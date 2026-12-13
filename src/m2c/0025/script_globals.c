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
extern int func_0051143C(lua_State *);
extern char D_006EBF38[]; /* push_all_lights */
extern int func_00511444(lua_State *);
extern char D_006EBF48[]; /* pop_all_lights */
extern int func_00511590(lua_State *);
extern char D_006EBF58[]; /* create_object */
extern int func_00511674(lua_State *);
extern char D_006EBF68[]; /* create_bg */
extern int func_00511E24(lua_State *);
extern char D_006EBF78[]; /* delete_object */
extern int func_00511ED0(lua_State *);
extern char D_006EBF88[]; /* object_display */
extern int func_00511F30(lua_State *);
extern char D_006EBF98[]; /* set_player_weapon */
extern int func_00512000(lua_State *);
extern char D_006EBFB0[]; /* set_black_in_time */
extern int func_00511FD8(lua_State *);
extern char D_006EBFC8[]; /* set_white_out_time */
extern int func_00511FB0(lua_State *);
extern char D_006EBFE0[]; /* set_bgm_start_time */
extern int func_00512088(lua_State *);
extern char D_006EBFF8[]; /* is_gallery */
extern int func_00511640(lua_State *);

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
    BIND(D_006EBF30, func_0051143C); \
    BIND(D_006EBF38, func_00511444); \
    BIND(D_006EBF48, func_00511590); \
    BIND(D_006EBF58, func_00511674); \
    BIND(D_006EBF68, func_00511E24); \
    BIND(D_006EBF78, func_00511ED0); \
    BIND(D_006EBF88, func_00511F30); \
    BIND(D_006EBF98, func_00512000); \
    BIND(D_006EBFB0, func_00511FD8); \
    BIND(D_006EBFC8, func_00511FB0); \
    BIND(D_006EBFE0, func_00512088); \
    lua_pushstring(state, D_006EBFF8); \
    lua_pushcclosure(state, func_00511640, 0); \
    __asm__ volatile(""); \
    lua_settable(state, -10001); \
    __asm__ volatile(""); \
}

DEFINE_SCRIPT_INIT(func_0025F780)
DEFINE_SCRIPT_INIT(func_0025FA0C)
