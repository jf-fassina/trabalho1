// WIP: save the room id; free functions into the class
#include <chrono>
#include <ctime>
#include <iomanip>
#include <save/save_mapper.h>
#include <sstream>

namespace {
const int SAVE_VERSION = 1;

StatusTableSave toStatusSave(const StatusTable& s) {
  return {s.getHP(),  s.getMP(),  s.getAtk(), s.getDef(),
          s.getSpA(), s.getSpD(), s.getSpe(), s.getLck()};
}

StatusTable fromStatusSave(const StatusTableSave& s) {
  StatusTable t;
  t.setHP(s.hp);
  t.setMP(s.mp);
  t.setAtk(s.atk);
  t.setDef(s.def);
  t.setSpA(s.spa);
  t.setSpD(s.spd);
  t.setSpe(s.spe);
  t.setLck(s.lck);
  return t;
}

PositionSave toPositionSave(const Position& p) {
  return {p.getX(), p.getY(), std::to_string(p.getIdMap())};
}

Position fromPositionSave(const PositionSave& s) {
  Position p;
  p.setX(s.x);
  p.setY(s.y);
  p.setIdMap(static_cast<unsigned int>(std::stoul(s.id_map)));
  return p;
}

ItemSave toItemSave(const Item& item, unsigned int quantity, bool equipped) {
  return {item.getId(), quantity, equipped};
}

std::string npcTypeToString(NPCType t) {
  switch (t) {
  case FRIENDLY:
    return "FRIENDLY";
  case MERCHANT:
    return "MERCHANT";
  case ENEMY:
    return "ENEMY";
  case BOSS:
    return "BOSS";
  }
  return "FRIENDLY";
}

NPCType npcTypeFromString(const std::string& s) {
  if (s == "MERCHANT")
    return MERCHANT;
  if (s == "ENEMY")
    return ENEMY;
  if (s == "BOSS")
    return BOSS;
  return FRIENDLY;
}

std::string nowTimestamp() {
  std::time_t t = std::chrono::system_clock::to_time_t(
      std::chrono::system_clock::now());
  std::ostringstream os;
  os << std::put_time(std::localtime(&t), "%Y-%m-%d %H:%M:%S");
  return os.str();
}
} // namespace

// Layout of SaveData::map: [0] = current map, [1] = base map.
SaveData SaveMapper::toSaveData(const Game& game) {
  SaveData data;
  data.version = SAVE_VERSION;
  data.timestamp = nowTimestamp();
  data.player = toPlayerSave(game.getPlayer());
  data.map.push_back(toMapSave(game.getCurrentMap()));
  data.map.push_back(toMapSave(game.getBaseMap()));
  data.progress = toProgressSave(game.getProgress());
  return data;
}

Game SaveMapper::toGame(const SaveData& data) {
  if (data.version != SAVE_VERSION)
    throw std::runtime_error("unsupported save version " +
                             std::to_string(data.version));
  if (data.map.size() < 2)
    throw std::runtime_error("corrupt save: missing map data");
  Game game;
  game.setPlayer(fromPlayerSave(data.player));
  game.setCurrentMap(fromMapSave(data.map[0]));
  game.setBaseMap(fromMapSave(data.map[1]));
  game.setProgress(fromProgressSave(data.progress));
  game.setState(EXPLORING); // a save never resumes mid-battle or mid-menu
  return game;
}

PlayerSave SaveMapper::toPlayerSave(const Player& player) {
  PlayerSave s;
  s.name = player.getName();
  s.sex = player.isSex();
  s.id_race = player.getRace().getId();
  s.id_class = player.getCharClass().getId();
  s.lvl = player.getLvl();
  s.xp = player.getXp();
  s.gold = player.getGold();
  s.hp = player.getStatus().getHP();
  s.mp = player.getStatus().getMP();
  s.base_status = toStatusSave(player.getBaseStatus());
  s.bag.capacity = player.getBag().getCapacity();
  for (const ItemStack& st : player.getBag().getItems())
    s.bag.items.push_back(
        toItemSave(st.getItem(), st.getQuantity(), st.isEquipped()));
  for (const Skill& sk : player.getSkills().getList())
    s.skills.push_back({sk.getName(), sk.getDesc(), toStatusSave(sk.getStatus())});
  for (const Attack& a : player.getMoves().getAttacks())
    s.moves.attacks.push_back({a.getName(), a.getDmg(), a.getMpCost()});
  for (const Defend& d : player.getMoves().getDefenses())
    s.moves.defenses.push_back(
        {d.getName(), d.getDeduction(), d.getDuration(), d.getMpCost()});
  s.position = toPositionSave(player.getPos());
  return s;
}

Player SaveMapper::fromPlayerSave(const PlayerSave& save) {
  Player p;
  p.setName(save.name);
  p.setSex(save.sex);
  p.setRace(loader.loadRace(save.id_race));
  p.setCharClass(loader.loadClass(save.id_class));
  p.setLvl(save.lvl);
  p.setXp(save.xp);
  p.setGold(save.gold);
  p.setBaseStatus(fromStatusSave(save.base_status));
  p.calculateStatus(); // rebuild derived status, then restore current hp/mp
  StatusTable st = p.getStatus();
  st.setHP(save.hp);
  st.setMP(save.mp);
  p.setStatus(st);

  Bag bag(save.bag.capacity);
  std::vector<ItemStack> stacks;
  for (const ItemSave& is : save.bag.items) {
    ItemStack stack(loader.loadItem(is.id_item), is.quantity);
    stack.setEquipped(is.equipped);
    stacks.push_back(stack);
  }
  bag.setItems(stacks);
  p.setBag(bag);

  SkillSet skills;
  for (const SkillSave& sk : save.skills)
    skills.add(Skill(sk.name, sk.desc, fromStatusSave(sk.status)));
  p.setSkills(skills);

  MoveSet moves;
  for (const AttackSave& a : save.moves.attacks)
    moves.addAtk(Attack(a.name, a.dmg, a.mp_cost));
  for (const DefendSave& d : save.moves.defenses)
    moves.addDef(Defend(d.deduction, d.duration, d.mp_cost, d.name));
  p.setMoves(moves);

  p.setPos(fromPositionSave(save.position));
  return p;
}

MapSave SaveMapper::toMapSave(const GameMap& map) {
  MapSave s;
  s.id_map = map.getId();
  for (const NPC& n : map.getNPCs())
    s.npcs.push_back(toNPCSave(n));
  for (const Item& i : map.getFloorItems())
    s.floor_items.push_back(toItemSave(i, 1, false));
  s.flags = map.getFlags();
  return s;
}

GameMap SaveMapper::fromMapSave(const MapSave& save) {
  GameMap map = loader.loadGameMap(save.id_map);
  std::vector<NPC> npcs;
  for (const NPCSave& n : save.npcs)
    npcs.push_back(fromNPCSave(n));
  map.setNPCs(npcs);
  std::vector<Item> items;
  for (const ItemSave& i : save.floor_items)
    items.push_back(loader.loadItem(i.id_item));
  map.setFloorItems(items);
  map.setFlags(save.flags);
  return map;
}

NPCSave SaveMapper::toNPCSave(const NPC& npc) {
  NPCSave s;
  s.id_npc = npc.getIdNpc();
  s.id_loot_table = npc.getLootTable().getId();
  s.type = npcTypeToString(npc.getType());
  s.position = toPositionSave(npc.getPosition());
  s.baseStatus = toStatusSave(npc.getBaseStatus());
  s.alive = npc.isAlive();
  return s;
}

NPC SaveMapper::fromNPCSave(const NPCSave& save) {
  NPC npc = loader.loadNPC(save.id_npc);
  npc.setType(npcTypeFromString(save.type));
  npc.setPosition(fromPositionSave(save.position));
  npc.setBaseStatus(fromStatusSave(save.baseStatus));
  npc.calculateStatus();
  npc.setAlive(save.alive);
  return npc;
}

ProgressSave SaveMapper::toProgressSave(const Progress& progress) {
  ProgressSave s;
  s.events = progress.getEvents();
  s.variables = progress.getVariables();
  return s;
}

Progress SaveMapper::fromProgressSave(const ProgressSave& save) {
  Progress p;
  for (const auto& [key, value] : save.events)
    p.setEvent(key, value);
  for (const auto& [key, value] : save.variables)
    p.setVariable(key, value);
  return p;
}
