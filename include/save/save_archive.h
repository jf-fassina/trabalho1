// WIP: id_room in PositionSave
#ifndef _SAVE_ARCHIVE_H
#define _SAVE_ARCHIVE_H

// cereal serialize() functions for the save DTOs. One definition drives both
// JsonSerializer and BinarySerializer. Free functions in the global namespace
// are found by cereal through ADL, since the DTOs live there too.

#include <cereal/cereal.hpp>
#include <cereal/types/map.hpp>
#include <cereal/types/string.hpp>
#include <cereal/types/vector.hpp>
#include <save/save_data.h>
#include <save/status_table_save.h>

template <class Archive> void serialize(Archive& ar, StatusTableSave& s) {
  ar(CEREAL_NVP(s.hp), CEREAL_NVP(s.mp), CEREAL_NVP(s.atk), CEREAL_NVP(s.def),
     CEREAL_NVP(s.spa), CEREAL_NVP(s.spd), CEREAL_NVP(s.spe),
     CEREAL_NVP(s.lck));
}

template <class Archive> void serialize(Archive& ar, PositionSave& p) {
  ar(CEREAL_NVP(p.x), CEREAL_NVP(p.y), CEREAL_NVP(p.id_map));
}

template <class Archive> void serialize(Archive& ar, ItemSave& i) {
  ar(CEREAL_NVP(i.id_item), CEREAL_NVP(i.quantity), CEREAL_NVP(i.equipped));
}

template <class Archive> void serialize(Archive& ar, BagSave& b) {
  ar(CEREAL_NVP(b.capacity), CEREAL_NVP(b.items));
}

template <class Archive> void serialize(Archive& ar, SkillSave& s) {
  ar(CEREAL_NVP(s.name), CEREAL_NVP(s.desc), CEREAL_NVP(s.status));
}

template <class Archive> void serialize(Archive& ar, AttackSave& a) {
  ar(CEREAL_NVP(a.name), CEREAL_NVP(a.dmg), CEREAL_NVP(a.mp_cost));
}

template <class Archive> void serialize(Archive& ar, DefendSave& d) {
  ar(CEREAL_NVP(d.name), CEREAL_NVP(d.deduction), CEREAL_NVP(d.duration),
     CEREAL_NVP(d.mp_cost));
}

template <class Archive> void serialize(Archive& ar, MoveSetSave& m) {
  ar(CEREAL_NVP(m.attacks), CEREAL_NVP(m.defenses));
}

template <class Archive> void serialize(Archive& ar, PlayerSave& p) {
  ar(CEREAL_NVP(p.name), CEREAL_NVP(p.sex), CEREAL_NVP(p.id_race),
     CEREAL_NVP(p.id_class), CEREAL_NVP(p.lvl), CEREAL_NVP(p.xp),
     CEREAL_NVP(p.gold), CEREAL_NVP(p.hp), CEREAL_NVP(p.mp),
     CEREAL_NVP(p.base_status), CEREAL_NVP(p.bag), CEREAL_NVP(p.skills),
     CEREAL_NVP(p.moves), CEREAL_NVP(p.position));
}

template <class Archive> void serialize(Archive& ar, NPCSave& n) {
  ar(CEREAL_NVP(n.id_npc), CEREAL_NVP(n.id_loot_table), CEREAL_NVP(n.type),
     CEREAL_NVP(n.position), CEREAL_NVP(n.baseStatus), CEREAL_NVP(n.alive));
}

template <class Archive> void serialize(Archive& ar, MapSave& m) {
  ar(CEREAL_NVP(m.id_map), CEREAL_NVP(m.npcs), CEREAL_NVP(m.floor_items),
     CEREAL_NVP(m.flags));
}

template <class Archive> void serialize(Archive& ar, ProgressSave& p) {
  ar(CEREAL_NVP(p.events), CEREAL_NVP(p.variables));
}

template <class Archive> void serialize(Archive& ar, SaveData& d) {
  ar(CEREAL_NVP(d.version), CEREAL_NVP(d.timestamp), CEREAL_NVP(d.slot_name),
     CEREAL_NVP(d.player), CEREAL_NVP(d.map), CEREAL_NVP(d.progress));
}
#endif
