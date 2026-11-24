// DONE:
#include <screen/screen_manager.h>

ScreenManager::ScreenManager(Game& game, Renderer& renderer, Settings& settings,
                             SaveManager& save_manager, Loader& loader)
    : game(game), renderer(renderer), settings(settings),
      save_manager(save_manager), loader(loader) {}

void ScreenManager::push(std::unique_ptr<Screen> screen) {
  to_push.push_back(std::move(screen));
}

void ScreenManager::pop() { ++to_pop; }

void ScreenManager::replaceAll(std::unique_ptr<Screen> screen) {
  clear_all = true;
  to_pop = 0;
  to_push.clear();
  to_push.push_back(std::move(screen));
}

void ScreenManager::requestQuit() { quit = true; }

bool ScreenManager::isQuitting() const {
  return quit || (screens.empty() && to_push.empty());
}

void ScreenManager::applyChanges() {
  if (clear_all)
    screens.clear();
  for (; to_pop > 0 && !screens.empty(); --to_pop)
    screens.pop_back();
  for (std::unique_ptr<Screen>& s : to_push)
    screens.push_back(std::move(s));
  to_push.clear();
  to_pop = 0;
  clear_all = false;
}

Screen* ScreenManager::top() const {
  return screens.empty() ? nullptr : screens.back().get();
}

void ScreenManager::handleInput(const Input& input) {
  applyChanges();
  if (Screen* s = top())
    s->handleInput(input);
  applyChanges();
}

void ScreenManager::update(float dt) {
  Screen* s = top();
  if (!s)
    return;
  s->update(dt);
  if (!s->pausesGame())
    game.update(dt);
  applyChanges();
}

void ScreenManager::render() {
  applyChanges();
  if (screens.empty())
    return;
  // lowest screen that shows: walk down while the screens are overlays
  size_t first = screens.size() - 1;
  while (first > 0 && screens[first]->isOverlay())
    --first;
  for (size_t i = first; i < screens.size(); ++i)
    screens[i]->render(renderer);
}

Game& ScreenManager::getGame() { return this->game; }
Renderer& ScreenManager::getRenderer() { return this->renderer; }
Settings& ScreenManager::getSettings() { return this->settings; }
SaveManager& ScreenManager::getSaveManager() { return this->save_manager; }
Loader& ScreenManager::getLoader() { return this->loader; }
