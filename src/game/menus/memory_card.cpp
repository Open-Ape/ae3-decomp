/*
 * Saving and loading: the menu of the memory card and what reads and writes the card. include/game/menus/memory_card.h has the
 * classes, the names on the card and the layout of a saved game; docs/game/menus.md tells how they work together.
 */
#include "game/menus/memory_card_internal.h"
#include "name_compare.h"
#include "save_names.h"
#include "screen_layout.h"

/* ---- Names ------------------------------------------------------------------------------------------------------------ */

/* The table of named values that is saved (getGameValues). Each function has copies of its own of the names it uses. */
extern const Name32 UNSAVED_CLEARS = {"unsave_clear_count"}; /* cleared stages since the last save */

namespace play_info {
extern const Name32 PLAYER_NAME = {"play_name"};
extern const Name32 PLAY_TIME = {"total_play_time"};        /* frames */
extern const Name32 STAGE_PROGRESS = {"stage_progress"};    /* the stage the story is at, or "survival" for a game of that mode */
extern const Name32 SURVIVAL = {"survival"};
extern const Name32 SURVIVAL_PROGRESS = {"survival_progress"}; /* the stage it is at; empty: all are done */
extern const Name32 LAST_BOSS = {"specter2"};
}

namespace unlocks {
/* Names of the table that is saved. */
extern const Name32 STAGE_PROGRESS = {"stage_progress"};
extern const Name32 LAST_BOSS = {"specter2"};
extern const Name32 SURVIVAL = {"survival"};
extern const Name32 SURVIVAL_PROGRESS = {"survival_progress"};
extern const Name32 SURVIVAL_ROUND = {"survival_round"};
/* Of the table that lasts until the console is switched off. */
extern const Name32 SHOW_SURVIVAL = {"show_survival"};
extern const Name32 SHOW_SURVIVAL_AGAIN = {"show_survival"};
extern const Name32 SURVIVAL_CLEARED = {"survival_cleared"};
}

namespace sounds {
extern const Name32 LOADED = {"COM3_NSYS_Heashin_Gage_End"};
extern const Name32 SAVED = {"COM3_Sword_Swing_Down1"};
/* The same three sounds, one copy for each place. */
extern const Name32 OK_METHOD = {"COM3_NSYS_OK"};
extern const Name32 CANCEL_METHOD = {"COM3_NSYS_Cansel"};
extern const Name32 OK_SLOT = {"COM3_NSYS_OK"};
extern const Name32 EMPTY_SLOT = {"COM3_NSYS_Invalid"};
extern const Name32 CANCEL_SLOT = {"COM3_NSYS_Cansel"};
extern const Name32 CANCEL_QUESTION = {"COM3_NSYS_Cansel"};
extern const Name32 OK_QUESTION = {"COM3_NSYS_OK"};
extern const Name32 OK_FAILED = {"COM3_NSYS_OK"};
extern const Name32 OK_SAVED = {"COM3_NSYS_OK"};
extern const Name32 OK_OTHER_MODE = {"COM3_NSYS_OK"};
extern const Name32 COMPLETE = {"COM2_StageClear_Effect"};
extern const Name32 COMPLETE_BOY = {"bPlyVceYattaze"};
extern const Name32 COMPLETE_GIRL = {"gPlyVceItadaki"};
extern const Name32 OK_COMPLETE = {"COM3_NSYS_OK"};
}

/* Set when the check at the start found a saved game; the title screen asks for it. */
extern const Name32 HAS_SAVED_GAME = {"game_savedata"};
extern const Name32 COMPLETE_PICTURE = {"secret_complete"};

/* The stage of SaveQueryScene, if it is a scene of secrets, as "secret_survival". */
extern const Name32 SECRET = {"secret_"};

extern const Name32 SOUND_MOVE_SLOT = {"COM3_NSYS_Cursor"};
extern const Name32 SOUND_MOVE_METHOD = {"COM3_NSYS_Cursor"};

/* ---- The numbers of the slots, the four menus ------------------------------------------------------------------------ */

extern "C" {

/*
 * Shows a number with one picture for each digit. `format` makes their names from the place: sarunum001 is for the ones,
 * sarunum010 for the tens; only the ones of the percent are called per000. Digits in front of the number are hidden.
 */
void dataSelect_showNumber(DataSelect *, NamedLayout *layout, const char *format, s32 digits, s32 number)
{
    char name[32] __attribute__((aligned(16)));
    s32 place = 1;
    for (s32 i = 0; i < digits; i++) {
        snprintf(name, sizeof(name), format, place);
        if (strcmp("per001", name) == 0)
            strcpy(name, "per000");
        if (i == 0 || number != 0) {
            NamedLayout_setPicture(layout, name, number % 10);
            NamedLayout_showPart(layout, name);
        } else {
            NamedLayout_hidePart(layout, name);
        }
        number /= 10;
        place *= 10;
    }
}

StatusMarshaler *memoryCard_takeLoadedGame()
{
    StatusMarshaler *game = memoryCard_loadedGame;
    memoryCard_loadedGame = 0;
    return game;
}

static inline MemoryCardMenu *newMenu(s32 purpose, bool *loaded, bool *saved)
{
    MemoryCardMenu *menu = (MemoryCardMenu *)_Znwj(sizeof(MemoryCardMenu));
    MemoryCardMenu_construct(menu, purpose, loaded, saved);
    return menu;
}

MemoryCardMenu *memoryCard_createInStage()
{
    memoryCard_loadedInStage = false;
    memoryCard_savedInStage = false;
    return newMenu(MemoryCardMenu::IN_STAGE, &memoryCard_loadedInStage, &memoryCard_savedInStage);
}

MemoryCardMenu *memoryCard_createSaveQuery()
{
    memoryCard_loadedInQuery = false;
    memoryCard_savedInQuery = false;
    return newMenu(MemoryCardMenu::SAVE_ONLY, &memoryCard_loadedInQuery, &memoryCard_savedInQuery);
}

MemoryCardMenu *memoryCard_createForLoading(bool *loaded)
{
    *loaded = false;
    memoryCard_savedInTitle = false;
    return newMenu(MemoryCardMenu::LOAD_ONLY, loaded, &memoryCard_savedInTitle);
}

MemoryCardMenu *memoryCard_createStartCheck()
{
    memoryCard_loadedAtStart = false;
    memoryCard_savedAtStart = false;
    return newMenu(MemoryCardMenu::CARD_CHECK, &memoryCard_loadedAtStart, &memoryCard_savedAtStart);
}

SaveQueryScene *SaveQueryScene_create(const simd::Octaword *stage)
{
    SaveQueryScene *self = (SaveQueryScene *)_Znwj(sizeof(SaveQueryScene));
    self->isEntered = false;
    self->stage = *stage;
    *(const void ***)self = SaveQueryScene_vtable;
    return self;
}

/* The first scene of the game. The later versions can leave out the check and begin with the logos. */
GameScene *MemoryCardCheckScene_create()
{
#ifndef VERSION_SCPS_15096
    if (D_00647930 != 0)
        return PublisherLogoScene_create();
#endif
    MemoryCardCheckScene *self = (MemoryCardCheckScene *)_Znwj(sizeof(MemoryCardCheckScene));
    self->isEntered = false;
    *(const void ***)self = MemoryCardCheckScene_vtable;
    return self;
}

/* ---- The menu: its life ---------------------------------------------------------------------------------------------- */

void SaveQueryScene_destruct(SaveQueryScene *self)
{
    *(const void ***)self = SaveQueryScene_vtable;
    MemoryManager_popGroup();
    *(const void ***)self = Scene_vtable;
}

void SaveQueryScene_delete(SaveQueryScene *self)
{
    *(const void ***)self = SaveQueryScene_vtable;
    MemoryManager_popGroup();
    *(const void ***)self = Scene_vtable;
    _ZdlPv(self);
}

void SaveQueryScene_begin(SaveQueryScene *self)
{
    MemoryManager_pushGroup("savequery");
    ModalScreen *menu = memoryCard_createSaveQuery();
    self->menu = menu;
    menu->isActive = true;
}

s32 SaveQueryScene_end(SaveQueryScene *self)
{
    delete self->menu;
    return 2;
}

static inline bool isSecret(SaveQueryScene *self, NameCopy start)
{
    return simd_matchesPattern(self->stage.lo, start.half[0].letters) && simd_matchesPattern(self->stage.hi, start.half[1].letters);
}

/* Runs the menu; then the next stage begins, saved or not. */
GameScene *SaveQueryScene_update(SaveQueryScene *self)
{
    const simd::Octaword *stage = &self->stage;
    self->menu->wasActive = self->menu->isActive;
    self->menu->draw();
    if (self->menu->isActive) {
        self->menu->update();
        spriteLayers_draw();
        return 0;
    }
    if (isSecret(self, SECRET))
        return SecretScene_create((const char *)&self->stage + 7);
    return createStageStartScene(findStage(stage)->scene, 0);
}

void MemoryCardCheckScene_destruct(MemoryCardCheckScene *self)
{
    *(const void ***)self = MemoryCardCheckScene_vtable;
    MemoryManager_popGroup();
    *(const void ***)self = Scene_vtable;
}

void MemoryCardCheckScene_delete(MemoryCardCheckScene *self)
{
    *(const void ***)self = MemoryCardCheckScene_vtable;
    MemoryManager_popGroup();
    *(const void ***)self = Scene_vtable;
    _ZdlPv(self);
}

void MemoryCardCheckScene_begin(MemoryCardCheckScene *self)
{
    MemoryManager_pushGroup("mc_check");
    ModalScreen *menu = memoryCard_createStartCheck();
    self->menu = menu;
    menu->isActive = true;
}

s32 MemoryCardCheckScene_end(MemoryCardCheckScene *self)
{
    delete self->menu;
    return 2;
}

/* Runs the check; then come the logos. */
GameScene *MemoryCardCheckScene_update(MemoryCardCheckScene *self)
{
    self->menu->wasActive = self->menu->isActive;
    self->menu->draw();
    if (!self->menu->isActive)
        return PublisherLogoScene_create();
    self->menu->update();
    spriteLayers_draw();
    return 0;
}

static inline void deleteWindow(MemoryCardMenu *self)
{
    YesNoWindow *window = self->prompt.window;
    if (window) {
        YesNoWindow_destruct(window);
        _ZdlPv(window);
    }
    self->prompt.window = 0;
}

static inline void destroyLayout(NamedLayout *layout)
{
    NamedLayout_free(layout);
    Layout_clear(layout);
}

static inline void destroy(MemoryCardMenu *self)
{
    *(const void ***)self = MemoryCardMenu_vtable;
    MemoryCardMenu_close(self);
    YesNoAnswers_destruct(self->unknown_530);
    MenuPointer_destruct(&self->pointer);
    destroyLayout(&self->returnSave);
    destroyLayout(&self->yesNo);
    destroyLayout(&self->help);
    destroyLayout(&self->window);
    destroyLayout(&self->survival);
    destroyLayout(&self->main);
    destroyLayout(&self->base);
    McAccess_close(&self->card);
    deleteWindow(self);
    TextMessage *playerName = &self->slots.playerName;
    TextMessage_remove(playerName);
    if (self->slots.isOpen)
        self->slots.isOpen = false;
    TextMessage_destruct(playerName);
    TextMessage_destruct(&self->warning);
    TextMessage_destruct(&self->message);
    *(const void ***)self = ModalScreen_vtable;
}

void MemoryCardMenu_destruct(MemoryCardMenu *self)
{
    destroy(self);
}

void MemoryCardMenu_delete(MemoryCardMenu *self)
{
    destroy(self);
    _ZdlPv(self);
}

/* Frees what MemoryCardMenu_open has loaded, and lets the displays of the stage come back. */
void MemoryCardMenu_close(MemoryCardMenu *self)
{
    Archive archive;

    if (!self->isOpen)
        return;
    TextMessage_remove(&self->slots.playerName);
    if (self->slots.isOpen)
        self->slots.isOpen = false;
    McAccess_close(&self->card);
    MenuPointer_unload(&self->pointer);
    NamedLayout_free(&self->returnSave);
    NamedLayout_free(&self->yesNo);
    NamedLayout_free(&self->help);
    NamedLayout_free(&self->window);
    NamedLayout_free(&self->survival);
    NamedLayout_free(&self->main);
    NamedLayout_free(&self->base);
    spriteLayers_delete(LAYER_CARD);
    spriteLayers_delete(LAYER_MENU);
    if (self->ownsLayer) {
        spriteLayers_delete(1);
        self->ownsLayer = false;
    }
    FileManager **files = fileReader();
    PackageReader_construct(&archive, FileReader_load(files, "/etc/memorycard/ui.pck.sz", FileReader_getDefaultAllocator(files), 0));
    PackageReader_removeResources(&archive);
    PackageReader_destruct(&archive);
    FileReader_free(files, "/etc/memorycard/ui.pck");
    if (self->purpose == MemoryCardMenu::IN_STAGE) {
        if (D_006A3318)
            StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.03f);
        if (gadgetButtons_instance)
            GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.03f);
    }
    self->isOpen = false;
}

/*
 * Called in every frame. Opens the menu when it is active and closes it when it is not; lets the library look at the card, and
 * draws. In a stage the scene behind the menu is darkened.
 */
void MemoryCardMenu_draw(MemoryCardMenu *self)
{
    if (!self->isActive) {
        MemoryCardMenu_close(self);
        return;
    }
    MemoryCardMenu_open(self);
    MemoryCard_update(cardJob());
    NamedLayout_draw(&self->base);
    NamedLayout_draw(&self->main);
    NamedLayout_draw(&self->survival);
    NamedLayout_draw(&self->window);
    NamedLayout_draw(&self->help);
    NamedLayout_draw(&self->yesNo);
    NamedLayout_draw(&self->returnSave);
    MenuPointer_update(&self->pointer);
    if (self->methods.isOpen)
        MethodSelect_refresh(&self->methods, false);
    DataSelect_animateSlots(&self->slots);
    if (self->prompt.window)
        YesNoWindow_draw(self->prompt.window);
    if (self->purpose == MemoryCardMenu::IN_STAGE) {
#ifdef VERSION_SCPS_15096
        drawRectangle(0x7000, 0x7200, 0x2000, 0x1C00, 0x40000000, -1, 12);
#else
        drawRectangle(0x7000, (0x800 - pictureHeight / 2) * 16, 0x2000, pictureHeight * 16, 0x40000000, -1, 12);
#endif
    }
}

/* ---- The menu: its states -------------------------------------------------------------------------------------------- */

/* matching device: the pointer to the loaded game lies in a struct, so that it is stored before `endsStage` is tested. */
struct LoadedGame {
    StatusMarshaler *game;
};

static inline void show(MemoryCardMenu *self, const char *text)
{
    TextMessage_showKey(&self->message, MESSAGES, text);
}

static inline void ask(MemoryCardMenu *self, s32 question)
{
    SavePrompt_open(&self->prompt, &self->pointer, &self->yesNo, question);
}

static inline bool isRead(s32 handle)
{
    return (u8)TextLabel_hasEnded(SHandle_h2p(handle));
}

/* Shows the text for the state, once. */
static inline void showNextText(MemoryCardMenu *self)
{
    if (self->nextText) {
        show(self, self->nextText);
        TextMessage_setPaged(&self->message, true);
        self->nextText = 0;
    }
}

/* Stops the animation of the slots at its start. */
static inline void stopSlots(DataSelect &slots)
{
    for (s32 i = 0; i < SAVE_SLOTS; i++) {
        const char *part = memoryCard_slotParts[i];
        NamedLayout_releasePart(slots.base, part);
    }
    slots.base->time = 0.0f;
    /* matching device: stored as a float, so that it keeps its place behind the time. */
    *(f32 *)&slots.base->isPlaying = 0.0f;
}

static inline bool isAnswered(MemoryCardMenu *self)
{
    return self->prompt.window ? YesNoWindow_isClosed(self->prompt.window) : true;
}

static inline bool saidYes(MemoryCardMenu *self)
{
    return self->prompt.window ? !YesNoWindow_getAnswer(self->prompt.window) : false;
}

/* A function, so that tests for several questions stay apart. */
static inline s32 asked(MemoryCardMenu *self)
{
    return self->prompt.question;
}

/* Is the question whether to save? matching device: a macro, so that the tests go straight to the code behind the condition. */
#ifdef VERSION_SCPS_15096
#define IS_TO_SAVE(self) (asked(self) == SavePrompt::OVERWRITE || asked(self) == SavePrompt::SAVE)
#else
#define IS_TO_SAVE(self)                                                                                \
    (asked(self) == SavePrompt::OVERWRITE || asked(self) == SavePrompt::OVERWRITE_MAIN ||       \
     asked(self) == SavePrompt::OVERWRITE_SURVIVAL || asked(self) == SavePrompt::SAVE)
#endif

static inline SaveData *saveIn(McAccess *card, s32 slot)
{
    return card->slots[slot].save;
}

/* matching device: volatile, the pointer is read once for the size and once for the data. */
static inline SaveData *chosenSave(McAccess *card)
{
    return *(SaveData *const volatile *)&card->slots[card->slot].save;
}

static inline void switchOn(NamedValues *values, NameCopy name)
{
    /* matching device: the value is set before the table. */
    register s32 on asm("a2") = 1;
    Variables_setNumber(values, *(const simd::Octaword *)&name, on);
}

/* The steps of the operation start with the list of the files. */
static inline void beginSaving(MemoryCardMenu *self, s32 slot)
{
    self->card.slot = slot;
    self->card.operation = McAccess::SAVE;
    self->card.step = McAccess::LIST_FILES;
}

/* Does one frame of the present state. Called by the owner in every frame while the menu is active. */
void MemoryCardMenu_update(MemoryCardMenu *self)
{
    if (!self->isActive)
        return;
    CardJob &card = *cardJob();
    MenuPad *pad = menuKeys;
    switch (self->state) {
    case MemoryCardMenu::OPENING:
        if (NamedLayout_hasEnded(&self->window)) {
            if (self->purpose == MemoryCardMenu::CARD_CHECK) {
                if (self->isNewState) {
                    show(self, "mc_slot_check");
                    self->isNewState = false;
                }
                if (card.cardType != CARD_UNKNOWN) {
                    TextMessage_remove(&self->message);
                    self->isNewState = true;
                    if (card.cardType != CARD_PS2) {
                        TextMessage_showKey(&self->warning, MESSAGES, "mc_slot_warning");
                        ask(self, SavePrompt::PLAY);
                        self->isNewState = true;
                        self->state = MemoryCardMenu::QUESTION;
                    } else {
                        show(self, "mc_slot_check");
                        McAccess_readAtStart(&self->card);
                        self->state = MemoryCardMenu::ACCESS;
                    }
                }
            } else {
                self->state = MemoryCardMenu::CHOOSE_METHOD;
            }
        }
        break;

    case MemoryCardMenu::ACCESS: {
        McAccess &access = self->card;
        McAccess_update(&access);
        if (self->card.step != McAccess::IDLE)
            break;
        bool saving = self->methods.method == MethodSelect::SAVE;
        SavePrompt &prompt = self->prompt;
        deleteWindow(self);
        self->isNewState = true;
        s32 operation = self->card.operation;
        if (operation == McAccess::READ_AT_START) {
            bool closes = false;
            if (card.cardType != CARD_PS2) {
                self->state = MemoryCardMenu::OPENING;
                self->isNewState = false;
                break;
            }
            if (!self->card.isGameOnCard && card.isFormatted && card.freeSpace < SAVE_KB_NEEDED) {
                TextMessage_showKey(&self->warning, MESSAGES, "mc_space_warning");
                SavePrompt_open(&prompt, &self->pointer, &self->yesNo, SavePrompt::PLAY);
                self->isNewState = true;
                self->state = MemoryCardMenu::QUESTION;
            } else {
                closes = true;
            }
            if (closes) {
                if (self->card.isGameOnCard) {
                    NamedValues *values = getGlobalValues();
                    switchOn(values, HAS_SAVED_GAME);
                    McAccess_applyUnlocks(&access);
                }
                TextMessage_remove(&self->message);
                McAccess_firstSlot(&access);
                self->isActive = false;
                self->state = MemoryCardMenu::CLOSED;
            }
        } else if (operation == McAccess::READ) {
            if (card.cardType == CARD_PS2) {
                if (saving) {
                    show(self, "mc_save_select");
                    self->state = MemoryCardMenu::CHOOSE_SLOT;
                } else if (self->card.isGameOnCard) {
                    show(self, "mc_load_select");
                    self->state = MemoryCardMenu::CHOOSE_SLOT;
                } else {
                    self->state = MemoryCardMenu::FAILED;
                    self->nextText = "mc_nofile";
                }
            } else {
                self->state = MemoryCardMenu::FAILED;
                self->nextText = "mc_lost_card";
            }
        } else if (operation == McAccess::LOAD) {
            self->nextText = "mc_load_successful";
            self->state = MemoryCardMenu::GAME_LOADED;
            sound_play(sounds::LOADED);
        } else if (self->card.error < 0) {
            self->state = MemoryCardMenu::FAILED;
            self->nextText = "mc_save_failed";
        } else {
            DataSelect_updatePlayInfo(&self->slots);
            self->nextText = "mc_save_successful";
            self->state = MemoryCardMenu::GAME_SAVED;
            sound_play(sounds::SAVED);
        }
        break;
    }

    case MemoryCardMenu::CHOOSE_METHOD: {
        if (self->isNewState) {
            MethodSelect_setEnabled(&self->methods, true);
            DataSelect_setEnabled(&self->slots, false);
            hideContents(self);
            MenuPointer_show(&self->pointer, true);
            self->isNewState = false;
        }
        bool leaves = false;
        if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
            sound_play(sounds::OK_METHOD);
            if (self->methods.method == MethodSelect::RETURN) {
                leaves = true;
            } else {
                self->isNewState = true;
                if (card.cardType == CARD_PS2) {
                    TextMessage_remove(&self->message);
                    McAccess_readForMenu(&self->card);
                    show(self, "mc_slot_check");
                    self->state = MemoryCardMenu::ACCESS;
                } else {
                    self->state = MemoryCardMenu::FAILED;
                    self->nextText = "mc_nocard";
                }
            }
        } else if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
            sound_play(sounds::CANCEL_METHOD);
            leaves = true;
        }
        if (leaves) {
            if (self->purpose == MemoryCardMenu::SAVE_ONLY) {
                self->isNewState = true;
                self->state = MemoryCardMenu::QUESTION;
                ask(self, SavePrompt::EXIT);
            } else {
                TextMessage_remove(&self->message);
                self->isActive = false;
                self->isNewState = true;
                self->state = MemoryCardMenu::CLOSED;
            }
        }
        MethodSelect_update(&self->methods);
        break;
    }

    case MemoryCardMenu::CHOOSE_SLOT:
        if (self->isNewState) {
            self->slots.slot = McAccess_firstSlot(&self->card);
            DataSelect_updatePlayInfo(&self->slots);
            MethodSelect_setEnabled(&self->methods, false);
            DataSelect_setEnabled(&self->slots, true);
            self->isNewState = false;
            TextMessage_setPaged(&self->message, false);
        }
        if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
            bool saving = self->methods.method == MethodSelect::SAVE;
            bool isUsed = saveIn(&self->card, self->slots.slot)->valid();
            if (saving || isUsed) {
                sound_play(sounds::OK_SLOT);
                self->state = MemoryCardMenu::QUESTION;
                self->isNewState = true;
#ifdef VERSION_SCPS_15096
                /* matching device: ask() is written out; the call of it is one instruction shorter. */
                SavePrompt_open(&self->prompt, &self->pointer, &self->yesNo,
                                saving ? (isUsed ? SavePrompt::OVERWRITE : SavePrompt::SAVE) : SavePrompt::LOAD);
#else
                if (saving) {
                    if (isUsed) {
                        s32 isSurvival = gameProgress_isSurvival();
                        if (isSurvival == self->slots.isSurvival) {
                            ask(self, SavePrompt::OVERWRITE);
                        } else {
                            const char *&text = self->nextText;
                            text = isSurvival ? "mc_overwrite_notice_s" : "mc_overwrite_notice_m";
                            self->state = MemoryCardMenu::OTHER_MODE;
                        }
                    } else {
                        ask(self, SavePrompt::SAVE);
                    }
                } else {
                    ask(self, SavePrompt::LOAD);
                }
#endif
            } else {
                sound_play(sounds::EMPTY_SLOT);
            }
        } else if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
            sound_play(sounds::CANCEL_SLOT);
            stopSlots(self->slots);
            self->isNewState = true;
            self->state = MemoryCardMenu::CHOOSE_METHOD;
        }
        if (card.cardType != CARD_PS2) {
            stopSlots(self->slots);
            DataSelect_setEnabled(&self->slots, false);
            hideContents(self);
            MenuPointer_show(&self->pointer, false);
            self->nextText = "mc_lost_card";
            self->isNewState = true;
            self->state = MemoryCardMenu::FAILED;
        }
        DataSelect_update(&self->slots);
        break;

    case MemoryCardMenu::QUESTION: {
        if (self->isNewState) {
            MenuPointer_show(&self->pointer, false);
            MethodSelect_setEnabled(&self->methods, false);
            DataSelect_setEnabled(&self->slots, false);
            self->isNewState = false;
        }
        bool isRefused = false;
        if (isAnswered(self)) {
            if (asked(self) == SavePrompt::EXIT) {
                if (saidYes(self)) {
                    TextMessage_remove(&self->message);
                    hideContents(self);
                    deleteWindow(self);
                    self->state = MemoryCardMenu::CLOSED;
                    self->isActive = false;
                } else {
                    deleteWindow(self);
                    MenuPointer_show(&self->pointer, true);
                    MethodSelect_setEnabled(&self->methods, true);
#ifndef VERSION_SCPS_15096
                    stopSlots(self->slots);
                    self->isNewState = true;
#endif
                    self->state = MemoryCardMenu::CHOOSE_METHOD;
                }
                break;
            } else if (asked(self) == SavePrompt::FORMAT) {
                if (saidYes(self)) {
                    TextMessage_remove(&self->message);
                    deleteWindow(self);
                    MenuPointer_show(&self->pointer, false);
                    self->isNewState = true;
                    show(self, "mc_format_wait");
                    self->state = MemoryCardMenu::FORMATTING;
                    break;
                }
                isRefused = true;
            } else if (saidYes(self)) {
                if (self->purpose == MemoryCardMenu::CARD_CHECK) {
                    TextMessage_remove(&self->warning);
                    TextMessage_remove(&self->message);
                    deleteWindow(self);
                    McAccess_firstSlot(&self->card);
                    self->isActive = false;
                    self->state = MemoryCardMenu::CLOSED;
                } else {
                    TextMessage_remove(&self->message);
                    deleteWindow(self);
                    MenuPointer_show(&self->pointer, true);
                    self->isNewState = true;
                    self->state = MemoryCardMenu::BEGIN_ACCESS;
                    break;
                }
            } else {
                isRefused = true;
                SavePrompt *prompt;
#ifdef VERSION_SCPS_15096
                /* matching device: this version takes the address before the test. */
                if (self->purpose == MemoryCardMenu::SAVE_ONLY && (prompt = &self->prompt, IS_TO_SAVE(self))) {
#else
                if (self->purpose == MemoryCardMenu::SAVE_ONLY && IS_TO_SAVE(self)) {
                    prompt = &self->prompt;
#endif
                    deleteWindow(self);
                    SavePrompt_open(prompt, &self->pointer, &self->yesNo, SavePrompt::EXIT);
                    break;
                }
            }
        }
        if (isRefused) {
            sound_play(sounds::CANCEL_QUESTION);
            TextMessage_remove(&self->message);
            deleteWindow(self);
            if (self->purpose == MemoryCardMenu::CARD_CHECK) {
                /* no: the player wants to put a card in, so look again */
                TextMessage_remove(&self->warning);
                self->isNewState = true;
                MenuPointer_show(&self->pointer, false);
                self->state = MemoryCardMenu::OPENING;
                break;
            }
            bool saving = self->methods.method == MethodSelect::SAVE;
            show(self, saving ? "mc_save_select" : "mc_load_select");
            DataSelect_setEnabled(&self->slots, true);
            self->isNewState = false;
            TextMessage_setPaged(&self->message, false);
            MenuPointer_show(&self->pointer, true);
            self->state = MemoryCardMenu::CHOOSE_SLOT;
        }
        if (self->purpose != MemoryCardMenu::CARD_CHECK && card.cardType != CARD_PS2 &&
            asked(self) != SavePrompt::EXIT) {
            TextMessage_remove(&self->message);
            deleteWindow(self);
            DataSelect_setEnabled(&self->slots, false);
            hideContents(self);
            MenuPointer_show(&self->pointer, false);
            stopSlots(self->slots);
            self->nextText = "mc_lost_card";
            self->isNewState = true;
            self->state = MemoryCardMenu::FAILED;
        }
        SavePrompt_update(&self->prompt);
        break;
    }

    case MemoryCardMenu::BEGIN_ACCESS:
        if (card.cardType == CARD_UNKNOWN)
            break;
        if (card.cardType == CARD_PS2) {
            bool saving = self->methods.method == MethodSelect::SAVE;
            s32 slot = self->slots.slot;
            sound_play(sounds::OK_QUESTION);
            if (card.isFormatted) {
                if (saving) {
                    if (!self->card.isGameOnCard && card.freeSpace < SAVE_KB_NEEDED) {
#ifndef VERSION_SCPS_15096
                        MenuPointer_show(&self->pointer, false);
#endif
                        self->state = MemoryCardMenu::FAILED;
                        self->nextText = "mc_nospace";
                        break;
                    }
                    show(self, "mc_save_wait");
                    beginSaving(self, slot);
                } else {
                    show(self, "mc_load_wait");
                    self->card.slot = slot;
                    self->card.operation = McAccess::LOAD;
                    self->card.step = McAccess::LOADED;
                }
                self->card.error = 0;
                MenuPointer_show(&self->pointer, false);
                self->state = MemoryCardMenu::ACCESS;
            } else if (saving) {
                self->isNewState = true;
                self->state = MemoryCardMenu::QUESTION;
                ask(self, SavePrompt::FORMAT);
            }
        } else {
            self->state = MemoryCardMenu::FAILED;
            self->nextText = "mc_lost_card";
        }
        break;

    case MemoryCardMenu::FORMATTING:
        if (self->isNewState) {
            if (MemoryCard_format(&card))
                self->isNewState = false;
        } else if (card.done) {
            if (card.result < 0) {
                self->state = MemoryCardMenu::FAILED;
                self->nextText = "mc_format_failed";
            } else {
                show(self, "mc_save_wait");
                beginSaving(self, self->slots.slot);
                self->card.error = 0;
                self->isNewState = true;
                MenuPointer_show(&self->pointer, false);
                self->state = MemoryCardMenu::ACCESS;
            }
        }
        break;

    case MemoryCardMenu::FAILED: {
        showNextText(self);
        s32 handle = self->message.handle;
        TextMessage &message = self->message;
        if (isRead(handle)) {
            sound_play(sounds::OK_FAILED);
            TextMessage_setPaged(&message, false);
#ifndef VERSION_SCPS_15096
            MenuPointer_show(&self->pointer, true);
            MethodSelect_setEnabled(&self->methods, true);
#endif
            self->state = MemoryCardMenu::CHOOSE_METHOD;
        }
        break;
    }

    case MemoryCardMenu::GAME_LOADED: {
        /* The state of the game is not touched here: the next scene switch takes the copy and applies it. */
        showNextText(self);
        if (isRead(self->message.handle)) {
            McAccess *access = &self->card;
            StatusMarshaler *game = (StatusMarshaler *)_Znwj(8);
            s32 size = chosenSave(access)->size;
            StatusMarshaler_construct(game, chosenSave(access)->data, size);
            ((LoadedGame *)&memoryCard_loadedGame)->game = game;
            if (self->card.endsStage)
                stageCommand_restartGame();
            self->isActive = false;
            self->state = MemoryCardMenu::CLOSED;
        }
        break;
    }

    case MemoryCardMenu::GAME_SAVED: {
        showNextText(self);
        s32 handle = self->message.handle;
        TextMessage &message = self->message;
        if (isRead(handle)) {
            sound_play(sounds::OK_SAVED);
            TextMessage_setPaged(&message, false);
            TextMessage_remove(&message);
            hideContents(self);
            bool closes = false;
            if (self->purpose != MemoryCardMenu::SAVE_ONLY && self->slots.percent >= 100) {
                self->isNewState = true;
                self->state = MemoryCardMenu::COMPLETE;
            } else {
                closes = true;
            }
            if (closes) {
                self->isActive = false;
                self->state = MemoryCardMenu::CLOSED;
            }
        }
        break;
    }

#ifndef VERSION_SCPS_15096
    case MemoryCardMenu::OTHER_MODE: {
        if (self->nextText) {
            show(self, self->nextText);
            TextMessage_setPaged(&self->message, true);
            MenuPointer_show(&self->pointer, false);
            DataSelect_setEnabled(&self->slots, false);
            self->nextText = 0;
        }
        s32 handle = self->message.handle;
        TextMessage &message = self->message;
        if (isRead(handle)) {
            sound_play(sounds::OK_OTHER_MODE);
            TextMessage_setPaged(&message, false);
            MenuPointer_show(&self->pointer, true);
            self->state = MemoryCardMenu::QUESTION;
            self->isNewState = true;
            ask(self, gameProgress_isSurvival() ? SavePrompt::OVERWRITE_MAIN : SavePrompt::OVERWRITE_SURVIVAL);
        }
        break;
    }
#endif

    case MemoryCardMenu::COMPLETE:
        if (self->isNewState) {
            screenFade_fromBlack(0.5f);
            sound_play(sounds::COMPLETE);
            self->hasSpoken = false;
            self->isNewState = false;
            self->seconds = 1.0f;
        }
        drawTextureByName(COMPLETE_PICTURE, 0x7000, 0x7200, 0x80808080, -1, 14, 0);
        self->seconds -= game_pictureTime;
        if (self->seconds < 0.0f)
            self->seconds = 0.0f;
        if (self->seconds < 0.5f && !self->hasSpoken) {
            if (!playerStatus.character)
                sound_play(sounds::COMPLETE_BOY);
            else
                sound_play(sounds::COMPLETE_GIRL);
            self->hasSpoken = true;
        }
        if (MenuKeys_get(pad, 0) == MENU_ACCEPT && self->seconds == 0.0f) {
            sound_play(sounds::OK_COMPLETE);
            self->isActive = false;
            self->state = MemoryCardMenu::CLOSED;
        }
        break;

    case MemoryCardMenu::CLOSED:
        return;
    }
    NamedLayout_advance(&self->base);
    NamedLayout_advance(&self->main);
    NamedLayout_advance(&self->survival);
    NamedLayout_advance(&self->window);
    NamedLayout_advance(&self->help);
    NamedLayout_advance(&self->yesNo);
    NamedLayout_advance(&self->returnSave);
    MenuPointer_draw(&self->pointer);
}

/* ---- Reading and writing the card ------------------------------------------------------------------------------------ */

/* Brings back the state that the game had when the menu was opened. */
static inline void restoreGame(McAccess *self)
{
    GZDeflator *state = self->gameState;
    s32 size = state->size;
    void *data = state->data;
    u8 *work = self->work;
    gzinf_unpack(data, size, work, SAVE_WORK_SIZE);
    s32 used = PlayerStatus_read(&playerStatus, self->work);
    Variables_clear(getGameValues());
    Variables_read(getGameValues(), self->work + used);
}

/*
 * Ends the work with the card: frees the memory and, if no game was loaded, brings back the state from before the menu, which
 * looking at the slots has overwritten. After saving or loading no cleared stage is unsaved.
 */
void McAccess_close(McAccess *self)
{
    if (self->files) {
        for (s32 i = 0; i < SAVE_SLOTS; i++)
            MemoryManager_free(self->slots[i].save);
        if (!*self->loaded)
            restoreGame(self);
        if (*self->loaded || *self->saved) {
            NamedValues *values = getGameValues();
            simd::Octaword name = UNSAVED_CLEARS.name;
            Variables_setNumber(values, name, 0);
        }
        MemoryManager_free(self->work);
        GZDeflator *state = self->gameState;
        if (state) {
            GZDeflator_destruct(state);
            _ZdlPv(state);
        }
        MemoryManager_free(self->files);
        self->files = 0;
    }
}

/* Tells the owner of the menu that a game was loaded or saved. */
static inline void finish(McAccess *self, bool *flag)
{
    s32 slot = self->slot;
    *flag = true;
    /* matching device: the slot is noted after the flag. */
    asm("");
    memoryCard_lastSlot = slot;
}

static inline void fail(McAccess *self, s32 error)
{
    self->error = error;
    self->step = McAccess::IDLE;
}


static inline void failIfBusy(McAccess *self)
{
    self->step = McAccess::IDLE;
    self->error = McAccess::BAD_REQUEST;
}

/*
 * Goes on with the present operation as soon as the library has finished the last request. Called in every frame while the menu
 * is in the state ACCESS.
 *
 *   reading   LIST_FILES, CHECK_FILES, TRANSFER, CHECK_SAVES
 *   saving    LIST_FILES, CHECK_FILES, WRITE_ICON (makes the folder first, if it is missing), TRANSFER, WRITE_ICON_SYS, SAVED
 *   loading   LOADED
 *
 * An error ends every operation and stays in `error`.
 */
void McAccess_update(McAccess *self)
{
    CardJob *job = cardJob();
    if (!job->done)
        return;

    char name[128];
    switch (self->step) {
    case McAccess::IDLE:
        break;
    case McAccess::LIST_FILES:
        if (MemoryCard_list(job, "*", 0, MAX_CARD_FILES, self->files))
            self->step = McAccess::CHECK_FILES;
        break;
    case McAccess::CHECK_FILES: {
        s32 count = job->result;
        if (count == CARD_NOT_FOUND) {
            if (self->operation != McAccess::SAVE) {
                self->error = count;
                self->fileCount = 0;
                self->isGameOnCard = false;
                self->step = McAccess::IDLE;
            } else if (MemoryCard_makeFolder(job, "")) {
                McAccess_markMissing(self);
                self->step = McAccess::WRITE_ICON;
            }
        } else if (count < 0) {
#ifdef VERSION_SCPS_15096
            fail(self, count);
#else
            if (count == CARD_NOT_EMPTY && self->operation == McAccess::SAVE)
                MemoryCard_remove(job, "");
            else
                fail(self, count);
#endif
        } else if (self->operation == McAccess::SAVE) {
            self->step = self->hasIcon ? McAccess::TRANSFER : McAccess::WRITE_ICON;
        } else {
            self->hasIconSys = false;
            self->hasIcon = false;
            self->chosen = 0;
            snprintf(name, sizeof(name), GAME_SAVE_NAME, self->slot);
            for (s32 i = 0; i < count; i++) {
                /* matching device: the slots are reached from an address one slot behind the object. */
                u8 *base = (u8 *)self + sizeof(McAccess::Slot);
                CardFile *entry = &self->files[i];
                const char *file = entry->name;
                s32 differs = strncmp(GAME_SAVE_NAME, file, 13);
                /* matching device: keep the next argument in a0. */
                register char *wanted asm("$4") = name;
                if (!differs) {
                    s32 slot = entry->name[13] - '0';
                    if (!entry->name[14] && slot >= 0 && slot < SAVE_SLOTS && self->files[i].size == sizeof(SaveData)) {
                        union {
                            CardTime bytes;
                            u64 value;
                        } time;
                        time.bytes = self->files[i].modified;
                        /* matching device: the address of the time is made before the flag is stored. */
                        u64 *modified = (u64 *)(slot * sizeof(McAccess::Slot) + (u32)base);
                        u8 *present = (u8 *)(slot * sizeof(McAccess::Slot) + (u32)self);
                        asm("" : "+r"(present) : "r"(modified), "r"(wanted));
                        present[0x4C] = true;       /* slots[slot].isPresent */
                        modified[8] = time.value;   /* slots[slot].modified */
                    }
                }
                if (!strcmp(wanted, file))
                    self->chosen = &self->files[i];
                if (!strcmp("icon.sys", file) && self->files[i].size == self->iconSysSize)
                    self->hasIconSys = true;
                if (!strcmp("saru3.ico", file) && self->files[i].size == self->iconSize)
                    self->hasIcon = true;
            }
            McAccess_markMissing(self);
            u8 *isGameOnCard = &self->isGameOnCard;
            *isGameOnCard = self->hasIconSys && self->hasIcon;
            self->step = McAccess::TRANSFER;
        }
        break;
    }
    case McAccess::WRITE_ICON:
        if (job->result < 0)
            fail(self, job->result);
        else if (MemoryCard_write(job, "saru3.ico", self->icon, self->iconSize))
            self->step = McAccess::TRANSFER;
        else
            failIfBusy(self);
        break;
    case McAccess::TRANSFER:
        if (job->result < 0) {
            fail(self, job->result);
        } else if (self->operation == McAccess::SAVE) {
            /* first the slots that are missing or damaged, then the chosen one with the state of the game */
            u8 started = false;
            for (s32 i = 0; i < SAVE_SLOTS; i++) {
                if (SLOT(i, isDirty)) {
                    snprintf(name, sizeof(name), GAME_SAVE_NAME, i);
                    if (MemoryCard_write(job, name, SLOT(i, save), sizeof(SaveData))) {
                        SLOT(i, isDirty) = false;
                        started = true;
                    } else {
                        failIfBusy(self);
                    }
                    break;
                }
            }
            if (!started) {
                snprintf(name, sizeof(name), GAME_SAVE_NAME, self->slot);
                SaveData *save = (SaveData *)self->work;
                s32 size = self->gameState->size;
                void *data = self->gameState->data;
                SaveData_fill(save, data, size);
                if (MemoryCard_write(job, name, save, sizeof(SaveData))) {
                    *self->slots[self->slot].save = *save;
                    self->step = self->hasIconSys ? McAccess::SAVED : McAccess::WRITE_ICON_SYS;
                } else {
                    failIfBusy(self);
                }
            }
        } else if ((u32)self->operation < McAccess::SAVE) {
            u8 started = false;
            for (s32 i = 0; i < SAVE_SLOTS; i++) {
                if (SLOT(i, isPresent) && !SLOT(i, isRead)) {
                    snprintf(name, sizeof(name), GAME_SAVE_NAME, i);
                    if (MemoryCard_read(job, name, SLOT(i, save), sizeof(SaveData))) {
                        SLOT(i, isRead) = true;
                        started = true;
                    } else {
                        failIfBusy(self);
                    }
                    break;
                }
            }
            if (!started)
                self->step = McAccess::CHECK_SAVES;
        }
        break;
    case McAccess::WRITE_ICON_SYS:
        if (job->result < 0)
            fail(self, job->result);
        else if (MemoryCard_write(job, "icon.sys", self->iconSys, self->iconSysSize))
            self->step = McAccess::SAVED;
        else
            failIfBusy(self);
        break;
    case McAccess::LOADED:
        finish(self, self->loaded);
        self->step = McAccess::IDLE;
        break;
    case McAccess::SAVED:
        if (job->result < 0) {
            fail(self, job->result);
        } else {
            finish(self, self->saved);
            self->step = McAccess::IDLE;
        }
        break;
    case McAccess::CHECK_SAVES:
        for (s32 i = 0; i < SAVE_SLOTS; i++) {
            SaveData *save = SLOT(i, save);
            if (crc32(&save->magic, sizeof(SaveData) - sizeof(save->checksum)) != save->checksum) {
                SLOT(i, isDirty) = true;
                SaveData_fill(SLOT(i, save), 0, 0);
            }
        }
        self->step = McAccess::IDLE;
        break;
    }
}

static inline void clearSlots(McAccess *self)
{
    for (s32 i = 0; i < SAVE_SLOTS; i++) {
        SLOT(i, isPresent) = false;
        SLOT(i, isRead) = false;
        SLOT(i, isDirty) = false;
        SaveData_fill(SLOT(i, save), 0, 0);
    }
    self->error = 0;
}

/* Starts to read all slots at the start of the game. */
void McAccess_readAtStart(McAccess *self)
{
    clearSlots(self);
    self->operation = McAccess::READ_AT_START;
    self->step = McAccess::LIST_FILES;
}

/* Starts to read all slots after the player chose to save or to load. */
void McAccess_readForMenu(McAccess *self)
{
    clearSlots(self);
    self->hasIconSys = false;
    self->hasIcon = false;
    self->isGameOnCard = false;
    self->operation = McAccess::READ;
    self->step = McAccess::LIST_FILES;
}

/* At the start of the game: loads one slot after the other and notes what each of them unlocks. */
void McAccess_applyUnlocks(McAccess *self)
{
    for (s32 i = 0; i < SAVE_SLOTS; i++) {
        if (McAccess_decodeData(self, i))
            memoryCard_unlockModes(self);
    }
}

/* The slot that is chosen at first: the one that was used last or, after the start of the game, the newest one. */
s32 McAccess_firstSlot(McAccess *self)
{
    if (!self->isGameOnCard)
        return 0;
    if (memoryCard_lastSlot < 0) {
        u64 newest = 0;
        s32 best = 0;
        for (s32 i = 0; i < SAVE_SLOTS; i++) {
            McAccess::Slot *slots = self->slots;
            u64 modified = slots[i].modified;
            if (newest < modified) {
                newest = modified;
                best = i;
            }
        }
        memoryCard_lastSlot = best;
    }
    return memoryCard_lastSlot;
}

/* ---- The question with yes and no ------------------------------------------------------------------------------------ */

static inline void moveWindow(YesNoWindow *const &window, f32 x, f32 y)
{
    YesNoWindow_move(window, x, y);
}

/* Asks a question. The pointer begins at "no". */
void SavePrompt_open(SavePrompt *self, Pointer *pointer, NamedLayout *layout, s32 question)
{
    self->pointer = pointer;
    self->layout = layout;
    self->question = question;
    switch (question) {
    case SavePrompt::PLAY:
        TextMessage_showKey(self->message, MESSAGES, "mc_play_confirm");
        break;
    case SavePrompt::FORMAT:
        TextMessage_showKey(self->message, MESSAGES, "mc_format_confirm");
        break;
    case SavePrompt::SAVE:
        TextMessage_showKey(self->message, MESSAGES, "mc_save_confirm");
        break;
    case SavePrompt::OVERWRITE:
        TextMessage_showKey(self->message, MESSAGES, "mc_overwrite_confirm");
        break;
#ifndef VERSION_SCPS_15096
    case SavePrompt::OVERWRITE_MAIN:
        TextMessage_showKey(self->message, MESSAGES, "mc_overwrite_confirm_s");
        break;
    case SavePrompt::OVERWRITE_SURVIVAL:
        TextMessage_showKey(self->message, MESSAGES, "mc_overwrite_confirm_m");
        break;
#endif
    case SavePrompt::LOAD:
        TextMessage_showKey(self->message, MESSAGES, "mc_load_confirm");
        break;
    case SavePrompt::EXIT:
        TextMessage_showKey(self->message, MESSAGES, "mc_exit_confirm");
        break;
    }
    TextMessage_setPaged(self->message, false);
    self->question = question;
    self->isYes = false;
    pointAt(self->pointer, self->layout, "no1", 0.0f);
    YesNoWindow *window = (YesNoWindow *)_Znwj(4);
    YesNoWindow_construct(window, 0, 0, 5, 0, 0);
    self->window = window;
    moveWindow(window, 0.0f, 0.03f);
}

/* Left is "yes", right is "no". */
void SavePrompt_update(SavePrompt *self)
{
    if (self->window)
        YesNoWindow_update(self->window);
    if (MenuKeys_get(menuKeys, 0) == MENU_LEFT) {
        if (!self->isYes)
            self->isYes = true;
    } else if (MenuKeys_get(menuKeys, 0) == MENU_RIGHT) {
        if (self->isYes)
            self->isYes = false;
    }
    pointAt(self->pointer, self->layout, self->isYes ? "yes1" : "no1", 0.0f);
}

/* ---- The six slots --------------------------------------------------------------------------------------------------- */

/* The local variables of updatePlayInfo: what the player has done, and copies of names. */
struct PlayInfo {
    GameProgress progress;
    simd::Octaword a, b, c, d;
};

static inline bool same(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

static inline bool empty(const simd::Octaword &name)
{
    return emptyName(name.lo) && emptyName(name.hi);
}

/* matching device: the frame is read one word in front of the text. */
static inline const StageFrame *stageFrame(s32 i)
{
    u8 *text = (u8 *)&memoryCard_loadedGame + 8 + i * sizeof(StageFrame);
    return (const StageFrame *)(text - 4);
}

/*
 * Shows what is in the chosen slot: the name of the player and, with two pictures of its own for each mode, the time played and
 * the picture of the present stage; for the main game also percent, monkeys, lives, chips and the jacket of the character.
 * To find that out it loads the saved game into the running one, and brings the state from before the menu back at the end.
 */
void DataSelect_updatePlayInfo(DataSelect *self)
{
    using namespace play_info;
    PlayInfo info;
    SaveData *save = self->card->slots[self->slot].save;
    s32 packedSize;
    u8 *packed;
    if (!save->valid()) {
        packedSize = 0;
        packed = 0;
    } else {
        packedSize = save->size;
        packed = save->data;
    }
    if (!packed) {
        self->base->hiddenParts = 0;
        NamedLayout_hidePart(self->base, "face");
        self->main->isShown = false;
        self->survival->isShown = false;
        TextMessage_showKey(&self->playerName, MESSAGES, "mc_nodata");
        return;
    }
    s32 size = gzinf_getUnpackedSize(packed);
    u8 *state = (u8 *)MemoryManager_allocate(size, "mc temp", "void <unnamed>::DataSelect::updatePlayInfo()");
    gzinf_unpack(packed, packedSize, state, size);
    s32 used = PlayerStatus_read(&playerStatus, state);
    Variables_clear(getGameValues());
    Variables_read(getGameValues(), state + used);
    GameProgress_construct(&info.progress);

    NamedLayout_showPart(self->base, "face");
    f32 character = !playerStatus.character ? 0.0f : 1.0f;
    NamedLayout_setPicture(self->base, "face", character);
    simd::Octaword *key = &info.b;
    simd::Octaword *name = &info.a;
    NamedValues *values = getGameValues();
    key->hi = PLAYER_NAME.name.hi;
    key->lo = PLAYER_NAME.name.lo;
    Variables_getText(name, values, *key);
    TextMessage_showText(&self->playerName, info.a);
    NamedLayout_setColorsLike(self->base, "w", 1.0f, 1.0f, 1.0f);

    /* the time played, from 0:01 to 99:59 */
    values = getGameValues();
    info.b = PLAY_TIME.name;
    s32 time = (s32)(Variables_getNumber(values, info.b) / (game_pictureRate * 60.0f));
    if (time == 0)
        ++time;
    if (time >= 100 * 60)
        time = 100 * 60 - 1;
    s32 hours = time / 60;
    s32 minutes = time % 60;
    s32 minuteTens = minutes / 10;
    s32 hourTens = hours / 10;
    s32 hourOnes = hours % 10;
    s32 minuteOnes = minutes % 10;

    values = getGameValues();
    info.a = STAGE_PROGRESS.name;
    Variables_getText(&info.b, values, info.a);
    info.a = SURVIVAL.name;
    if (same(info.b, info.a)) {
#ifndef VERSION_SCPS_15096
        /* matching device: a constant of its own for the mode. */
        register bool on asm("t7") = true;
        asm("" : "+r"(on));
        self->isSurvival = on;
#endif
        self->main->isShown = false;
        self->survival->isShown = true;
        NamedLayout_setPicture(self->survival, "timenum0", hourTens);
        NamedLayout_setPicture(self->survival, "timenum1", hourOnes);
        NamedLayout_setPicture(self->survival, "timenum2", minuteTens);
        NamedLayout_setPicture(self->survival, "timenum3", minuteOnes);
        simd::Octaword *stageKey = &info.d;
        simd::Octaword *stage = &info.c;
        values = getGameValues();
        *stageKey = SURVIVAL_PROGRESS.name;
        Variables_getText(stage, values, *stageKey);
        if (empty(info.c)) {
            Octaword_fromText(&info.d, "all_clear");
            info.c = info.d;
        }
        for (s32 i = 0; i < 32; i++) {
            const StageFrame *frame = stageFrame(i);
            if (!strcmp(frame->stage, (char *)&info.c)) {
                NamedLayout_setPicture(self->survival, "stageName", frame->frame);
                break;
            }
        }
        self->percent = 0;
    } else {
#ifndef VERSION_SCPS_15096
        self->isSurvival = false;
#endif
        info.d = LAST_BOSS.name;
        if (stage_countCaughtMonkeys(info.d, 0)) {
            Octaword_fromText(&info.c, "all_clear");
            info.b = info.c;
        }
        self->main->isShown = true;
        self->survival->isShown = false;
        for (s32 i = 0; i < 32; i++) {
            const StageFrame *frame = stageFrame(i);
            if (!strcmp(frame->stage, (char *)&info.b)) {
                NamedLayout_setPicture(self->main, "stageName", frame->frame);
                break;
            }
        }
        NamedLayout_setPicture(self->main, "timenum0", hourTens);
        NamedLayout_setPicture(self->main, "timenum1", hourOnes);
        NamedLayout_setPicture(self->main, "timenum2", minuteTens);
        NamedLayout_setPicture(self->main, "timenum3", minuteOnes);
        self->percent = info.progress.percent;
        dataSelect_showNumber(self, self->main, "per%03d", 3, info.progress.percent);
        dataSelect_showNumber(self, self->main, "sarunum%03d", 3, info.progress.monkeys);
        s32 lives = playerStatus.lives;
        dataSelect_showNumber(self, self->main, "lifenum%03d", 3, lives);
        dataSelect_showNumber(self, self->main, "chipnum%04d", 4, playerStatus.chips);
        NamedLayout_setPicture(self->main, "jacket", !playerStatus.character ? 0.0f : 1.0f);
    }
    MemoryManager_free(state);
    restoreGame(self->card);
}

/* The slots stay where the animation of the layout has them; only the picture of the chosen one moves. */
void DataSelect_animateSlots(DataSelect *self)
{
    if (self->isOpen) {
        for (s32 i = 0; i < SAVE_SLOTS; i++) {
            if (i == self->slot)
                NamedLayout_releasePart(self->base, slotPart(i));
            else
                NamedLayout_holdPart(self->base, slotPart(i));
        }
    }
}

/* The parts "w...", "smallWin...", "face" and those of the methods are not animated with the slots. */
static inline void keepOtherParts(DataSelect *self)
{
    self->base->trackByPart |= 4 | 8;
    NamedLayout_holdPartsLike(self->base, "w");
    NamedLayout_holdPartsLike(self->base, "smallWin");
    NamedLayout_holdPart(self->base, "face");
    NamedLayout_holdPart(self->base, "ret");
    NamedLayout_holdPart(self->base, "save");
    NamedLayout_holdPart(self->base, "load");
}

/* Left and right choose the slot. The pointer glides there, and the layout shows what is in it. */
void DataSelect_update(DataSelect *self)
{
    keepOtherParts(self);
    MenuPad *pad = menuKeys;
    s32 before = self->slot;
    if (MenuKeys_get(pad, 0) == MENU_LEFT) {
        if (--self->slot < 0)
            self->slot = 0;
    } else if (MenuKeys_get(pad, 0) == MENU_RIGHT) {
        if (++self->slot >= SAVE_SLOTS)
            self->slot = SAVE_SLOTS - 1;
    }
    if (before != self->slot) {
        sound_play(SOUND_MOVE_SLOT);
        DataSelect_updatePlayInfo(self);
        self->base->isPlaying = 1;
        self->base->time = -1.0f;
        for (s32 i = 0; i < SAVE_SLOTS; i++)
            NamedLayout_releasePart(self->base, slotPart(i));
    }
    pointAt(self->pointer, self->base, slotPart(self->slot), 0.2f);
}

/* Shows the slots bright and starts their animation, or dimmed while there is nothing to choose. */
void DataSelect_setEnabled(DataSelect *self, s32 enabled)
{
    if ((u8)enabled) {
        for (s32 i = 0; i < SAVE_SLOTS; i++)
            NamedLayout_setColor(self->base, slotPart(i), 1.0f, 1.0f, 1.0f);
        for (s32 i = 0; i < SAVE_SLOTS; i++)
            NamedLayout_releasePart(self->base, slotPart(i));
        self->base->isPlaying = 1;
        self->base->time = -1.0f;
    } else {
        for (s32 i = 0; i < SAVE_SLOTS; i++)
            NamedLayout_setColor(self->base, slotPart(i), 0.5f, 0.5f, 0.5f);
    }
}

/* ---- Return, save or load -------------------------------------------------------------------------------------------- */

/* Shows the three pictures bright, with the text for the choice, or dimmed. What is not allowed stays dimmed. */
void MethodSelect_setEnabled(MethodSelect *self, u8 enabled)
{
    if (enabled) {
        for (s32 i = 0; i < MethodSelect::METHODS; i++)
            NamedLayout_setColor(self->layout, methodPart(i), 1.0f, 1.0f, 1.0f);
        self->frame = 0.0f;
        MethodSelect_refresh(self, true);
    } else {
        for (s32 i = 0; i < MethodSelect::METHODS; i++)
            NamedLayout_setColor(self->layout, methodPart(i), 0.5f, 0.5f, 0.5f);
    }
    if (!self->canReturn)
        NamedLayout_setColor(self->layout, "ret", 0.5f, 0.5f, 0.5f);
    if (!self->canSave)
        NamedLayout_setColor(self->layout, "save", 0.5f, 0.5f, 0.5f);
    if (!self->canLoad)
        NamedLayout_setColor(self->layout, "load", 0.5f, 0.5f, 0.5f);
}

/* Every frame: the picture of the choice grows for 10 frames, the others have their first size. For a new choice: its text. */
void MethodSelect_refresh(MethodSelect *self, u8 isNew)
{
    self->frame += 1.0f;
    if (self->frame > 10.0f)
        self->frame = 10.0f;

    switch (self->method) {
    case MethodSelect::RETURN:
        if (isNew) {
            TextMessage_showKey(self->message, MESSAGES, "mc_method_return");
        } else {
            NamedLayout_setScaleTime(self->layout, memoryCard_methodMotions[0], self->frame);
            NamedLayout_setScaleTime(self->layout, memoryCard_methodMotions[1], 0.0f);
            NamedLayout_setScaleTime(self->layout, memoryCard_methodMotions[2], 0.0f);
        }
        break;
    case MethodSelect::SAVE:
        if (isNew) {
            TextMessage_showKey(self->message, MESSAGES, "mc_method_save");
        } else {
            NamedLayout_setScaleTime(self->layout, memoryCard_methodMotions[0], 0.0f);
            NamedLayout_setScaleTime(self->layout, memoryCard_methodMotions[1], self->frame);
            NamedLayout_setScaleTime(self->layout, memoryCard_methodMotions[2], 0.0f);
        }
        break;
    case MethodSelect::LOAD:
        if (isNew) {
            TextMessage_showKey(self->message, MESSAGES, "mc_method_load");
        } else {
            NamedLayout_setScaleTime(self->layout, memoryCard_methodMotions[0], 0.0f);
            NamedLayout_setScaleTime(self->layout, memoryCard_methodMotions[1], 0.0f);
            NamedLayout_setScaleTime(self->layout, memoryCard_methodMotions[2], self->frame);
        }
        break;
    }
}

/* Left and right choose what to do; what is not allowed is skipped. */
void MethodSelect_update(MethodSelect *self)
{
    MenuPad *pad = menuKeys;
    s32 before = self->method;
    if (MenuKeys_get(pad, 0) == MENU_LEFT) {
        s32 next = self->method - 1;
        if (next >= 0)
            self->method = next;
        if (!self->canReturn && self->method == MethodSelect::RETURN)
            self->method = MethodSelect::SAVE;
        if (!self->canSave && self->method == MethodSelect::SAVE)
            self->method = MethodSelect::RETURN;
    } else if (MenuKeys_get(pad, 0) == MENU_RIGHT) {
        s32 next = self->method + 1;
        if (next < MethodSelect::METHODS)
            self->method = next;
        if (!self->canSave && self->method == MethodSelect::SAVE)
            self->method = MethodSelect::LOAD;
        if (!self->canLoad && self->method == MethodSelect::LOAD)
            self->method = MethodSelect::SAVE;
    }
    if (before != self->method) {
        sound_play(SOUND_MOVE_METHOD);
        self->frame = 0;
        MethodSelect_refresh(self, true);
    }
    pointAt(self->pointer, self->layout, methodPart(self->method), 0.2f);
}

/* ---- The menu: opening ----------------------------------------------------------------------------------------------- */

static inline s128 pair(f32 x, f32 y)
{
    return m2c_ee_ppacw_bits(y, x);
}

/* A text at a place in pixels, and with letters of a size. matching device: macros, so that the fields are reached from the
 * object that contains the text. */
#define PLACE_MESSAGE(text, position)                                 \
    {                                                                 \
        (text).place = position;                                      \
        if (SHandle_isAlive((text).handle) & 0xFF)                      \
            PLACE_LABEL(SHandle_h2p((text).handle), position);      \
    }
#define SCALE_MESSAGE(text, scale)                                    \
    {                                                                 \
        (text).size = scale;                                          \
        if (SHandle_isAlive((text).handle) & 0xFF)                      \
            TextLabel_setScale(SHandle_h2p((text).handle), scale);       \
    }

/*
 * The first frame of the menu: hides the displays of the stage, loads the pictures and texts, prepares the card and chooses its
 * folder. CARD_CHECK has only the window with the question.
 */
void MemoryCardMenu_open(MemoryCardMenu *self)
{
    if (self->isOpen)
        return;
    Archive archive;
    self->unknown_1C = 0;
    self->isNewState = true;
    self->state = MemoryCardMenu::OPENING;
    if (self->purpose == MemoryCardMenu::IN_STAGE) {
        if (D_006A3318)
            StatusEnergy_fadeTo(D_006A3318, 0.0f, 0.03f);
        if (gadgetButtons_instance)
            GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 0.03f);
    }
    stageFiles_endPreload();
    FileManager **files = fileReader();
    PackageReader_construct(&archive, FileReader_load(files, "/etc/memorycard/ui.pck.sz", FileReader_getDefaultAllocator(files), 0));
    PackageReader_addResources(&archive);
    PackageReader_destruct(&archive);
    if (spriteLayers_exists(1)) {
        self->ownsLayer = false;
    } else {
        spriteLayers_create(1, 0x40, 0x40);
        self->ownsLayer = true;
    }
    spriteLayers_create(LAYER_MENU, 0x40, 0x40);
    TextMessage *message = &self->message;
    spriteLayers_create(LAYER_CARD, 0x40, 0x40);

    s128 place = m2c_ee_vec4_bits(48.0f, 290.0f, 1.0f, 1.0f);
    PLACE_MESSAGE(self->message, place)
    s128 size = m2c_ee_vec4_bits(0.75f, 0.75f, 1.0f, 1.0f);
    SCALE_MESSAGE(self->message, size)
    TextMessage_setStyle(message, "memorycard");
    self->message.stays = false;
    if (SHandle_isAlive(self->message.handle) & 0xFF)
        TextLabel_setStays(SHandle_h2p(self->message.handle), false);
    /* matching device: the value stays in t6 past the test. */
    register s32 on asm("t6") = true;
    self->message.showsNextPage = on;
    TextMessage *warning = &self->warning;
    TextMessage_setPaged(message, false);

    place = m2c_ee_vec4_bits(48.0f, 80.0f, 1.0f, 1.0f);
    PLACE_MESSAGE(self->warning, place)
    SCALE_MESSAGE(self->warning, size)
    TextMessage_setStyle(warning, "memorycard");
    TextMessage_setPaged(warning, false);

    if (self->purpose != MemoryCardMenu::CARD_CHECK) {
        NamedLayout *base = &self->base;
        NamedLayout_load(base, UI_FOLDER, "ui_memcard_base", LAYER_CARD);
        NamedLayout_load(&self->main, UI_FOLDER, "ui_memcard_main", LAYER_CARD);
        NamedLayout_load(&self->survival, UI_FOLDER, "ui_memcard_survival", LAYER_CARD);
        NamedLayout_load(&self->help, UI_FOLDER, "ui_memcard_help", LAYER_CARD);
        NamedLayout_load(&self->returnSave, UI_FOLDER, "ui_memcard_retsave", LAYER_CARD);
        NamedLayout_hidePart(base, "face");
    }
    NamedLayout_load(&self->window, UI_FOLDER, "ui_memcard_window", LAYER_CARD);
    NamedLayout_load(&self->yesNo, UI_FOLDER, "ui_memcard_yesno", LAYER_CARD);
    Pointer *pointer = &self->pointer;
#ifdef VERSION_SCPS_15096
    MenuPointer_load(pointer, LAYER_CARD);
#else
    MenuPointer_load(pointer, LAYER_CARD, "/static", "ui_static");
#endif
    MenuPointer_show(pointer, false);
    MethodSelect *methods = &self->methods;
    NamedLayout *base = &self->base;
    MenuPointer_fadeTo(pointer, 1.0f, 0.2f);
    MenuPointer_moveTo(pointer, 0.5f, 0.5f, 0.0f);
    NamedLayout_visitParts(&self->main);
    NamedLayout_visitParts(&self->survival);
    self->main.isShown = false;
    self->main.stillTracks |= 4;
    self->survival.stillTracks |= 4;
    self->survival.isShown = false;
    self->window.isPlaying = 1;
    self->help.isPlaying = 1;
    self->window.loops = false;
    self->help.loops = false;
    self->yesNo.isShown = false;
    self->returnSave.isShown = false;
    McAccess_initialize(&self->card);
    MethodSelect_open(methods, pointer, base, self->purpose != MemoryCardMenu::SAVE_ONLY,
                      self->purpose != MemoryCardMenu::LOAD_ONLY, self->purpose != MemoryCardMenu::SAVE_ONLY);
    DataSelect_open(&self->slots, &self->card, pointer, base, &self->main, &self->survival);
    MethodSelect_setEnabled(methods, false);
    DataSelect_setEnabled(&self->slots, false);
    hideContents(self);
    CardJob *job = cardJob();
    MemoryCard_setFolder(job, GAME_FOLDER_NAME);
    MemoryCard_forgetCard(cardJob());
    if (self->purpose != MemoryCardMenu::IN_STAGE)
        screenFade_fromBlack(0.5f);
    self->isOpen = true;
}

/* ---- Saved games ----------------------------------------------------------------------------------------------------- */

/* Fills in a saved game; without data it is an empty slot. Returns 0 if the data does not fit. */
s32 SaveData_fill(SaveData *save, const void *data, s32 size)
{
    save->magic = SAVE_MAGIC;
    memset(save->data, 0, sizeof(save->data));
    if (data != NULL) {
        if (size > (s32)sizeof(save->data))
            return 0;
        save->size = size;
        save->used = 1;
        memcpy(save->data, data, size);
    } else {
        save->used = 0;
        save->size = 0;
    }
    save->checksum = crc32(&save->magic, sizeof(SaveData) - sizeof(save->checksum));
    return 1;
}

/* Marks the slots that are not on the card: there is nothing to read, and the next save writes them. */
void McAccess_markMissing(McAccess *self)
{
    for (s32 i = 0; i < SAVE_SLOTS; i++) {
        if (!SLOT(i, isPresent))
            SLOT(i, isDirty) = SLOT(i, isRead) = true;
    }
}

static inline void enable(NamedValues *values, const simd::Octaword &name)
{
    /* matching device: the value is there before the name is copied. */
    register s32 on asm("a2") = 1;
    Variables_setNumber(values, name, on);
}

/* Is the survival mode done? Then no stage is left, or it is in its second round. */
static inline bool isSurvivalCleared(simd::Octaword &name, simd::Octaword &key, simd::Octaword &round)
{
    bool cleared = false;
    NamedValues *values = getGlobalValues();
    enable(values, name = unlocks::SHOW_SURVIVAL_AGAIN.name);
    NamedValues *saved = getGameValues();
    Variables_getText(&name, saved, key = unlocks::SURVIVAL_PROGRESS.name);
    if (empty(name) || (values = getGameValues(), Variables_getNumber(values, round = unlocks::SURVIVAL_ROUND.name)) > 0)
        cleared = true;
    return cleared;
}

/*
 * Notes what the game that was just loaded has unlocked for the title screen: the survival mode, after the last boss or in a game
 * of that mode, and that it was cleared.
 */
void memoryCard_unlockModes(McAccess *)
{
    using namespace unlocks;
    simd::Octaword progress, key, name, stage, round, flag;

    NamedValues *values = getGameValues();
    Variables_getText(&progress, values, key = STAGE_PROGRESS.name);
    if (stage_countCaughtMonkeys(key = LAST_BOSS.name, 0)) {
        NamedValues *flags = getGlobalValues();
        Variables_setNumber(flags, name = SHOW_SURVIVAL.name, 1);
    }
    if (same(progress, name = SURVIVAL.name)) {
        if (isSurvivalCleared(key, stage, round)) {
            NamedValues *flags = getGlobalValues();
            Variables_setNumber(flags, flag = SURVIVAL_CLEARED.name, 1);
        }
    }
}

/* Loads the game in a slot into the running game. Returns false for an empty slot. */
u8 McAccess_decodeData(McAccess *self, s32 slot)
{
    SaveData *save = self->slots[slot].save;
    const u8 *data;
    s32 size;
    if (!save->valid()) {
        size = 0;
        data = 0;
    } else {
        size = save->size;
        data = save->data;
    }
    if (!data)
        return false;

    s32 unpackedSize = gzinf_getUnpackedSize(data);
    u8 *unpacked = (u8 *)MemoryManager_allocate(unpackedSize, "mc temp", "bool <unnamed>::McAccess::decodeData(int)");
    gzinf_unpack(data, size, unpacked, unpackedSize);
    s32 used = PlayerStatus_read(&playerStatus, unpacked);
    Variables_clear(getGameValues());
    Variables_read(getGameValues(), unpacked + used);
    MemoryManager_free(unpacked);
    return true;
}

/* ---- Setting up the two choices -------------------------------------------------------------------------------------- */

/* Sets the choice of a slot up when the menu opens. The name of the player is written at 88, 128 with letters of 0.6. */
void DataSelect_open(DataSelect *self, McAccess *card, Pointer *pointer, NamedLayout *base, NamedLayout *main,
                     NamedLayout *survival)
{
    if (!self->isOpen) {
        self->card = card;
        self->pointer = pointer;
        self->base = base;
        self->main = main;
        self->survival = survival;
        self->slot = -1;
        TextMessage_setStyle(&self->playerName, "memorycard");
        /* matching device: both vectors share the pair (1, 1), which is made first. */
        s128 ones = m2c_ee_por(0, pair(1.0f, 1.0f));
        s128 place = m2c_ee_ppacw(ones, pair(88.0f, 128.0f));
        PLACE_MESSAGE(self->playerName, place)
        s128 size = m2c_ee_ppacw(ones, pair(0.6f, 0.6f));
        SCALE_MESSAGE(self->playerName, size)
        keepOtherParts(self);
        self->percent = 0;
        self->isOpen = true;
    }
}

/* Sets the choice of a method up when the menu opens: "return" if both saving and loading
 * are allowed, otherwise the one of the two that is allowed. */
void MethodSelect_open(MethodSelect *self, Pointer *pointer, NamedLayout *layout, s32 canReturn, u8 canSave, u8 canLoad)
{
    self->canReturn = canReturn;
    self->canSave = canSave;
    self->canLoad = canLoad;
    self->pointer = pointer;
    self->layout = layout;
    NamedLayout_visitParts(layout);
    layout->isPlaying = 1;
    layout->loops = false;
    if (canSave)
        self->method = !canLoad;
    else if (canLoad)
        self->method = MethodSelect::LOAD;
    MethodSelect_refresh(self, true);
    pointAt(self->pointer, self->layout, methodPart(self->method), 0.0f);
    MethodSelect_setEnabled(self, false);
    TextMessage_remove(self->message);
    self->frame = 0.0f;
    self->isOpen = true;
}

}

/* matching device: marks where the last text of this file ends; what follows it is only padding. */
extern const char END_OF_TEXTS[] = "";
