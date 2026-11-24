// DONE:
#include <item/item_stack.h>

ItemStack::ItemStack() {}
ItemStack::ItemStack(const Item& item, unsigned int quant)
    : item(item), quantity(quant) {}

bool ItemStack::addItem(unsigned int quant) {
  unsigned int lim = this->item.getItemStackLim();
  if (this->quantity >= lim)
    return quant == 0;
  unsigned int put = std::min(lim - this->quantity, quant);
  this->quantity += put;
  return quant == put;
}

bool ItemStack::rmItem(unsigned int quant) {
  if (quant > this->quantity)
    return false;
  this->quantity -= quant;
  return true;
}

const Item& ItemStack::getItem() const { return this->item; }
void ItemStack::setItem(const Item& item) { this->item = item; }
unsigned int ItemStack::getQuantity() const { return this->quantity; }
void ItemStack::setQuantity(unsigned int quantity) {
  this->quantity = quantity;
}
bool ItemStack::isEquipped() const { return this->equipped; }
void ItemStack::setEquipped(bool equipped) { this->equipped = equipped; }
