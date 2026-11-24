// DONE:
#ifndef _COLOR_H
#define _COLOR_H

// RGBA color, 0..255 per channel.
class Color {
private:
  unsigned char r, g, b, a;

public:
  constexpr Color(unsigned char r = 0, unsigned char g = 0, unsigned char b = 0,
                  unsigned char a = 255)
      : r(r), g(g), b(b), a(a) {}

  constexpr unsigned char getR() const { return r; }
  constexpr unsigned char getG() const { return g; }
  constexpr unsigned char getB() const { return b; }
  constexpr unsigned char getA() const { return a; }
  constexpr bool isOpaque() const { return a == 255; }
};

// Colors of the "Gaucho RPG - UI Kit".
class Palette {
public:
  static constexpr Color OUTLINE{0x18, 0x10, 0x14};
  static constexpr Color PANEL_BG{0x2a, 0x1a, 0x12};
  static constexpr Color PANEL_INNER{0x4c, 0x2c, 0x1c};
  static constexpr Color PANEL_EDGE{0xa0, 0x68, 0x3a};
  static constexpr Color SLOT_BG{0x1d, 0x12, 0x0d};
  static constexpr Color SLOT_SHADOW{0x0e, 0x08, 0x09};
  static constexpr Color SLOT_LIGHT{0x34, 0x20, 0x16};
  static constexpr Color TEXT{0xf0, 0xea, 0xdc};
  static constexpr Color TEXT_DIM{0xbe, 0xb8, 0xae};
  static constexpr Color TEXT_DISABLED{0x6b, 0x60, 0x68};
  static constexpr Color GOLD{0xec, 0xbc, 0x2c};
  static constexpr Color GOLD_LIGHT{0xfb, 0xe2, 0x7a};
  static constexpr Color GOLD_DARK{0xd3, 0x98, 0x33};
  static constexpr Color RED{0xce, 0x22, 0x2a};
  static constexpr Color RED_LIGHT{0xec, 0x8c, 0x78};
  static constexpr Color RED_DARK{0x8a, 0x1c, 0x22};
  static constexpr Color BROWN{0x68, 0x4a, 0x3b};
  static constexpr Color BROWN_DARK{0x34, 0x20, 0x16};
  static constexpr Color GREEN{0x56, 0x5c, 0x34};
  static constexpr Color GREY{0x8c, 0x80, 0x88};
  static constexpr Color BLUE{0x3f, 0x6c, 0x93};
  static constexpr Color BLUE_LIGHT{0xa8, 0xd0, 0xe6};
  static constexpr Color PARCHMENT{0xdb, 0xd5, 0xc6};
  // floating text
  static constexpr Color HEAL{0x9a, 0xa0, 0x66};
  static constexpr Color MANA{0x6f, 0xa0, 0xc4};
  static constexpr Color CRIT{0xe5, 0x97, 0xbe};
};
#endif
