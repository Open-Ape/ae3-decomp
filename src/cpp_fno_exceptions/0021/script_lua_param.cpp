#include "common.h"

/* matching device: -fno-exceptions keeps only normal string destruction paths. */
/* Inferred string representation with three words before the character data. */
struct Alloc { char pad; Alloc() {} } __attribute__((aligned(16)));
struct Rep { u32 length, capacity; s32 refs; };
struct String;
struct lua_State;
extern "C" {
void func_00627128(String *, const char *, const Alloc *);
void func_00626D48(Rep *, Alloc *);
void func_00626C70(Alloc *);
void func_00626C68(String *);
s32 memcmp(const void *, const void *, u32);
void lua_pushnil(lua_State *);
s32 lua_next(lua_State *, s32);
s32 lua_type(lua_State *, s32);
const char *lua_tostring(lua_State *, s32);
s32 lua_toboolean(lua_State *, s32);
f32 lua_tonumber(lua_State *, s32);
void lua_settop(lua_State *, s32);
void func_0037BA84(const char *, bool);
void func_0037B768(const char *, f32);
void func_0037BCB8(const char *, const char *);
void func_0037C0D8(const char *);
extern const char D_006E2FF0[];
}

/* matching device: compare the lengths by reference, as in the string helper. */
static inline const u32 &shorter(const u32 &a, const u32 &b)
{
    if (b < a) return b;
    return a;
}

struct String {
    char *data;

    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String() {
        Alloc a;
        func_00626D48(rep(), &a);
        func_00626C70(&a);
        func_00626C68(this);
    }

    Rep *rep() const { return (Rep *)data - 1; }
    bool operator==(const String &rhs) const {
        const u32 n = rep()->length, m = rhs.rep()->length;
        s32 r = memcmp(data, rhs.data, shorter(n, m));
        if (!r)
            r = n - m;
        return r == 0;
    }
} __attribute__((aligned(16)));

extern "C" void script_lua_param(lua_State *state)
{
    lua_pushnil(state);
    while (lua_next(state, 1)) {
        s32 type = lua_type(state, -1);
        const char *key = lua_tostring(state, -2);
        switch (type) {
        case 1:
            func_0037BA84(key, lua_toboolean(state, -1) != 0);
            break;
        case 3:
            func_0037B768(key, lua_tonumber(state, -1));
            break;
        case 4: {
            String name(key);
            if (name == String(D_006E2FF0))
                func_0037C0D8(lua_tostring(state, -1));
            else
                func_0037BCB8(key, lua_tostring(state, -1));
            break;
        }
        }
        lua_settop(state, -2);
    }
}
