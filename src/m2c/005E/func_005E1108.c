#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
typedef struct { s128 lo, hi; } Name;
Name func_0035AB88(const char *);
void func_00378100(void *, const Name *);
void func_003781D0(void *, void *);
s32 func_0037AB94(const Name *);
Name func_0037BDC8(const char *, const char *);
void func_0037C0D8(const char *);
extern f32 D_00635488;
extern s32 D_006B52D0;
extern s32 D_006B53B0;
extern const char D_00718B08[];
extern const char D_00718B18[];
extern const char D_00718BB0[];
extern const char D_00718BC0[];
extern const char D_00718BC8[];
extern const char D_00718C78[];

void func_005E1108(void *self)
{
    Name names[3];
    Name *key;
    void *node;
    f32 elapsed = M2C_FIELD(self, f32 *, 0x40) + D_00635488;
    M2C_FIELD(self, f32 *, 0x40) = elapsed;
    if (elapsed > 1.0f) {
        func_0037C0D8(D_00718B08);
        names[0] = func_0037BDC8(D_00718BC8, D_00718BC0);
        if (func_0037AB94(names)) {
            key = &names[1];
            node = _Znwj(0x50);
            *key = func_0035AB88(D_00718B18);
            func_00378100(node, key);
            M2C_FIELD(node, s32 *, 0x40) = 0;
            M2C_FIELD(node, s32 **, 0) = &D_006B52D0;
            func_003781D0(self, node);
        } else {
            names[1] = func_0037BDC8(D_00718C78, D_00718BC0);
            if (func_0037AB94(&names[1])) {
                key = &names[2];
                node = _Znwj(0x40);
                *key = func_0035AB88(D_00718BB0);
                func_00378100(node, key);
                M2C_FIELD(node, s32 **, 0) = &D_006B53B0;
                func_003781D0(self, node);
            }
        }
    }
}
