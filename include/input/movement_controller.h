// DONE:
#ifndef _MOVEMENT_CONTROLLER_H
#define _MOVEMENT_CONTROLLER_H

#include <input/input.h>

class Game;

// Turns held WASD into tile steps: one step at once on a fresh press, then
// one every STEP_DELAY seconds while held. Two keys move diagonally.
class MovementController {
private:
  static constexpr float STEP_DELAY = 0.15f; // s per tile while held
  float cooldown = 0;

public:
  void update(const Input& input, Game& game);
};
#endif
