// DONE:
#ifndef _EXPLORE_SCREEN_H
#define _EXPLORE_SCREEN_H

#include <input/movement_controller.h>
#include <render/hud_view.h>
#include <render/text_box_view.h>
#include <screen/screen.h>

// Walking around the map with the HUD; NPC dialogue opens over it.
class ExploreScreen : public Screen {
private:
  MovementController movement;
  HudView hud;
  TextBoxView text_box;

  void handleDialogueInput(const Input& input);

public:
  explicit ExploreScreen(ScreenManager& manager);

  void handleInput(const Input& input) override;
  void render(Renderer& renderer) override;
  void update(float dt) override; // opens the battle screen when one starts
  bool pausesGame() const override;
};
#endif
