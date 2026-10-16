#ifndef _GAME_H
#define _GAME_H

#include <character/npc.h>
#include <character/player.h>
#include <game/battle.h>
#include <game/progress.h>
#include <map/game_map.h>
#include <reused.h>

enum GameState { EXPLORING, BATTLE, MENU, DIALOGUE };

class Game {
private:
  Player player;
  GameMap current_map;
  GameMap base_map;
  Progress progress;
  Battle battle;
  GameState game_state;

public:
  void update(float dt);
  void changeMap(unsigned int id_map);
  void startBattle(std::vector<NPC> enemies);
  void endBattle();
};
#endif
