// DONE:
#include <item/bag.h>

Bag::Bag() : capacity(9) {}
Bag::Bag(unsigned int cap) : capacity(cap) {}

bool Bag::add(const Item& item, unsigned int quant) {
  unsigned int lim = item.getItemStackLim();

  if (ItemStack* stack = findItemStack(item)) {
    unsigned int room = lim - stack->getQuantity();
    unsigned int put = std::min(room, quant);
    stack->setQuantity(stack->getQuantity() + put);
    quant -= put;
  }

  while (quant > 0 && items.size() < capacity) {
    unsigned int put = std::min(lim, quant);
    items.push_back(ItemStack(item, put));
    quant -= put;
  }

  return quant == 0;
}

bool Bag::rm(const Item& item, unsigned int quantity) {
  ItemStack* stack = findItemStack(item);
  if (stack == nullptr || stack->getQuantity() < quantity)
    return false;
  if (stack->getQuantity() == quantity) {
    items.erase(items.begin() + (stack - items.data()));
    return true;
  }
  stack->setQuantity(stack->getQuantity() - quantity);
  return true;
}

ItemStack* Bag::findItemStack(const Item& item) {
  for (auto& stack : items)
    if (stack.getItem().getId() == item.getId())
      return &stack;
  return nullptr;
}

unsigned int Bag::getCapacity() const { return this->capacity; }
void Bag::setCapacity(unsigned int capacity) { this->capacity = capacity; }
const std::vector<ItemStack>& Bag::getItems() const { return this->items; }
void Bag::setItems(const std::vector<ItemStack>& items) { this->items = items; }

const ItemStack* Bag::getEquipped(EquipSlot slot) const {
  for (const ItemStack& st : this->items)
    if (st.isEquipped() && st.getItem().getEquipSlot() == slot)
      return &st;
  return nullptr;
}
