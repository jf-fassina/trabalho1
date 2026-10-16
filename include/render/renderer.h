#ifndef _RENDERER_H
#define _RENDERER_H

#include <character/character.h>
#include <game/battle.h>
#include <game/game.h>
#include <map/game_map.h>

class Renderer {
private:
  unsigned int tileSize;

public:
  void render(Game game);
  void renderMap(GameMap game_map);
  void renderCharacter(const Character& character);
  void renderBattle(Battle battle);
  void renderMenu(Game game);
};
#endif
