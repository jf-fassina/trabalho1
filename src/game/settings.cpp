// REFAC: free functions into the class
#include <game/settings.h>

namespace {
const Resolution RESOLUTIONS[] = {Resolution::HD_720, Resolution::FHD_1080,
                                  Resolution::QHD_1440};
const int RES_COUNT = 3;

int resIndex(Resolution r) {
  for (int i = 0; i < RES_COUNT; ++i)
    if (RESOLUTIONS[i] == r)
      return i;
  return 0;
}
} // namespace

const std::vector<unsigned int>& Settings::fpsCaps() {
  static const std::vector<unsigned int> caps = {30, 60, 120, 144, 240, 0};
  return caps;
}

int Settings::width() const {
  switch (resolution) {
  case Resolution::FHD_1080:
    return 1920;
  case Resolution::QHD_1440:
    return 2560;
  default:
    return 1280;
  }
}

int Settings::height() const {
  switch (resolution) {
  case Resolution::FHD_1080:
    return 1080;
  case Resolution::QHD_1440:
    return 1440;
  default:
    return 720;
  }
}

std::string Settings::resolutionName() const {
  return std::to_string(width()) + "x" + std::to_string(height());
}

void Settings::cycleResolution(int dir) {
  int i = (resIndex(resolution) + dir + RES_COUNT) % RES_COUNT;
  resolution = RESOLUTIONS[i];
}

void Settings::cycleFpsCap(int dir) {
  const std::vector<unsigned int>& caps = fpsCaps();
  int n = static_cast<int>(caps.size());
  int i = 0;
  for (int k = 0; k < n; ++k)
    if (caps[k] == fps_cap)
      i = k;
  fps_cap = caps[(i + dir + n) % n];
}

int Settings::rowCount(int tab) { return tab == 0 ? 1 : 3; }

bool Settings::isToggle(int tab, int row) {
  return tab == 0 || row == 1;
}

void Settings::adjust(int tab, int row, int dir) {
  if (tab == 0) {
    toggleAudio();
    return;
  }
  switch (row) {
  case 0:
    cycleResolution(dir);
    break;
  case 1:
    toggleVsync();
    break;
  default:
    cycleFpsCap(dir);
  }
}

void Settings::reset() { *this = Settings(); }

void Settings::toggleVsync() { vsync = !vsync; }
void Settings::toggleAudio() { audio = !audio; }

Resolution Settings::getResolution() const { return resolution; }
void Settings::setResolution(Resolution resolution) {
  this->resolution = resolution;
}
bool Settings::isVsync() const { return vsync; }
void Settings::setVsync(bool vsync) { this->vsync = vsync; }
unsigned int Settings::getFpsCap() const { return fps_cap; }
void Settings::setFpsCap(unsigned int fps_cap) { this->fps_cap = fps_cap; }
bool Settings::isAudio() const { return audio; }
void Settings::setAudio(bool audio) { this->audio = audio; }

bool Settings::load(const std::string& path) {
  std::ifstream in(path);
  if (!in)
    return false;
  std::string line;
  while (std::getline(in, line)) {
    size_t eq = line.find('=');
    if (eq == std::string::npos)
      continue;
    std::string key = line.substr(0, eq), val = line.substr(eq + 1);
    try {
      if (key == "resolution") {
        int h = std::stoi(val);
        resolution = h >= 1440   ? Resolution::QHD_1440
                     : h >= 1080 ? Resolution::FHD_1080
                                 : Resolution::HD_720;
      } else if (key == "vsync") {
        vsync = std::stoi(val) != 0;
      } else if (key == "fps_cap") {
        fps_cap = static_cast<unsigned int>(std::stoul(val));
      } else if (key == "audio") {
        audio = std::stoi(val) != 0;
      }
    } catch (const std::exception&) {
      // bad value: keep the default
    }
  }
  return true;
}

bool Settings::save(const std::string& path) const {
  std::ofstream out(path);
  if (!out)
    return false;
  out << "resolution=" << height() << "\n"
      << "vsync=" << vsync << "\n"
      << "fps_cap=" << fps_cap << "\n"
      << "audio=" << audio << "\n";
  return static_cast<bool>(out);
}
