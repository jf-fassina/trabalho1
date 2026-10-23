#include <map/hidden_room.h>

void HiddenRoom::reveal() { this->discovered = true; }
bool HiddenRoom::isDiscovered() const { return this->discovered; }
