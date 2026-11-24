// WIP: real new game
#include <render/renderer.h>
#include <render/sprite_catalog.h>
#include <screen/explore_screen.h>
#include <screen/screen_manager.h>
#include <screen/settings_screen.h>
#include <screen/title_screen.h>

TitleScreen::TitleScreen(ScreenManager& manager) : Screen(manager) {}

bool TitleScreen::canContinue() const {
  return manager.getSaveManager().existsSave(0);
}

void TitleScreen::step(int dir) {
  const bool can_continue = canContinue();
  do {
    selected = (selected + ROW_COUNT + dir) % ROW_COUNT;
  } while (selected == CONTINUE && !can_continue); // skip a disabled row
}

int TitleScreen::hit(float x, float y) const {
  if (x < ROW_X || x >= ROW_X + ROW_W || y < ROW_Y ||
      y >= ROW_Y + ROW_COUNT * ROW_H)
    return -1;
  return static_cast<int>(y - ROW_Y) / ROW_H;
}

void TitleScreen::handleInput(const Input& input) {
  bool confirm = input.isConfirm();
  if (input.isUp())
    step(-1);
  if (input.isDown())
    step(1);
  if (input.isPointing()) {
    int row = hit(input.getMouseX(), input.getMouseY());
    if (row >= 0 && !(row == CONTINUE && !canContinue())) {
      selected = row;
      confirm = confirm || input.isClickLeft();
    }
  }
  if (confirm)
    choose();
}

void TitleScreen::choose() {
  Game& game = manager.getGame();
  switch (selected) {
  case NEW_GAME:
    // TODO: real new game once Loader builds maps
    // Loader builds maps now (Loader::loadGameMap). Build the Game:
    // game.setCurrentMap(loader.loadGameMap(0)), base map the same, player
    // from character creation (name, race via loadRace, class via
    // loadClass), placed in map 0's first CHECKPOINT room.
    game = manager.getLoader().loadDemoGame();
    manager.replaceAll(std::make_unique<ExploreScreen>(manager));
    break;
  case CONTINUE:
    try {
      game = manager.getSaveManager().loadGame(0);
      manager.replaceAll(std::make_unique<ExploreScreen>(manager));
    } catch (const std::exception& e) {
      std::cerr << "continue failed: " << e.what() << "\n";
    }
    break;
  case OPTIONS:
    manager.push(std::make_unique<SettingsScreen>(manager, true));
    break;
  default:
    manager.requestQuit();
  }
}

void TitleScreen::render(Renderer& renderer) {
  renderer.setLogical(Renderer::MENU_W, Renderer::MENU_H);
  UIKit& ui = renderer.getUI();
  const bool can_continue = canContinue();
  ui.fillRect(0, 0, Renderer::MENU_W, Renderer::MENU_H, Palette::OUTLINE);
  ui.blit("sprites/ui/scene_title.png", 0, 0, Renderer::MENU_W,
          Renderer::MENU_H);
  ui.blit(SpriteCatalog::PLAYER, 170, 366, 96, 96);
  ui.blit("sprites/prenda.png", 696, 372, 96, 96);

  const std::string title = "GAÚCHO";
  ui.titleText(title,
               (Renderer::MENU_W - ui.textWidth(Font::Display, title)) / 2, 48);

  // red ribbon with two tails
  for (int tx : {240, 696}) {
    ui.fillRect(tx - 3, 147, 30, 18, Palette::OUTLINE);
    ui.fillRect(tx, 150, 24, 12, Palette::RED_DARK);
  }
  ui.fillRect(267, 135, 426, 42, Palette::OUTLINE);
  ui.fillRect(270, 138, 420, 36, Palette::RED);
  ui.fillRect(270, 138, 420, 3, Palette::RED_LIGHT);
  ui.fillRect(270, 171, 420, 3, Palette::RED_DARK);
  const std::string sub = "LENDAS DO PAMPA";
  ui.text(Font::Menu, sub,
          (Renderer::MENU_W - ui.textWidth(Font::Menu, sub)) / 2, 148,
          Palette::TEXT, true);

  ui.panel(330, 252, 300, 216, 3);
  const char* items[] = {"NOVO JOGO", "CONTINUAR", "OPÇÕES", "SAIR"};
  for (int i = 0; i < ROW_COUNT; ++i) {
    const int bx = ROW_X, by = ROW_Y + i * ROW_H, bw = ROW_W;
    bool sel = i == this->selected;
    bool disabled = i == CONTINUE && !can_continue;
    if (sel) {
      ui.fillRect(bx, by, bw, ROW_H, Palette::PANEL_INNER);
      ui.arrow(bx + 16, by + 13, 12, 16, 1, Palette::GOLD);
    }
    ui.text(Font::Menu, items[i], bx + 44, by + 13,
            disabled ? Palette::TEXT_DISABLED
                     : (sel ? Palette::GOLD : Palette::TEXT));
  }

  ui.text(Font::Desc, "v0.1.0", 24, Renderer::MENU_H - 12 - 16,
          Palette::TEXT_DIM, true);
  const std::string hint = "SETAS ESCOLHER · Z CONFIRMAR";
  ui.text(Font::Desc, hint,
          Renderer::MENU_W - 24 - ui.textWidth(Font::Desc, hint),
          Renderer::MENU_H - 12 - 16, Palette::TEXT, true);
}
