# Requiriments
Here defined, the design decisions made while in development, following the OOP paradigm.

1. [Functional Requiriments](#functional-requirements)
2. [Non-Functional Requiriments](#non-functional-requirements)
3. [Business Rules](#business-rules)
4. [Style Decisions](#style-decisions)

This document outlines the functional requirements, non-functional requirements, and business rules for the game. It is intended to serve as a reference for design, development, and UML modeling.

---

## Functional Requirements

Functional requirements describe what the system must do — the features and behaviors visible to the player.

### Core Gameplay & Dungeon

| ID     | Requirement                                                                                                                 |
|--------|-----------------------------------------------------------------------------------------------------------------------------|
| FR-01  | The game shall be a 2D top‑down dungeon crawler set in a **almost** infinite dungeon.                                       |
| FR-02  | The player shall explore each floor sequentially; the exit must be found before proceeding to the next.                     |
| FR-03  | The game shall implement a fog‑of‑war system where visibility expands only when torches are lit or mapping skills are used. |
| FR-04  | Each floor may contain traps that trigger effects (damage, status, teleport) when stepped on.                               |
| FR-05  | Each floor may contain puzzles that block progression until solved.                                                         |
| FR-06  | The game shall provide a mapping feature (manual or automatic) to help navigate explored areas.                             |

### Character System

| ID     | Requirement                                                                                                                                            |
|--------|--------------------------------------------------------------------------------------------------------------------------------------------------------|
| FR-07  | Players shall create characters by selecting one of 3 races and one of 9 initial job classes.                                                          |
| FR-08  | Characters may change their job class; upon changing, inheritable skills from the previous class are permanently retained.                             |
| FR-09  | Skills shall be categorized as either Class Skills (lost on class change) or Inherited Skills (permanent).                                             |
| FR-10  | A character’s effective stats shall be the sum of base racial stats and current job class bonuses.                                                     |
| FR-11  | The player shall manage a party of multiple characters, with the ability to add or remove members at the Adventurers' Guild or designated save points. |

### Combat System

| ID     | Requirement                                                                                                   |
|--------|---------------------------------------------------------------------------------------------------------------|
| FR-12  | Combat shall be turn‑based and presented in a side‑view layout.                                               |
| FR-13  | Turn order shall be determined by the speed/agility stat of all participants.                                 |
| FR-14  | Characters may use any skill they possess (inherited or from the active class) if they have sufficient MP/SP. |
| FR-15  | A battle ends when all enemies are defeated or all party members are incapacitated.                           |

### Difficulty & Quality of Life

| ID     | Requirement                                                                                                                |
|--------|----------------------------------------------------------------------------------------------------------------------------|
| FR-16  | The game shall offer two difficulty modes: “Retro” (classic challenge) and “Modern” (doubled EXP, reduced encounter rate). |
| FR-17  | The game shall include adjustable battle speed.                                                                            |
| FR-18  | The game shall not include permadeath; fallen characters can be revived.                                                   |
| FR-19  | The game shall support local saves on platforms.                                                                           |
| FR-20  | The game shall only allow for saving in "safe spots" (checkpoints).                                                        |

---

## Non‑Functional Requirements

Non‑functional requirements define quality attributes, constraints, and performance targets.

### Performance & Technical

| ID      | Requirement                                                                                             |
|---------|---------------------------------------------------------------------------------------------------------|
| NFR-01  | The game shall run on Window, Mac an Linux.                                                             |
| NFR-02  | The game shall target 30 fps(changing fps changes speed, giving old school vibes).                      |
| NFR-03  | The game shall support controller features.                                                             |
| NFR-04  | The game shall support touchscreen controls.                                                            |
| NFR-05  | The game’s file size shall be small to allow for quick downloads.                                       |
| NFR-06  | The game shall be optimized to the bone.                                                                |

### Usability & Accessibility

| ID      | Requirement                                                                                             |
|---------|---------------------------------------------------------------------------------------------------------|
| NFR-07  | The game shall be localized into 2 languages: English and Portuguese.                                   |
| NFR-08  | The average playtime shall be between 10 and 20 hours, with the main story taking around 8.5 hours.     |
| NFR-09  | The save system shall prevent data corruption when keys are pressed rapidly during loading.             |

### Reliability & Maintainability

| ID      | Requirement                                                                                             |
|---------|---------------------------------------------------------------------------------------------------------|
| NFR-10  | The game shall maintain a stable frame rate and avoid crashes during extended play sessions.            |

---

## Business Rules

Business rules are domain constraints and policies that govern the game’s logic. They are essential for UML class modeling.

| ID     | Rule                                                                                                                                                                           | Category               |
|--------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|------------------------|
| BR-01  | A player character must be created by selecting exactly one Race (from 3) and one initial JobClass (from 9) at the Adventurers' Guild.                                         | Character Creation     |
| BR-02  | A character may change their JobClass at any time (subject to stat requirements). Upon changing, all previously learned skills marked as inheritable are permanently retained. | Character Progression  |
| BR-03  | Skills are of two types: Class Skills (locked to a specific JobClass and lost upon changing away) and Inherited Skills (permanently carried by the character).                 | Character Progression  |
| BR-04  | A character’s effective stats are the sum of their base racial stats plus stat bonuses granted by their current JobClass.                                                      | Character Stats        |
| BR-05  | Combat is turn‑based and resolved in a side‑view battle screen. Turn order is determined by the speed stat of all participants.                                                | Combat                 |
| BR-06  | A character may use any skill they currently possess (inherited or from the active class) if they have sufficient MP/SP.                                                       | Combat                 |
| BR-07  | A battle ends when all enemies are defeated or all party members are incapacitated.                                                                                            | Combat                 |
| BR-08  | The dungeon consists of 10 sequential floors. A floor must be explored and its exit located before the party can proceed to the next.                                          | Dungeon Exploration    |
| BR-09  | Visibility on a floor is governed by a fog‑of‑war system. The visible area expands only when the player lights torches or uses a Mapping/Torch skill.                          | Dungeon Exploration    |
| BR-10  | Each floor may contain traps and puzzles. Traps trigger effects (damage, status ailments, teleportation) when stepped on; puzzles block progression until solved.              | Dungeon Exploration    |
| BR-11  | The player controls a party of multiple characters. Characters can be added or removed from the active party at the Guild or at designated save points.                        | Party Management       |
| BR-12  | Some story characters (e.g., Max, Nene) have fixed origins/races but their JobClass can be freely changed like any created character.                                          | Party Management       |
| BR-13  | Items are consumable or equipment. Consumables are depleted on use; equipment modifies character stats while equipped.                                                         | Item & Economy         |
| BR-14  | Currency (Gold) is earned from battles and treasure. It is spent at shops and the Guild (for revival, curse removal, class changes, etc.).                                     | Item & Economy         |
| BR-15  | The game state (party composition, character stats, skills, dungeon mapping data, inventory, gold) must be persistable and loadable via cloud saves on supported platforms.    | Save & Persistence     |

---

## Style Decisions

Style decision are how the game should feel for the user given a set feeling.

| ID    | Rule                                                                                                      | Category      |
|-------|-----------------------------------------------------------------------------------------------------------|---------------|
| ST-01 | The game must have a 8bit pre globalization feeling.                                                      | Game Feeling  |
| ST-02 | The game must be based in old school JRPGs ( but not limited to ), mainly the newly made Crescent Tower.  | Game Feeling  |
| ST-03 | The game must have a compact UI/UX, enabling the view of all important stats, items, maps, etc.           | UI/UX         |
| ST-04 | The game must be composed of 32x32 attributes                                                             | UI/UX         |
