#include <game/game.h>
#include <map/unsafe_room.h>

bool UnsafeRoom::rollEncounter() const {
  // como a sorte vai mexer com isso?

  // TODO: random roll against encounter_rate
  return false;
}

void UnsafeRoom::onEnter(Game& game) {
  // TODO: if rollEncounter() -> game.startBattle(...)
}

float UnsafeRoom::getEncounterRate() const { return this->encounter_rate; }
void UnsafeRoom::setEncounterRate(float encounter_rate) {
  this->encounter_rate = encounter_rate;
}
