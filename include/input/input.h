// DONE:
#ifndef _INPUT_H
#define _INPUT_H

// What the player did during one frame: key presses are edge-triggered,
// WASD is the held state. Filled by InputManager, read by the screens.
class Input {
private:
  bool up = false, down = false, left = false, right = false;
  bool confirm = false, back = false;
  bool tab_prev = false, tab_next = false;
  bool inventory = false; // I: open/close the bag
  // mouse, in the logical coordinates of the screen being shown
  float mouse_x = 0, mouse_y = 0;
  bool mouse_moved = false, click_left = false, click_right = false;
  // WASD held: -1, 0 or +1 per axis
  int move_x = 0, move_y = 0;
  float dt = 0; // seconds since the previous poll

  friend class InputManager;

public:
  bool isUp() const;
  bool isDown() const;
  bool isLeft() const;
  bool isRight() const;
  bool isConfirm() const;
  bool isBack() const;
  bool isTabPrev() const;
  bool isTabNext() const;
  bool isInventory() const;

  float getMouseX() const;
  float getMouseY() const;
  bool isMouseMoved() const;
  bool isClickLeft() const;
  bool isClickRight() const;
  bool isPointing() const; // mouse moved or left click: hover hit tests

  int getMoveX() const;
  int getMoveY() const;
  float getDt() const;

  // -1 left, +1 right, 0 none or both
  int horizontal() const;
};
#endif
