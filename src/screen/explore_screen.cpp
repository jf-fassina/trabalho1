// DONE:
#include <render/renderer.h>
#include <render/sprite_catalog.h>
#include <screen/battle_screen.h>
#include <screen/explore_screen.h>
#include <screen/inventory_screen.h>
#include <screen/screen_manager.h>
#include <screen/settings_screen.h>

ExploreScreen::ExploreScreen(ScreenManager& manager)
    : Screen(manager), hud(manager.getRenderer().getUI()),
      text_box(manager.getRenderer().getUI()) {}

bool ExploreScreen::pausesGame() const { return false; }

void ExploreScreen::handleDialogueInput(const Input& input) {
  Game& game = manager.getGame();
  if (input.isBack())
    game.closeDialogue();
  else if (input.isConfirm() || input.isClickLeft() || input.isClickRight())
    game.advanceDialogue();
}

void ExploreScreen::handleInput(const Input& input) {
  Game& game = manager.getGame();
  if (game.getState() == DIALOGUE) {
    handleDialogueInput(input);
    return; // no walking while talking
  }
  if (input.isBack()) { // Esc / X opens the settings
    manager.push(std::make_unique<SettingsScreen>(manager, false));
    return;
  }
  if (input.isInventory()) {
    manager.push(std::make_unique<InventoryScreen>(manager));
    return;
  }

  movement.update(input, game);

  // mouse: left click attacks, right click interacts, on the clicked tile
  if (input.isClickLeft() || input.isClickRight()) {
    int tx, ty;
    if (hud.tileAt(game.getPlayer(), input.getMouseX(), input.getMouseY(), tx,
                   ty)) {
      if (input.isClickLeft())
        game.attack(tx, ty);
      else
        game.interact(tx, ty);
    }
  }
}

void ExploreScreen::update(float) {
  if (manager.getGame().getState() == BATTLE)
    manager.push(std::make_unique<BattleScreen>(manager));
}

void ExploreScreen::render(Renderer& renderer) {
  const Game& game = manager.getGame();
  renderer.setLogical(HudView::CANVAS_W, HudView::CANVAS_H);
  hud.render(game);
  if (game.getState() == DIALOGUE) {
    const Dialogue& d = game.getDialogue();
    renderer.setLogical(Renderer::MENU_W, Renderer::MENU_H);
    text_box.dialogue(d.getSpeaker(), SpriteCatalog::npc(d.getType()),
                      d.getPage(), d.hasMore());
  }
}
