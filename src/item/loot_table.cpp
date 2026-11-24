// DONE:
#include "character/status_table.h"
#include <item/loot_table.h>
#include <random.h>

// optionoal faz com qeu talvez volte um item!
// FEAT: Show at README.md
std::optional<Item> LootTable::drop(const StatusTable& st) const {
  if (items.empty())
    return std::nullopt;

  double p =
      std::min(1.0, drop_chance + st.getLck() * 0.001); // luck bonus, tune
  if (!std::bernoulli_distribution(p)(Random::rng()))
    return std::nullopt;

  return items[std::uniform_int_distribution<size_t>(0, items.size() -
                                                            1)(Random::rng())];
}

unsigned int LootTable::getId() const { return this->id; }
void LootTable::setId(unsigned int id) { this->id = id; }
const std::vector<Item>& LootTable::getItems() const { return this->items; }
void LootTable::setItems(const std::vector<Item>& items) {
  this->items = items;
}
float LootTable::getDropChance() const { return this->drop_chance; }
void LootTable::setDropChance(float drop_chance) {
  this->drop_chance = drop_chance;
}
