// REFAC: move argument parsing to Main::parseArgs
#include <main.h>
#include <save/json_serializer.h>
#include <screen/battle_screen.h>
#include <screen/explore_screen.h>
#include <screen/inventory_screen.h>
#include <screen/settings_screen.h>
#include <screen/title_screen.h>

Main::Main()
    : save_manager("saves", std::make_shared<JsonSerializer>()),
      screens(game, renderer, settings, save_manager, loader) {}

void Main::main(int argc, char** argv) {
  // TODO: parse args, set up game / save_manager / loader
  // Args are parsed below and save_manager/loader are built in the
  // constructor. Left: move the parsing into a private method
  // (Main::parseArgs) with the flags as fields, and have --demo use the
  // real maps (Loader::loadGameMap) instead of loadDemoGame().
  const char* screenshot = nullptr;
  bool demo = false, title = false, open_settings = false, bag = false,
       battle = false;
  int tab = 0;
  settings.load(Settings::PATH);
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--demo")
      demo = true;
    else if (arg == "--menu")
      title = true;
    else if (arg == "--tab" && i + 1 < argc)
      tab = std::atoi(argv[++i]);
    else if (arg == "--settings")
      open_settings = true;
    else if (arg == "--bag")
      bag = true;
    else if (arg == "--battle") // preview: fight the map's enemies
      battle = true;
    else if (arg == "--screenshot" && i + 1 < argc)
      screenshot = argv[++i];
  }
  if (!renderer.init("Gaucho PG", settings.width(), settings.height()))
    return;
  renderer.applySettings(settings);

  // first screens, bottom to top
  title = title || !demo;
  if (title) {
    screens.push(std::make_unique<TitleScreen>(screens));
  } else {
    game = loader.loadDemoGame();
    screens.push(std::make_unique<ExploreScreen>(screens));
    if (battle) {
      std::vector<NPC> enemies;
      for (const NPC& npc : game.getCurrentMap().getNPCs())
        if (npc.getType() == ENEMY || npc.getType() == BOSS)
          enemies.push_back(npc);
      game.startBattle(enemies);
      screens.push(std::make_unique<BattleScreen>(screens));
    }
    if (bag)
      screens.push(std::make_unique<InventoryScreen>(screens));
  }
  if (open_settings)
    screens.push(std::make_unique<SettingsScreen>(screens, title, tab));

  if (screenshot) { // draw one frame, save it, quit
    renderer.beginFrame();
    screens.render();
    renderer.saveScreenshot(screenshot);
    renderer.endFrame();
  } else {
    run();
  }
  renderer.shutdown();
}

void Main::run() {
  Input input;
  while (!screens.isQuitting() && input_manager.poll(input, renderer)) {
    screens.handleInput(input);
    screens.update(input.getDt());
    renderer.beginFrame();
    screens.render();
    renderer.endFrame();
  }
  settings.save(Settings::PATH);
}

int main(int argc, char** argv) {
  Main app;
  app.main(argc, argv);
  return 0;
}
