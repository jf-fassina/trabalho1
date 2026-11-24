// DONE:
#ifndef _BATTLE_SCREEN_H
#define _BATTLE_SCREEN_H

#include <game/battle.h>
#include <screen/screen.h>

// Side-view battle (the kit's Battle board): turn order, enemies, hero,
// the 2x3 command grid, its description and the party status.
class BattleScreen : public Screen {
private:
  static constexpr int CMD_X = 12, CMD_Y = 396, CMD_W = 252, CMD_H = 132;
  static constexpr int CMD_PAD = 12, CMD_ROW = 36;
  static constexpr int CMD_COL_W = (CMD_W - 2 * CMD_PAD) / 2;
  static constexpr const char* CMD_NAMES[CMD_COUNT] = {
      "ATACAR", "ITEM", "HABILID.", "FUGIR", "DEFESA", "PAUSA"};
  // where up to 3 enemies stand (96 px sprites)
  static constexpr int ENEMY_POS[3][2] = {{642, 192}, {780, 282}, {520, 300}};
  static constexpr int HERO_X = 210, HERO_Y = 270;

  int command = CMD_ATTACK; // selected BattleCommand

  int hit(float x, float y) const; // command under the point, or -1

public:
  explicit BattleScreen(ScreenManager& manager);

  void handleInput(const Input& input) override;
  void render(Renderer& renderer) override;
  void update(float dt) override; // closes when the battle is over
  bool pausesGame() const override;
};
#endif
