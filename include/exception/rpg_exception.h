// DONE:
#ifndef _RPG_EXCEPTION_H
#define _RPG_EXCEPTION_H

#include <reused.h>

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

class DataNotFound : public RpgException {
public:
  DataNotFound(const std::string& file, unsigned int id)
      : RpgException("Data not found: id " + std::to_string(id) + " in " +
                     file) {}
  explicit DataNotFound(const std::string& what)
      : RpgException("Data not found: " + what) {}
};
#endif
