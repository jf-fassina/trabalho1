// DONE:
#include <game/game.h>
#include <input/movement_controller.h>

void MovementController::update(const Input& input, Game& game) {
  cooldown -= input.getDt();
  const int dx = input.getMoveX(), dy = input.getMoveY();
  if (dx == 0 && dy == 0) {
    cooldown = 0; // a fresh tap moves at once
    return;
  }
  if (cooldown <= 0) {
    game.movePlayer(dx, dy);
    cooldown = STEP_DELAY;
  }
}
