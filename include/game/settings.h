// DONE:
#ifndef _SETTINGS_H
#define _SETTINGS_H

#include <reused.h>

enum class Resolution { HD_720, FHD_1080, QHD_1440 };

// Video/audio options. Stored as plain `key=value` lines.
class Settings {
private:
  Resolution resolution = Resolution::HD_720;
  bool vsync = true;
  unsigned int fps_cap = 60; // 0 = unlimited
  bool audio = true;

public:
  static const std::vector<unsigned int>& fpsCaps(); // selectable caps

  int width() const;
  int height() const;
  std::string resolutionName() const;

  // Tabs: 0 = ÁUDIO, 1 = VÍDEO. rowCount = adjustable rows in a tab.
  static const int TAB_COUNT = 2;
  static int rowCount(int tab);
  static bool isToggle(int tab, int row); // on/off row (no left/right)
  void adjust(int tab, int row, int dir); // change one row; dir = +1 / -1
  void reset();                           // back to the defaults

  void cycleResolution(int dir);
  void cycleFpsCap(int dir);
  void toggleVsync();
  void toggleAudio();

  Resolution getResolution() const;
  void setResolution(Resolution resolution);
  bool isVsync() const;
  void setVsync(bool vsync);
  unsigned int getFpsCap() const;
  void setFpsCap(unsigned int fps_cap);
  bool isAudio() const;
  void setAudio(bool audio);

  static constexpr const char* PATH = "settings.cfg"; // next to the game

  bool load(const std::string& path); // false: missing file, defaults kept
  bool save(const std::string& path) const;
};
#endif
