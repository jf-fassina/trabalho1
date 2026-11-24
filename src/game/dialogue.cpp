// DONE:
#include <game/dialogue.h>

Dialogue::Dialogue(const std::string& speaker, NPCType type,
                   const std::vector<std::string>& pages)
    : speaker(speaker), type(type), pages(pages) {}

bool Dialogue::isEmpty() const { return this->pages.empty(); }

bool Dialogue::hasMore() const { return this->page + 1 < this->pages.size(); }

bool Dialogue::next() {
  if (!hasMore())
    return false;
  ++this->page;
  return true;
}

const std::string& Dialogue::getSpeaker() const { return this->speaker; }
NPCType Dialogue::getType() const { return this->type; }

const std::string& Dialogue::getPage() const {
  static const std::string none;
  return this->page < this->pages.size() ? this->pages[this->page] : none;
}
