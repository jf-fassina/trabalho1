// WIP: states and flags for shop and save screens
#ifndef _GAME_H
#define _GAME_H

#include <character/npc.h>
#include <character/player.h>
#include <game/battle.h>
#include <game/dialogue.h>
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
  GameState game_state = EXPLORING;
  Dialogue dialogue; // open while game_state == DIALOGUE

public:
  Game();

  void update(float dt);
  void changeMap(unsigned int id_map);
  void startBattle(const std::vector<NPC>& enemies);
  void endBattle();

  // Player actions, in tile units. Called by the input handlers.
  void movePlayer(int dx, int dy);
  void attack(int tx, int ty);   // left click on a tile
  void interact(int tx, int ty); // right click on a tile

  // Dialogue box: open with the NPC's lines, advance page by page.
  void openDialogue(const NPC& npc);
  void advanceDialogue(); // next page, closes after the last one
  void closeDialogue();
  const Dialogue& getDialogue() const;

  // Battle menu: the command picked on the player's turn.
  void battleCommand(BattleCommand command);
  // Bag screen: confirm on the bag stack at index (equip, unequip or use).
  void useItem(unsigned int index);

  const Player& getPlayer() const;
  void setPlayer(const Player& player);
  const GameMap& getCurrentMap() const;
  void setCurrentMap(const GameMap& current_map);
  const GameMap& getBaseMap() const;
  void setBaseMap(const GameMap& base_map);
  const Progress& getProgress() const;
  void setProgress(const Progress& progress);
  const Battle& getBattle() const;
  void setBattle(const Battle& battle);
  GameState getState() const;
  void setState(GameState game_state);
  const Room& getCurrentRoom() const;
};
#endif
