# Requiriments
Here defined, the design decisions made while in development, following the OOP paradigm.

1. [Functional Requiriments](#functional-requirements)
2. [Non-Functional Requiriments](#non-functional-requirements)
3. [Business Rules](#business-rules)
4. [Style Decisions](#style-decisions)

## Functional Requiriments
 - System must calculate raw-damage, buff, debuff, speed of attacker on attack;
 - System must calculate attacker-damage, buff, debuff, evasion, defense, speed of attacked on attack;
 - System must save game in safe-spots(checkpoints) to a json file;
 - System must implement a pause menu;

---

## Non-Functional Requiriments
 - System must be developed in C++26(latest as of 28/09/2026);
 - Animation frame/tick rate must be 24FPS;
 - Update-Rate linked to movement;
 - uint8_t for tiles (256 possible tiles);
 - json save file;


---

## Business Rules
 - Must be saveable;
 - 5 saves;
 - Player has 3 Lives;
 - Items have weight;
 - Initial inventory of 10 items;
 - initial currency of 2 gold;
 - Max balance of 256 gold (uint8);
 - 1 silver = 10 copper coins;
 - 1 gold = 100 silver coins;
 - Individual armor slots;
 - Left/Right hand slots;
 - 3 Amulet slots;
 - Action Dependant;
 - Player has luck?
 - De/Buff must have duration from 1 to 5 turns;
 - Attackers have base speed stat;

## Style Decisions
 - 8bit pre globalization feel
 - Based in Crescent Tower

