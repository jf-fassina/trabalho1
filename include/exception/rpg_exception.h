#ifndef _RPG_EXCEPTION_H
#define _RPG_EXCEPTION_H
#include <stdexcept>
#include <string>

class RpgException : public std::runtime_error {
public:
  explicit RpgException(const std::string& msg) : std::runtime_error(msg) {}
};

class NotEnoughMp : public RpgException {
  int required, available;

public:
  NotEnoughMp(int required, int available)
      : RpgException("Not enough MP: need " + std::to_string(required) +
                     ", have " + std::to_string(available)),
        required(required), available(available) {}
  int getRequired() const { return required; }
  int getAvailable() const { return available; }
};

class NotEnoughMoney : public RpgException {
public:
  NotEnoughMoney(int price, int gold)
      : RpgException("Not enough gold: need " + std::to_string(price) +
                     ", have " + std::to_string(gold)) {}
};

class InventoryFull : public RpgException {
public:
  InventoryFull() : RpgException("Inventory full") {}
};
#endif
