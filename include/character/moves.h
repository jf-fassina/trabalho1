// DONE:
#ifndef _MOVES_H
#define _MOVES_H

#include <reused.h>

// Character is abstract: only used by reference. moves.cpp includes it.
class Character;

// Abstract: base of every battle move (Attack, Defend). Battle only knows
// Move and calls execute(); each subclass decides what it does.
class Move {
private:
  static inline unsigned int current_id = 0;
  unsigned int id_move;
  unsigned int mp_cost;
  std::string name;

public:
  Move();
  Move(const std::string& name, unsigned int mp_cost);
  virtual ~Move();
  static unsigned int getCurrentID();
  // user: who uses the move. target: who receives it (Defend ignores it).
  virtual void execute(Character& user, Character& target) const = 0;
  unsigned int getID() const;
  unsigned int getMpCost() const;
  void setMpCost(unsigned int mp_cost);
  const std::string& getName() const;
  void setName(const std::string& name);
};
#endif
