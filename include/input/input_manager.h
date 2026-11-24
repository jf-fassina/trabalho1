// DONE:
#ifndef _INPUT_MANAGER_H
#define _INPUT_MANAGER_H

#include <input/input.h>
#include <reused.h>

class Renderer;

// Reads SDL's events and keyboard state into an Input, once per frame.
class InputManager {
private:
  uint64_t last_poll_ns = 0;

public:
  // false when the player closed the window. Mouse positions come out in
  // the renderer's current logical coordinates.
  bool poll(Input& input, const Renderer& renderer);
};
#endif
