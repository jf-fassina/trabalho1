// DONE:
#ifndef _TILE_ID_H
#define _TILE_ID_H

#include <reused.h>

// Width of a tile id. Maps store one TileId per cell (assets/data/tiles.json
// "id_bits" must match). To go past 256 tiles, change this to uint16_t, set
// "id_bits": 16 and regenerate tile_ids.h: Loader, Tile and the tools all
// use TileId / id_bits, so nothing else changes.
using TileId = uint8_t;

#endif
