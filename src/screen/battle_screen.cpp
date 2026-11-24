// WIP: battle log
#include <render/renderer.h>
#include <render/sprite_catalog.h>
#include <screen/battle_screen.h>
#include <screen/screen_manager.h>
#include <screen/settings_screen.h>

BattleScreen::BattleScreen(ScreenManager& manager) : Screen(manager) {}

bool BattleScreen::pausesGame() const { return false; }

int BattleScreen::hit(float x, float y) const {
  const int gx = CMD_X + CMD_PAD, gy = CMD_Y + CMD_PAD;
  if (x < gx || y < gy || x >= gx + 2 * CMD_COL_W || y >= gy + 3 * CMD_ROW)
    return -1;
  return static_cast<int>(y - gy) / CMD_ROW * 2 +
         static_cast<int>(x - gx) / CMD_COL_W;
}

void BattleScreen::handleInput(const Input& input) {
  if (input.isBack()) { // pause
    manager.push(std::make_unique<SettingsScreen>(manager, false));
    return;
  }
  // 2 columns x 3 rows
  int col = command % 2, row = command / 2;
  if (input.isLeft() || input.isRight())
    col = 1 - col;
  if (input.isUp())
    row = (row + 2) % 3;
  if (input.isDown())
    row = (row + 1) % 3;
  command = row * 2 + col;

  bool confirm = input.isConfirm();
  if (input.isPointing()) {
    int cmd = hit(input.getMouseX(), input.getMouseY());
    if (cmd >= 0) {
      command = cmd;
      confirm = confirm || input.isClickLeft();
    }
  }
  if (!confirm)
    return;
  if (command == CMD_PAUSE)
    manager.push(std::make_unique<SettingsScreen>(manager, false));
  else
    manager.getGame().battleCommand(static_cast<BattleCommand>(command));
}

void BattleScreen::update(float) {
  if (manager.getGame().getState() != BATTLE)
    manager.pop();
}

void BattleScreen::render(Renderer& renderer) {
  renderer.setLogical(Renderer::MENU_W, Renderer::MENU_H);
  UIKit& ui = renderer.getUI();
  const Battle& battle = manager.getGame().getBattle();
  ui.fillRect(0, 0, Renderer::MENU_W, Renderer::MENU_H, Palette::OUTLINE);
  ui.blit("sprites/ui/scene_battle.png", 0, 0, Renderer::MENU_W,
          Renderer::MENU_H);

  const Player& player = battle.getPlayer();
  const std::vector<NPC>& enemies = battle.getEnemies();

  // turn order strip; until Battle::start() fills turn_order, the player
  // and then the enemies in list order
  std::vector<const Character*> order(battle.getTurnOrder().begin(),
                                      battle.getTurnOrder().end());
  if (order.empty()) {
    order.push_back(&player);
    for (const NPC& e : enemies)
      order.push_back(&e);
  }
  const size_t current = battle.getCurrentTurn();
  ui.text(Font::Label, "TURNO", 24, 34, Palette::GOLD, true);
  int qx = 24 + ui.textWidth(Font::Label, "TURNO") + 18;
  for (size_t i = 0; i < order.size(); ++i) {
    bool cur = i == current;
    if (cur) {
      ui.fillRect(qx - 6, 18 - 6, 60, 60, Palette::OUTLINE);
      ui.fillRect(qx - 3, 18 - 3, 54, 54, Palette::GOLD);
    } else {
      ui.fillRect(qx - 3, 18 - 3, 54, 54, Palette::OUTLINE);
    }
    ui.fillRect(qx, 18, 48, 48, Palette::BROWN_DARK);
    ui.blit(SpriteCatalog::character(*order[i]), qx, 18, 48, 48);
    qx += 48 + 12;
  }

  // enemies: name and PV bar over each one
  for (size_t i = 0; i < enemies.size() && i < std::size(ENEMY_POS); ++i) {
    const NPC& e = enemies[i];
    const int ex = ENEMY_POS[i][0], ey = ENEMY_POS[i][1];
    if (!e.isAlive())
      continue;
    ui.blit(SpriteCatalog::npc(e.getType()), ex, ey, 96, 96);
    std::string name = UIKit::upper(e.getName());
    ui.text(Font::Label, name, ex + 48 - ui.textWidth(Font::Label, name) / 2,
            ey - 62, Palette::TEXT, true);
    ui.bar(ex - 12, ey - 36, 120, 15, e.getStatus().getHP(),
           e.getBaseStatus().getHP(), Palette::RED, Palette::RED_LIGHT, 3);
  }

  // hero, with the gold marker on the player's turn
  ui.blit(SpriteCatalog::PLAYER, HERO_X, HERO_Y, 96, 96);
  if (current < order.size() && order[current] == &player) {
    ui.arrowDown(HERO_X + 34 - 3, HERO_Y - 24 + 3, 28, 16, Palette::OUTLINE);
    ui.arrowDown(HERO_X + 34, HERO_Y - 24, 28, 16, Palette::GOLD);
  }

  // message panel
  // TODO: show the battle log once Battle keeps one
  // Add std::vector<std::string> log to Battle (private, getLog()).
  // Battle::start pushes "<name> aparece!", executeAtk/executeDef push
  // lines like "Slime perde 5 PV". Here draw the last line of the log
  // instead of building the message from enemies.front().
  if (!enemies.empty()) {
    ui.panel(252, 84, 456, 48, 3);
    std::string msg = enemies.front().getName() + " aparece!";
    ui.text(Font::Dialogue, msg,
            252 + (456 - ui.textWidth(Font::Dialogue, msg)) / 2,
            84 + (48 - ui.lineHeight(Font::Dialogue)) / 2, Palette::TEXT);
  }

  // command grid
  ui.panel(CMD_X, CMD_Y, CMD_W, CMD_H, 3);
  for (int i = 0; i < CMD_COUNT; ++i) {
    const int cx = CMD_X + CMD_PAD + (i % 2) * CMD_COL_W;
    const int cy = CMD_Y + CMD_PAD + (i / 2) * CMD_ROW;
    bool sel = i == this->command;
    if (sel) {
      ui.fillRect(cx, cy, CMD_COL_W, CMD_ROW, Palette::PANEL_INNER);
      ui.arrow(cx + 9, cy + 10, 12, 16, 1, Palette::GOLD);
    }
    ui.text(Font::Label, CMD_NAMES[i], cx + 26,
            cy + (CMD_ROW - ui.lineHeight(Font::Label)) / 2,
            sel ? Palette::GOLD : Palette::TEXT);
  }

  // description of the selected command
  struct Help {
    std::string title, body, foot;
  } help;
  const ItemStack* weapon = player.getBag().getEquipped(RIGHT_HAND);
  switch (this->command) {
  case CMD_ATTACK:
    help = {weapon && !weapon->getItem().getName().empty()
                ? weapon->getItem().getName()
                : "Ataque",
            "Golpe com a arma equipada. 1 alvo.", "Custo: 0 PM"};
    break;
  case CMD_ITEM:
    help = {"Item", "Usa um item do bornal.", "Gasta o turno"};
    break;
  case CMD_SKILL:
    help = {"Habilidades", "Golpes especiais da tua classe.", "Custo: PM"};
    break;
  case CMD_FLEE:
    help = {"Fugir", "Tenta escapar da luta.", "Pode falhar"};
    break;
  case CMD_DEFEND:
    help = {"Defesa", "Reduz o dano até o próximo turno.", "Custo: 0 PM"};
    break;
  default:
    help = {"Pausa", "Abre as opções.", ""};
  }
  ui.panel(276, 396, 264, 132, 3);
  ui.text(Font::Label, UIKit::upper(help.title), 276 + 21, 396 + 18,
          Palette::GOLD);
  ui.textWrapped(Font::Body, help.body, 276 + 21, 396 + 42, 264 - 42,
                 Palette::TEXT);
  ui.text(Font::Body, help.foot, 276 + 21, 396 + 132 - 18 - 22,
          Palette::TEXT_DIM);

  // party status
  ui.panel(552, 396, 396, 132, 3);
  const StatusTable& now = player.getStatus();
  const StatusTable& max = player.getBaseStatus();
  const int px = 552 + 21, py = 396 + 24;
  std::string name = UIKit::upper(player.getName());
  ui.text(Font::Label, name.empty() ? "HERÓI" : name, px, py + 10,
          Palette::GOLD);
  struct Stat {
    std::string label;
    unsigned int value, max;
    Color fill, light;
  } stats[] = {
      {"PV " + std::to_string(now.getHP()) + "/" + std::to_string(max.getHP()),
       now.getHP(), max.getHP(), Palette::RED, Palette::RED_LIGHT},
      {"PM " + std::to_string(now.getMP()) + "/" + std::to_string(max.getMP()),
       now.getMP(), max.getMP(), Palette::BLUE, Palette::BLUE_LIGHT}};
  int sx = px + 96 + 12;
  for (const Stat& s : stats) {
    ui.text(Font::Body, s.label, sx, py - 4, Palette::TEXT);
    ui.bar(sx, py + 20, 114, 15, s.value, s.max, s.fill, s.light, 3);
    sx += 114 + 15;
  }
}
