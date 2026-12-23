typedef struct lua_State lua_State;
typedef struct {
    lua_State *state;
    unsigned char field04, field05;
    int fields[3];
} Script;
extern Script *D_00649690;
extern void func_0036CD2C(Script *);
extern void lua_pushstring(lua_State *, const char *);
extern void lua_pushcclosure(lua_State *, int (*)(lua_State *), int);
extern void lua_settable(lua_State *, int);
extern char D_006EBF30[]; /* print */
extern int script_print_0051143C(lua_State *);
extern char D_006EBF38[]; /* push_all_lights */
extern int script_push_all_lights(lua_State *);
extern char D_006EBF48[]; /* pop_all_lights */
extern int script_pop_all_lights(lua_State *);
extern char D_006EBF58[]; /* create_object */
extern int script_create_object(lua_State *);
extern char D_006EBF68[]; /* create_bg */
extern int script_create_bg(lua_State *);
extern char D_006EBF78[]; /* delete_object */
extern int script_delete_object(lua_State *);
extern char D_006EBF88[]; /* object_display */
extern int script_object_display(lua_State *);
extern char D_006EBF98[]; /* set_player_weapon */
extern int script_set_player_weapon(lua_State *);
extern char D_006EBFB0[]; /* set_black_in_time */
extern int script_set_black_in_time(lua_State *);
extern char D_006EBFC8[]; /* set_white_out_time */
extern int script_set_white_out_time(lua_State *);
extern char D_006EBFE0[]; /* set_bgm_start_time */
extern int script_set_bgm_start_time(lua_State *);
extern char D_006EBFF8[]; /* is_gallery */
extern int script_is_gallery(lua_State *);

#define BIND(key, callback) \
    lua_pushstring(state, key); \
    lua_pushcclosure(state, callback, 0); \
    lua_settable(state, -10001)

/* Both copies install the same twelve globals. Preserve the stack slot
 * and scheduling of the retail build, including the final non-tail call. */
#define DEFINE_SCRIPT_INIT(name) \
void name(Script *script) \
{ \
    int frame; \
    __asm__("" : "=m"(frame)); \
    func_0036CD2C(script); \
    lua_State *state = script->state; \
    __asm__("" : "+r"(script)); \
    D_00649690 = script; \
    script->fields[1] = 0; \
    script->fields[2] = 0; \
    script->field04 = 0; \
    script->field05 = 0; \
    script->fields[0] = 0; \
    BIND(D_006EBF30, script_print_0051143C); \
    BIND(D_006EBF38, script_push_all_lights); \
    BIND(D_006EBF48, script_pop_all_lights); \
    BIND(D_006EBF58, script_create_object); \
    BIND(D_006EBF68, script_create_bg); \
    BIND(D_006EBF78, script_delete_object); \
    BIND(D_006EBF88, script_object_display); \
    BIND(D_006EBF98, script_set_player_weapon); \
    BIND(D_006EBFB0, script_set_black_in_time); \
    BIND(D_006EBFC8, script_set_white_out_time); \
    BIND(D_006EBFE0, script_set_bgm_start_time); \
    lua_pushstring(state, D_006EBFF8); \
    lua_pushcclosure(state, script_is_gallery, 0); \
    __asm__ volatile(""); \
    lua_settable(state, -10001); \
    __asm__ volatile(""); \
}

DEFINE_SCRIPT_INIT(func_0025F780)
DEFINE_SCRIPT_INIT(func_0025FA0C)
