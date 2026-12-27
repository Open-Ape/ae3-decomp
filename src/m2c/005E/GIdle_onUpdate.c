#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
typedef struct { s128 lo, hi; } Name;
Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const Name *);
void EntityState_changeTo(void *, void *);
s32 isTriggerOn(const Name *);
Name luaParam_getName(const char *, const char *);
void luaParam_setNamespace(const char *);
extern f32 game_pictureTime;
extern s32 GDownChop_vtable;
extern s32 GUpLaser_vtable;
extern const char D_00718B08[];
extern const char D_00718B18[];
extern const char D_00718BB0[];
extern const char D_00718BC0[];
extern const char D_00718BC8[];
extern const char D_00718C78[];

void GIdle_onUpdate(void *self)
{
    Name names[3];
    Name *key;
    void *node;
    f32 elapsed = M2C_FIELD(self, f32 *, 0x40) + game_pictureTime;
    M2C_FIELD(self, f32 *, 0x40) = elapsed;
    if (elapsed > 1.0f) {
        luaParam_setNamespace(D_00718B08);
        names[0] = luaParam_getName(D_00718BC8, D_00718BC0);
        if (isTriggerOn(names)) {
            key = &names[1];
            node = _Znwj(0x50);
            *key = Octaword_fromText(D_00718B18);
            EntityState_construct_base(node, key);
            M2C_FIELD(node, s32 *, 0x40) = 0;
            M2C_FIELD(node, s32 **, 0) = &GDownChop_vtable;
            EntityState_changeTo(self, node);
        } else {
            names[1] = luaParam_getName(D_00718C78, D_00718BC0);
            if (isTriggerOn(&names[1])) {
                key = &names[2];
                node = _Znwj(0x40);
                *key = Octaword_fromText(D_00718BB0);
                EntityState_construct_base(node, key);
                M2C_FIELD(node, s32 **, 0) = &GUpLaser_vtable;
                EntityState_changeTo(self, node);
            }
        }
    }
}
