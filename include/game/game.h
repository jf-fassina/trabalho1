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
  GameMap current_map, base_map;
  Progress progress;
  Battle battle;
  GameState game_state;

public:
  void update(float dt);
  void changeMap(unsigned int id_map);
  void startBattle(const std::vector<NPC>& enemies);
  void endBattle();

  const Player &getPlayer() const;
  void setPlayer(const Player &player);
  const GameMap &getCurrentMap() const;
  void setCurrentMap(const GameMap &current_map);
  const GameMap &getBaseMap() const;
  void setBaseMap(const GameMap &base_map);
  const Progress &getProgress() const;
  void setProgress(const Progress &progress);
  const Battle &getBattle() const;
  void setBattle(const Battle &battle);
  GameState getState() const;
  void setState(GameState game_state);
};
#endif
