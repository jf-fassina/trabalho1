// DONE:
#include <input/input_manager.h>
#include <render/renderer.h>

#include <SDL3/SDL.h>

bool InputManager::poll(Input& input, const Renderer& renderer) {
  input = Input();
  uint64_t now = SDL_GetTicksNS();
  if (last_poll_ns != 0)
    input.dt = static_cast<float>(now - last_poll_ns) / 1e9f;
  last_poll_ns = now;

  const bool* keys = SDL_GetKeyboardState(nullptr);
  input.move_x =
      (keys[SDL_SCANCODE_D] ? 1 : 0) - (keys[SDL_SCANCODE_A] ? 1 : 0);
  input.move_y =
      (keys[SDL_SCANCODE_S] ? 1 : 0) - (keys[SDL_SCANCODE_W] ? 1 : 0);

  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_EVENT_QUIT)
      return false;
    if (e.type == SDL_EVENT_MOUSE_MOTION) {
      renderer.windowToLogical(e.motion.x, e.motion.y, input.mouse_x,
                               input.mouse_y);
      input.mouse_moved = true;
      continue;
    }
    if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
      renderer.windowToLogical(e.button.x, e.button.y, input.mouse_x,
                               input.mouse_y);
      if (e.button.button == SDL_BUTTON_LEFT)
        input.click_left = true;
      else if (e.button.button == SDL_BUTTON_RIGHT)
        input.click_right = true;
      continue;
    }
    if (e.type != SDL_EVENT_KEY_DOWN)
      continue;
    switch (e.key.key) {
    case SDLK_UP:
      input.up = true;
      break;
    case SDLK_DOWN:
      input.down = true;
      break;
    case SDLK_LEFT:
      input.left = true;
      break;
    case SDLK_RIGHT:
      input.right = true;
      break;
    case SDLK_RETURN:
    case SDLK_SPACE:
    case SDLK_Z:
      input.confirm = true;
      break;
    case SDLK_ESCAPE:
    case SDLK_X:
      input.back = true;
      break;
    case SDLK_Q:
      input.tab_prev = true;
      break;
    case SDLK_E:
    case SDLK_TAB:
      input.tab_next = true;
      break;
    case SDLK_I:
      input.inventory = true;
      break;
    default:
      break;
    }
  }
  return true;
}
