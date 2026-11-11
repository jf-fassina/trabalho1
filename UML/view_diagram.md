```mermaid
---
title: Diagrama de Classes - JRPG
---
classDiagram
    class Main {
        -game : Game
        -saveManager : SaveManager
        -loader : Loader
        -renderer : Renderer
        +main() int
        +run() void
    }
    class Game {
        -player : Player
        -currentMap : GameMap
        -progress : Progress
        -battle : Battle
        -state : GameState
        +update(dt: float) void
        +changeMap(id_map: unsigned int) void
        +startBattle(enemies: List~NPC~) void
        +endBattle() void
    }
    class GameState {
        <<enumeration>>
        EXPLORING
        BATTLE
        MENU
        DIALOGUE
    }
    class Battle {
        -player : Player
        -enemies : List~NPC~
        -turnOrder : List~Character~
        -currentTurn : unsigned int
        +start() void
        +nextTurn() void
        +executeAttack(Attack, Character, Character) void
        +executeDefend(Defend, Character) void
        +isOver() bool
        +calculateRewards() void
    }
    class Progress {
        -events : Map~String, bool~
        -variables : Map~String, int~
        +setEvent(key: String, value: bool) void
        +hasEvent(key: String) bool
        +setVariable(key: String, value: int) void
        +getVariable(key: String) int
    }
    class Loader {
        -dataPath : String
        +loadMap(id_map: unsigned int) GameMap
        +loadRace(id: unsigned int) Race
        +loadClass(id: unsigned int) CharClass
        +loadItem(id: unsigned int) Item
        +loadNPC(id: unsigned int) NPC
    }
    class Renderer {
        -tileSize : unsigned int
        +render(Game) void
        +renderMap(GameMap) void
        +renderCharacter(Character) void
        +renderBattle(Battle) void
        +renderMenu(Game) void
    }
    class Character {
        <<abstract>>
        -name : String
        -sex : bool
        -race : Race
        -charClass : CharClass
        -baseStatus : StatusTable
        -status : StatusTable
        -moves : MoveSet
        +calculateStatus() void
        +takeDamage(amount: unsigned int) void
        +heal(amount: unsigned int) void
    }
    class Player {
        -bag : Bag
        -skills : SkillSet
        -level : unsigned int
        -exp : unsigned int
        -position : Position
        +gainExp(amount: unsigned int) void
        +lvlUp() void
        +equip(Item) bool
    }
    class NPC {
        -id_npc : unsigned int
        -type : NPCType
        -interactable : bool
        -alive : bool
        -expReward : unsigned int
        -lootTable : LootTable
        -position : Position
        -level : unsigned int
        +interact(Player) void
    }
    class NPCType {
        <<enumeration>>
        FRIENDLY
        MERCHANT
        ENEMY
        BOSS
    }
    class Position {
        -x : float
        -y : float
    }
    class Multiplier {
        -mult_hp : float
        -mult_mp : float
        -mult_atk : float
        -mult_def : float
        -mult_spAtk : float
        -mult_spDef : float
        -mult_speed : float
        -mult_luck : float
        +apply(StatusTable) StatusTable
    }
    class Race {
        -id : unsigned int
        -name : String
        -description : String
        -multiplier : Multiplier
        -skills : SkillSet
        +applyMultiplier(StatusTable) StatusTable
        +gets e sets
    }
    class CharClass {
        -id : unsigned int
        -name : String
        -description : String
        -multiplier : Multiplier
        -skills : SkillSet
        +applyMultiplier(StatusTable) StatusTable
    }
    class Skill {
        -id : unsigned int
        -name : String
        -description : String
        -status : StatusTable
        +apply(Character) void
    }
    class SkillSet {
        -list : List~Skill~
        +add(Skill) void
        +getList() List~Skill~
    }
    class MoveSet {
        -attacks : List~Attack~
        -defenses : List~Defend~
        +addAttack(Attack) void
        +addDefense(Defend) void
    }
    class Attack {
        -id : unsigned int
        -name : String
        -dmg : unsigned int
        -mp_cost : unsigned int
        +execute(user: Character, target: Character) void
    }
    class Defend {
        -id : unsigned int
        -name : String
        -deduction : unsigned int
        -duration : unsigned int
        -mp_cost : unsigned int
        +execute(user: Character) void
    }
    class Bag {
        -capacity : unsigned int
        -items : List~ItemStack~
        +add(Item) bool
        +remove(Item) bool
    }
    class ItemStack {
        -item : Item
        -quantity : unsigned int
        -equipped : bool
        +gets e sets
    }
    class Item {
        -id_item : unsigned int
        -name : String
        -description : String
        -status : StatusTable
        -price : unsigned int
        -rarity : Rarity
        -equipSlot : EquipSlot
        +use(Character) void
        +gets e sets
    }
    class Rarity {
        <<enumeration>>
        COMMON
        UNCOMMON
        RARE
        EPIC
        LEGENDARY
    }
    class EquipSlot {
        <<enumeration>>
        NONE
        LEFT_HAND
        RIGHT_HAND
        BOTH_HANDS
        HELMET
        CHESTPLATE
        LEGGINGS
        BOOTS
        ACCESSORY
    }
    class LootTable {
        -id : unsigned int
        -items : List~Item~
        -dropChance : float
        +itemDrop() Item
    }
    class GameMap {
        -id_map : unsigned int
        -name : String
        -level : unsigned int
        -layout : Layout
        -npcs : List~NPC~
        -floorItems : List~Item~
        -flags : Map~String, bool~
        +addNPC(NPC) void
        +removeNPC(NPC) void
    }
    class Layout {
        -areas : List~Area~
        +getArea(id_area: unsigned int) Area
    }
    class Area {
        -id_area : unsigned int
        -name : String
        -toughness : unsigned int
        -rooms : List~Room~
        +getRooms() List~Room~
    }
    class Room {
        -id_room : unsigned int
        -name : String
        -width : unsigned int
        -height : unsigned int
        -tiles : List~Tile~
        -type : RoomType
        +getTile(x: unsigned int, y: unsigned int) Tile
        +enter(Game) void
    }
    class Tile {
        -id_tile : unsigned int
        -walkable : bool
        -sprite : String
        +isWalkable() bool
    }
    class RoomType {
        <<abstract>>
        -name : String
        +onEnter(Game) void
    }
    class Safe {
        <<abstract>>
        +onEnter(Game) void
    }
    class Unsafe {
        <<abstract>>
        -encounterRate : float
        +rollEncounter() bool
        +onEnter(Game) void
    }
    class Checkpoint {
        +restore(Player) void
        +save(Player) void
    }
    class Shop {
        -stock : List~Item~
        +buy(Player, Item) bool
        +sell(Player, Item) bool
    }
    class Normal {
        -enemyPool : List~NPC~
        +spawnEnemies() List~NPC~
    }
    class Hidden {
        -discovered : bool
        +reveal() void
    }
    class Boss {
        -boss : NPC
        -defeated : bool
    }
    class SaveManager {
        -directory : String
        -serializer : Serializer
        -mapper : SaveMapper
        +saveGame(slot: unsigned int, game: Game) bool
        +loadGame(slot: unsigned int) Game
        +listSlots() List~SlotInfo~
        +deleteSlot(slot: unsigned int) bool
        +saveExists(slot: unsigned int) bool
    }
    class SaveMapper {
        -loader : Loader
        +toSaveData(Game) SaveData
        +toGame(SaveData) Game
        +toPlayerSave(Player) PlayerSave
        +fromPlayerSave(PlayerSave) Player
        +toMapSave(GameMap) MapSave
        +fromMapSave(MapSave) GameMap
        +toNPCSave(NPC) NPCSave
        +fromNPCSave(NPCSave) NPC
        +toProgressSave(Progress) ProgressSave
        +fromProgressSave(ProgressSave) Progress
    }
    class Serializer {
        <<interface>>
        +serialize(SaveData, path: String) void
        +deserialize(path: String) SaveData
    }
    class JsonSerializer {
        +serialize(SaveData, path: String) void
        +deserialize(path: String) SaveData
    }
    class BinarySerializer {
        +serialize(SaveData, path: String) void
        +deserialize(path: String) SaveData
    }
    class SaveData {
        +version : int
        +timestamp : String
        +slotName : String
        +player : PlayerSave
        +map : List~MapSave~
        +progress : ProgressSave
    }
    class SlotInfo {
        +id : unsigned int
        +path : String
        +timestamp : String
        +playerName : String
        +lvl : unsigned int
        +currentMap : unsigned int
    }
    class PlayerSave {
        +name : String
        +sex : bool
        +id_race : unsigned int
        +id_class : unsigned int
        +lvl : unsigned int
        +exp : unsigned int
        +currentHp : unsigned int
        +currentMp : unsigned int
        +baseStatus : StatusTableSave
        +bag : BagSave
        +id_skills : List~unsigned int~
        +moves : MoveSetSave
        +position : PositionSave
    }
    class BagSave {
        +capacity : unsigned int
        +items : List~ItemSave~
    }
    class ItemSave {
        +id_item : unsigned int
        +quantity : unsigned int
        +equipped : bool
    }
    class MoveSetSave {
        +id_atks : List~String~
        +id_defs : List~String~
    }
    class StatusTableSave {
        +hp : unsigned int
        +mp : unsigned int
        +atk : unsigned int
        +def : unsigned int
        +spAtk : unsigned int
        +spDef : unsigned int
        +speed : unsigned int
        +luck : unsigned int
    }
    class PositionSave {
        +x : float
        +y : float
        +id_map : String
    }
    class MapSave {
        +id_map : unsigned int
        +npcs : List~NPCSave~
        +floorItems : List~ItemSave~
        +flags : Map~String, bool~
    }
    class ProgressSave {
        +events : Map~String, bool~
        +variables : Map~String, int~
    }
    class NPCSave {
        +id_npc : unsigned int
        +type : String
        +position : PositionSave
        +baseStatus : StatusTableSave
        +alive : bool
        +id_LootTable : unsigned int
    }
    class StatusTable {
        -hp : unsigned int
        -mp : unsigned int
        -atk : unsigned int
        -def : unsigned int
        -spAtk : unsigned int
        -spDef : unsigned int
        -speed : unsigned int
        -luck : unsigned int
        +sum(StatusTable) StatusTable
    }

    Main *-- Game
    Main *-- SaveManager
    Main *-- Loader
    Main *-- Renderer
    Game *-- Player
    Game --> GameMap
    Game *-- Progress
    Game *-- Battle
    Game --> GameState
    Battle --> Player
    Battle --> NPC
    Loader ..> Race
    Loader ..> CharClass
    Loader ..> Item
    Loader ..> NPC
    Character <|-- Player
    Character <|-- NPC
    Character *-- StatusTable
    Character --> Race
    Character --> CharClass
    Character *-- MoveSet
    Race *-- Multiplier
    CharClass *-- SkillSet
    Player *-- SkillSet
    Player *-- Position
    Player *-- Bag
    NPC *-- Position
    NPC --> NPCType
    NPC --> LootTable
    SkillSet o-- Skill
    Skill *-- StatusTable
    MoveSet o-- Attack
    MoveSet o-- Defend
    Multiplier ..> StatusTable
    Bag *-- ItemStack
    ItemStack --> Item
    Item --> Rarity
    Item --> EquipSlot
    Item *-- StatusTable
    LootTable o-- Item
    GameMap *-- Layout
    Layout *-- Area
    Area *-- Room
    Room *-- Tile
    Room --> RoomType
    RoomType <|-- Safe
    RoomType <|-- Unsafe
    Safe <|-- Checkpoint
    Safe <|-- Shop
    Unsafe <|-- Normal
    Unsafe <|-- Hidden
    Unsafe <|-- Boss
    GameMap o-- NPC
    Shop o-- Item
    Normal o-- NPC
    Boss --> NPC
    SaveManager --> Serializer
    SaveManager --> SaveMapper
    SaveManager ..> SlotInfo
    SaveManager ..> Game
    SaveMapper ..> SaveData
    SaveMapper ..> Game
    SaveMapper --> Loader
    Serializer <|.. JsonSerializer
    Serializer <|.. BinarySerializer
    Serializer ..> SaveData
    SaveData *-- PlayerSave
    SaveData *-- MapSave
    SaveData *-- ProgressSave
    PlayerSave *-- BagSave
    PlayerSave *-- MoveSetSave
    PlayerSave *-- StatusTableSave
    PlayerSave *-- PositionSave
    BagSave *-- ItemSave
    MapSave *-- NPCSave
    MapSave *-- ItemSave
    NPCSave *-- StatusTableSave
    NPCSave *-- PositionSave
    CharClass -- Multiplier

    note "Inimigos são NPC com type = ENEMY/BOSS, usando Race #quot;Monster#quot; e CharClass #quot;Monster#quot; (reduz tamanho/complexidade)"
```
