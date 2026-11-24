// WIP: rollEncounter
#include <game/game.h>
#include <map/unsafe_room.h>

bool UnsafeRoom::rollEncounter() const {
  // como a sorte vai mexer com isso?

  // TODO: random roll against encounter_rate
  // std::uniform_real_distribution<float> d(0.f, 1.f);
  // return d(Random::rng()) < encounter_rate;
  // Luck (question above): scale the rate down by the player's lck, e.g.
  // rate * (1 - min(lck, 100) / 200.f); needs lck as a parameter.
  return false;
}

void UnsafeRoom::onEnter(Game& game) {
  // TODO: if rollEncounter() -> game.startBattle(...)
  // UnsafeRoom has no enemy list, so nothing to start here: leave it
  // empty (NormalRoom/HiddenRoom do the roll themselves), or move
  // enemy_pool up from NormalRoom into UnsafeRoom and roll here.
}

float UnsafeRoom::getEncounterRate() const { return this->encounter_rate; }
void UnsafeRoom::setEncounterRate(float encounter_rate) {
  this->encounter_rate = encounter_rate;
}
