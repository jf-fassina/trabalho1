// WIP: mute audio
#include <render/renderer.h>
#include <screen/screen_manager.h>
#include <screen/settings_screen.h>

SettingsScreen::Hit::Hit(Kind kind, int index, int dir)
    : kind(kind), index(index), dir(dir) {}
SettingsScreen::Hit::Kind SettingsScreen::Hit::getKind() const {
  return this->kind;
}
int SettingsScreen::Hit::getIndex() const { return this->index; }
int SettingsScreen::Hit::getDir() const { return this->dir; }

SettingsScreen::SettingsScreen(ScreenManager& manager, bool over_title, int tab)
    : Screen(manager), over_title(over_title),
      tab(std::clamp(tab, 0, Settings::TAB_COUNT - 1)) {}

bool SettingsScreen::isOverlay() const { return true; }

void SettingsScreen::close() {
  manager.getSettings().save(Settings::PATH);
  manager.pop();
}

SettingsScreen::Hit SettingsScreen::hit(UIKit& ui, float x, float y) const {
  // tabs (same widths as render)
  const char* tabs[] = {"ÁUDIO", "VÍDEO"};
  int tx = 72;
  for (int i = 0; i < Settings::TAB_COUNT; ++i) {
    int w = ui.textWidth(Font::Menu, tabs[i]) + 36;
    if (x >= tx && x < tx + w && y >= 90 && y < 132)
      return Hit(Hit::TAB, i);
    tx += w + 12;
  }
  // rows
  const int rows = Settings::rowCount(tab);
  if (x >= 99 && x < 99 + 762 && y >= 168 && y < 168 + rows * 48)
    return Hit(Hit::ROW, static_cast<int>(y - 168) / 48,
               x >= 729 ? 1 : (x >= 590 ? -1 : 0));
  // buttons
  const int w0 = ui.buttonWidth("VOLTAR");
  const int w1 = ui.buttonWidth("PADRÃO");
  const int w2 = ui.buttonWidth("SAIR");
  const int x1 = 72 + w0 + 18 + 6;
  const int x2 = x1 + w1 + 18 + 6;
  if (y >= 468 && y < 468 + UIKit::BUTTON_H) {
    if (x >= 72 && x < 72 + w0)
      return Hit(Hit::BUTTON, 0);
    if (x >= x1 && x < x1 + w1)
      return Hit(Hit::BUTTON, 1);
    if (x >= x2 && x < x2 + w2)
      return Hit(Hit::BUTTON, 2);
  }
  return Hit();
}

void SettingsScreen::handleInput(const Input& input) {
  Settings& settings = manager.getSettings();
  const int rows = Settings::rowCount(tab);
  const int items = rows + 3; // rows, VOLTAR, PADRÃO, SAIR
  bool confirm = input.isConfirm();
  int dir = input.horizontal();
  bool tab_prev = input.isTabPrev(), tab_next = input.isTabNext();
  bool back = input.isBack() || input.isClickRight();

  // mouse: hover selects, left click acts
  if (input.isPointing()) {
    Hit h = hit(manager.getRenderer().getUI(), input.getMouseX(),
                input.getMouseY());
    if (h.getKind() == Hit::ROW) {
      selected = h.getIndex();
      if (input.isClickLeft()) {
        dir = h.getDir();
        if (dir == 0 && Settings::isToggle(tab, h.getIndex()))
          dir = 1;
      }
    } else if (h.getKind() == Hit::BUTTON) {
      selected = rows + h.getIndex();
      confirm = confirm || input.isClickLeft();
    } else if (h.getKind() == Hit::TAB && input.isClickLeft()) {
      if (h.getIndex() != tab)
        (h.getIndex() > tab ? tab_next : tab_prev) = true;
    }
  }

  if (back) {
    close();
    return;
  }
  if (tab_prev || tab_next) {
    tab =
        (tab + Settings::TAB_COUNT + (tab_next ? 1 : -1)) % Settings::TAB_COUNT;
    selected = 0;
    return;
  }
  if (input.isUp())
    selected = (selected + items - 1) % items;
  if (input.isDown())
    selected = (selected + 1) % items;
  if (confirm && selected < rows && dir == 0)
    dir = 1;

  if (selected < rows) {
    if (dir == 0)
      return;
    settings.adjust(tab, selected, dir);
  } else if (confirm && selected == rows) {
    close();
    return;
  } else if (confirm && selected == rows + 1) {
    settings.reset();
  } else if (confirm) {
    settings.save(Settings::PATH);
    manager.requestQuit();
    return;
  } else {
    return;
  }
  manager.getRenderer().applySettings(settings);
  // TODO: mute/unmute the audio system once there is one
  // When an audio class exists (SDL3 audio wrapper), call something like
  // audio.setMuted(!settings.isAudio()) here and once at startup in
  // Main::main after settings.load().
}

void SettingsScreen::render(Renderer& renderer) {
  renderer.setLogical(Renderer::MENU_W, Renderer::MENU_H);
  UIKit& ui = renderer.getUI();
  const Settings& settings = manager.getSettings();
  if (over_title) {
    ui.fillRect(0, 0, Renderer::MENU_W, Renderer::MENU_H, Palette::OUTLINE);
    ui.blit("sprites/ui/scene_title.png", 0, 0, Renderer::MENU_W,
            Renderer::MENU_H);
  }
  ui.fillRect(0, 0, Renderer::MENU_W, Renderer::MENU_H,
              Color(0, 0, 0, over_title ? 140 : 215));

  ui.text(Font::Title, "OPÇÕES", 72, 36, Palette::GOLD, true);

  // tabs
  const char* tabs[] = {"ÁUDIO", "VÍDEO"};
  int tx = 72;
  for (int i = 0; i < Settings::TAB_COUNT; ++i) {
    bool on = i == this->tab;
    int w = ui.textWidth(Font::Menu, tabs[i]) + 36;
    ui.fillRect(tx - 3, 87, w + 6, 48, Palette::OUTLINE);
    ui.fillRect(tx, 90, w, 42, on ? Palette::GOLD : Palette::BROWN_DARK);
    if (on)
      ui.fillRect(tx, 90, w, 3, Palette::GOLD_LIGHT);
    ui.text(Font::Menu, tabs[i], tx + 18, 103,
            on ? Palette::OUTLINE : Palette::TEXT_DIM);
    tx += w + 12;
  }

  ui.panel(72, 144, 816, 300, 3);

  std::string fps = settings.getFpsCap() == 0
                        ? "SEM LIMITE"
                        : std::to_string(settings.getFpsCap());
  struct Row {
    const char* label;
    bool toggle;
    bool on;
    std::string value;
  };
  std::vector<Row> rows;
  if (this->tab == 0) {
    rows = {{"ÁUDIO", true, settings.isAudio(), ""}};
  } else {
    rows = {{"RESOLUÇÃO", false, false, settings.resolutionName()},
            {"VSYNC", true, settings.isVsync(), ""},
            {"LIMITE DE FPS", false, false, fps}};
  }

  const int rx = 99, rw = 762, rh = 48, right = rx + rw - 12;
  for (size_t i = 0; i < rows.size(); ++i) {
    const Row& r = rows[i];
    const int ry = 168 + static_cast<int>(i) * rh;
    bool sel = static_cast<int>(i) == this->selected;
    if (sel) {
      ui.fillRect(rx, ry, rw, rh, Palette::PANEL_INNER);
      ui.fillRect(rx, ry, 3, rh, Palette::GOLD);
    }
    ui.text(Font::Menu, r.label, rx + 12, ry + 16,
            sel ? Palette::GOLD : Palette::TEXT);
    if (r.toggle) {
      const int vw = 130;
      std::string txt = r.on ? "LIGADO" : "DESLIGADO";
      ui.text(Font::Value, txt,
              right - vw + (vw - ui.textWidth(Font::Value, txt)) / 2, ry + 16,
              sel ? Palette::GOLD : Palette::TEXT);
      const int sx = right - vw - 12 - 48, sy = ry + 12;
      ui.fillRect(sx - 3, sy - 3, 54, 30, Palette::OUTLINE);
      ui.fillRect(sx, sy, 48, 24, r.on ? Palette::GREEN : Palette::PANEL_INNER);
      ui.fillRect(r.on ? sx + 24 : sx, sy, 24, 24,
                  r.on ? Palette::GOLD : Palette::GREY);
    } else {
      const int vw = 200;
      const int vx = right - 12 - 8 - vw;
      ui.arrow(right - 12, ry + 16, 12, 16, 1, Palette::GOLD);
      ui.arrow(vx - 8 - 12, ry + 16, 12, 16, -1, Palette::GOLD);
      ui.text(Font::Value, r.value,
              vx + (vw - ui.textWidth(Font::Value, r.value)) / 2, ry + 16,
              sel ? Palette::GOLD : Palette::TEXT);
    }
  }

  // buttons
  const int n = static_cast<int>(rows.size());
  ui.button(72, 468, "VOLTAR", this->selected == n);
  const int bx1 = 72 + ui.buttonWidth("VOLTAR") + 18 + 6;
  ui.button(bx1, 468, "PADRÃO", this->selected == n + 1);
  ui.button(bx1 + ui.buttonWidth("PADRÃO") + 18 + 6, 468, "SAIR",
            this->selected == n + 2);

  const std::string hint = "SETAS ITEM E AJUSTE · Q/E ABA · X VOLTAR";
  ui.text(Font::Desc, hint,
          Renderer::MENU_W - 72 - ui.textWidth(Font::Desc, hint), 480,
          Palette::TEXT, true);
}
