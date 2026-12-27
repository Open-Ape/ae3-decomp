#ifndef GAME_SCRIPTS_DEMO_SCRIPT_H
#define GAME_SCRIPTS_DEMO_SCRIPT_H

/*
 * The Lua script of a demo. A demo brings it in its records; it creates objects that do not move and sets how the demo begins
 * and ends. Its functions:
 *
 *   demo_init()  called when the demo has been set up     demo_end()  called when it is cleared
 *
 * What it can call:
 *
 *   push_all_lights()             switches all lights of the scene off and keeps which of them were on
 *   pop_all_lights()              puts them back as they were
 *   create_object(name, {POS="x y z", SCL="x y z", ROT="x y z", NAME="..."})   puts a model into the scene
 *   create_bg(name)               the same for a background
 *   delete_object(name)           removes a model
 *   object_display(name, on)      shows it or hides it
 *   set_player_weapon(name)       "empty", "net", "club"; anything else: what the player has at present
 *   set_black_in_time(seconds)    fade from black at the start
 *   set_white_out_time(seconds)   fade at the end; 0 for none
 *   set_bgm_start_time(seconds)   when the music of the stage begins; below 0: never
 *   is_gallery()                  whether the demo is shown in the gallery
 *   print(...)                    does nothing in the finished game
 */

#include "game/types.h"
#include "game/scripts/containers.h"
#include "game/scripts/lua.h"

/* A light that push_all_lights has switched off. */
struct SavedLight {
    simd::Octaword name;
    u8 wasOff;                      /* 0x20 */
};                                  /* 0x30 */

struct DemoScript {
    lua_State *state;
    bool initCalled, endCalled;     /* 0x04: each function is called once */
    Vector<SavedLight> lights;      /* 0x08 */
};                                  /* 0x14 */

/* What the player holds in a demo (set_player_weapon). */
enum PlayerWeapon {
    WEAPON_EMPTY = 0,
    WEAPON_NET = 1,
    WEAPON_CLUB = 2,
    WEAPON_PRESENT = 3              /* the one that is selected in the game */
};

extern "C" {
extern DemoScript *demoScript;      /* of the running demo, or 0 */

void DemoScript_construct(DemoScript *self);
u128 demoScript_readVector(const char *text);           /* "x y z"; w is 0 */
}

#endif
