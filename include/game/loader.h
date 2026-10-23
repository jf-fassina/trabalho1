#ifndef _LOADER_H
#define _LOADER_H

#include <character/char_class.h>
#include <character/npc.h>
#include <character/race.h>
#include <game/game.h>
#include <item/item.h>
#include <map/game_map.h>
#include <reused.h>

class Loader {
private:
  std::string data_path;

public:
  GameMap loadGameMap(unsigned int id_map) const;
  Race loadRace(unsigned int id_race) const;
  CharClass loadClass(unsigned int id_class) const;
  Item loadItem(unsigned int id_item) const;
  NPC loadNPC(unsigned int id_npc) const;
  // Hand-built game for `--demo` and "NOVO JOGO", until the data files exist.
  Game loadDemoGame() const;

  const std::string &getDataPath() const;
  void setDataPath(const std::string &data_path);
};

#endif
