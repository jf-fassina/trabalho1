#ifndef _RENDERER_H
#define _RENDERER_H

class Renderer {
private:
  unsigned int tileSize;

public:
  void render(Game game);
  void renderMap(GameMap game_map);
  void renderCharacter(Character character);
  void renderBattle(Battle battle);
  void renderMenu(Game game);
};
#endif
