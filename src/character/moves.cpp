// DONE:
#include <character/character.h>
#include <character/moves.h>

unsigned int Move::getCurrentID() { return current_id++; }
unsigned int Move::getID() const { return this->id_move; }

Move::Move() : id_move(getCurrentID()), mp_cost(0), name("") {}
Move::Move(const std::string& nm, unsigned int mp)
    : id_move(getCurrentID()), mp_cost(mp), name(nm) {}
Move::~Move() {}

unsigned int Move::getMpCost() const { return this->mp_cost; }
void Move::setMpCost(unsigned int mp_cost) { this->mp_cost = mp_cost; }
const std::string& Move::getName() const { return this->name; }
void Move::setName(const std::string& name) { this->name = name; }
