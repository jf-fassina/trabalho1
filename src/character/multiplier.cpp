// DONE:
#include <character/multiplier.h>

Multiplier::Multiplier()
    : hp(1), mp(1), atk(1), def(1), spa(1), spd(1), spe(1), lck(1) {}

Multiplier::Multiplier(float mt)
    : hp(mt), mp(mt), atk(mt), def(mt), spa(mt), spd(mt), spe(mt), lck(mt) {}

Multiplier::Multiplier(float hp, float mp, float atk, float def, float spa,
                       float spd, float spe, float lck)
    : hp(hp), mp(mp), atk(atk), def(def), spa(spa), spd(spd), spe(spe),
      lck(lck) {}

float Multiplier::getHP() const { return this->hp; }
float Multiplier::getMP() const { return this->mp; }
float Multiplier::getAtk() const { return this->atk; }
float Multiplier::getDef() const { return this->def; }
float Multiplier::getSpA() const { return this->spa; }
float Multiplier::getSpD() const { return this->spd; }
float Multiplier::getSpe() const { return this->spe; }
float Multiplier::getLck() const { return this->lck; }
