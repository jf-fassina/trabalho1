// DONE:
#include <screen/screen.h>

Screen::Screen(ScreenManager& manager) : manager(manager) {}

void Screen::update(float) {}

bool Screen::isOverlay() const { return false; }

bool Screen::pausesGame() const { return true; }
