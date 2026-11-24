// WIP: apply the item effect
#include <character/character.h>
#include <item/bag.h>
#include <item/item.h>

unsigned int Item::getItemStackLim() const { return this->stack_lim; }

void Item::use(Character& target, Item& item, Bag& bag) {
  // TODO: consumables are depleted on use (BR-13); apply item effect to target.
  // Item::use only applies the effect:
  //   target.heal(status.getHP()); target.restoreMP(status.getMP());
  //   (other stats: temporary buff, needs a timed field on Character).
  // Depleting is the bag's job: the caller (Game::useItem) does
  // bag.rm(item, 1). Gear (equip slot != BAG) is not used: return.
  bag.rm(item, 1);
}

unsigned int Item::getId() const { return this->id_item; }
void Item::setId(unsigned int id_item) { this->id_item = id_item; }
unsigned int Item::getPrice() const { return this->price; }
void Item::setPrice(unsigned int price) { this->price = price; }
const std::string& Item::getName() const { return this->name; }
void Item::setName(const std::string& name) { this->name = name; }
const std::string& Item::getDesc() const { return this->desc; }
void Item::setDesc(const std::string& desc) { this->desc = desc; }
const StatusTable& Item::getStatus() const { return this->status; }
void Item::setStatus(const StatusTable& status) { this->status = status; }
Rarity Item::getRarity() const { return this->rarity; }
void Item::setRarity(Rarity rarity) { this->rarity = rarity; }
EquipSlot Item::getEquipSlot() const { return this->equip_slot; }
void Item::setEquipSlot(EquipSlot equip_slot) { this->equip_slot = equip_slot; }
unsigned int Item::getStackLim() const { return this->stack_lim; }
void Item::setStackLim(unsigned int stack_lim) { this->stack_lim = stack_lim; }
