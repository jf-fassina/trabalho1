#include <game/loader.h>

#include <cereal/archives/json.hpp>
#include <cereal/types/string.hpp>
#include <cereal/types/vector.hpp>
#include <exception/rpg_exception.h>
#include <limits>
#include <map/boss_room.h>
#include <map/checkpoint_room.h>
#include <map/hidden_room.h>
#include <map/normal_room.h>
#include <map/shop_room.h>

Loader::Loader() : data_path(DEFAULT_PATH) {}

Loader::Loader(const std::string& data_path) : data_path(data_path) {}

std::ifstream Loader::openFile(const std::string& file) const {
  std::ifstream in(this->data_path + file);
  if (!in)
    throw DataNotFound("cannot open " + this->data_path + file);
  return in;
}

void Loader::enterEntry(cereal::JSONInputArchive& ar, const char* list,
                        unsigned int id, const std::string& file) {
  unsigned int size = enterArray(ar, list);
  for (unsigned int i = 0; i < size; ++i) {
    ar.startNode();
    unsigned int entry_id;
    ar(cereal::make_nvp("id", entry_id));
    if (entry_id == id)
      return; // left open: the caller reads the rest of the entry
    ar.finishNode();
  }
  throw DataNotFound(file, id);
}

unsigned int Loader::enterArray(cereal::JSONInputArchive& ar,
                                const char* name) {
  ar.setNextName(name);
  ar.startNode();
  cereal::size_type size;
  ar.loadSize(size);
  return static_cast<unsigned int>(size);
}

StatusTable Loader::readStatus(cereal::JSONInputArchive& ar,
                               const char* name) {
  unsigned int hp, mp, atk, def, spa, spd, spe, lck;
  ar.setNextName(name);
  ar.startNode();
  ar(cereal::make_nvp("hp", hp), cereal::make_nvp("mp", mp),
     cereal::make_nvp("atk", atk), cereal::make_nvp("def", def),
     cereal::make_nvp("spa", spa), cereal::make_nvp("spd", spd),
     cereal::make_nvp("spe", spe), cereal::make_nvp("lck", lck));
  ar.finishNode();
  StatusTable status;
  status.setHP(hp);
  status.setMP(mp);
  status.setAtk(atk);
  status.setDef(def);
  status.setSpA(spa);
  status.setSpD(spd);
  status.setSpe(spe);
  status.setLck(lck);
  return status;
}

Multiplier Loader::readMult(cereal::JSONInputArchive& ar, const char* name) {
  float hp, mp, atk, def, spa, spd, spe, lck;
  ar.setNextName(name);
  ar.startNode();
  ar(cereal::make_nvp("hp", hp), cereal::make_nvp("mp", mp),
     cereal::make_nvp("atk", atk), cereal::make_nvp("def", def),
     cereal::make_nvp("spa", spa), cereal::make_nvp("spd", spd),
     cereal::make_nvp("spe", spe), cereal::make_nvp("lck", lck));
  ar.finishNode();
  return Multiplier(hp, mp, atk, def, spa, spd, spe, lck);
}

SkillSet Loader::readSkills(cereal::JSONInputArchive& ar, const char* name) {
  SkillSet skills;
  unsigned int size = enterArray(ar, name);
  for (unsigned int i = 0; i < size; ++i) {
    std::string skill_name, desc;
    ar.startNode();
    ar(cereal::make_nvp("name", skill_name), cereal::make_nvp("desc", desc));
    StatusTable status = readStatus(ar, "status");
    ar.finishNode();
    skills.add(Skill(skill_name, desc, status));
  }
  ar.finishNode();
  return skills;
}

MoveSet Loader::readMoves(cereal::JSONInputArchive& ar, const char* name) {
  MoveSet moves;
  ar.setNextName(name);
  ar.startNode();
  unsigned int size = enterArray(ar, "attacks");
  for (unsigned int i = 0; i < size; ++i) {
    std::string atk_name;
    unsigned int dmg, mp_cost;
    ar.startNode();
    ar(cereal::make_nvp("name", atk_name), cereal::make_nvp("dmg", dmg),
       cereal::make_nvp("mp_cost", mp_cost));
    ar.finishNode();
    moves.addAtk(Attack(atk_name, dmg, mp_cost));
  }
  ar.finishNode();
  size = enterArray(ar, "defenses");
  for (unsigned int i = 0; i < size; ++i) {
    std::string def_name;
    unsigned int deduction, duration, mp_cost;
    ar.startNode();
    ar(cereal::make_nvp("name", def_name),
       cereal::make_nvp("deduction", deduction),
       cereal::make_nvp("duration", duration),
       cereal::make_nvp("mp_cost", mp_cost));
    ar.finishNode();
    moves.addDef(Defend(deduction, duration, mp_cost, def_name));
  }
  ar.finishNode();
  ar.finishNode();
  return moves;
}

Rarity Loader::rarityFromString(const std::string& s) {
  if (s == "COMMON")
    return COMMON;
  if (s == "UNCOMMON")
    return UNCOMMON;
  if (s == "RARE")
    return RARE;
  if (s == "EPIC")
    return EPIC;
  if (s == "LEGENDARY")
    return LEGENDARY;
  throw DataNotFound("rarity " + s);
}

EquipSlot Loader::equipSlotFromString(const std::string& s) {
  if (s == "BAG")
    return BAG;
  if (s == "RIGHT_HAND")
    return RIGHT_HAND;
  if (s == "LEFT_HAND")
    return LEFT_HAND;
  if (s == "HELMET")
    return HELMET;
  if (s == "CHESTPLATE")
    return CHESTPLATE;
  if (s == "LEGGINGS")
    return LEGGINGS;
  if (s == "BOOTS")
    return BOOTS;
  if (s == "ACCESSORY")
    return ACCESSORY;
  throw DataNotFound("equip slot " + s);
}

NPCType Loader::npcTypeFromString(const std::string& s) {
  if (s == "FRIENDLY")
    return FRIENDLY;
  if (s == "MERCHANT")
    return MERCHANT;
  if (s == "ENEMY")
    return ENEMY;
  if (s == "BOSS")
    return BOSS;
  throw DataNotFound("npc type " + s);
}

Race Loader::loadRace(unsigned int id_race) const {
  std::ifstream in = openFile("races.json");
  cereal::JSONInputArchive ar(in);
  enterEntry(ar, "races", id_race, "races.json");
  std::string name, desc;
  ar(cereal::make_nvp("name", name), cereal::make_nvp("desc", desc));
  Race race(name, desc, readMult(ar, "mult"), readSkills(ar, "skills"));
  race.setId(id_race);
  return race;
}

CharClass Loader::loadClass(unsigned int id_class) const {
  std::ifstream in = openFile("classes.json");
  cereal::JSONInputArchive ar(in);
  enterEntry(ar, "classes", id_class, "classes.json");
  std::string name, desc;
  ar(cereal::make_nvp("name", name), cereal::make_nvp("desc", desc));
  CharClass char_class(name, desc, readMult(ar, "mult"),
                       readSkills(ar, "skills"));
  char_class.setId(id_class);
  return char_class;
}

Item Loader::loadItem(unsigned int id_item) const {
  std::ifstream in = openFile("items.json");
  cereal::JSONInputArchive ar(in);
  enterEntry(ar, "items", id_item, "items.json");
  std::string name, desc, rarity, equip_slot;
  unsigned int price, stack_lim;
  ar(cereal::make_nvp("name", name), cereal::make_nvp("desc", desc),
     cereal::make_nvp("price", price), cereal::make_nvp("stack_lim", stack_lim),
     cereal::make_nvp("rarity", rarity),
     cereal::make_nvp("equip_slot", equip_slot));
  Item item;
  item.setId(id_item);
  item.setName(name);
  item.setDesc(desc);
  item.setPrice(price);
  item.setStackLim(stack_lim);
  item.setRarity(rarityFromString(rarity));
  item.setEquipSlot(equipSlotFromString(equip_slot));
  item.setStatus(readStatus(ar, "status"));
  return item;
}

NPC Loader::loadNPC(unsigned int id_npc) const {
  std::ifstream in = openFile("npcs.json");
  cereal::JSONInputArchive ar(in);
  enterEntry(ar, "npcs", id_npc, "npcs.json");
  std::string name, type;
  bool sex, interactable;
  unsigned int id_race, id_class, lvl, xp_reward;
  std::vector<std::string> dialogue;
  ar(cereal::make_nvp("name", name), cereal::make_nvp("sex", sex),
     cereal::make_nvp("type", type), cereal::make_nvp("race", id_race),
     cereal::make_nvp("class", id_class), cereal::make_nvp("lvl", lvl),
     cereal::make_nvp("xp_reward", xp_reward),
     cereal::make_nvp("interactable", interactable),
     cereal::make_nvp("dialogue", dialogue));
  NPC npc;
  npc.setIdNpc(id_npc);
  npc.setName(name);
  npc.setSex(sex);
  npc.setType(npcTypeFromString(type));
  npc.setRace(loadRace(id_race));
  npc.setCharClass(loadClass(id_class));
  npc.setLvl(lvl);
  npc.setXpReward(xp_reward);
  npc.setInteractable(interactable);
  npc.setDialogue(dialogue);
  npc.setBaseStatus(readStatus(ar, "base_status"));
  npc.setMoves(readMoves(ar, "moves"));
  npc.calculateStatus();
  npc.setAlive(true);

  unsigned int id_loot;
  float drop_chance;
  std::vector<unsigned int> loot_ids;
  ar.setNextName("loot");
  ar.startNode();
  ar(cereal::make_nvp("id", id_loot),
     cereal::make_nvp("drop_chance", drop_chance),
     cereal::make_nvp("items", loot_ids));
  ar.finishNode();
  LootTable loot;
  loot.setId(id_loot);
  loot.setDropChance(drop_chance);
  std::vector<Item> loot_items;
  for (unsigned int id : loot_ids)
    loot_items.push_back(loadItem(id));
  loot.setItems(loot_items);
  npc.setLootTable(loot);
  return npc;
}

TileCollision Loader::collisionFromString(const std::string& s) {
  if (s == "NONE")
    return TileCollision::NONE;
  if (s == "SOLID")
    return TileCollision::SOLID;
  if (s == "OBJECT")
    return TileCollision::OBJECT;
  if (s == "HAZARD")
    return TileCollision::HAZARD;
  throw DataNotFound("collision " + s);
}

TileId Loader::toTileId(unsigned int id) {
  if (id > std::numeric_limits<TileId>::max())
    throw DataNotFound("tile id " + std::to_string(id) +
                       " does not fit in TileId");
  return static_cast<TileId>(id);
}

std::map<TileId, Tile> Loader::loadTileset() const {
  std::ifstream in = openFile("tiles.json");
  cereal::JSONInputArchive ar(in);
  std::map<TileId, Tile> tileset;
  unsigned int size = enterArray(ar, "tiles");
  for (unsigned int i = 0; i < size; ++i) {
    unsigned int id;
    std::string name, layer, collision, object, sprite;
    bool walkable, interactable;
    ar.startNode();
    ar(cereal::make_nvp("id", id), cereal::make_nvp("name", name),
       cereal::make_nvp("layer", layer),
       cereal::make_nvp("collision", collision),
       cereal::make_nvp("walkable", walkable),
       cereal::make_nvp("interactable", interactable),
       cereal::make_nvp("object", object),
       cereal::make_nvp("sprite", sprite));
    ar.finishNode();
    Tile tile;
    tile.setId(toTileId(id));
    tile.setName(name);
    tile.setLayer(layer);
    tile.setCollision(collisionFromString(collision));
    tile.setWalkable(walkable);
    tile.setInteractable(interactable);
    tile.setObject(object);
    tile.setSprite(sprite);
    tileset[tile.getId()] = tile;
  }
  return tileset;
}

// "type": { "kind": "SHOP" | "CHECKPOINT" | "NORMAL" | "BOSS" | "HIDDEN", ...
// plus the fields of that kind }
std::shared_ptr<RoomType>
Loader::loadRoomType(cereal::JSONInputArchive& ar) const {
  std::string kind;
  ar.setNextName("type");
  ar.startNode();
  ar(cereal::make_nvp("kind", kind));
  std::shared_ptr<RoomType> type;
  if (kind == "SHOP") {
    auto shop = std::make_shared<ShopRoom>();
    std::vector<std::pair<Item, unsigned int>> stock;
    unsigned int size = enterArray(ar, "stock");
    for (unsigned int i = 0; i < size; ++i) {
      unsigned int id_item, quantity;
      ar.startNode();
      ar(cereal::make_nvp("item", id_item),
         cereal::make_nvp("quantity", quantity));
      ar.finishNode();
      stock.push_back({loadItem(id_item), quantity});
    }
    ar.finishNode();
    shop->setStock(stock);
    type = shop;
  } else if (kind == "CHECKPOINT") {
    type = std::make_shared<CheckPointRoom>();
  } else if (kind == "NORMAL" || kind == "BOSS" || kind == "HIDDEN") {
    float encounter_rate;
    ar(cereal::make_nvp("encounter_rate", encounter_rate));
    std::shared_ptr<UnsafeRoom> unsafe;
    if (kind == "NORMAL") {
      auto normal = std::make_shared<NormalRoom>();
      NormalRoom::EnemyPool pool;
      unsigned int size = enterArray(ar, "enemy_pool");
      for (unsigned int i = 0; i < size; ++i) {
        std::vector<unsigned int> ids;
        unsigned int weight;
        ar.startNode();
        ar(cereal::make_nvp("npcs", ids), cereal::make_nvp("weight", weight));
        ar.finishNode();
        std::vector<NPC> group;
        for (unsigned int id : ids)
          group.push_back(loadNPC(id));
        pool.push_back({group, weight});
      }
      ar.finishNode();
      normal->setEnemyPool(pool);
      unsafe = normal;
    } else if (kind == "BOSS") {
      auto boss = std::make_shared<BossRoom>();
      unsigned int id_boss;
      float x, y;
      ar(cereal::make_nvp("boss", id_boss), cereal::make_nvp("boss_x", x),
         cereal::make_nvp("boss_y", y));
      NPC boss_npc = loadNPC(id_boss);
      Position pos;
      pos.setX(x);
      pos.setY(y);
      boss_npc.setPosition(pos);
      boss->setBoss(boss_npc);
      boss->setDefeated(false);
      unsafe = boss;
    } else {
      unsafe = std::make_shared<HiddenRoom>();
    }
    unsafe->setEncounterRate(encounter_rate);
    type = unsafe;
  } else {
    throw DataNotFound("room kind " + kind);
  }
  ar.finishNode();
  type->setName(kind);
  return type;
}

// "objects": [ { "id", "def", "x", "y", "state", "facing",
//               "to": { "map", "room", "door" }, "loot": [ item ids ] } ]
std::vector<MapObject> Loader::loadObjects(cereal::JSONInputArchive& ar) const {
  std::vector<MapObject> objects;
  unsigned int size = enterArray(ar, "objects");
  for (unsigned int i = 0; i < size; ++i) {
    std::string id, def, state, facing, door;
    unsigned int x, y;
    int to_map, to_room;
    std::vector<unsigned int> loot;
    ar.startNode();
    ar(cereal::make_nvp("id", id), cereal::make_nvp("def", def),
       cereal::make_nvp("x", x), cereal::make_nvp("y", y),
       cereal::make_nvp("state", state), cereal::make_nvp("facing", facing),
       cereal::make_nvp("loot", loot));
    ar.setNextName("to");
    ar.startNode();
    ar(cereal::make_nvp("map", to_map), cereal::make_nvp("room", to_room),
       cereal::make_nvp("door", door));
    ar.finishNode();
    ar.finishNode();
    MapObject object;
    object.setId(id);
    object.setDef(def);
    object.setX(x);
    object.setY(y);
    object.setState(state);
    object.setFacing(facing);
    object.setTargetMap(to_map);
    object.setTargetRoom(to_room);
    object.setTargetDoor(door);
    object.setLoot(loot);
    objects.push_back(object);
  }
  ar.finishNode();
  return objects;
}

// "tiles" holds `height` rows of `width` tile ids from tiles.json
Room Loader::loadRoom(cereal::JSONInputArchive& ar,
                      const std::map<TileId, Tile>& tileset,
                      unsigned int id_map, std::vector<NPC>& npcs) const {
  unsigned int id, width, height, base_floor;
  std::string name, category;
  std::vector<std::vector<unsigned int>> rows;
  ar(cereal::make_nvp("id", id), cereal::make_nvp("name", name),
     cereal::make_nvp("category", category), cereal::make_nvp("width", width),
     cereal::make_nvp("height", height),
     cereal::make_nvp("base_floor", base_floor),
     cereal::make_nvp("tiles", rows));
  if (rows.size() != height)
    throw DataNotFound("room " + std::to_string(id) + ": expected " +
                       std::to_string(height) + " rows");
  std::vector<Tile> tiles;
  for (const std::vector<unsigned int>& row : rows) {
    if (row.size() != width)
      throw DataNotFound("room " + std::to_string(id) + ": expected rows of " +
                         std::to_string(width) + " tiles");
    for (unsigned int tile_id : row) {
      auto it = tileset.find(toTileId(tile_id));
      if (it == tileset.end())
        throw DataNotFound("tiles.json", tile_id);
      tiles.push_back(it->second);
    }
  }
  Room room;
  room.setId(id);
  room.setName(name);
  room.setCategory(category);
  room.setWidth(width);
  room.setHeight(height);
  room.setBaseFloor(toTileId(base_floor));
  room.setTiles(tiles);
  room.setObjects(loadObjects(ar));

  // "npcs": [ { "id": <npcs.json id>, "x": .., "y": .. } ]
  unsigned int size = enterArray(ar, "npcs");
  for (unsigned int i = 0; i < size; ++i) {
    unsigned int id_npc;
    float x, y;
    ar.startNode();
    ar(cereal::make_nvp("id", id_npc), cereal::make_nvp("x", x),
       cereal::make_nvp("y", y));
    ar.finishNode();
    NPC npc = loadNPC(id_npc);
    Position pos;
    pos.setX(x);
    pos.setY(y);
    pos.setIdMap(id_map);
    npc.setPosition(pos);
    npcs.push_back(npc);
  }
  ar.finishNode();
  room.setType(loadRoomType(ar));
  return room;
}

GameMap Loader::loadGameMap(unsigned int id_map) const {
  std::map<TileId, Tile> tileset = loadTileset();
  std::ifstream in = openFile("maps.json");
  cereal::JSONInputArchive ar(in);
  enterEntry(ar, "maps", id_map, "maps.json");
  std::string name;
  unsigned int lvl;
  std::vector<unsigned int> floor_ids;
  ar(cereal::make_nvp("name", name), cereal::make_nvp("lvl", lvl),
     cereal::make_nvp("floor_items", floor_ids));
  GameMap map;
  map.setId(id_map);
  map.setName(name);
  map.setLvl(lvl);

  std::vector<Item> floor_items;
  for (unsigned int id : floor_ids)
    floor_items.push_back(loadItem(id));
  map.setFloorItems(floor_items);

  // "npcs": [ { "id": <npcs.json id>, "x": .., "y": .. } ]
  std::vector<NPC> npcs;
  unsigned int size = enterArray(ar, "npcs");
  for (unsigned int i = 0; i < size; ++i) {
    unsigned int id;
    float x, y;
    ar.startNode();
    ar(cereal::make_nvp("id", id), cereal::make_nvp("x", x),
       cereal::make_nvp("y", y));
    ar.finishNode();
    NPC npc = loadNPC(id);
    Position pos;
    pos.setX(x);
    pos.setY(y);
    pos.setIdMap(id_map);
    npc.setPosition(pos);
    npcs.push_back(npc);
  }
  ar.finishNode();

  std::vector<Area> areas;
  size = enterArray(ar, "areas");
  for (unsigned int i = 0; i < size; ++i) {
    unsigned int id, toughness;
    std::string area_name;
    ar.startNode();
    ar(cereal::make_nvp("id", id), cereal::make_nvp("name", area_name),
       cereal::make_nvp("toughness", toughness));
    std::vector<Room> rooms;
    unsigned int room_count = enterArray(ar, "rooms");
    for (unsigned int j = 0; j < room_count; ++j) {
      ar.startNode();
      rooms.push_back(loadRoom(ar, tileset, id_map, npcs));
      ar.finishNode();
    }
    ar.finishNode();
    ar.finishNode();
    Area area;
    area.setId(id);
    area.setName(area_name);
    area.setToughness(toughness);
    area.setRooms(rooms);
    areas.push_back(area);
  }
  ar.finishNode();
  map.setNPCs(npcs); // map-level NPCs, then every room's NPCs
  Layout layout;
  layout.setAreas(areas);
  map.setLayout(layout);
  return map;
}

Game Loader::loadDemoGame() const {
  Game game;

  Player player;
  player.setName("Gaúcho");
  player.setLvl(4);
  player.setXp(player.getRequiredXP() * 62 / 100);
  player.setGold(128);
  StatusTable base;
  base.setHP(60);
  base.setMP(24);
  base.setAtk(14);
  base.setDef(9);
  base.setSpe(6);
  base.setLck(3);
  player.setBaseStatus(base);
  StatusTable now = base;
  now.setHP(42);
  now.setMP(18);
  player.setStatus(now);
  Position pos;
  pos.setX(5);
  pos.setY(5);
  player.setPos(pos);

  std::vector<ItemStack> stacks;
  struct Gear {
    EquipSlot slot;
    Rarity rarity;
    const char* name;
    const char* desc;
    unsigned int quantity;
    bool equipped;
  } gear[] = {
      {HELMET, COMMON, "Chapéu de Aba Larga", "Protege do sol do pampa.", 1,
       true},
      {CHESTPLATE, UNCOMMON, "Poncho de Lã", "Quente e resistente.", 1, true},
      {RIGHT_HAND, RARE, "Facão de Campo", "Golpe simples, 1 alvo.", 1, true},
      {LEGGINGS, EPIC, "Bombacha Bordada", "Bordada pela Vó Chica.", 1, true},
      {BOOTS, COMMON, "Botas de Garrão", "Couro cru, firmes no barro.", 1,
       true},
      {LEFT_HAND, UNCOMMON, "Rodela de Couro", "Escudo leve de couro.", 1,
       true},
      {BAG, COMMON, "Cuia de Mate", "Chimarrão quente: recupera PV.", 3,
       false},
      {RIGHT_HAND, EPIC, "Lança de Lanceiro",
       "Herança dos lanceiros farroupilhas.", 1, false},
  };
  for (const Gear& g : gear) {
    Item item;
    item.setEquipSlot(g.slot);
    item.setRarity(g.rarity);
    item.setName(g.name);
    item.setDesc(g.desc);
    ItemStack stack(item, g.quantity);
    stack.setEquipped(g.equipped);
    stacks.push_back(stack);
  }
  Bag bag(15);
  bag.setItems(stacks);
  player.setBag(bag);
  game.setPlayer(player);

  GameMap map;
  map.setName("Salão · B1");
  NPC slime;
  slime.setName("Slime");
  slime.setType(ENEMY);
  Position sp;
  sp.setX(3);
  sp.setY(5);
  slime.setPosition(sp);
  slime.setAlive(true);
  NPC merchant;
  merchant.setType(MERCHANT);
  merchant.setName("Mascate");
  merchant.setDialogue(
      {"Ia vender tudo na feira, mas pra ti faço preço de compadre.",
       "Volta quando tiver uns pila, tchê!"});
  Position mp;
  mp.setX(6);
  mp.setY(4);
  merchant.setPosition(mp);
  merchant.setAlive(true);
  map.setNPCs({slime, merchant});
  game.setCurrentMap(map);
  return game;
}

const std::string &Loader::getDataPath() const { return this->data_path; }
void Loader::setDataPath(const std::string &data_path) { this->data_path = data_path; }
