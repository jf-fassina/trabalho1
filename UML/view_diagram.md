```mermaid
---
title: Diagrama de Classes - JRPG
---
classDiagram
    %% ===== Núcleo =====
    class Main {
        -game : Game
        -save_manager : SaveManager
        -loader : Loader
        -renderer : Renderer
        -settings : Settings
        -input_manager : InputManager
        -screens : ScreenManager
        +main(argc: int, argv: char**) void
        +run() void
    }
    class Game {
        -player : Player
        -current_map : GameMap
        -base_map : GameMap
        -progress : Progress
        -battle : Battle
        -game_state : GameState
        -dialogue : Dialogue
        +update(dt: float) void
        +changeMap(id_map: unsigned int) void
        +startBattle(enemies: List~NPC~) void
        +endBattle() void
        +movePlayer(dx: int, dy: int) void
        +attack(tx: int, ty: int) void
        +interact(tx: int, ty: int) void
        +openDialogue(NPC) void
        +advanceDialogue() void
        +closeDialogue() void
        +battleCommand(BattleCommand) void
        +useItem(index: unsigned int) void
        +gets e sets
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
        -turn_order : List~Character~
        -mv_tgt : Pair~Move, Character~
        -current_turn : unsigned int
        +start() void
        +nextTurn() void
        +executeMove(Move, user: Character, target: Character) void
        +isOver() bool
        +calculateRewards() void
    }
    class BattleCommand {
        <<enumeration>>
        CMD_ATTACK
        CMD_ITEM
        CMD_SKILL
        CMD_FLEE
        CMD_DEFEND
        CMD_PAUSE
    }
    class Dialogue {
        -speaker : String
        -type : NPCType
        -pages : List~String~
        -page : size_t
        +hasMore() bool
        +next() bool
        +gets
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
        -data_path : String
        +DEFAULT_PATH$ : String
        +loadGameMap(id_map: unsigned int) GameMap
        +loadRace(id_race: unsigned int) Race
        +loadClass(id_class: unsigned int) CharClass
        +loadItem(id_item: unsigned int) Item
        +loadNPC(id_npc: unsigned int) NPC
        +loadDemoGame() Game
        -loadTileset() Map~TileId, Tile~
        -loadRoom(...) Room
        -loadRoomType(...) RoomType
        -loadObjects(...) List~MapObject~
    }
    class Settings {
        -resolution : Resolution
        -vsync : bool
        -fps_cap : unsigned int
        -audio : bool
        +PATH$ : String
        +width() int
        +height() int
        +adjust(tab: int, row: int, dir: int) void
        +reset() void
        +cycleResolution(dir: int) void
        +cycleFpsCap(dir: int) void
        +toggleVsync() void
        +toggleAudio() void
        +load(path: String) bool
        +save(path: String) bool
    }
    class Resolution {
        <<enumeration>>
        HD_720
        FHD_1080
        QHD_1440
    }
    class Random {
        +rng()$ mt19937
    }

    %% ===== Input =====
    class Input {
        -up, down, left, right : bool
        -confirm, back : bool
        -tab_prev, tab_next : bool
        -inventory : bool
        -mouse_x, mouse_y : float
        -click_left, click_right : bool
        -move_x, move_y : int
        -dt : float
        +horizontal() int
        +gets
    }
    class InputManager {
        -last_poll_ns : uint64
        +poll(Input, Renderer) bool
    }
    class MovementController {
        -STEP_DELAY$ : float
        -cooldown : float
        +update(Input, Game) void
    }

    %% ===== Telas =====
    class ScreenManager {
        -game : Game
        -renderer : Renderer
        -settings : Settings
        -save_manager : SaveManager
        -loader : Loader
        -screens : List~Screen~
        -to_push : List~Screen~
        -to_pop : int
        -quit : bool
        +push(Screen) void
        +pop() void
        +replaceAll(Screen) void
        +requestQuit() void
        +handleInput(Input) void
        +update(dt: float) void
        +render() void
        +gets
    }
    class Screen {
        <<abstract>>
        #manager : ScreenManager
        +handleInput(Input)* void
        +render(Renderer)* void
        +update(dt: float) void
        +isOverlay() bool
        +pausesGame() bool
    }
    class TitleScreen {
        -selected : int
        -canContinue() bool
        -choose() void
        +handleInput(Input) void
        +render(Renderer) void
    }
    class ExploreScreen {
        -movement : MovementController
        -hud : HudView
        -text_box : TextBoxView
        +handleInput(Input) void
        +render(Renderer) void
        +update(dt: float) void
    }
    class BattleScreen {
        -command : int
        +handleInput(Input) void
        +render(Renderer) void
        +update(dt: float) void
    }
    class InventoryScreen {
        -selected : int
        +handleInput(Input) void
        +render(Renderer) void
        +isOverlay() bool
    }
    class SettingsScreen {
        -over_title : bool
        -tab : int
        -selected : int
        +handleInput(Input) void
        +render(Renderer) void
        +isOverlay() bool
    }

    %% ===== Render =====
    class Renderer {
        -window : SDL_Window
        -sdl_renderer : SDL_Renderer
        -ui : UIKit
        -fps_cap : unsigned int
        +init(title: String, width: int, height: int) bool
        +shutdown() void
        +applySettings(Settings) void
        +beginFrame() void
        +endFrame() void
        +saveScreenshot(path: String) bool
        +getUI() UIKit
    }
    class UIKit {
        -fonts : List~TTF_Font~
        -textures : Map~String, SDL_Texture~
        -text_cache : Map~String, SDL_Texture~
        +sprite(path: String) SDL_Texture
        +panel(x, y, w, h) void
        +button(x, y, label: String, selected: bool) void
        +bar(x, y, w, h, value, max, Color, Color) void
        +text(Font, str: String, x, y, Color) void
    }
    class HudView {
        -ui : UIKit
        +render(Game) void
        +tileAt(Player, x: float, y: float, tx: int, ty: int) bool
    }
    class TextBoxView {
        -ui : UIKit
        +dialogue(speaker: String, portrait: String, text: String, more: bool) void
        +narration(text: String) void
        +toast(title: String, text: String) void
    }
    class SpriteCatalog {
        +npc(NPCType)$ String
        +character(Character)$ String
        +equipColumn(EquipSlot)$ int
        +equipRow(Rarity)$ int
    }
    class Color {
        -r, g, b, a : unsigned char
        +isOpaque() bool
    }
    class Palette {
        +OUTLINE$ : Color
        +GOLD$ : Color
        +RED$ : Color
        +...
    }

    %% ===== Personagem =====
    class Character {
        <<abstract>>
        #name : String
        #sex : bool
        #race : Race
        #char_class : CharClass
        #base_status : StatusTable
        #status : StatusTable
        #moves : MoveSet
        +calculateStatus() void
        +takeDmg(amount: unsigned int) void
        +heal(amount: unsigned int) void
        +spendMP(amount: unsigned int) bool
        +restoreMP(amount: unsigned int) void
        +gets e sets
    }
    class Player {
        -bag : Bag
        -skills : SkillSet
        -lvl : unsigned int
        -xp : unsigned int
        -gold : unsigned int
        -pos : Position
        -growth(lvl: unsigned int)$ float
        +gainXP(amount: unsigned int) void
        +lvlUp() void
        +equip(Item) bool
        +gets e sets
    }
    class NPC {
        -id_npc : unsigned int
        -xp_reward : unsigned int
        -lvl : unsigned int
        -type : NPCType
        -interactable : bool
        -alive : bool
        -loot_table : LootTable
        -position : Position
        -dialogue : List~String~
        +interact(Game) void
        +gets e sets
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
        -id_map : unsigned int
        -id_room : unsigned int
        +gets e sets
    }
    class StatusTable {
        -hp, mp : unsigned int
        -atk, def : unsigned int
        -spa, spd : unsigned int
        -spe, lck : unsigned int
        +applyMult(Multiplier) void
        +gets e sets
    }
    class Multiplier {
        -hp, mp : float
        -atk, def : float
        -spa, spd : float
        -spe, lck : float
        +gets
    }
    class Race {
        -current_id$ : unsigned int
        -id_race : unsigned int
        -name : String
        -desc : String
        -mult : Multiplier
        -skills : SkillSet
        +applyMult(StatusTable) StatusTable
        +gets e sets
    }
    class CharClass {
        -current_id$ : unsigned int
        -id_class : unsigned int
        -name : String
        -desc : String
        -mult : Multiplier
        -skills : SkillSet
        +applyMult(StatusTable) StatusTable
        +gets e sets
    }
    class Skill {
        -current_id$ : unsigned int
        -id_skill : unsigned int
        -name : String
        -desc : String
        -status : StatusTable
        +apply(Character) void
        +gets e sets
    }
    class SkillSet {
        -list : List~Skill~
        +add(Skill) void
        +rm(Skill) void
        +gets e sets
    }
    class MoveSet {
        -attacks : List~Attack~
        -defenses : List~Defend~
        +addAtk(Attack) void
        +addDef(Defend) void
        +rmAtk(Attack) void
        +rmDef(Defend) void
        +gets e sets
    }
    class Move {
        <<abstract>>
        -current_id$ : unsigned int
        -id_move : unsigned int
        -mp_cost : unsigned int
        -name : String
        +execute(user: Character, target: Character)* void
        +gets e sets
    }
    class Attack {
        -dmg : unsigned int
        +execute(user: Character, target: Character) void
        +gets e sets
    }
    class Defend {
        -deduction : unsigned int
        -duration : unsigned int
        +execute(user: Character, target: Character) void
        +gets e sets
    }

    %% ===== Itens =====
    class Bag {
        -capacity : unsigned int
        -items : List~ItemStack~
        +add(Item, quant: unsigned int) bool
        +rm(Item, quantity: unsigned int) bool
        +findItemStack(Item) ItemStack
        +getEquipped(EquipSlot) ItemStack
        +gets e sets
    }
    class ItemStack {
        -item : Item
        -quantity : unsigned int
        -equipped : bool
        +addItem(quantity: unsigned int) bool
        +rmItem(quantity: unsigned int) bool
        +gets e sets
    }
    class Item {
        -id_item : unsigned int
        -stack_lim : unsigned int
        -price : unsigned int
        -name : String
        -desc : String
        -status : StatusTable
        -rarity : Rarity
        -equip_slot : EquipSlot
        +use(target: Character, Item, Bag) void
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
        BAG
        RIGHT_HAND
        LEFT_HAND
        HELMET
        CHESTPLATE
        LEGGINGS
        BOOTS
        ACCESSORY
    }
    class LootTable {
        -id : unsigned int
        -items : List~Item~
        -drop_chance : float
        +drop(StatusTable) Optional~Item~
        +gets e sets
    }

    %% ===== Mapa =====
    class GameMap {
        -id_map : unsigned int
        -lvl : unsigned int
        -name : String
        -layout : Layout
        -npcs : List~NPC~
        -floor_items : List~Item~
        -flags : Map~String, bool~
        +addNPC(NPC) void
        +rmNPC(NPC) void
        +getRoom(id_room: unsigned int) Room
        +gets e sets
    }
    class Layout {
        -areas : List~Area~
        +getArea(id_area: unsigned int) Area
    }
    class Area {
        -id_area : unsigned int
        -toughness : unsigned int
        -name : String
        -rooms : List~Room~
        +gets e sets
    }
    class Room {
        -id_room : unsigned int
        -width : unsigned int
        -height : unsigned int
        -name : String
        -category : String
        -tiles : List~Tile~
        -base_floor : Tile
        -objects : List~MapObject~
        -type : RoomType
        +getTile(x: unsigned int, y: unsigned int) Tile
        +enter(Game) void
        +gets e sets
    }
    class Tile {
        -id_tile : TileId
        -walkable : bool
        -interactable : bool
        -name : String
        -sprite : String
        -layer : String
        -object : String
        -collision : TileCollision
        +gets e sets
    }
    class TileCollision {
        <<enumeration>>
        NONE
        SOLID
        OBJECT
        HAZARD
    }
    class TileIds {
        <<utility>>
        +FLOOR_STONE$ : TileId
        +WALL_STONE$ : TileId
        +...
        +COUNT$ : unsigned int
    }
    class MapObject {
        -id : String
        -def : String
        -state : String
        -facing : String
        -target_door : String
        -x, y : unsigned int
        -target_map : int
        -target_room : int
        -loot : List~unsigned int~
        +gets
    }
    class RoomType {
        <<abstract>>
        #name : String
        +onEnter(Game)* void
        +onInteract(Game) void
    }
    class SafeRoom {
        <<abstract>>
        +onEnter(Game)* void
    }
    class UnsafeRoom {
        <<abstract>>
        #encounter_rate : float
        +rollEncounter() bool
        +onEnter(Game)* void
    }
    class CheckPointRoom {
        +onEnter(Game) void
        +onInteract(Game) void
        +restore(Player) void
        +save(Game, slot: unsigned int) bool
    }
    class ShopRoom {
        -stock : List~Pair~Item, unsigned int~~
        +onEnter(Game) void
        +buy(Player, Item, qnt: unsigned int) bool
        +sell(Player, Item, qnt: unsigned int) bool
    }
    class NormalRoom {
        -enemy_pool : EnemyPool
        +onEnter(Game) void
        +spawnEnemies() List~NPC~
    }
    class HiddenRoom {
        -discovered : bool
        +onEnter(Game) void
        +reveal() void
    }
    class BossRoom {
        -boss : NPC
        -defeated : bool
        +onEnter(Game) void
    }

    %% ===== Save =====
    class SaveManager {
        -directory : String
        -serializer : Serializer
        -save_mapper : SaveMapper
        -slotPath(slot: unsigned int) String
        +saveGame(slot: unsigned int, Game) bool
        +loadGame(slot: unsigned int) Game
        +listSlots() List~SlotInfo~
        +deleteSlot(slot: unsigned int) bool
        +existsSave(slot: unsigned int) bool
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
        +serialize(SaveData, path: String)* void
        +deserialize(path: String)* SaveData
        +extension()* String
    }
    class JsonSerializer {
        +serialize(SaveData, path: String) void
        +deserialize(path: String) SaveData
        +extension() String
    }
    class BinarySerializer {
        +serialize(SaveData, path: String) void
        +deserialize(path: String) SaveData
        +extension() String
    }
    class SaveData {
        +version : int
        +timestamp : String
        +slot_name : String
        +player : PlayerSave
        +map : List~MapSave~
        +progress : ProgressSave
    }
    class SlotInfo {
        +id_slot : unsigned int
        +current_map : unsigned int
        +lvl : unsigned int
        +path : String
        +timestamp : String
        +player_name : String
    }
    class PlayerSave {
        +name : String
        +sex : bool
        +id_race : unsigned int
        +id_class : unsigned int
        +lvl : unsigned int
        +xp : unsigned int
        +gold : unsigned int
        +hp : unsigned int
        +mp : unsigned int
        +base_status : StatusTableSave
        +bag : BagSave
        +skills : List~SkillSave~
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
    class SkillSave {
        +name : String
        +desc : String
        +status : StatusTableSave
    }
    class MoveSetSave {
        +attacks : List~AttackSave~
        +defenses : List~DefendSave~
    }
    class AttackSave {
        +name : String
        +dmg : unsigned int
        +mp_cost : unsigned int
    }
    class DefendSave {
        +name : String
        +deduction : unsigned int
        +duration : unsigned int
        +mp_cost : unsigned int
    }
    class StatusTableSave {
        +hp, mp : unsigned int
        +atk, def : unsigned int
        +spa, spd : unsigned int
        +spe, lck : unsigned int
    }
    class PositionSave {
        +x : float
        +y : float
        +id_map : String
    }
    class MapSave {
        +id_map : unsigned int
        +npcs : List~NPCSave~
        +floor_items : List~ItemSave~
        +flags : Map~String, bool~
    }
    class ProgressSave {
        +events : Map~String, bool~
        +variables : Map~String, int~
    }
    class NPCSave {
        +id_npc : unsigned int
        +id_loot_table : unsigned int
        +type : String
        +position : PositionSave
        +baseStatus : StatusTableSave
        +alive : bool
    }

    %% ===== Exceções =====
    class RpgException {
        +RpgException(msg: String)
    }
    class NotEnoughMp {
        -required : int
        -available : int
        +gets
    }
    class NotEnoughMoney
    class InventoryFull
    class DataNotFound

    %% ===== Relações: núcleo =====
    Main *-- Game
    Main *-- SaveManager
    Main *-- Loader
    Main *-- Renderer
    Main *-- Settings
    Main *-- InputManager
    Main *-- ScreenManager
    Game *-- Player
    Game *-- GameMap
    Game *-- Progress
    Game *-- Battle
    Game *-- Dialogue
    Game --> GameState
    Game ..> BattleCommand
    Battle *-- Player
    Battle *-- NPC
    Battle --> Character
    Battle ..> Move
    Dialogue --> NPCType
    Settings --> Resolution
    Loader ..> GameMap
    Loader ..> Race
    Loader ..> CharClass
    Loader ..> Item
    Loader ..> NPC
    Loader ..> Game
    Loader ..> DataNotFound

    %% ===== Relações: input e telas =====
    InputManager ..> Input
    InputManager ..> Renderer
    MovementController ..> Input
    MovementController ..> Game
    ScreenManager --> Game
    ScreenManager --> Renderer
    ScreenManager --> Settings
    ScreenManager --> SaveManager
    ScreenManager --> Loader
    ScreenManager o-- Screen
    Screen --> ScreenManager
    Screen ..> Input
    Screen <|-- TitleScreen
    Screen <|-- ExploreScreen
    Screen <|-- BattleScreen
    Screen <|-- InventoryScreen
    Screen <|-- SettingsScreen
    ExploreScreen *-- MovementController
    ExploreScreen *-- HudView
    ExploreScreen *-- TextBoxView

    %% ===== Relações: render =====
    Renderer *-- UIKit
    Renderer ..> Settings
    HudView --> UIKit
    TextBoxView --> UIKit
    UIKit ..> Color
    Palette ..> Color
    SpriteCatalog ..> NPCType
    SpriteCatalog ..> EquipSlot
    SpriteCatalog ..> Rarity

    %% ===== Relações: personagem =====
    Character <|-- Player
    Character <|-- NPC
    Character *-- StatusTable
    Character *-- Race
    Character *-- CharClass
    Character *-- MoveSet
    Race *-- Multiplier
    Race *-- SkillSet
    CharClass *-- Multiplier
    CharClass *-- SkillSet
    Player *-- SkillSet
    Player *-- Position
    Player *-- Bag
    NPC *-- Position
    NPC *-- LootTable
    NPC --> NPCType
    SkillSet *-- Skill
    Skill *-- StatusTable
    MoveSet *-- Attack
    MoveSet *-- Defend
    Move <|-- Attack
    Move <|-- Defend
    StatusTable ..> Multiplier

    %% ===== Relações: itens =====
    Bag *-- ItemStack
    ItemStack *-- Item
    Item --> Rarity
    Item --> EquipSlot
    Item *-- StatusTable
    LootTable *-- Item
    LootTable ..> Random

    %% ===== Relações: mapa =====
    GameMap *-- Layout
    GameMap *-- NPC
    GameMap *-- Item
    Layout *-- Area
    Area *-- Room
    Room *-- Tile
    Room *-- MapObject
    Room o-- RoomType
    Tile --> TileCollision
    TileIds ..> Tile
    RoomType <|-- SafeRoom
    RoomType <|-- UnsafeRoom
    SafeRoom <|-- CheckPointRoom
    SafeRoom <|-- ShopRoom
    UnsafeRoom <|-- NormalRoom
    UnsafeRoom <|-- HiddenRoom
    UnsafeRoom <|-- BossRoom
    ShopRoom *-- Item
    NormalRoom *-- NPC
    BossRoom *-- NPC
    CheckPointRoom ..> SaveManager

    %% ===== Relações: save =====
    SaveManager o-- Serializer
    SaveManager *-- SaveMapper
    SaveManager ..> SlotInfo
    SaveManager ..> Game
    SaveMapper *-- Loader
    SaveMapper ..> SaveData
    SaveMapper ..> Game
    Serializer <|.. JsonSerializer
    Serializer <|.. BinarySerializer
    Serializer ..> SaveData
    SaveData *-- PlayerSave
    SaveData *-- MapSave
    SaveData *-- ProgressSave
    PlayerSave *-- StatusTableSave
    PlayerSave *-- BagSave
    PlayerSave *-- SkillSave
    PlayerSave *-- MoveSetSave
    PlayerSave *-- PositionSave
    BagSave *-- ItemSave
    SkillSave *-- StatusTableSave
    MoveSetSave *-- AttackSave
    MoveSetSave *-- DefendSave
    MapSave *-- NPCSave
    MapSave *-- ItemSave
    NPCSave *-- StatusTableSave
    NPCSave *-- PositionSave

    %% ===== Relações: exceções =====
    RpgException <|-- NotEnoughMp
    RpgException <|-- NotEnoughMoney
    RpgException <|-- InventoryFull
    RpgException <|-- DataNotFound

    note "Inimigos são NPC com type = ENEMY/BOSS, usando Race #quot;Monstro#quot; e CharClass #quot;Monstro#quot; (reduz tamanho/complexidade)"
```
