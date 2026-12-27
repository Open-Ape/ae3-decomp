#include "cinema_state.h"
#include "record_state.h"
#include "m2c_ee_packed.h"

/* Layout and phase names are provisional. */
typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern int D_0072DF8C;
extern char D_006C53B0[];
extern void WindowManager_construct(MenuManager *);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void *buttonHelp_getInstance(int);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern void *filmEffect_getInstance(int);
extern void FilmEffect_drawColor(void *, int, float, float, float, float);
extern void WindowManager_close(MenuManager *, int);
extern void *filmSave_getInstance(int);
extern void FilmSave_fail(void *);

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

extern s8 D_0072C798;
extern char D_00771530[];
extern void MemoryCard_construct(void *);
extern void MemoryCard_update(void *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void filmSave_checkCardAtEntry(void);
extern void filmSave_checkCardForList(void);
extern CinemaName D_006C5580, D_006C56B0, D_006C56E0;
extern u8 D_0072E290, D_0072E2A1, D_0072E2A2;

static inline void ensure_request(void) {
    if (!D_0072C798) {
        MemoryCard_construct(D_00771530);
        D_0072C798 = 1;
    }
}

static inline void setup(void) {
    ensure_request();
    MemoryCard_update(D_00771530);
}

/* The retail handlers keep a local copy of the 32-byte cinema name.
 * Passing the globals through an inline function instead keeps their addresses
 * live across calls, changing the saved registers and address loads. */
enum TextAction { CLOSE_THEN_RETURN, SETUP_AND_CHAIN, CHAIN_ONLY, RETURN_THEN_CLOSE };

#define UPDATE_TEXT(key, label, accepted, action, next) do { \
    MenuManager *m = manager(); \
    if (start(cinema())) { \
        CinemaName copy; \
        CinemaName *name = &copy; \
        *name = (key); \
        WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, label, name); \
        (accepted) = 0; \
    } \
    if (action == SETUP_AND_CHAIN) { \
        if (in_phase(cinema(), 0)) setup(); \
    } else { \
        cinema(); \
    } \
    if (in_phase(cinema(), 1) && ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) \
        (accepted) = 1; \
    if (in_phase(cinema(), 2)) \
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f); \
    if (in_phase(cinema(), 3) && (accepted)) { \
        if (action == SETUP_AND_CHAIN || action == CHAIN_ONLY) { \
            CinemaState_setNext(cinema(), next); \
        } else if (action == RETURN_THEN_CLOSE) { \
            FilmSave_fail(filmSave_getInstance(0)); \
            WindowManager_close(m, D_0072DF8C); \
        } else { \
            WindowManager_close(m, D_0072DF8C); \
            FilmSave_fail(filmSave_getInstance(0)); \
        } \
    } \
} while (0)

extern CinemaName D_006C5810;
extern char D_006C5700[];
extern u8 D_0072E79D;
extern CinemaName D_006C5890;
extern u8 D_0072E7A5;
extern CinemaName D_006C59C0;
extern char D_006C59E0[];
extern u8 D_0072EC99;
extern CinemaName D_006C5A00;
extern char D_006C55A0[];
extern u8 D_0072EC9A;
extern CinemaName D_006C5B30;
extern char D_006C5B50[];
extern u8 D_0072ECA5;
extern CinemaName D_006C5B70;
extern char D_006C5B90[];
extern u8 D_0072ECA6;
extern CinemaName D_006C5BB0;
extern char D_006C5BD0[];
extern u8 D_0072ECA7;
extern CinemaName D_006C5D00;
extern u8 D_0072F188;

/* Tells the player that the film cannot be loaded because the memory card is missing, unformatted or was changed. */
void filmSave_showLoadImpossible(void) {
    UPDATE_TEXT(D_006C5810, D_006C5700, D_0072E79D, CLOSE_THEN_RETURN, NULL);
}

/* Tells the player that reading the film from the memory card has failed. */
void filmSave_showLoadFailed(void) {
    UPDATE_TEXT(D_006C5890, D_006C5700, D_0072E7A5, CLOSE_THEN_RETURN, NULL);
}

/* Tells the player that the film cannot be saved because there is no memory card. */
void filmSave_showNoCardForSave(void) {
    UPDATE_TEXT(D_006C59C0, D_006C59E0, D_0072EC99, CLOSE_THEN_RETURN, NULL);
}

/* Tells the player that the memory card was changed or taken out before the film was saved, and gives up. */
void filmSave_showSaveInterrupted(void) {
    UPDATE_TEXT(D_006C5A00, D_006C55A0, D_0072EC9A, CLOSE_THEN_RETURN, NULL);
}

/* Tells the player that the memory card could not be formatted. */
void filmSave_showFormatFailed(void) {
    UPDATE_TEXT(D_006C5B30, D_006C5B50, D_0072ECA5, CLOSE_THEN_RETURN, NULL);
}

/* Tells the player that the memory card has not enough free space for another film. */
void filmSave_showNoSpace(void) {
    UPDATE_TEXT(D_006C5B70, D_006C5B90, D_0072ECA6, CLOSE_THEN_RETURN, NULL);
}

/* Tells the player that saving the film has failed. */
void filmSave_showSaveFailed(void) {
    UPDATE_TEXT(D_006C5BB0, D_006C5BD0, D_0072ECA7, CLOSE_THEN_RETURN, NULL);
}

/* Tells the player that the memory card was changed or taken out, waits for a button and then takes the step for
 * failure. */
void filmSave_showCardChanged(void) {
    UPDATE_TEXT(D_006C5D00, D_006C55A0, D_0072F188, CLOSE_THEN_RETURN, NULL);
}

/* Tells the player that the memory card was changed or taken out, and starts the check from the beginning after a
 * button. */
void filmSave_showEntryCheckInterrupted(void) {
    UPDATE_TEXT(D_006C5580, D_006C55A0, D_0072E290, SETUP_AND_CHAIN, filmSave_checkCardAtEntry);
}

/* Tells the player that the memory card was changed or taken out, and starts the list from the beginning after a button. */
void filmSave_showListInterrupted(void) {
    UPDATE_TEXT(D_006C56B0, D_006C55A0, D_0072E2A1, SETUP_AND_CHAIN, filmSave_checkCardForList);
}

/* Tells the player that reading the films has failed, and starts the list from the beginning after a button. */
void filmSave_showListReadFailed(void) {
    UPDATE_TEXT(D_006C56E0, D_006C5700, D_0072E2A2, SETUP_AND_CHAIN, filmSave_checkCardForList);
}

extern u8 D_00771540;
extern void filmSave_findSavedFilm(void);
extern void filmSave_checkListFolder(void);
extern void filmSave_checkSlotFolder(void);

static inline u8 ready(void) {
    ensure_request();
    return D_00771540;
}

static inline __attribute__((always_inline)) void wait_then_chain(void (*next)(void)) {
    start(cinema());
    if (in_phase(cinema(), 0))
        setup();
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && ready())
        CinemaState_setNext(cinema(), next);
}

/* Waits until the memory card is free again before the next of the 20 film folders is looked at. */
void filmSave_waitBeforeNextFind(void) {
    wait_then_chain(filmSave_findSavedFilm);
}

/* Waits until the memory card is free again before the next folder is looked at for the film list. */
void filmSave_waitBeforeNextFolder(void) {
    wait_then_chain(filmSave_checkListFolder);
}

/* Waits until the memory card is free again before the next of the 20 places is looked at. */
void filmSave_waitBeforeNextSlot(void) {
    wait_then_chain(filmSave_checkSlotFolder);
}

/* Callback names and field meanings are provisional. */
typedef void (*Callback)(void);
typedef struct {
    Callback first, second;
    u8 pad[13];
    u8 flag;
} Callbacks;

typedef struct { u8 pad[8]; int slot; s8 *record; } RecordOwner;
extern RecordOwner *D_006A5AAC;
extern char D_006C65B0[];
extern void FilmList_setCount(void *, int);
extern void FilmList_addReadyMadeFilms(void *);
extern void FilmSave_reset(void *);
extern void FilmSave_setTask(void *, int);
extern void FilmSave_start(void *);
extern void screenFade_fromBlack(float);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void studio_takeFilmList(void), studio_startWithNewFilm(void);
extern void theater_takeFilmList(void), theater_startWithNewFilm(void);
extern void saveMessages_onCardRead(void), saveMessages_onCardReadFailed(void);
extern void studio_takeLoadedFilm(void), studio_returnAfterFailure(void);
extern void studio_enter(void);

static inline void update_phase_two(void) {
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
}

#define INSTALL_CALLBACKS(a, b, mode) do { \
    ((Callbacks *)filmSave_getInstance(0))->first = a; \
    ((Callbacks *)filmSave_getInstance(0))->second = b; \
    FilmSave_setTask(filmSave_getInstance(0), mode); \
    FilmSave_start(filmSave_getInstance(0)); \
} while (0)

/* Collects the ready-made films and those that this player saved on the memory card for the list of the studio. */
void studio_listFilms(void) {
    if (start(cinema())) {
        FilmList_setCount(D_006A5AAC, 0);
        FilmList_addReadyMadeFilms(D_006A5AAC);
        FilmSave_reset(filmSave_getInstance(0));
        ((Callbacks *)filmSave_getInstance(0))->flag = 1;
        INSTALL_CALLBACKS(studio_takeFilmList, studio_startWithNewFilm, 2);
    }
    update_phase_two();
}

/* Collects the ready-made films and those of all players on the memory card for the list of the theater; also runs
 * again after each film. */
void theater_listFilms(void) {
    if (start(cinema())) {
        screenFade_fromBlack(0.1f);
        FilmList_setCount(D_006A5AAC, 0);
        FilmList_addReadyMadeFilms(D_006A5AAC);
        FilmSave_reset(filmSave_getInstance(0));
        ((Callbacks *)filmSave_getInstance(0))->flag = 0;
        INSTALL_CALLBACKS(theater_takeFilmList, theater_startWithNewFilm, 2);
    }
    update_phase_two();
}

/* Starts reading the films on the memory card, so that the player can choose a place for the new one. */
void saveMessages_readCard(void) {
    if (start(cinema())) {
        FilmList_setCount(D_006A5AAC, 0);
        FilmSave_reset(filmSave_getInstance(0));
        ((Callbacks *)filmSave_getInstance(0))->flag = 0;
        INSTALL_CALLBACKS(saveMessages_onCardRead, saveMessages_onCardReadFailed, 7);
    }
    update_phase_two();
}

/* Starts the message that the memory card was changed when a saved film was picked, instead of loading it. */
void studio_reportCardChanged(void) {
    if (start(cinema())) {
        FilmSave_reset(filmSave_getInstance(0));
        INSTALL_CALLBACKS(studio_takeLoadedFilm, studio_returnAfterFailure, 6);
        screenFade_fromBlack(0.2f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C65B0, 0, -1.0f);
    }
    update_phase_two();
}

/* Starts to load the picked film from the memory card. */
void studio_loadSavedFilm(void) {
    if (start(cinema())) {
        FilmSave_reset(filmSave_getInstance(0));
        INSTALL_CALLBACKS(studio_takeLoadedFilm, studio_returnAfterFailure, 3);
        screenFade_fromBlack(0.2f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C65B0, 0, -1.0f);
    }
    update_phase_two();
}

/* Runs when a film could not be loaded: starts the studio again from its beginning. */
void studio_returnAfterFailure(void) {
    if (start(cinema())) {
        filmSave_getInstance(1);
        CinemaState_setNext(cinema(), studio_enter);
    }
    update_phase_two();
}

extern void FilmList_resetFilm(void *, int);
extern s8 *FilmList_getCurrentFilm(void *);
extern void screenFade_toBlack(float);
extern int screenFade_isBusy(void);
extern void FilmSave_clearCardChanged(void *);
extern void studio_chooseFilm(void), theater_chooseFilm(void);
extern void theater_enter(void), studio_reportOutdatedFilm(void), studio_leaveFilmList(void);
extern void saveMessages_chooseSlot(void), saveMessages_close(void);

/* Runs when the films could not be listed: the list of the studio then holds nothing but a new film. */
void studio_startWithNewFilm(void) {
    if (start(cinema())) {
        FilmList_resetFilm(D_006A5AAC, 0);
        FilmList_setCount(D_006A5AAC, 1);
        screenFade_toBlack(0.0f);
        CinemaState_setNext(cinema(), studio_chooseFilm);
    }
    update_phase_two();
}

/* Runs when the films could not be listed: the list of the theater then holds nothing but an entry for a new, empty
 * film. */
void theater_startWithNewFilm(void) {
    if (start(cinema())) {
        FilmList_resetFilm(D_006A5AAC, 0);
        FilmList_setCount(D_006A5AAC, 1);
        screenFade_toBlack(0.1f);
        CinemaState_setNext(cinema(), theater_chooseFilm);
    }
    update_phase_two();
}

/* Runs when a film could not be loaded: starts the theater again from its beginning. */
void theater_returnAfterFailure(void) {
    if (start(cinema())) {
        filmSave_getInstance(1);
        CinemaState_setNext(cinema(), theater_enter);
        screenFade_toBlack(0.1f);
    }
    update_phase_two();
}

/* Runs after a film was loaded from the memory card: checks its format, takes over its set and goes on into the studio. */
void studio_takeLoadedFilm(void) {
    if (start(cinema())) {
        filmSave_getInstance(1);
        if (FilmList_getCurrentFilm(D_006A5AAC)[2] != 5) {
            CinemaState_setNext(cinema(), studio_reportOutdatedFilm);
        } else {
            s8 *src = FilmList_getCurrentFilm(D_006A5AAC);
            int value = src[0x70];
            D_006A5AAC->record[0x70] = value;
            CinemaState_setNext(cinema(), studio_leaveFilmList);
        }
    }
    update_phase_two();
}

/* Runs when the films on the memory card have been read: fades out and shows the list of places. */
void saveMessages_onCardRead(void) {
    if (start(cinema()))
        screenFade_toBlack(0.1f);
    update_phase_two();
    if (in_phase(cinema(), 3) && !screenFade_isBusy()) {
        CinemaState_setNext(cinema(), saveMessages_chooseSlot);
        FilmSave_clearCardChanged(filmSave_getInstance(0));
    }
}

/* Runs when the memory card could not be read: fades out and leaves the save screen. */
void saveMessages_onCardReadFailed(void) {
    if (start(cinema()))
        screenFade_toBlack(0.1f);
    update_phase_two();
    if (in_phase(cinema(), 3) && !screenFade_isBusy()) {
        filmSave_getInstance(1);
        CinemaState_setNext(cinema(), saveMessages_close);
    }
}

typedef struct CinemaChoice CinemaChoice;
extern void _ZdlPv(void *);
extern void WindowManager_setTextStays(MenuManager *, int, int);
extern void YesNoAnswers_construct(CinemaChoice *);
extern void YesNoAnswers_load(CinemaChoice *, int, int, int);
extern void YesNoAnswers_setOffset(CinemaChoice *, s128);
extern void YesNoAnswers_choose(CinemaChoice *, int, float);
extern char menuKeys[];
extern int MenuKeys_get(void *, int);
extern void sound_play(CinemaName *);
extern void YesNoAnswers_update(CinemaChoice *);
extern void YesNoAnswers_draw(CinemaChoice *);
extern int YesNoAnswers_isYes(CinemaChoice *);
extern void FilmSave_succeed(void *);
extern void YesNoAnswers_unload(CinemaChoice *);
extern void YesNoAnswers_destruct(CinemaChoice *);
extern void filmSave_askLeaveCinema(void);

/* The five names share one aligned stack slot. The explicit confirmation
 * copy keeps the flag store ahead of both quadword stores on EE GCC. */
#define OPEN_CHOICE(m, name, title, label, choice) do { \
    CinemaChoice *item; \
    CinemaName *key = &name; \
    *key = title; \
    WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, label, key); \
    WindowManager_setTextStays(m, D_0072DF8C, 1); \
    item = _Znwj(0x30); \
    YesNoAnswers_construct(item); \
    choice = item; \
    YesNoAnswers_load(choice, 0x1a, 1, 0); \
    YesNoAnswers_setOffset(choice, m2c_ee_vec4_bits(0, -0.1f, 0, 0)); \
    YesNoAnswers_choose(choice, 1, 1.0f); \
} while (0)

#define UPDATE_CHOICE(name, choice, accepted, ok, cancel, left, right) do { \
    if (in_phase(cinema(), 1)) { \
        if (MenuKeys_get(menuKeys, 0) == 5) { \
            CinemaName *key = &name; \
            accepted = 1; \
            __builtin_memcpy(key, &ok, sizeof(*key)); \
            sound_play(key); \
        } else if (MenuKeys_get(menuKeys, 0) == 6) { \
            YesNoAnswers_choose(choice, 1, 0.2f); \
            name = cancel; \
            sound_play(&name); \
        } else if (MenuKeys_get(menuKeys, 0) == 3) { \
            YesNoAnswers_choose(choice, 0, 0.2f); \
            name = left; \
            sound_play(&name); \
        } else if (MenuKeys_get(menuKeys, 0) == 4) { \
            YesNoAnswers_choose(choice, 1, 0.2f); \
            name = right; \
            sound_play(&name); \
        } \
        YesNoAnswers_update(choice); \
    } \
    if (in_phase(cinema(), 2)) { \
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f); \
        YesNoAnswers_draw(choice); \
    } \
} while (0)

#define CLOSE_CHOICE(choice) do { \
    CinemaChoice *item; \
    YesNoAnswers_unload(choice); \
    item = choice; \
    if (item) { \
        YesNoAnswers_destruct(item); \
        _ZdlPv(item); \
    } \
} while (0)

#define CINEMA_CHOICE(title, label, choice, accepted, ok, cancel, left, right, finish, next) do { \
    CinemaName name; \
    MenuManager *m = manager(); \
    if (start(cinema())) { \
        OPEN_CHOICE(m, name, title, label, choice); \
        accepted = 0; \
    } \
    if (in_phase(cinema(), 0)) setup(); \
    UPDATE_CHOICE(name, choice, accepted, ok, cancel, left, right); \
    if (in_phase(cinema(), 3) && accepted) { \
        if (YesNoAnswers_isYes(choice)) { \
            finish(filmSave_getInstance(0)); \
            WindowManager_close(m, D_0072DF8C); \
        } else { \
            CinemaState_setNext(cinema(), next); \
        } \
        CLOSE_CHOICE(choice); \
    } \
} while (0)

extern CinemaName D_006C53E0, D_006C5400, D_006C5420, D_006C5440, D_006C5460;
extern char D_006C5480[];
extern CinemaChoice *D_0072DF9C;
extern u8 D_0072DF99;

/* Asks whether the player wants to enter the film mode although there is no memory card. */
void filmSave_askEnterWithoutCard(void) {
    CINEMA_CHOICE(D_006C53E0, D_006C5480, D_0072DF9C, D_0072DF99,
                  D_006C5400, D_006C5420, D_006C5440, D_006C5460, FilmSave_succeed, filmSave_askLeaveCinema);
}

extern CinemaName D_006C54C0, D_006C54E0, D_006C5500, D_006C5520, D_006C5540;
extern char D_006C5560[];
extern CinemaChoice *D_0072E28C;
extern u8 D_0072E288;

/* Asks whether the player wants to enter the film mode although the memory card has no space for a film. */
void filmSave_askEnterWithoutSpace(void) {
    CINEMA_CHOICE(D_006C54C0, D_006C5560, D_0072E28C, D_0072E288,
                  D_006C54E0, D_006C5500, D_006C5520, D_006C5540, FilmSave_succeed, filmSave_askLeaveCinema);
}

extern CinemaName D_006C55C0, D_006C55E0, D_006C5600, D_006C5620, D_006C5640;
extern char D_006C5660[];
extern CinemaChoice *D_0072E294;
extern u8 D_0072E291;

/* Asks whether the player wants to leave the film mode, after declining to enter without a card or without space on
 * it; no starts the check again. */
void filmSave_askLeaveCinema(void) {
    CINEMA_CHOICE(D_006C55C0, D_006C5660, D_0072E294, D_0072E291,
                  D_006C55E0, D_006C5600, D_006C5620, D_006C5640, FilmSave_fail, filmSave_checkCardAtEntry);
}

typedef struct {
    char pad[0x10];
    u8 complete;
    char gap[0xF];
    int result;
    int reserved;
    int count;
    int unknown[2];
    int mode;
    int unknown38;
    int limit;
    int unknown40;
    int available;
} SaveRequest;

static inline SaveRequest *request(void) {
    ensure_request();
    return (SaveRequest *)D_00771530;
}

extern CinemaName D_006C5A30, D_006C5A50, D_006C5A70, D_006C5A90, D_006C5AB0;
extern char D_006C5AD0[];
extern CinemaChoice *D_0072ECA0;
extern u8 D_0072EC9B, D_0072EC9C;
extern void filmSave_showSaveInterrupted(void), filmSave_formatCard(void);

/* Asks whether the unformatted memory card shall be formatted so that the film can be saved. */
void filmSave_askFormat(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        OPEN_CHOICE(m, name, D_006C5A30, D_006C5AD0, D_0072ECA0);
        D_0072EC9B = 0;
        D_0072EC9C = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072EC9C = 1;
    }
    UPDATE_CHOICE(name, D_0072ECA0, D_0072EC9B, D_006C5A50, D_006C5A70, D_006C5A90, D_006C5AB0);
    if (in_phase(cinema(), 3) && D_0072EC9B) {
        if (D_0072EC9C) {
            CinemaState_setNext(cinema(), filmSave_showSaveInterrupted);
        } else if (YesNoAnswers_isYes(D_0072ECA0)) {
            CinemaState_setNext(cinema(), filmSave_formatCard);
        } else {
            WindowManager_close(m, D_0072DF8C);
            FilmSave_fail(filmSave_getInstance(0));
        }
        CLOSE_CHOICE(D_0072ECA0);
    }
}

extern void filmSave_beginTask(void), theater_takeLoadedFilm(void), cinemaTitle_update(void);
extern void CinemaState_end(CinemaState *);

/* First step of every job on the memory card: notes that no message window is open yet, while the screen is black. */
void filmSave_prepareTask(void) {
    if (start(cinema())) {
        D_0072DF8C = -1;
        CinemaState_setNext(cinema(), filmSave_beginTask);
    }
    update_phase_two();
}

/* Starts the chosen memory card job by handing the film mode over to the first state of the save steps. */
void FilmSave_start(void *owner) {
    CinemaState_setNext(cinema(), filmSave_prepareTask);
}

/* Ends the listing without films from the memory card; studio and theater open with the other films. */
void filmSave_finishWithoutCard(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        WindowManager_close(m, D_0072DF8C);
        FilmSave_succeed(filmSave_getInstance(0));
    }
    update_phase_two();
}

/* Starts the message that the memory card was changed when a saved film was picked, instead of loading it. */
void theater_reportCardChanged(void) {
    if (start(cinema())) {
        FilmSave_reset(filmSave_getInstance(0));
        INSTALL_CALLBACKS(theater_takeLoadedFilm, theater_returnAfterFailure, 6);
        screenFade_fromBlack(0.1f);
    }
    update_phase_two();
}

/* Starts to load the picked film from the memory card. */
void theater_loadSavedFilm(void) {
    if (start(cinema())) {
        FilmSave_reset(filmSave_getInstance(0));
        INSTALL_CALLBACKS(theater_takeLoadedFilm, theater_returnAfterFailure, 3);
        screenFade_fromBlack(0.1f);
    }
    update_phase_two();
}

/* Runs after the memory card screen has finished: closes it, fades out and starts the title screen of the film mode. */
void cinemaEntry_goToTitle(void) {
    if (start(cinema())) {
        filmSave_getInstance(1);
        screenFade_toBlack(0.1f);
    }
    update_phase_two();
    if (in_phase(cinema(), 3) && !screenFade_isBusy())
        CinemaState_setNext(cinema(), cinemaTitle_update);
}

/* Runs if the player chooses to leave at the memory card check: no step follows, so the film mode ends. */
void cinemaEntry_cancel(void) {
    update_phase_two();
    if (in_phase(cinema(), 3))
        CinemaState_end(cinema());
}

/* Starts the memory card screen at the entry of the film mode and tells it where to go on success and on cancelling. */
void cinemaEntry_openCardScreen(void) {
    if (start(cinema())) {
        FilmSave_reset(filmSave_getInstance(0));
        INSTALL_CALLBACKS(cinemaEntry_goToTitle, cinemaEntry_cancel, 1);
    }
    update_phase_two();
}

extern void wordScreen_chooseLineStart(void), cinemaMenu_open(void);
extern int D_007307B0;

/* Goes back to choosing the start of the line after the player has typed nothing. */
void wordScreen_rejectEmptyLine(void) {
    CinemaState_setNext(cinema(), wordScreen_chooseLineStart);
}

/* Goes straight back to the studio menu; stands in for menu action 6, which probably never got a screen of its own. */
void cinemaMenu_leaveUnusedChoice(void) {
    CinemaState_setNext(cinema(), cinemaMenu_open);
}

/* Runs when the film could not be saved: leaves the save screen without another message. */
void saveMessages_onSaveFailed(void) {
    if (start(cinema()))
        D_007307B0 = 0;
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), saveMessages_close);
}

typedef struct {
    u8 first;
    int mode;
    u8 a, b;
    int last;
} CinemaOptions;

extern void FilmSave_forgetCard(void *);
extern void screen_setOptions(CinemaOptions *);

/* First step of the film mode: sets the screen options, forgets what is known about the memory card and fades in from
 * black. */
void cinemaEntry_start(void) {
    if (start(cinema())) {
        CinemaOptions options;
        FilmSave_forgetCard(filmSave_getInstance(0));
        options.first = 0;
        options.mode = 1;
        options.a = 0;
        options.b = 0;
        options.last = 0;
        screen_setOptions(&options);
        screenFade_fromBlack(0.1f);
    }
    update_phase_two();
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), cinemaEntry_openCardScreen);
}

extern CinemaName D_006C58F0, D_006C5960;
extern char D_006C5910[];
extern u8 D_0072E7AD, D_0072EC90;
extern void filmSave_checkCardForSlots(void);

/* Tells the player that there is no memory card, so that no place for the film can be chosen. */
void filmSave_showNoCardForSlots(void) {
    UPDATE_TEXT(D_006C58F0, D_006C5910, D_0072E7AD, RETURN_THEN_CLOSE, NULL);
}

/* Tells the player that the memory card was changed or taken out, and reads the places from the beginning after a
 * button. */
void filmSave_showSlotsInterrupted(void) {
    UPDATE_TEXT(D_006C5960, D_006C55A0, D_0072EC90, CHAIN_ONLY, filmSave_checkCardForSlots);
}

extern void ButtonHelp_setKind(void *, int);
extern void FilmListMenu_draw(void *);
extern void FilmListMenu_unload(void *);
extern void FilmListMenu_destruct(void *);
extern void _ZdlPv(void *);
extern void CinemaFiles_closeSaveLoad(void *);
extern void CinemaFiles_closeTheater(void *);
extern void spriteLayers_delete(int);
extern void *D_006A5A9C;
extern char D_006C6860[];
extern u8 D_0072F1F8;
extern void *D_0072F1F4;

/* Leaves the theater for the title screen of the film mode when the player goes back. */
void theater_leave(void) {
    if (start(cinema())) {
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C6860, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
    }
    if (in_phase(cinema(), 2) && D_0072F1F8)
        FilmListMenu_draw(D_0072F1F4);
    if (in_phase(cinema(), 3) && !screenFade_isBusy()) {
        void *obj;
        FilmListMenu_unload(D_0072F1F4);
        obj = D_0072F1F4;
        if (obj) {
            FilmListMenu_destruct(obj);
            _ZdlPv(obj);
        }
        CinemaState_setNext(cinema(), cinemaTitle_update);
        CinemaFiles_closeSaveLoad(D_006A5A9C);
        CinemaFiles_closeTheater(D_006A5A9C);
        spriteLayers_delete(15);
    }
}

extern void studio_turnCamera(void);
extern void studio_waitForSet(void);
extern int D_0072F1EC;
extern u8 D_0072F1D4;
extern void *D_0072F1D0;

/* Leaves the part of the studio with the film list, after a film is ready or the player went back. */
void studio_leaveFilmList(void) {
    if (start(cinema())) {
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C65B0, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
        D_0072F1EC = 0;
    }
    if (in_phase(cinema(), 2)) {
        if (D_0072F1D4)
            FilmListMenu_draw(D_0072F1D0);
        else
            FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        studio_turnCamera();
        if (D_0072F1EC++ >= 30) {
            if (D_0072F1D4) {
                void *obj;
                FilmListMenu_unload(D_0072F1D0);
                obj = D_0072F1D0;
                if (obj) {
                    FilmListMenu_destruct(obj);
                    _ZdlPv(obj);
                }
            }
            CinemaState_setNext(cinema(), studio_waitForSet);
            CinemaFiles_closeSaveLoad(D_006A5A9C);
            spriteLayers_delete(15);
        }
    }
}

/* Last step of saving a film: closes the message window and goes on with the step that the caller named for success. */
void filmSave_finishSaving(void) {
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        WindowManager_close(manager(), D_0072DF8C);
        FilmSave_succeed(filmSave_getInstance(0));
    }
}

extern void *D_0072F338;
extern void CinemaFiles_openStudio(void *);
extern void cinemaMenu_create(void);

/* First step of the studio's icon menu: opens the pack directory with the studio pictures and clears the pointer to
 * the menu. */
void cinemaMenu_loadFiles(void) {
    if (start(cinema())) {
        void *owner = D_006A5A9C;
        D_0072F338 = 0;
        CinemaFiles_openStudio(owner);
    }
    /* Each intermediate phase still ensures that the cinema state exists. */
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), cinemaMenu_create);
}

extern char D_006C89D8[], D_006C8A58[];
extern int D_00730378;
extern void *D_00730374;
extern void WindowManager_showText(MenuManager *, int, char *, char *);
extern void Layout_setFlags(void *, int);
extern void musicScreen_close(void);

/* Empties the text window after the player has declined the piece and goes on to closing the music screen. */
void musicScreen_clearMessage(void) {
    MenuManager *m = manager();
    if (start(cinema()))
        WindowManager_showText(m, D_00730378, D_006C89D8, D_006C8A58);
    if (in_phase(cinema(), 2))
        Layout_setFlags(D_00730374, 8);
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), musicScreen_close);
}

extern char D_006C9970[];
extern int D_00730784;

/* Fades out after the title was typed and returns to the studio menu. */
void nameInput_close(void) {
    if (start(cinema())) {
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9970, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
        D_00730784 = 0;
    }
    cinema();
    if (in_phase(cinema(), 3) && D_00730784++ >= 20) {
        spriteLayers_delete(19);
        CinemaState_setNext(cinema(), cinemaMenu_open);
    }
}

extern CinemaName D_006C57A0;
extern char D_006C57C0[];
extern u8 D_0072E298, D_0072E790;
extern int D_0072E794;

/* Tells the player for two seconds that loading has worked, then takes the step for success; if the list has read no
 * film, it waits without a message. */
void filmSave_showLoaded(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        if (D_0072E298) {
            CinemaName copy;
            CinemaName *name = &copy;
            *name = D_006C57A0;
            WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, D_006C57C0, name);
            WindowManager_setTextStays(m, D_0072DF8C, 1);
        }
        D_0072E794 = 0;
        D_0072E790 = 0;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0)) || D_0072E794++ >= 120)
            D_0072E790 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072E790) {
        WindowManager_close(m, D_0072DF8C);
        FilmSave_succeed(filmSave_getInstance(0));
    }
}

/* The remaining save steps share a request, but each keeps its own error latch. */
extern char *filmSave_getProductCode(void);
extern int sprintf(char *, const char *, ...);
extern void MemoryCard_setFolder(void *, char *);
extern void MemoryCard_makeFolder(void *, char *);
extern void MemoryCard_remove(void *, char *);
extern char D_006C5C28[], D_006C5C30[], D_006C5C38[], D_006C54A0[];
extern char D_006C5870[], D_006C5C48[], D_006C5C58[];
extern u8 D_0072ECA9, D_0072ECAA, D_0072ECAB, D_0072ECAC, D_0072ECAD;
extern void filmSave_removeRecord(void), filmSave_removeRecording(void), filmSave_removeIconInfo(void);
extern void filmSave_removeIcon(void), filmSave_writeIcon(void);

extern CinemaName D_006C5BF0;
extern char D_006C5C10[];
extern u8 D_0072ECA8;
extern void filmSave_makeFolder(void);

/* Shows the message that the film is being saved; it stays on the screen during all writing steps. */
void filmSave_showSaving(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5BF0;
        WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, D_006C5C10, name);
        WindowManager_setTextStays(m, D_0072DF8C, 1);
        D_0072ECA8 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECA8 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        if (D_0072ECA8)
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
        else
            CinemaState_setNext(cinema(), filmSave_makeFolder);
    }
}

/* The Japanese format strings already include the product code, and the icon file has another size. */
#ifdef VERSION_SCPS_15096
#define FORMAT_SAVE_PATH(dest, format, slot) sprintf(dest, format, slot)
#define ICON_SIZE 0xAB38
#else
#define FORMAT_SAVE_PATH(dest, format, slot) sprintf(dest, format, filmSave_getProductCode(), slot)
#define ICON_SIZE 0xA966
#endif

/* Makes the folder for the film on the memory card; if that is not possible because it exists, the files of the old
 * film are removed next. */
void filmSave_makeFolder(void) {
    char path[256];
    if (start(cinema())) {
        int slot = 10 + ((int *)filmSave_getInstance(0))[6];
        FORMAT_SAVE_PATH(path, D_006C5C28, slot);
        MemoryCard_setFolder(request(), D_006C5C30);
        MemoryCard_makeFolder(request(), path);
        D_0072ECA9 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECA9 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072ECA9)
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
        else if (!request()->result)
            CinemaState_setNext(cinema(), filmSave_writeIcon);
        else
            CinemaState_setNext(cinema(), filmSave_removeRecord);
    }
}

/* First of four steps that delete an old film before it is overwritten: removes the record with title and settings. */
void filmSave_removeRecord(void) {
    char path[256], filename[64];
    if (start(cinema())) {
        int slot = 10 + ((int *)filmSave_getInstance(0))[6];
        FORMAT_SAVE_PATH(path, D_006C5C38, slot);
        MemoryCard_setFolder(request(), path);
        {
            int file_slot = 10 + ((int *)filmSave_getInstance(0))[6];
            FORMAT_SAVE_PATH(filename, D_006C54A0, file_slot);
        }
        MemoryCard_remove(request(), filename);
        D_0072ECAA = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECAA = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072ECAA)
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
        else if (!request()->result)
            CinemaState_setNext(cinema(), filmSave_removeRecording);
        else
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
    }
}

/* The two failure paths must remain separate to reproduce the retail branches. */
#define SAVE_FILE_STEP(handler, file, failed, next) \
void handler(void) { \
    char path[256]; \
    if (start(cinema())) { \
        int slot = 10 + ((int *)filmSave_getInstance(0))[6]; \
        FORMAT_SAVE_PATH(path, D_006C5C38, slot); \
        MemoryCard_setFolder(request(), path); \
        MemoryCard_remove(request(), file); \
        failed = 0; \
    } \
    if (in_phase(cinema(), 0)) { \
        setup(); \
        if (request()->mode != 2 || request()->count) \
            failed = 1; \
    } \
    if (in_phase(cinema(), 2)) \
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f); \
    if (in_phase(cinema(), 3) && request()->complete) { \
        if (failed) \
            CinemaState_setNext(cinema(), filmSave_showSaveFailed); \
        else if (!request()->result) \
            CinemaState_setNext(cinema(), next); \
        else \
            CinemaState_setNext(cinema(), filmSave_showSaveFailed); \
    } \
}

/* time.bin */
SAVE_FILE_STEP(filmSave_removeRecording, D_006C5870, D_0072ECAB, filmSave_removeIconInfo)
/* icon.sys */
SAVE_FILE_STEP(filmSave_removeIconInfo, D_006C5C48, D_0072ECAC, filmSave_removeIcon)
/* cinema.ico */
SAVE_FILE_STEP(filmSave_removeIcon, D_006C5C58, D_0072ECAD, filmSave_writeIcon)
#undef SAVE_FILE_STEP

extern u8 D_0072ECAE;
extern void *boss_cutinLoader __attribute__((weak));
extern char D_006C5C68[], D_006C5C70[], D_006C5C88[];
extern void *LayoutFinder_find(void *, char *, char *, char *);
extern void MemoryCard_write(void *, char *, void *, int);
extern void filmSave_writeRecording(void);

/* Writes the icon that the browser of the console shows for a film, the first of four files. */
void filmSave_writeIcon(void) {
    char path[256];
    if (start(cinema())) {
        int slot;
        void *icon;
        D_0072ECAE = 0;
        slot = 10 + ((int *)filmSave_getInstance(0))[6];
        FORMAT_SAVE_PATH(path, D_006C5C38, slot);
        MemoryCard_setFolder(request(), path);
        if (!boss_cutinLoader)
            boss_cutinLoader = _Znwj(1);
        icon = LayoutFinder_find(boss_cutinLoader, D_006C5C68, D_006C5C70, D_006C5C88);
        MemoryCard_write(request(), D_006C5C58, icon, ICON_SIZE);
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECAE = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072ECAE)
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
        else if (request()->result >= 0)
            CinemaState_setNext(cinema(), filmSave_writeRecording);
        else
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
    }
}

extern CinemaName D_006C5CD0;
extern char D_006C5880[];
extern u8 D_0072F084;
typedef struct {
    u8 pad[3], flag;
    char gap[0x40], name[0x2B];
    u8 active;
    char tail[0x8C];
    int slot;
} CinemaRecord;
extern CinemaRecord D_0072F088;
extern void *FilmList_getSpare(void *);
extern void *memcpy(void *, void *, int);
extern void *getGameValues(void);
extern void Variables_getText(CinemaName *, void *, CinemaName *);

/* Last writing step: stores the record of the film with title, author and settings. It comes last, so an interrupted
 * save counts as broken. */
void filmSave_writeRecord(void) {
    char path[256];
    CinemaName name, copy;
    char filename[64];
    if (start(cinema())) {
        int slot = 10 + ((int *)filmSave_getInstance(0))[6];
        FORMAT_SAVE_PATH(path, D_006C5C38, slot);
        MemoryCard_setFolder(request(), path);
        memcpy(&D_0072F088, FilmList_getSpare(D_006A5AAC), 256);
        {
            void *text = getGameValues();
            CinemaName *key = &copy;
            *key = D_006C5CD0;
            Variables_getText(&name, text, key);
        }
        sprintf(D_0072F088.name, D_006C5880, &name);
        D_0072F088.active = 1;
        D_0072F088.flag = 0;
        D_0072F088.slot = 10 + ((int *)filmSave_getInstance(0))[6];
        D_0072F084 = 0;
        {
            int fileSlot = 10 + ((int *)filmSave_getInstance(0))[6];
            FORMAT_SAVE_PATH(filename, D_006C54A0, fileSlot);
        }
        MemoryCard_write(request(), filename, &D_0072F088, 256);
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072F084 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072F084)
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
        else if (request()->result >= 0)
            CinemaState_setNext(cinema(), filmSave_finishSaving);
        else
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
    }
}

#undef FORMAT_SAVE_PATH

extern CinemaName D_006C5680;
extern char D_006C53C0[];
extern u8 D_0072E2A0;
extern int D_0072E29C;
extern void filmSave_beginList(void);

/* First step of listing films for studio and theater: checks the memory card for one second. */
void filmSave_checkCardForList(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5680;
        WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, D_006C53C0, name);
        WindowManager_setTextStays(m, D_0072DF8C, 1);
        D_0072E2A0 = 0;
        D_0072E29C = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode == 2)
            ensure_request();
    }
    cinema();
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072E29C++ >= 60) {
        if (D_0072E2A0) {
            CinemaState_setNext(cinema(), filmSave_showListInterrupted);
        } else if (request()->mode != 2) {
            CinemaState_setNext(cinema(), filmSave_finishWithoutCard);
        } else if (!request()->available) {
            CinemaState_setNext(cinema(), filmSave_finishWithoutCard);
        } else {
            CinemaState_setNext(cinema(), filmSave_beginList);
        }
    }
}

extern int D_0072DF84, D_0072DF88;
extern u8 D_0072E2A3;
extern int FilmList_getCount(void *);

/* Starts the search for films: from the first of the 20 folders, adding behind the films that are in the list already. */
void filmSave_beginList(void) {
    if (start(cinema())) {
        void *owner = D_006A5AAC;
        D_0072DF84 = 0;
        D_0072DF88 = FilmList_getCount(owner);
        D_0072E2A3 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072E2A3 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        if (D_0072E2A3)
            CinemaState_setNext(cinema(), filmSave_showListInterrupted);
        else {
            D_0072E298 = 0;
            CinemaState_setNext(cinema(), filmSave_checkListFolder);
        }
    }
}

extern CinemaName D_006C57E0;
extern char D_006C5780[];
extern u8 D_0072E79C;
extern int D_0072E798;
extern void filmSave_loadRecording(void);

/* First step of loading a film: shows the loading message and checks the memory card for one second. */
void filmSave_checkCardForLoad(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C57E0;
        WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, D_006C5780, name);
        WindowManager_setTextStays(m, D_0072DF8C, 1);
        D_0072E79C = 0;
        D_0072E798 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072E79C = 1;
    }
    cinema();
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072E798++ >= 60) {
        if (D_0072E79C) {
            CinemaState_setNext(cinema(), filmSave_showLoadImpossible);
        } else if (request()->mode != 2) {
            CinemaState_setNext(cinema(), filmSave_showLoadImpossible);
        } else if (!request()->available) {
            CinemaState_setNext(cinema(), filmSave_showLoadImpossible);
        } else {
            CinemaState_setNext(cinema(), filmSave_loadRecording);
        }
    }
}

extern void MemoryCard_format(void *);
extern CinemaName D_006C5AF0;
extern char D_006C5B10[];
extern u8 D_0072ECA4;

/* Formats the memory card with a message on the screen, then goes on with saving. */
void filmSave_formatCard(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5AF0;
        WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, D_006C5B10, name);
        WindowManager_setTextStays(m, D_0072DF8C, 1);
        MemoryCard_format(request());
        D_0072ECA4 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECA4 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072ECA4)
            CinemaState_setNext(cinema(), filmSave_showFormatFailed);
        else if (!request()->result)
            CinemaState_setNext(cinema(), filmSave_showSaving);
        else
            CinemaState_setNext(cinema(), filmSave_showFormatFailed);
    }
}

extern CinemaName D_006C5990;
extern u8 D_0072EC98;
extern int D_0072EC94;

/* First step of saving a film: checks the memory card for one second; a film in a new place needs 157 KB of free space. */
void filmSave_checkCardForSave(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5990;
        WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, D_006C53C0, name);
        WindowManager_setTextStays(m, D_0072DF8C, 1);
        D_0072EC98 = 0;
        D_0072EC94 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072EC98 = 1;
    }
    cinema();
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072EC94++ >= 60) {
        if (D_0072EC98) {
            CinemaState_setNext(cinema(), filmSave_showSaveInterrupted);
        } else if (request()->mode != 2) {
            CinemaState_setNext(cinema(), filmSave_showNoCardForSave);
        } else if (!request()->available) {
            CinemaState_setNext(cinema(), filmSave_askFormat);
        } else if (request()->limit >= 157) {
            CinemaState_setNext(cinema(), filmSave_showSaving);
        } else if (((u8 *)filmSave_getInstance(0))[0x1C]) {
            CinemaState_setNext(cinema(), filmSave_showNoSpace);
        } else {
            CinemaState_setNext(cinema(), filmSave_showSaving);
        }
    }
}

extern void CinemaState_showScene(CinemaState *, int);
extern void studioKeeper_showAuditionRoom(void *, int);
extern void spriteLayers_create(int, int, int);
extern void CinemaFiles_openSaveLoad(void *);
extern void CinemaFiles_openTheater(void *);
extern void *D_006A5AA8;
extern int D_0072F1CC;

/* First state of the studio, where the player makes films: prepares screen and files, then lets the saved films be
 * listed. */
void studio_enter(void) {
    if (start(cinema())) {
        CinemaState_showScene(cinema(), 0);
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        spriteLayers_create(15, 16, 0);
        D_0072F1CC = 0;
        screenFade_fromBlack(0.1f);
        CinemaFiles_openSaveLoad(D_006A5A9C);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C65B0, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    /* Empty phase handlers still ensure the state exists. */
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3)) {
        studio_turnCamera();
        CinemaState_setNext(cinema(), studio_listFilms);
    }
}

/* First state of the theater, where the player watches films: prepares screen and files, then lets the films be listed. */
void theater_enter(void) {
    if (start(cinema())) {
        CinemaState_showScene(cinema(), 0);
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        spriteLayers_create(15, 16, 0);
        CinemaFiles_openTheater(D_006A5A9C);
        CinemaFiles_openSaveLoad(D_006A5A9C);
    }
    cinema();
    cinema();
    update_phase_two();
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), theater_listFilms);
}

extern void theater_showFilmTitle(void);

/* Runs after a film was loaded from the memory card: takes over its set and goes on to the title; hangs on purpose if
 * the format is old. */
void theater_takeLoadedFilm(void) {
    if (start(cinema())) {
        filmSave_getInstance(1);
        if (FilmList_getCurrentFilm(D_006A5AAC)[2] != 5) {
            /* Retail branches to itself at 0x0012A744 for this record type. */
            for (;;) {}
        } else {
            s8 *src = FilmList_getCurrentFilm(D_006A5AAC);
            int value = src[0x70];
            D_006A5AAC->record[0x70] = value;
        }
        screenFade_toBlack(0.1f);
    }
    update_phase_two();
    if (in_phase(cinema(), 3) && !screenFade_isBusy())
        CinemaState_setNext(cinema(), theater_showFilmTitle);
}

extern char D_006C9B30[];
extern void saveMessages_onSaved(void);

/* Starts the message that the memory card was removed or changed while the player was choosing, then the save screen
 * closes. */
void saveMessages_reportCardChanged(void) {
    if (start(cinema())) {
        INSTALL_CALLBACKS(saveMessages_onSaved, saveMessages_onSaveFailed, 6);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9B30, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    update_phase_two();
}

extern CinemaName D_006C9BE0, D_006C9C00;
extern int Variables_getNumber(void *, CinemaName *);
extern void Variables_setNumber(void *, CinemaName *, int);

/* Starts writing the film to the chosen place on the memory card; may also raise the progress of the film mode in the
 * saved game values. */
void saveMessages_startSave(void) {
    if (start(cinema())) {
        ((Callbacks *)filmSave_getInstance(0))->first = saveMessages_onSaved;
        ((Callbacks *)filmSave_getInstance(0))->second = saveMessages_onSaveFailed;
        if (FilmList_getCurrentFilm(D_006A5AAC)[0x7B] == 3) {
            void *text = getGameValues();
            CinemaName name = D_006C9BE0;
            if (Variables_getNumber(text, &name) == 1) {
                void *target = getGameValues();
                CinemaName key = D_006C9C00;
                Variables_setNumber(target, &key, 2);
            }
        }
        if (FilmList_getCurrentFilm(D_006A5AAC)[0x6F] >= 10)
            FilmSave_setTask(filmSave_getInstance(0), 4);
        else
            FilmSave_setTask(filmSave_getInstance(0), 5);
        FilmSave_start(filmSave_getInstance(0));
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9B30, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    update_phase_two();
}

extern int D_007307A8, D_007307AC;
extern CinemaName D_006C9BA0;
extern char D_006C9B10[], D_006C9BC0[];
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_setOffset(MenuManager *, int, float, float);
extern void WindowManager_setFrameOpacity(MenuManager *, int, float);
extern void saveMessages_close(void);

/* Shows for two seconds that the film was saved and then leaves the save screen. */
void saveMessages_onSaved(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        D_007307A8 = WindowManager_open(m, 4, 15);
        WindowManager_setOffset(m, D_007307A8, 0.1f, -0.2f);
        WindowManager_setFrameOpacity(m, D_007307A8, 0.0f);
        *name = D_006C9BA0;
        WindowManager_showMessage(m, D_007307A8, D_006C9B10, D_006C9BC0, name);
        D_007307AC = 0;
    }
    if (in_phase(cinema(), 3) && D_007307AC++ >= 120) {
        WindowManager_close(m, D_007307A8);
        CinemaState_setNext(cinema(), saveMessages_close);
    }
}

extern int D_007303DC;

extern void FilmList_loadMusic(void *, int);
extern void FilmList_playMusic(void *);
extern void Layout_clear(void *);
extern void operator_delete(void *);
extern void cinemaMenu_announceNewIcons(void);

/* Fades the music screen out, starts the menu music again and returns to the studio menu. */
void musicScreen_close(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
        D_007303DC = 0;
    }
    if (in_phase(cinema(), 2))
        Layout_setFlags(D_00730374, 8);
    if (in_phase(cinema(), 3) && D_007303DC++ >= 20) {
        void *sound;
        FilmList_loadMusic(D_006A5AAC, 99);
        FilmList_playMusic(D_006A5AAC);
        Layout_clear(D_00730374);
        sound = D_00730374;
        if (sound) {
            Layout_clear(sound);
            operator_delete(sound);
        }
        WindowManager_close(m, D_00730378);
        spriteLayers_delete(16);
        CinemaState_setNext(cinema(), cinemaMenu_announceNewIcons);
    }
}

extern void FilmList_copyToSpare(void *, int);

/* First state for saving a film: loads the pictures of the save screen and keeps a copy of the current film's record. */
void saveMessages_open(void) {
    if (start(cinema())) {
        spriteLayers_create(15, 16, 0);
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 0);
        CinemaFiles_openSaveLoad(D_006A5A9C);
        FilmList_copyToSpare(D_006A5AAC, D_006A5AAC->slot);
        screenFade_fromBlack(0.2f);
    }
    cinema();
    cinema();
    update_phase_two();
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), saveMessages_readCard);
}

extern char D_00730740[], D_006C9940[];
extern void nameInput_editTitle(void);

/* First state for changing the title of a film: remembers the old title and goes on to the on-screen keyboard. */
void nameInput_open(void) {
    if (start(cinema())) {
        screenFade_fromBlack(0.3f);
        spriteLayers_create(19, 16, 0);
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        sprintf(D_00730740, D_006C9940, FilmList_getCurrentFilm(D_006A5AAC) + 4);
    }
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), nameInput_editTitle);
}

extern void *D_006A5AB0;
extern u8 D_007306EC;
extern void wordScreen_loadCast(void);
extern int captionKeeper_isEmpty(void *);
extern void wordScreen_showFrame(int);
extern void wordScreen_slideClockIn(void);

/* First state of the screen for spoken lines: loads the actors, sets the clock to 0 and notes whether the film has any
 * words yet. */
void wordScreen_open(void) {
    if (start(cinema())) {
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        screenFade_fromBlack(0.3f);
        spriteLayers_create(15, 16, 0);
        set_clock(0);
        wordScreen_loadCast();
        D_007306EC = captionKeeper_isEmpty(D_006A5AB0);
    }
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3)) {
        wordScreen_showFrame(0);
        CinemaState_setNext(cinema(), wordScreen_slideClockIn);
    }
}

extern char D_006C7470[];
extern int D_0072F368, D_0072F33C;
extern void CinemaMenu_animate(void *), CinemaMenu_hideLists(void *);
extern void cinemaMenu_leave(void);
extern void screening_open(void);
extern void cinemaMenu_leaveUnusedChoice(void);
extern void monkeyScreen_open(void);
extern void audition_open(void);
extern void castRemoval_open(void);
extern void setScreen_open(void);
extern void cameraScreen_open(void);
extern void cameraScreen_idle(void);
extern void musicScreen_open(void);
extern void soundScreen_open(void);

/* Fades the studio menu out, waits about 20 frames and then starts the screen that the player chose, such as camera,
 * music, set or saving. */
void cinemaMenu_openChoice(void) {
    if (start(cinema())) {
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C7470, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
        D_0072F368 = 0;
    }
    cinema();
    cinema();
    if (in_phase(cinema(), 2))
        CinemaMenu_animate(D_0072F338);
    if (in_phase(cinema(), 3) && D_0072F368++ >= 21) {
        CinemaMenu_hideLists(D_0072F338);
        switch (D_0072F33C) {
        case 3: CinemaState_setNext(cinema(), screening_open); break;
        case 1:
        case 2: CinemaState_setNext(cinema(), cinemaMenu_leave); break;
        case 4: CinemaState_setNext(cinema(), saveMessages_open); break;
        case 6: CinemaState_setNext(cinema(), cinemaMenu_leaveUnusedChoice); break;
        case 7: CinemaState_setNext(cinema(), monkeyScreen_open); break;
        case 8: CinemaState_setNext(cinema(), audition_open); break;
        case 9: CinemaState_setNext(cinema(), castRemoval_open); break;
        case 10: CinemaState_setNext(cinema(), setScreen_open); break;
        case 11: CinemaState_setNext(cinema(), cameraScreen_open); break;
        case 12: CinemaState_setNext(cinema(), cameraScreen_idle); break;
        case 5:
        case 13: CinemaState_setNext(cinema(), nameInput_open); break;
        case 14: CinemaState_setNext(cinema(), musicScreen_open); break;
        case 15: CinemaState_setNext(cinema(), soundScreen_open); break;
        case 16: CinemaState_setNext(cinema(), wordScreen_open); break;
        }
    }
}

extern int D_0072DF90;
typedef struct {
    Callback first, second;
    int mode;
    u8 pad[16];
    u8 flag;
} CinemaMode;

/* Waits half a second so that the memory card is known, opens the message window and starts the job: check, list,
 * load, save or report. */
void filmSave_beginTask(void) {
    MenuManager *m = manager();
    if (start(cinema()))
        D_0072DF90 = 0;
    if (in_phase(cinema(), 0))
        setup();
    update_phase_two();
    if (in_phase(cinema(), 3) && D_0072DF90++ >= 30) {
        D_0072DF8C = WindowManager_open(m, 4, 26);
        WindowManager_setOffset(m, D_0072DF8C, 0.1f, -0.2f);
        WindowManager_setFrameOpacity(m, D_0072DF8C, 0.0f);
        switch (((CinemaMode *)filmSave_getInstance(0))->mode) {
        case 1: CinemaState_setNext(cinema(), filmSave_checkCardAtEntry); break;
        case 2: CinemaState_setNext(cinema(), filmSave_checkCardForList); break;
        case 3: CinemaState_setNext(cinema(), filmSave_checkCardForLoad); break;
        case 4:
            CinemaState_setNext(cinema(), filmSave_checkCardForSave);
            ((CinemaMode *)filmSave_getInstance(0))->flag = 1;
            break;
        case 5:
            CinemaState_setNext(cinema(), filmSave_checkCardForSave);
            ((CinemaMode *)filmSave_getInstance(0))->flag = 0;
            break;
        case 6: CinemaState_setNext(cinema(), filmSave_showCardChanged); break;
        case 7: CinemaState_setNext(cinema(), filmSave_checkCardForSlots); break;
        }
    }
}

extern int D_0072F334;
extern void CinemaMenu_setUnlockLevel(void *, int, int);
extern void CinemaMenu_clearCommand(void *);
extern void cinemaMenu_choose(void);

/* Shows the icon menu again after another screen, with the picture fading in, and hands over to the step where the
 * player chooses. */
void cinemaMenu_open(void) {
    if (start(cinema())) {
        s8 *record;
        screenFade_fromBlack(1.0f);
        record = FilmList_getCurrentFilm(D_006A5AAC);
        if (D_0072F334 != record[0x7B])
            CinemaMenu_setUnlockLevel(D_0072F338, record[0x7B], 2);
        D_0072F334 = record[0x7B];
        CinemaMenu_clearCommand(D_0072F338);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 6);
    }
    cinema();
    cinema();
    if (in_phase(cinema(), 2))
        CinemaMenu_animate(D_0072F338);
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), cinemaMenu_choose);
}

typedef struct {
    u8 pad[0x20];
    float position;
    u8 pad24[8];
    int mode;
    int unk30;
    float speed;
    u8 current, enabled;
} CinemaToggle;

extern CinemaName D_006C6220, D_006C6240;

/* Switches the running text line with the explanations on or off when the player presses select. */
void ButtonHelp_toggleText(CinemaToggle *item) {
    CinemaName name;
    CinemaName *key = &name;
    item->enabled = !item->enabled;
    if (item->enabled) {
        *key = D_006C6220;
        sound_play(key);
    } else {
        *key = D_006C6240;
        sound_play(key);
    }
    item->position = 608.0f;
    item->speed = 0.16f;
    if (item->mode == 2)
        item->current = item->enabled;
}

typedef struct {
    u8 pad[12];
    s8 *entries;
    int index;
} CinemaList;

extern void studioKeeper_getSoundName(CinemaName *, CinemaList *, int);
extern int strlen(const void *);

/* Plays the sound effect that belongs to this frame of the film, once for each new frame. */
void studioKeeper_playFrameSound(CinemaList *list, int index) {
    if (list->index != index) {
        CinemaName name;
        studioKeeper_getSoundName(&name, list, list->entries[index]);
        if (strlen(&name)) {
            CinemaName key;
            studioKeeper_getSoundName(&key, list, list->entries[index]);
            sound_play(&key);
        }
    }
    list->index = index;
}

extern void *D_006A5AA4;
extern void castKeeper_showActorFrame(void *, int, int);
extern void castKeeper_requestActor(void *, int, int, int);
extern void castKeeper_createActor(void *, int);
extern void castKeeper_setActorPosition(void *, int, s128);
extern void castKeeper_setActorDirection(void *, int, s128);
extern float castKeeper_playMotion(void *, int, int, float);
extern void castKeeper_afterCreateActor(void *, int);

static inline __attribute__((always_inline)) void init_cinema_cast(void) {
    short *ids = (short *)(FilmList_getCurrentFilm(D_006A5AAC) + 0x64);
    int i;
    for (i = 0; i < 4; i++) {
        int id = *ids++;
        if (id != -1) {
            s128 zero;
            castKeeper_requestActor(D_006A5AA4, i, id, 1);
            castKeeper_createActor(D_006A5AA4, i);
            zero = m2c_ee_ppacw_bits(0.0f, 0.0f);
            castKeeper_setActorPosition(D_006A5AA4, i, m2c_ee_ppacw(zero, zero));
            castKeeper_setActorDirection(D_006A5AA4, i, m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 1.0f), zero));
            castKeeper_playMotion(D_006A5AA4, i, 0, 1.0f);
            castKeeper_showActorFrame(D_006A5AA4, i, 0);
            castKeeper_afterCreateActor(D_006A5AA4, i);
        }
    }
}

/* Loads the actors of the film and places them as they stand at the first frame, when the camera screen opens. */
void cameraScreen_loadCast(void) { init_cinema_cast(); }
/* Loads the up to four monkeys of the film for the word screen, puts them at the origin in their first motion and
 * poses them for frame 0. */
void wordScreen_loadCast(void) { init_cinema_cast(); }
/* Loads the up to four monkeys of the film for the screen where sound effects are added. */
void soundScreen_loadCast(void) { init_cinema_cast(); }

typedef struct {
    int buttons, unknown;
    float axis;
} CinemaInput;
extern CinemaInput pads_states;

/* Tells by how many pictures the film position goes back while left is held; it grows from 1 to 10 the longer it lasts. */
int ButtonHelp_getLeftSpeed(float *repeat) {
    int alt = (pads_states.buttons & 0x400) > 0;
    int held = (pads_states.buttons & 0x10) > 0;
    if (pads_states.axis <= -0.4f || (alt | held)) {
        if (repeat[0] >= 10.0f)
            repeat[0] = 10.0f;
        else if (repeat[0] <= 8.0f)
            repeat[0] += 0.05f;
        else
            repeat[0] += 0.5f;
        return (int)repeat[0];
    }
    return 0;
}

/* Tells by how many pictures the film position goes forward while right is held; it grows from 1 to 10 the longer it
 * lasts. */
int ButtonHelp_getRightSpeed(float *repeat) {
    int alt = (pads_states.buttons & 0x2000) > 0;
    int held = (pads_states.buttons & 0x20) > 0;
    if (pads_states.axis >= 0.4f || (alt | held)) {
        if (repeat[1] >= 10.0f)
            repeat[1] = 10.0f;
        else if (repeat[1] <= 8.0f)
            repeat[1] += 0.05f;
        else
            repeat[1] += 0.5f;
        return (int)repeat[1];
    }
    return 0;
}

extern void *D_006A5AA0;
extern void cameraKeeper_showFrame(void *, int);

static inline __attribute__((always_inline)) void update_cinema_cast(int mode) {
    /* Keep the slot in s1 across updates and the shared frame in s2. */
    register int i asm("s1") = 0;
    short *ids = (short *)(FilmList_getCurrentFilm(D_006A5AAC) + 0x64);
    int frame = D_006A59F8->frame;
    for (; i < 4; i++) {
        int id = *ids++;
        if (id != -1)
            castKeeper_showActorFrame(D_006A5AA4, i, frame);
    }
    cameraKeeper_showFrame(D_006A5AA0, mode);
}

/* Shows the film at one frame while words are edited: actors stand as at the clock frame and the recorded camera of
 * the given frame is used. */
void wordScreen_showFrame(int mode) { update_cinema_cast(mode); }
/* Shows one frame of the film: poses the monkeys at the time of the film clock and places the camera for the given
 * frame. */
void soundScreen_showFrame(int mode) { update_cinema_cast(mode); }

extern char D_006CBCD0[], D_006CBD40[];
extern int D_00731188;
extern void *D_00731184;
extern void setScreen_close(void);

/* Empties the message window when the player turned the set down, then closes the screen. */
void setScreen_clearMessage(void) {
    MenuManager *m = manager();
    if (start(cinema()))
        WindowManager_showText(m, D_00731188, D_006CBCD0, D_006CBD40);
    if (in_phase(cinema(), 2))
        Layout_setFlags(D_00731184, 8);
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), setScreen_close);
}

typedef struct {
    u8 pad[0x24];
    int index;
} StudioSelection;

extern void *D_006A5BA0;
extern StudioSelection *CinemaMenu_getItem(void *, int);
extern int D_007303C4;
extern char D_006C88E0[], D_006C88F8[], D_006C8900[];
extern void Layout_visitPictures(RecordState *);
extern void Layout_setFile(RecordState *, void *);
extern int Layout_createSprites(RecordState *, int);
extern void Layout_clearFlags(RecordState *, int);
extern void musicScreen_moveCameraIn(void);

/* First step of the music screen: plays the piece that the player chose in the studio menu, loads the picture and
 * fades in. */
void musicScreen_open(void) {
    if (start(cinema())) {
        StudioSelection *selection;
        RecordState *sound;
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        spriteLayers_create(16, 16, 0);
        selection = CinemaMenu_getItem(D_006A5BA0, 6);
        FilmList_loadMusic(D_006A5AAC, selection->index + 1);
        FilmList_playMusic(D_006A5AAC);
        D_007303C4 = selection->index + 1;
        D_00730374 = NULL;
        D_00730378 = -1;
        sound = allocate_record_state();
        D_00730374 = sound;
        if (!boss_cutinLoader)
            boss_cutinLoader = _Znwj(1);
        Layout_setFile(sound, LayoutFinder_find(boss_cutinLoader, D_006C8900, D_006C88E0, D_006C88F8));
        Layout_createSprites(sound, 16);
        Layout_clearFlags(D_00730374, 12);
        Layout_visitPictures(D_00730374);
        screenFade_fromBlack(0.3f);
    }
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), musicScreen_moveCameraIn);
}

extern char D_006CBBE0[], D_006CBBF8[], D_006CBC00[];
extern int D_007311D4, D_007311D8, D_007311DC;
extern void studioKeeper_requestSet(void *, int);
extern int studioKeeper_applyLoadedSet(void *);
extern void setScreen_moveCameraIn(void);

/* First step of choosing the set of a film: loads the selected set, waits until it is there and fades in. */
void setScreen_open(void) {
    if (start(cinema())) {
        StudioSelection *selection;
        RecordState *set;
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        D_007311D8 = ((int *)D_006A5AA8)[2];
        spriteLayers_create(16, 16, 0);
        selection = CinemaMenu_getItem(D_006A5BA0, 3);
        studioKeeper_requestSet(D_006A5AA8, selection->index);
        D_007311D4 = selection->index;
        D_00731184 = NULL;
        D_00731188 = -1;
        set = allocate_record_state();
        D_00731184 = set;
        if (!boss_cutinLoader)
            boss_cutinLoader = _Znwj(1);
        Layout_setFile(set, LayoutFinder_find(boss_cutinLoader, D_006CBC00, D_006CBBE0, D_006CBBF8));
        Layout_createSprites(set, 16);
        Layout_clearFlags(D_00731184, 12);
        Layout_visitPictures(D_00731184);
        D_007311DC = 0;
    }
    if (in_phase(cinema(), 0) && studioKeeper_applyLoadedSet(D_006A5AA8)) {
        screenFade_fromBlack(0.3f);
        CinemaState_setNext(cinema(), setScreen_moveCameraIn);
    }
    cinema();
    cinema();
    cinema();
}

extern char D_006CBD48[];
extern int D_007311F4;

/* Loads the set that the film now has while the picture is black, after a yes the new one, after a no the old one,
 * then leaves the screen. */
void setScreen_loadFilmSet(void) {
    if (start(cinema())) {
        int studio = FilmList_getCurrentFilm(D_006A5AAC)[0x70];
        studioKeeper_requestSet(D_006A5AA8, studio);
    }
    release_state_register();
    if (in_phase(cinema(), 0) && studioKeeper_applyLoadedSet(D_006A5AA8)) {
        FilmList_getCurrentFilm(D_006A5AAC);
        preserve_camera_register();
        CinemaState_setNext(cinema(), cinemaMenu_announceNewIcons);
        spriteLayers_delete(16);
    }
}

/* Fades to black and frees the pictures and the message window of the set screen. */
void setScreen_close(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006CBD48, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
        D_007311F4 = 0;
    }
    if (in_phase(cinema(), 2))
        Layout_setFlags(D_00731184, 8);
    if (in_phase(cinema(), 3) && D_007311F4++ >= 20) {
        void *set;
        Layout_clear(D_00731184);
        set = D_00731184;
        if (set) {
            Layout_clear(set);
            operator_delete(set);
        }
        WindowManager_close(m, D_00731188);
        CinemaState_setNext(cinema(), setScreen_loadFilmSet);
    }
}

extern s128 D_00730380, D_00730390, D_007303A0, D_007303B0;

/* Sets the start and end places of the camera movement of the music screen before the game starts. */
void musicScreen_initStatics(int init, int priority) {
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00730380 = m2c_ee_vec4_bits(0, 35, 120, 0);
        D_00730390 = m2c_ee_vec4_bits(0, 30, 100, 0);
        D_007303B0 = D_007303A0 = m2c_ee_vec4_bits(0, 24, 0, 0);
    }
}

extern s128 D_00731190, D_007311A0, D_007311B0, D_007311C0;

/* Fills the positions and targets of the camera glide for the set screen at program start. */
void setScreen_initStatics(int init, int priority) {
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00731190 = m2c_ee_vec4_bits(0, 35, 120, 0);
        D_007311A0 = m2c_ee_vec4_bits(0, 30, 100, 0);
        D_007311C0 = D_007311B0 = m2c_ee_vec4_bits(0, 24, 0, 0);
    }
}

extern CinemaName D_006CBD10;
extern char D_006CBD30[];
extern int D_007311F0;

/* Tells the player that the set is taken and goes on after a button or four seconds. */
void setScreen_showSetChosen(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        D_007311DC = 1;
        D_007311F0 = 0;
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        *name = D_006CBD10;
        WindowManager_showMessage(m, D_00731188, D_006CBCD0, D_006CBD30, name);
    }
    if (in_phase(cinema(), 1) && ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0)))
        CinemaState_setNext(cinema(), setScreen_close);
    if (in_phase(cinema(), 2))
        Layout_setFlags(D_00731184, 8);
    if (in_phase(cinema(), 3) && D_007311F0++ >= 240)
        CinemaState_setNext(cinema(), setScreen_close);
}

extern CinemaName D_006C58C0;
extern u8 D_0072E7AC;
extern int D_0072E7A8;

/* Both availability paths converge in the EE build. Keeping the test
 * preserves the request access and cinema state register allocation. */
static inline void finish_request(void) {
    D_0072DF84 = 0;
    CinemaState_setNext(cinema(), filmSave_checkSlotFolder);
}

/* First step before the 20 places for saving are shown: checks the memory card for one second. */
void filmSave_checkCardForSlots(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C58C0;
        WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, D_006C53C0, name);
        WindowManager_setTextStays(m, D_0072DF8C, 1);
        D_0072E7AC = 0;
        D_0072E7A8 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode == 2)
            ensure_request();
    }
    cinema();
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072E7A8++ >= 60) {
        if (D_0072E7AC) {
            CinemaState_setNext(cinema(), filmSave_showSlotsInterrupted);
        } else if (request()->mode != 2) {
            CinemaState_setNext(cinema(), filmSave_showNoCardForSlots);
        } else if (!request()->available) {
            finish_request();
        } else {
            finish_request();
        }
    }
}
