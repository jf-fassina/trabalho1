#ifndef _RENDERER_H
#define _RENDERER_H

#include <character/character.h>
#include <game/battle.h>
#include <game/game.h>
#include <map/game_map.h>

struct SDL_Window;
struct SDL_Renderer;

class Renderer {
private:
  unsigned int tileSize = 32;
  SDL_Window* window = nullptr;
  SDL_Renderer* sdl_renderer = nullptr;

public:
  Renderer() = default;
  ~Renderer();
  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  bool init(const char* title, int width, int height);
  void shutdown();
  bool pollEvents(); // false when the player asked to quit
  void beginFrame();
  void endFrame();

  void render(const Game& game);
  void renderMap(const GameMap& game_map);
  void renderCharacter(const Character& character);
  void renderBattle(const Battle& battle);
  void renderMenu(const Game& game);
};
#endif
