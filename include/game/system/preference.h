#ifndef GAME_SYSTEM_PREFERENCE_H
#define GAME_SYSTEM_PREFERENCE_H

#include "game/types.h"

/*
 * The switches of the developers. Each developer had a file preference/<name>.xml on the server, where <name> was the first argument
 * of the program, and could change most switches in a menu while the game ran. The names are original: the elements of the file are
 * <my:show_pa>true</my:show_pa> and so on.
 *
 * In the finished game (game_buildKind is 2) nothing sets them: all are 0. (PlayDemo_start, the start of a recorded demo,
 * would set hide_cockpit and hideAll, but nothing starts one.) Someone who gives a switch the value 1 in memory sees what it does; only the texts stay invisible (see console.h). With game_buildKind 0 the button SELECT works as well.
 */
extern "C" {

/* The button SELECT of the first controller goes round: as the switches say, show everything, hide everything. */
extern bool preference_showAll;             /* consoles, load, occlusion, regions and sensors are shown even if their switches are off */
extern bool preference_hideAll;             /* no display of the developers is shown, and the buttons for tests do nothing */

/* "System". */
extern bool preference_show_pa;             /* the load of the processors (performance analyzer); the function that drew it is empty */
extern bool preference_detailed_pa;         /* the same in more detail; nothing reads it */
extern bool preference_show_occlusion;      /* the surfaces that hide what is behind them */
extern bool preference_show_region;         /* the regions of the scene */

/* "Game". */
extern bool preference_show_navigation;     /* where monkeys can walk, if monkey_debug is on; where enemies can, if enemy_debug is on */
extern bool preference_monkey_debug;        /* what each monkey is doing */
extern bool preference_detailed_monkey;     /* more of it; only together with monkey_debug */
extern bool preference_enemy_debug;         /* what each enemy is doing */
extern bool preference_boss_debug;          /* also switches the test buttons of the bosses on */
extern bool preference_trap_debug;          /* the objects of the stage */

/* "Collision". */
extern bool preference_show_wall;           /* the ground and the walls as things collide with them */
extern bool preference_show_sensor;         /* the shapes that notice a touch */
extern bool preference_detailed_collision;  /* the sensors in more detail */

/* "Consoles": texts on the screen. */
extern bool preference_temporal_console;    /* the left one: values that are written anew in each picture */
extern bool preference_message_console;     /* the right one: messages, one below the other */
extern bool preference_hide_message;        /* the messages disappear about ten seconds after the last one */
extern bool preference_status_console;      /* the line at the bottom */
extern bool preference_scroll_console;      /* one more console, for the texts of ScrollConsole_print; D_0063F8E8 has to be on as well */
extern bool preference_verbose_message;     /* nothing reads it */
extern bool preference_darken_screen;       /* the picture behind the texts is darker */

/* "Others". */
extern bool preference_hide_cockpit;        /* without hearts, gadgets and all other displays of the player */
extern bool preference_photo_mode;          /* for taking pictures of the game: monkeys keep one model at every distance, for example */
extern bool preference_check_navigation;    /* mistakes in the ways of monkeys (monkey_debug) and enemies (enemy_debug) */

/* Only in the file, not in the menu. */
extern bool preference_prefer_female;       /* a new game begins with the girl */
extern bool preference_disable_se;          /* the sound effects that are always there are not loaded */
extern bool preference_disable_bgm;         /* no music */
extern bool preference_disable_preload;     /* the files of the next stage are not read ahead */
extern bool preference_prefer_wide;         /* the picture for a wide screen from the start */
extern bool preference_pseudo_wide;         /* the finished picture is shown with three quarters of its height */
extern bool preference_use_dtv;             /* a picture for digital television: 480 lines, not interlaced */
extern bool preference_overscan_dtv;        /* together with use_dtv: the picture is one and a half times as wide on the screen */
extern bool preference_inf_dress;           /* a costume lasts for ever */
extern simd::Octaword preference_favorite_area; /* probably where the game begins; nothing reads it */

/* SELECT (without L1) for preference_showAll and preference_hideAll; called in every frame, works only in a development build. */
void preference_update();
/* What is on if the file does not say anything else: the consoles and the load of the processors. */
void preference_setDefaults();
/* Opens the menu with the switches. Nothing calls it: the menus of the developers are not in the finished game. */
void preference_openMenu();
}

struct Preference {
    /* Reads the file of this developer. Called once at the start of the program; does nothing in the finished game. */
    static void initialize();
};

#endif
