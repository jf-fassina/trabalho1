#include <game/loader.h>

GameMap Loader::loadGameMap(unsigned int id_map) const {
  // TODO: read map data from data_path
}

Race Loader::loadRace(unsigned int id_race) const {
  // TODO: read race data from data_path
}

CharClass Loader::loadClass(unsigned int id_class) const {
  // TODO: read class data from data_path
}

Item Loader::loadItem(unsigned int id_item) const {
  // TODO: read item data from data_path
}

NPC Loader::loadNPC(unsigned int id_npc) const {
  // TODO: read npc data from data_path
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
