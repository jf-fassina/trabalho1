// DONE:
#include <input/input.h>

bool Input::isUp() const { return this->up; }
bool Input::isDown() const { return this->down; }
bool Input::isLeft() const { return this->left; }
bool Input::isRight() const { return this->right; }
bool Input::isConfirm() const { return this->confirm; }
bool Input::isBack() const { return this->back; }
bool Input::isTabPrev() const { return this->tab_prev; }
bool Input::isTabNext() const { return this->tab_next; }
bool Input::isInventory() const { return this->inventory; }

float Input::getMouseX() const { return this->mouse_x; }
float Input::getMouseY() const { return this->mouse_y; }
bool Input::isMouseMoved() const { return this->mouse_moved; }
bool Input::isClickLeft() const { return this->click_left; }
bool Input::isClickRight() const { return this->click_right; }
bool Input::isPointing() const { return this->mouse_moved || this->click_left; }

int Input::getMoveX() const { return this->move_x; }
int Input::getMoveY() const { return this->move_y; }
float Input::getDt() const { return this->dt; }

int Input::horizontal() const {
  return (this->right ? 1 : 0) - (this->left ? 1 : 0);
}
