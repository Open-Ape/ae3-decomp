#include "common.h"

typedef struct lua_State lua_State;
const char *lua_tostring(lua_State *, s32);
s32 strcmp(const char *, const char *);

extern const char D_006E2E68[], D_006E2E78[], D_006E2E90[], D_006E2EA0[];
extern const char D_006E2EB0[], D_006E2EC0[], D_006E2ED0[], D_006E2740[];
extern const char D_006E2ED8[], D_006E2EE0[], D_006E2EF0[], D_006E2F08[];
extern const char D_006E2D88[], D_006E2F18[], D_006E2F28[], D_006E2F40[];
extern const char D_006E2F50[], D_006E2F60[], D_006E2B10[], D_006E2F68[];
extern const char D_006E2F70[];

s32 script_c_ctrl_anim_replay(lua_State *);
s32 script_c_ctrl_anim_roller_play(lua_State *);
s32 script_c_ctrl_trig_access(lua_State *);
s32 script_c_ctrl_trig_wait(lua_State *);
s32 script_c_ctrl_weapon_spawn(lua_State *);
s32 script_c_ctrl_monkey_cap_wait(lua_State *);
s32 script_c_ctrl_wait(lua_State *);
s32 script_c_ctrl_se(lua_State *);
s32 script_c_ctrl_se_stop(lua_State *);
s32 script_c_ctrl_add_entity_se(lua_State *);
s32 script_c_ctrl_kick_entity_effect(lua_State *);
s32 script_c_ctrl_kick_entity_se(lua_State *);
s32 script_c_ctrl_message(lua_State *, s32);
s32 script_c_ctrl_mgs_signal_alert(lua_State *);
s32 script_c_ctrl_message_wait(lua_State *);
s32 script_c_ctrl_path_replay(lua_State *);
s32 script_c_ctrl_value(lua_State *);
s32 script_c_ctrl_onDamage(lua_State *);
s32 script_c_ctrl_print(lua_State *);
s32 script_c_ctrl_quake(lua_State *);

s32 script_c_ctrl(lua_State *L)
{
    const char *command = lua_tostring(L, 1);

    if (!strcmp(command, D_006E2E68))
        return script_c_ctrl_anim_replay(L);
    if (!strcmp(command, D_006E2E78))
        return script_c_ctrl_anim_roller_play(L);
    if (!strcmp(command, D_006E2E90))
        return script_c_ctrl_trig_access(L);
    if (!strcmp(command, D_006E2EA0))
        return script_c_ctrl_trig_wait(L);
    if (!strcmp(command, D_006E2EB0))
        return script_c_ctrl_weapon_spawn(L);
    if (!strcmp(command, D_006E2EC0))
        return script_c_ctrl_monkey_cap_wait(L);
    if (!strcmp(command, D_006E2ED0))
        return script_c_ctrl_wait(L);
    if (!strcmp(command, D_006E2740))
        return script_c_ctrl_se(L);
    if (!strcmp(command, D_006E2ED8))
        return script_c_ctrl_se_stop(L);
    if (!strcmp(command, D_006E2EE0))
        return script_c_ctrl_add_entity_se(L);
    if (!strcmp(command, D_006E2EF0))
        return script_c_ctrl_kick_entity_effect(L);
    if (!strcmp(command, D_006E2F08))
        return script_c_ctrl_kick_entity_se(L);
    if (!strcmp(command, D_006E2D88))
        return script_c_ctrl_message(L, 0);
    if (!strcmp(command, D_006E2F18))
        return script_c_ctrl_message(L, 1);
    if (!strcmp(command, D_006E2F28))
        return script_c_ctrl_mgs_signal_alert(L);
    if (!strcmp(command, D_006E2F40))
        return script_c_ctrl_message_wait(L);
    if (!strcmp(command, D_006E2F50))
        return script_c_ctrl_path_replay(L);
    if (!strcmp(command, D_006E2F60))
        return script_c_ctrl_value(L);
    if (!strcmp(command, D_006E2B10))
        return script_c_ctrl_onDamage(L);
    if (!strcmp(command, D_006E2F68))
        return script_c_ctrl_print(L);
    if (!strcmp(command, D_006E2F70))
        return script_c_ctrl_quake(L);
    return 1;
}
