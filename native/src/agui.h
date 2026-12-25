#pragma once

#include <compare>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Views of Factorio's agui widgets and the few calls we make into them. Only use these on the
// game's main thread from inside the owning Gui's logic(), while the widget tree is not being
// changed.
namespace fa::agui {

struct Gui;    // agui::Gui
struct Widget; // agui::Widget or any subclass

const Gui* instance(); // agui::Gui::instance
// The application's Gui, which holds the main menu and its screens; null before it exists.
const Gui* applicationGui();
// Whether a game (or the map editor) is loaded, as opposed to the pre-game menus.
bool inGame();
// The window of the app state on top (the main menu, the game menu, Settings, Save game, ...), or
// null while the top state owns none: InGame, plain play, is one.
const Widget* menuStateWindow();

// The game's version, drawn in a corner behind the main menu (AppManager::backgroundVersionLabel),
// or null.
const Widget* versionLabel();
// The panels the main menu shows beside its window: the language selector, the background
// simulation selector and the Space Age advert, those that exist. Empty for any other window.
std::vector<const Widget*> mainMenuPanels(const Widget* mainMenu);

// The scenario's message dialog shown over the loaded game (LuaGameScript show_message_dialog, the
// freeplay welcome), or null. Its text is the label scenarioMessageLabel returns.
const Widget* scenarioMessage();
const Widget* scenarioMessageLabel(const Widget* message);
// Closes the scenario message dialog as the game's Confirm message control does; the next queued
// one, if any, takes its place. Main thread only.
void confirmScenarioMessage();

const Widget* baseWidget(const Gui* gui);
const Widget* focusedWidget(const Gui* gui);
const Widget* widgetUnderMouse(const Gui* gui);
// The modal widget with the highest priority (an open dialog, a dropped-down list), or null.
const Widget* topModal(const Gui* gui);

const Widget* parent(const Widget* widget);
std::span<const Widget* const> children(const Widget* widget);
// Children a widget manages itself rather than through add(), e.g. a Frame's content layout.
std::span<const Widget* const> privateChildren(const Widget* widget);
// Widget::text, or for anything derived from agui::Label its caption.
std::string_view text(const Widget* widget);
bool visible(const Widget* widget);
bool enabled(const Widget* widget);

// Fully qualified C++ class from RTTI, e.g. "agui::TextButton" or "MainMenuGui".
const std::string& className(const Widget* widget);

// What a widget is, from the agui classes in its RTTI hierarchy; game subclasses map to their
// agui base.
enum class Kind {
   Container, // anything without a kind of its own: flows, frames, game panels
   Ignored,   // chrome with nothing to say: scroll bars, fillers, tooltips
   Window,
   ScrollPane,
   Table,
   HorizontalFlow,
   TabbedPane,
   Label,
   Button,
   CheckBox,
   RadioButton,
   DropDown,
   Slider,
   Switch,
   TextBox,
   Tab,
   ListBox,
   ProgressBar,
   EquipmentGrid, // the cells of an armor's or vehicle's grid, all drawn by one widget
};

Kind kind(const Widget* widget);

// The caption of a Frame or Window, or null for anything else.
const Widget* frameTitle(const Widget* widget);

enum class CheckState { Unchecked, Checked, Intermediate };
CheckState checkState(const Widget* toggleButton);
bool buttonToggled(const Widget* button);
// Whether a click flips the button on and off (agui::Button::isButtonToggleButton).
bool buttonIsToggle(const Widget* button);

struct SliderValue {
   double value;
   double min;
   double max;
   double step;
};
SliderValue sliderValue(const Widget* slider);

enum class SwitchState { Left, Right, None };
SwitchState switchState(const Widget* widget);

bool readOnly(const Widget* textBox);
std::string_view textBoxText(const Widget* textBox);

// The game's bold red and bold orange label styles, which say something the text does not: in a
// recipe tooltip, an ingredient count there is short, red when it cannot be made and orange when
// crafting makes it from intermediates.
enum class LabelTone { Plain, Red, Orange };
LabelTone labelTone(const Widget* label);
// Whether a slot button has the compact red slot style: in a recipe tooltip's total raw, a material
// the player has too little of.
bool redSlot(const Widget* slot);

bool tabSelected(const Widget* tab);

// Cells per row of an agui::Table; its children fill the rows in order.
unsigned tableColumns(const Widget* table);

// The title and text of a widget's plain tooltip, already translated; empty when it has none or
// its tooltip is built some other way.
struct ToolTip {
   std::string_view title;
   std::string_view text;
};
ToolTip toolTip(const Widget* widget);

// The tooltip the game shows while the mouse rests on the widget, made now as hovering makes it
// (Widget::checkCreateTooltip), so it is on screen too; null when the widget has none. `created`
// tells whether this call made it, for removeTooltip. Mutating, so main thread inside logic() only.
const Widget* showTooltip(const Widget* widget, bool& created);
// Takes down and destroys the widget's tooltip.
void removeTooltip(const Widget* widget);

// Whether the widget's class is, or derives from, the named class, e.g. "SettingsGui".
bool derivesFrom(const Widget* widget, std::string_view className);
// The same for any instantiation of a class template, e.g. "FilterSelectGui" for every
// FilterSelectGui<T>; the name is unscoped.
bool derivesFromTemplate(const Widget* widget, std::string_view templateName);

// The base class of any polymorphic game object (an entity as well as a widget) by its decorated
// RTTI name, e.g. ".?AVInserter@@", or null when the object's class does not derive from it.
const std::byte* objectAsBase(const void* object, std::string_view decoratedBase);

// A widget the game keeps as a member at `offset` inside `owner`, by value or (for `pointer`)
// through a pointer; offsets come from game::layout.
const Widget* member(const Widget* owner, uint32_t offset);
const Widget* pointerMember(const Widget* owner, uint32_t offset);

// The footer of a Dialog window (back, confirm and the like), or null for other windows.
const Widget* dialogButtons(const Widget* window);
// The footer button E presses in a Dialog window (Dialog<>::confirm), the one the game paints
// green; null for other windows and for dialogs E does not confirm.
const Widget* dialogConfirmButton(const Widget* window);
// The right-hand group of a Dialog window's footer, where the game puts its confirm buttons (the
// left holds Back), or null for other windows.
const Widget* dialogRightButtons(const Widget* window);

// The parts of a MenuGui window (the main menu, single player, the game menu, ...), or all null
// for any other window: the highlighted buttons on top (Continue), the main buttons, the bottom
// row (Exit, Back).
struct MenuParts {
   const Widget* top = nullptr;
   const Widget* main = nullptr;
   const Widget* bottom = nullptr;
};
MenuParts menuParts(const Widget* window);

// The item buttons of an agui::ListBox, in order.
std::vector<const Widget*> listBoxItems(const Widget* listBox);

// What an IconButton depicts: the translated name of the prototype its sprite belongs to (a planet,
// an item), as the game itself would write it; empty for anything else or an ownerless sprite.
// Translates through the game's locale, so main thread only.
std::string_view iconName(const Widget* widget);

// Whether an IconButton shows the game's check mark (UtilitySprites::checkMark), a confirm button
// with no text or tooltip (the map editor's new surface).
bool showsCheckMark(const Widget* widget);

// What an item slot of the game's inventory windows (InventoryGuiSlot) holds: the item's name and
// count, and its quality unless that is normal; an empty slot has a count of 0 and no name. Names
// are translated, so main thread only. `data` is the stack's own Item (a blueprint, a book), null
// for plain items. A slot whose item is in the player's hand shows a hand (`inHand`); a book's slot
// is highlighted while it is the book's active one (`active`).
struct SlotItem {
   std::string_view name;
   std::string_view quality;
   uint32_t count = 0;
   const void* data = nullptr;
   bool inHand = false;
   bool active = false;
};
SlotItem slotItem(const Widget* slot);

// What robots are to do with an entity's slot (an InventoryGuiSlot), as the slot draws it: the
// item requested there (`name`, its `quality` unless normal, and `count`; an empty name for none),
// which a ghost in hand puts there in remote view, and whether its stack is to be taken out
// (`removal`). Main thread only.
struct SlotRequest {
   std::string_view name;
   std::string_view quality;
   uint32_t count = 0;
   bool removal = false;
};
SlotRequest slotRequest(const Widget* slot);

// A blueprint library slot (BlueprintRecordSlotButton), as it draws itself: its `record` (a
// BlueprintRecord, null for an empty slot), whether only the record's `preview` has arrived (drawn
// grey), the player holds it (a hand over it), it is the `active` one of its book, and how far its
// transfer is (`progress`, drawn while in (0, 1)).
struct RecordSlot {
   const void* record = nullptr;
   const void* player = nullptr; // the Player the slot shows the library to
   bool preview = false;
   bool inHand = false;
   bool active = false;
   float progress = 0;
};
bool isRecordSlot(const Widget* widget);
RecordSlot recordSlot(const Widget* slot);
// The record of a BlueprintBookRecord that `player` builds from: the book's own for the owner, the
// player's choice for a book on the game's shelf or another player's.
uint16_t bookRecordActiveIndex(const void* book, const void* player);
// A library record's BlueprintRecordID: the player whose library made it and its number there. It
// names the record while the record moves between shelves and books.
struct RecordId {
   uint16_t player = 0;
   uint32_t index = 0;
   auto operator<=>(const RecordId&) const = default;
};
// The record a library slot shows, none for an empty slot.
std::optional<RecordId> slotRecordId(const Widget* slot);
// The book record a book opened in the library shows (BlueprintBookRecordWidget).
RecordId openBookRecordId(const Widget* book);

// An achievement's card (AchievementCard) in the achievements window: the AchievementPrototype it
// shows, its state as its frame draws it, the flow of its texts (name, description, progress; on
// the HUD the progress alone), the track button of a normal one or one on the HUD, and the warning
// icon of a failed one in the window, whose tooltip says why it failed (null where not shown).
enum class AchievementState { Normal, Earned, Failed };
struct AchievementCard {
   const void* prototype = nullptr;
   AchievementState state = AchievementState::Normal;
   const Widget* description = nullptr;
   const Widget* track = nullptr;
   const Widget* warning = nullptr;
};
AchievementCard achievementCard(const Widget* card);

// The game's tips (TipsAndTricks::items) in the order of the tips and tricks window's list, whose
// buttons are made one per tip: how far each is indented under the title tip heading it, whether
// it is such a title, and whether it is suggested (the list's notification sprite).
struct Tip {
   uint8_t indent = 0;
   bool title = false;
   bool suggested = false;
};
std::vector<Tip> tips();

// Whether a list of blueprints (BlueprintsList, in a book's window or the library) is in List
// view, a row per item with its name and description beside the slot, rather than Grid or Slots.
bool blueprintsListView(const Widget* list);

// A chest's slot limit, for any widget in the window part that sets it (an InventoryWithBarGui):
// its red X `button`, whether the player is `choosing` the first slot to lock (after a click on
// the button), and how many of its `size` slots are `unlocked`. All null and 0 outside one.
struct InventoryBar {
   const Widget* button = nullptr;
   bool choosing = false;
   unsigned unlocked = 0;
   unsigned size = 0;
};
InventoryBar inventoryBar(const Widget* widget);

// Whether an item slot (InventoryGuiSlot) of such a part is at or past the limit.
bool slotLocked(const Widget* slot);

// A recipe button (RecipeSlot) of a crafting list (CraftingGui): the recipe's translated name and
// how many the player can craft from what they carry.
struct RecipeItem {
   std::string_view name;
   uint32_t craftable = 0;
};
RecipeItem recipeItem(const Widget* craftingList, const Widget* slot);

// Whether a recipe button shows the new recipe dot; false for any other widget.
bool recipeIsNew(const Widget* slot);

// Whether a slot shows its choice selected: toggled, but for a recipe button, which shows toggled
// while it is new as well.
bool slotSelected(const Widget* slot);

// Any slot button (SlotButtonBase): the item slots of inventories, a machine's fluid boxes, recipe
// and filter choices.
bool isSlotButton(const Widget* widget);

// What a slot button depicts, as the game itself reads it for drawing: the prototype's translated
// name (an empty slot's expected or filtered item, or nothing), its quality unless that is normal,
// and the number drawn on it (a stack's count, a fluid's amount). Main thread only.
struct SlotButton {
   std::string_view name;
   std::string_view quality;
   double count = 0;
};
SlotButton slotButton(const Widget* slot);

// A logistic request slot (ChooseLogisticRequestAndTrashButton), whose slotButton count is the
// request's minimum.
bool isRequestSlot(const Widget* widget);
// Its maximum, as drawn in its top corner; nothing for a request without one.
std::optional<uint32_t> requestMax(const Widget* slot);
// Whether the request is on, which the game shows by drawing its count white rather than gray.
bool requestActive(const Widget* slot);
// Sets its minimum as the Set request window's confirm does, keeping its item and its maximum
// (raised to the minimum below it): the slot's section sends the change to the game.
void setRequestMin(const Widget* slot, int64_t min);

// How full an agui::ProgressBar is, 0 to 1.
double progress(const Widget* bar);

// The parts of an entity's window (GameGuiWithControllerInventory: a chest, a furnace, a drill, an
// assembler, ...), or all null for any other window. `entity` is the window titled with the entity's
// name; it holds the player's inventory beside the entity's own part. `inventory` is the player's
// InventoryGui, `inventoryPanel` the panel holding it under `inventoryTitle` ("Character"), and
// `header` the title bar's search and close buttons. In remote view the window may hold
// `ghostChoices` (a SelectListGui, "Ghost cursor selection") there instead of the inventory; then
// `inventoryPanel` is that list. A crafting machine or drill has a
// `progressBar` and the productivity `bonusBar` under it, and may take `modules`; a crafting
// machine shows its `recipe` (a RecipeInfoWidget) and the tables of its `inputs` and `outputs`,
// and an assembler the `changeRecipe` button, which is in the window only when the recipe can
// change.
struct EntityWindowParts {
   const Widget* entity = nullptr;
   const Widget* header = nullptr;
   const Widget* inventoryPanel = nullptr;
   const Widget* inventoryTitle = nullptr;
   const Widget* inventory = nullptr;
   const Widget* ghostChoices = nullptr;
   const Widget* progressBar = nullptr;
   const Widget* bonusBar = nullptr;
   const Widget* recipe = nullptr;
   const Widget* inputs = nullptr;
   const Widget* outputs = nullptr;
   const Widget* modules = nullptr;
   const Widget* changeRecipe = nullptr;
};
EntityWindowParts entityWindowParts(const Widget* window);

// The fuel part of a burner-powered entity's window (a BurnerInfo): the tables of fuel slots and
// of what the fuel leaves when burnt, and the bar of what is left of the fuel burning.
struct BurnerParts {
   const Widget* slots = nullptr;
   const Widget* burntResults = nullptr;
   const Widget* bar = nullptr;
};
BurnerParts burnerParts(const Widget* burnerInfo);

// The parts of a window with circuit and logistic network buttons in its title bar
// (GuiWithSideButtons) that is a transport belt's, a pipe's, a lamp's or another
// GenericOnOffEntityGui, a splitter's (SplitterGui), a train stop's (TrainStopGui), or a pump's, a
// boiler's or another EntityWithEnergySourceGui; all null for any other window. `titled` is the window titled with the
// entity's name, `sidePanel` the container the buttons open their panels in.
struct EntityPanelParts {
   const Widget* titled = nullptr;
   const Widget* sidePanel = nullptr;
};
EntityPanelParts entityPanelParts(const Widget* window);

// The parts of a pipe's or a storage tank's window (SingleFluidBoxEntityGui) that repeat its fluid
// line ("Water 100%"): the fluid's icon and the bar of how full the entity is. Null for any other
// window.
struct FluidBoxParts {
   const Widget* icon = nullptr;
   const Widget* bar = nullptr;
};
FluidBoxParts fluidBoxParts(const Widget* window);

// The parts of an electric network's window (ElectricNetworkGuiWindow): a pole's network, or every
// network of the surface. `bars` is the row of bars of how well the network is supplied, `flows`
// the columns below them: `consumption`, `production` and `storage` (accumulators), each with its
// graph. All null for any other window.
struct ElectricNetworkParts {
   const Widget* bars = nullptr;
   const Widget* flows = nullptr;
   const Widget* consumption = nullptr;
   const Widget* production = nullptr;
   const Widget* storage = nullptr;
   std::vector<const Widget*> graphs;
};
ElectricNetworkParts electricNetworkParts(const Widget* window);

// The tabbed pane of a train stop's window (TrainStopGui), each tab a TrainsWidget: the trains
// whose schedules have the stop, and the trains on the way to it. Null for any other window.
const Widget* trainStopTabs(const Widget* window);

// A train's card in a TrainsWidget (TrainWithMinimap): the button captioned with the train's state,
// which shows the train on the map, and the minimap button, which opens the train's window.
struct TrainCard {
   const Widget* status = nullptr;
   const Widget* open = nullptr;
};
// The cards of a TrainsWidget in the order shown; none for any other widget.
std::vector<TrainCard> trainCards(const Widget* trainsWidget);
// The subheader a TrainsWidget shows while it has no trains, or null for any other widget.
const Widget* trainsWidgetEmpty(const Widget* trainsWidget);

// The parts of a locomotive's window (TrainGui): its tabbed pane, the Schedule tab, and the
// schedule (a ScheduleGui) that tab shows. All null for any other window.
struct TrainWindowParts {
   const Widget* tabs = nullptr;
   const Widget* scheduleTab = nullptr;
   const Widget* schedule = nullptr;
};
TrainWindowParts trainWindowParts(const Widget* window);

// A station of a schedule (ScheduleStationGui): its name, the go-to button (toggled on the station
// the train heads to), the change and remove buttons, the unload checkbox (a space platform's),
// then its wait conditions (ScheduleConditionGui each), the drag pane holding them, and the button
// adding one. `widget` is the station's own, a child of its list's drag pane.
struct ScheduleStation {
   const Widget* widget = nullptr;
   const Widget* label = nullptr;
   const Widget* goTo = nullptr;
   const Widget* change = nullptr;
   const Widget* remove = nullptr;
   const Widget* unload = nullptr;
   std::vector<const Widget*> conditions;
   const Widget* conditionsPane = nullptr;
   const Widget* addCondition = nullptr;
};
// An interrupt of a schedule (ScheduleInterruptGui): its name and its go-to, edit and remove
// buttons. `widget` is the interrupt's own, a child of the interrupts' drag pane.
struct ScheduleInterrupt {
   const Widget* widget = nullptr;
   const Widget* name = nullptr;
   const Widget* goTo = nullptr;
   const Widget* edit = nullptr;
   const Widget* remove = nullptr;
};
// The parts of a schedule (ScheduleGui), in the order shown: the note of a train group's shared
// schedule, the stations, their drag pane and the button adding one, the interrupts, their drag
// pane and the button adding one. Empty for any other widget.
struct ScheduleParts {
   const Widget* groupNote = nullptr;
   std::vector<ScheduleStation> stations;
   const Widget* stationsPane = nullptr;
   const Widget* addStation = nullptr;
   std::vector<ScheduleInterrupt> interrupts;
   const Widget* interruptsPane = nullptr;
   const Widget* addInterrupt = nullptr;
};
ScheduleParts scheduleParts(const Widget* scheduleGui);
// The drag handle filling a wait condition's row (ScheduleConditionGui), or null for any other widget.
const Widget* scheduleConditionDrag(const Widget* condition);
// A wait condition's remove button, an icon with no tooltip, or null for any other widget.
const Widget* scheduleConditionRemove(const Widget* condition);

// The parts of the window editing an interrupt (EditInterruptGui): the scroll panes of its trigger
// conditions and of its targets, the conditions (ScheduleConditionGui each) and the button adding
// one, the targets (stations, each with its wait conditions) and the button adding one. All empty
// for any other window.
struct InterruptEditorParts {
   const Widget* conditionsScroll = nullptr;
   const Widget* targetsScroll = nullptr;
   std::vector<const Widget*> conditions;
   const Widget* conditionsPane = nullptr;
   const Widget* addCondition = nullptr;
   std::vector<ScheduleStation> targets;
   const Widget* targetsPane = nullptr;
   const Widget* addTarget = nullptr;
};
InterruptEditorParts interruptEditorParts(const Widget* window);

// The parts of the trains overview (TrainsGui) for the tab it shows: its tabbed pane, the tab's list
// on the left (the schedules, the stations' names, the groups), and the cards it chooses: `trains`
// (a TrainsWidget) on the Trains and Groups tabs, or on the Stations tab `stops` (a TrainStopWithMinimap
// each) and `noStops`, the frame saying there are none. All empty for any other window.
struct TrainsOverviewParts {
   const Widget* tabs = nullptr;
   const Widget* list = nullptr;
   const Widget* trains = nullptr;
   std::vector<const Widget*> stops;
   const Widget* noStops = nullptr;
};
TrainsOverviewParts trainsOverviewParts(const Widget* window);

// A column of the production statistics window's tab (a FlowDataFrame): its subheader, which holds
// the caption ("Production") and, while the game shows them, the global statistics checkbox, the
// quality dropdown and the reset filters button; and its table of rows (TableItem: the item's slot
// with the total drawn on it, a bar, and the rate).
struct ProductionColumn {
   const Widget* subheader = nullptr;
   const Widget* global = nullptr;
   const Widget* quality = nullptr;
   const Widget* reset = nullptr;
   const Widget* table = nullptr;
};
// The parts of the production statistics window (ProductionGui): its tabbed pane, the subheader of
// time span buttons, and the two columns of the tab it shows. All null for any other window.
struct ProductionParts {
   const Widget* tabs = nullptr;
   const Widget* precisions = nullptr;
   ProductionColumn columns[2];
};
ProductionParts productionParts(const Widget* window);

// The number a slot button draws on itself ("45.3k"), written as the game writes it; empty when it
// draws none. Main thread only.
std::string slotNumberText(const Widget* slot);

// A game window a mod attached relative GUI elements to sits in an invisible window the game puts
// on the root in its place (CustomGuiGameGuiWrapper). The window it wraps, or null when `widget` is
// no such wrapper.
const Widget* wrappedWindow(const Widget* widget);

// The flows of such a wrapper that hold the mod's elements, in reading order: above the window,
// left of it, right of it, below it.
std::vector<const Widget*> relativeFlows(const Widget* wrapper);

// The visible windows mods and the scenario put on the loaded game's screen (player.gui.screen of
// the player the game shows), in drawing order, the topmost last. Elements of any type count, not
// only frames; FactorioAccess's own are left out. Empty outside a game. `opened` is the one among
// them holding what the mod made the player's opened GUI (LuaPlayer::opened), or null.
struct ModScreenWindows {
   std::vector<const Widget*> windows;
   const Widget* opened = nullptr;
};
ModScreenWindows modScreenWindows();

// The quickbar along the bottom of the screen (QuickBarGui), or null outside a game or while the
// view has none.
const Widget* quickBar();

// One bar of the quickbar: the page it shows (0 for page 1), the button showing that page's number,
// and the page's slots in order (QuickBarItemSlot buttons).
struct QuickBarRow {
   uint8_t page = 0;
   const Widget* button = nullptr;
   std::vector<const Widget*> slots;
};
// The bars on screen, the one the quickbar keys (1 to 0) use first.
std::vector<QuickBarRow> quickBarRows(const Widget* quickBar);
// While the page picker is open, the bar it chooses a page for (an index into quickBarRows);
// otherwise -1.
int quickBarPickingFor(const Widget* quickBar);
// The page picker's rows, one per page: clicking a row's button shows that page on the bar.
std::vector<QuickBarRow> quickBarPickerRows(const Widget* quickBar);

// The table of the toolbar beside the quickbar (a ToolEquipTable), or null outside a game or while
// the view has none: the character's gun, ammo and armor slots, or with `vehicle` the guns of the
// vehicle being driven. A column per gun, its ammo under it; the first column holds the button that
// opens the character's (or vehicle's) window over the armor, which sits in a flow beside the
// armor's battery bar.
const Widget* toolBarTable(bool vehicle);

// The caption the game's tooltip gives an empty item slot for what goes in it ("Armor", "Guns"), or
// empty for a slot without one.
std::string_view emptySlotCaption(const Widget* slot);

// The shortcut bar beside the quickbar (ShortcutBarGui), or null outside a game or while the view
// has none.
const Widget* shortcutBar();

// A shortcut on the bar: its button (a ShortcutButton), the shortcut's translated name, and whether
// it is one that stays on or off (the personal roboport, alt mode) rather than acting once.
struct Shortcut {
   const Widget* button = nullptr;
   std::string_view name;
   bool toggle = false;
};
// The shortcuts on the bar, a row per row of buttons as the bar lays them out, left to right. The
// empty places are left out. Names are translated, so main thread only.
std::vector<std::vector<Shortcut>> shortcutBarRows(const Widget* shortcutBar);
// The button that opens and closes the list of every shortcut, where the player chooses those on
// the bar.
const Widget* shortcutBarListButton(const Widget* shortcutBar);
// Each visible row in the expanded list runs the shortcut on the left and docks it on the right.
struct ShortcutListRow {
   Shortcut shortcut;
   const Widget* dockCheckbox;
};
std::vector<ShortcutListRow> shortcutBarListRows(const Widget* shortcutBar);

// The side menu at the top right (SideMenu), or null outside a game or while the view has none (a
// gamepad, or a mod hiding it).
const Widget* sideMenu();
// Its master mute button, the one button of it that opens no window.
const Widget* sideMenuMuteButton(const Widget* sideMenu);

// The achievements the player tracks at the top left (an AchievementCardHolder of AchievementCards),
// or null outside a game or while it is hidden.
const Widget* trackedAchievements();

// The crafting queue at the bottom left (CraftingQueueGui), or null outside a game or while the view
// has none (remote view, or the queue hidden by game_view_settings).
const Widget* craftingQueue();
// Its slots, the order being crafted first, one CraftingQueueSlot per order: a click cancels one,
// five or all of it, as the game's cancel craft controls bind the button and modifiers held. Past
// two rows a last button shows every order or two rows again. Empty while nothing is queued.
std::vector<const Widget*> craftingQueueSlots(const Widget* craftingQueue);

// The crafting queue in the character window's left pane (CharacterInfoGui): its "Crafting queue"
// label and the CraftingQueueTableGui holding the same slots as the bottom left's, a row per table
// row.
struct CharacterQueue {
   const Widget* label = nullptr;
   const Widget* table = nullptr;
};
CharacterQueue characterQueue(const Widget* characterInfo);

// An equipment grid as its window draws it (EquipmentGridGuiHolder, one widget the game paints
// every cell in): the armor's or the vehicle's grid. Cells count from the top left, from 0.
//
// A piece of equipment: its name and its quality unless normal (a ghost's are the equipment it
// stands for), its top left cell, its size, and the cells it covers in that box, row by row.
struct EquipmentPiece {
   std::string_view name;
   std::string_view quality;
   int x = 0;
   int y = 0;
   int width = 0;
   int height = 0;
   std::vector<bool> cells;
   bool ghost = false;
   bool toBeRemoved = false;

   bool covers(int column, int row) const;
};
struct EquipmentGridView {
   int width = 0;
   int height = 0;
   std::vector<EquipmentPiece> pieces;
};
// The grid the widget draws, or nothing for any other widget. Names are translated, so main thread
// only.
std::optional<EquipmentGridView> equipmentGrid(const Widget* holder);
// The equipment the player's hand would place in the grid (equipment, or its ghost), as a piece at
// (0, 0); nothing for anything else in hand.
std::optional<EquipmentPiece> heldEquipment(const Widget* holder);
// Whether the equipment in hand goes in with its top left at the cell, as the game checks it before
// placing it; as a ghost when `ghost`.
bool canPlaceHeld(const Widget* holder, int x, int y, bool ghost);
// A cell's size on screen, in pixels: width and height.
std::pair<int, int> equipmentCellSize(const Widget* holder);
// Rests the grid's mouse at the cell's centre, as hovering it does, so that the tooltip, the
// pipette and the held equipment's preview are the cell's.
void hoverEquipmentCell(const Widget* holder, int x, int y);

// The HUD's status, each part null while the game does not show it. Main thread only.
//
// The research box at the top right (CurrentResearchInfo, a button that opens the technology
// tree): its title (the technology with its level, or "not researching") and the label of its
// progress ("45%"), which is null while nothing is researched.
struct ResearchBox {
   const Widget* button = nullptr;
   const Widget* title = nullptr;
   const Widget* progress = nullptr;
};
ResearchBox researchBox();

// The alert buttons over the shortcut bar, one per category that has alerts, in the game's order.
// The button (an IconButtonWithNumber) opens the list of the category's alerts.
enum class AlertCategory : uint8_t { Attack, Construction, PlatformConstruction, Custom, Logistics, Trains, Pipelines };
struct AlertButton {
   const Widget* button = nullptr;
   AlertCategory category = AlertCategory::Attack;
};
std::vector<AlertButton> alertButtons();
// The number on an IconButtonWithNumber: an alert button's count of its most important alert. It
// reads 0 while the button blinks.
double iconButtonCount(const Widget* button);

// The alerts window an alert button opens (GameView::alertsOverview) while it shows, else a null
// window. `rows` pairs each row of its list with what stands beside it: a group of alerts with its
// pin button, or a surface's name heading the groups on it (pin null). Main thread only.
struct AlertsRow {
   const Widget* item = nullptr; // the list's TextButton: "[icon] Turret is under attack (3)", or the surface
   const Widget* pin = nullptr;  // the group's pin button, which pins it to the pins panel
};
struct AlertsWindow {
   const Widget* window = nullptr;
   AlertCategory category = AlertCategory::Attack;
   std::vector<AlertsRow> rows;
};
AlertsWindow alertsWindow();

// The map search's results in remote view (GameView::chartSearchResultGui) while they show, else a
// null window: a row per result of what the search box in remote view's title bar found, as the
// game words it ("[item=iron-ore] Iron ore 402k"), with its pin button. Clicking a row moves the
// camera to the result; the pin button pins it to the pins panel. Main thread only.
struct ChartSearchRow {
   const Widget* item = nullptr; // the list's TextButton
   const Widget* pin = nullptr;  // its pin button
};
struct ChartSearchResults {
   const Widget* window = nullptr;
   std::vector<ChartSearchRow> rows;
};
ChartSearchResults chartSearchResults();

// The map view options at the right in remote view (MapViewOptionsGui) while they show: the add
// tag and add ping buttons, and on the map the overlay toggles. Null in the character view.
const Widget* mapViewOptions();

// The panel above them while a character rides a space platform (RemoteViewGui): its drop to a
// planet button, which opens DropToPlanetSelectionGui, and the button cancelling the drop. Null
// while it does not show.
const Widget* remoteViewPanel();

// The pins panel at the right (PinsGui) while it shows: in every view, while the player has a pin.
// Null outside a game, without pins, or while game_view_settings hides it.
const Widget* pinsPanel();
// Its rows, one per pin in the player's order, each the game's own buttons: edit (opens the pin's
// settings), the pin's name (a click opens remote view on it), delete. `list` is the drag pane
// holding the rows, through which a row moves as dragging it does (dragChild).
struct PinRow {
   const Widget* row = nullptr;
   const Widget* edit = nullptr;
   const Widget* name = nullptr;
   const Widget* remove = nullptr;
};
struct PinRows {
   const Widget* list = nullptr;
   std::vector<PinRow> rows;
};
PinRows pinRows(const Widget* pinsPanel);

// The map editor's panel at the left (MapEditorGui) while it shows: the Editors and Settings tabs.
// Null outside the map editor.
const Widget* mapEditorPanel();

// The scenario's goal window at the top left while it shows (GoalDescription): its frame, which
// holds the goal text, hidden while empty, and under it what the scenario adds to player.gui.goal.
// The window shows while either has something.
const Widget* goalFrame();

// The bars over the quickbar (ControllerProgressBar), those the game shows.
struct HudBars {
   const Widget* health = nullptr;
   const Widget* shield = nullptr;
   const Widget* vehicleHealth = nullptr;
   const Widget* vehicleShield = nullptr;
   const Widget* mining = nullptr;
};
HudBars hudBars();

// Whether a game window is open in place of the map (GameView::activeWindow): the inventory, an
// entity's window, production statistics and the like.
bool gameWindowOpen();

// Factoriopedia (GameView::factoriopedia) while it shows, else a null window. Main thread only.
struct Factoriopedia {
   const Widget* window = nullptr;
   const Widget* header = nullptr;           // the title bar's buttons
   const Widget* list = nullptr;             // the entries: group tabs over a grid of entry buttons
   const Widget* subheader = nullptr;        // the frame over the page, holding the entry's title label
   const Widget* page = nullptr;             // the scroll pane of the entry's description and sections
   const Widget* showUnresearched = nullptr; // the title bar's toggle
   bool pinned = false;                      // kept open while playing, without the modal focus
};
Factoriopedia factoriopedia();

// The icons a LabelWithHoverableRichText (a description's lines) lets the mouse hover and click,
// by the index of their section in the label's text, with the tag each shows ("item=iron-plate")
// and the line of the text it stands in, counted from 0 over every line break, empty lines too.
// Empty for any other label.
struct RichTextLink {
   size_t section = 0;
   std::string_view tag;
   size_t line = 0;
};
std::vector<RichTextLink> richTextLinks(const Widget* label);
// Mutating, so main thread inside logic() only. A click on the icon, as the label runs it for the
// section under the mouse: opens its Factoriopedia entry, or its technology.
void clickRichTextLink(const Widget* label, size_t section);
// The tooltip hovering the icon shows, or null. It stays up until clearRichTextHover.
const Widget* hoverRichTextLink(const Widget* label, size_t section);
void clearRichTextHover(const Widget* label);

// The console's input field (ConsoleInput, a child of the root widget) while the console is open,
// else null. Main thread only.
const Widget* consoleInput();
// The lines of the console's log that the open console draws, from the top of the screen to the
// newest at the bottom: the line as drawn (the speaker's name, then the message, in rich text) and
// its icons, with gps tags among them. `item` (an OutputConsole::Item) keys the line and is what its
// links act on; empty before the game has drawn the log once. Main thread only.
struct ConsoleLine {
   const void* item = nullptr;
   std::string text;
   std::vector<RichTextLink> links;
};
std::vector<ConsoleLine> consoleLines();
// Mutating, so main thread inside logic() only. A click on a line's icon, as the mouse does: a gps
// tag closes the console and opens the map there, a blueprint closes it and takes the blueprint.
// Nothing when the line has left the log.
void clickConsoleLink(const void* item, size_t section);
// The tooltip hovering the icon shows, or null. It stays up until clearConsoleHover.
const Widget* hoverConsoleLink(const void* item, size_t section);
void clearConsoleHover();

// The technology window (GameView::technologyGui, opened by T or the research box) while it shows,
// else a null window. Main thread only.
struct TechnologyWindow {
   const Widget* window = nullptr;
   const Widget* queue = nullptr;       // the research queue (ResearchQueueGui), hidden while the queue is off
   const Widget* title = nullptr;       // the selected technology's name with its level
   const Widget* status = nullptr;      // beside it, its status: "(Available)"
   const Widget* featured = nullptr;    // its cost, effects, description and Start research
   const Widget* list = nullptr;        // every technology, the grid the search filters (TechnologyListGui)
   const Widget* listTable = nullptr;   // that grid's table of TechnologySlot buttons
   const Widget* graphTitle = nullptr;  // the graph's title bar, with Back, Forward and close
   const Widget* graphHolder = nullptr; // "Show only essential technologies" over the graph
   const Widget* graph = nullptr;       // the graph (TechnologyGraphGui)
};
TechnologyWindow technologyWindow();

// The research queue's entries in its order, the research going on first: the technology's button,
// which selects it, and the button that takes it out of the queue. The empty places are left out.
struct QueueEntry {
   const Widget* slot = nullptr;
   const Widget* cancel = nullptr;
};
std::vector<QueueEntry> researchQueueEntries(const Widget* queue);

// A technology's button (TechnologySlot), in the list, the queue, the details or the graph.
bool isTechnologySlot(const Widget* widget);

// What a technology's button shows, in words: the technology's name with the level its band shows,
// and its status as the game words the selected one's ("Researched", "Available", "Queued",
// "Researching", "Unavailable", "Undiscovered"). A queued technology has its place in the queue,
// 1 for the research going on. `progress` is how much of it is researched, 0 to 1, when the button
// draws it. Translates through the game's locale, so main thread only.
struct TechnologyInfo {
   uint16_t id = 0;
   std::string name;
   std::string status;
   unsigned queuePosition = 0;
   double progress = 0;
   // What the button draws along its bottom: the science packs of a research unit, or the icon of
   // what a trigger technology asks for. Empty where the button draws none.
   std::vector<std::string> ingredients;
};
TechnologyInfo technologyInfo(const Widget* slot);

// The graph of the selected technology, as the game lays it out: layers top to bottom, each
// technology's prerequisites in layers above it and what it unlocks below, and within a layer left
// to right by x. The routing vertices an edge passes through are left out; edges link the
// technologies at their ends. An omitted vertex is the button standing for `omitted` technologies
// the view leaves out; its `technology` is the one it hangs from. `central` indexes the selected
// technology, or is SIZE_MAX while the graph is empty.
struct TechnologyVertex {
   const Widget* button = nullptr; // a TechnologySlot, or for an omitted vertex a TechnologyOmittedButton
   uint16_t technology = 0;
   unsigned omitted = 0;
   unsigned layer = 0;
   int x = 0;
   std::vector<size_t> prerequisites;
   std::vector<size_t> unlocks;
};
struct TechnologyGraph {
   std::vector<TechnologyVertex> vertices;
   size_t central = SIZE_MAX;
};
TechnologyGraph technologyGraph(const Widget* graph);

// The selected row of an agui::TableWithSelection, the header row counting as 0.
unsigned selectedRow(const Widget* table);
// The column an agui::TableWithSelection is sorted by and the game's direction flag for it
// (Header::ascending), or nothing while it is unsorted. The table's owner gives the flag its
// meaning: the mods lists sort A to Z, and enabled mods first, with it off.
struct TableOrdering {
   unsigned column = 0;
   bool ascending = false;
};
std::optional<TableOrdering> tableOrdering(const Widget* table);

// Calls into the game. Mutating, so main thread inside logic() only.
bool isFocusable(const Widget* widget);
// Gives the widget the game's keyboard focus, as Tab would.
void focus(const Widget* widget);
// Takes the game's keyboard focus from the widget, if it has it.
void clearFocus(const Widget* widget);
// Greys the widget out or back in (Widget::setEnabled).
void setEnabled(const Widget* widget, bool enabled);
// Replaces the widget's tooltip with plain text, as the game's own Widget::setToolTip does.
void setToolTip(const Widget* widget, const std::string& text);
// Sets the caption of an agui::Label.
void setLabelText(const Widget* label, const std::string& text);
// Scrolls the nearest scroll pane holding the widget so that it is in view.
void scrollIntoView(const Widget* widget);

// Presses and releases a mouse button on the widget exactly as the Gui does for a real click that
// hit it, at its centre: mouse enter, mouse down, click, mouse up, mouse leave, each through the
// widget's own dispatcher, so its handlers, listeners, click sound and pressed look all run as in
// vanilla. Tabs select and dropdowns open on the press, toggles flip on the release. The OS mouse
// is never moved. (A Button's own Enter key confirms the window instead, hence clicks.)
enum class MouseButton { Left, Right, Middle };
void press(const Widget* widget, MouseButton button, bool shift, bool control);

// Moves `child` of a drag pane (a schedule's stations, a station's wait conditions) one place up
// (`by` -1) or down (+1), as letting go of it there after dragging it does: through the pane's own
// item drag dispatcher, whose handlers make the change. False, doing nothing, when the child is
// not in the pane or is already at that end.
bool dragChild(const Widget* pane, const Widget* child, int by);
// The same, but at the centre of `over`, a widget inside `widget`: for widgets that act on where
// they were clicked, such as a table selecting the row under the mouse.
void pressOver(const Widget* widget, const Widget* over, MouseButton button, bool shift, bool control);
// The same at a point of the widget, in its own coordinates: for widgets that act on the place
// clicked inside them, such as a blueprint's picture.
void pressAt(const Widget* widget, int x, int y, MouseButton button, bool shift, bool control);
// Moves an agui::Switch one step with a left click where the mouse would click to move it there.
// A switch of two sides flips wherever it is clicked. One with a middle (a splitter's priority)
// takes the third clicked, so the press lands on the next state in the game's own order for a
// controller: left, middle, right, then left again.
void pressSwitch(const Widget* toggle);
// Detour for determineWidgetUnderMouse: during a press the mouse is over the pressed widget, so the
// controls its handlers ask about (craft, craft-5, craft-all) hold wherever the real mouse is. While
// the mod drives the cursor the mouse is over no GUI otherwise, so the world answers the FA cursor
// wherever the real mouse rests.
void* underMouseDetour();
void** underMouseOriginal();

// The widget the navigator's focus is on while a window takes the keys, else null. The game's
// controls that act on what the mouse points at (the pipette, open Factoriopedia) take it for
// the widget under the mouse while they run, as they take a sighted player's hovered slot or
// recipe. Main thread, from the GUI logic; a widget freed since is never pointed at.
void setPointed(const Widget* widget);
// Detours for agui::Gui::getWidgetUnderMouse, PlayerInputSource::processPipette and
// PlayerInputSource::processOpenFactoriopedia, which point at that widget.
void* widgetUnderMouseDetour();
void** widgetUnderMouseOriginal();
void* pipetteDetour();
void** pipetteOriginal();
void* openFactoriopediaDetour();
void** openFactoriopediaOriginal();

// The DropDown whose list is open as the top modal, or null.
const Widget* openDropDown(const Gui* gui);
// A DropDown's own list and the index of its current value.
const Widget* dropDownList(const Widget* dropDown);
int dropDownSelected(const Widget* dropDown);

// Keys we hand to widgets, as agui::KeyEnum / agui::ExtendedKeyEnum values.
enum class Key { Enter, Space, Up, Down, Left, Right };
// Delivers the key to the widget's own keyDown, and keyUp too when `release`; the widget reacts
// exactly as if it had keyboard focus. Returns whether keyDown handled it.
bool sendKey(const Widget* widget, Key key, bool release);

} // namespace fa::agui
