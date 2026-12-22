#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
M2C_UNK func_0038D280();                     /* extern */
void func_0038D2DC(void *, s32);                /* extern */
M2C_UNK func_0038D610();            /* extern */
M2C_UNK func_0038DA5C();            /* extern */
M2C_UNK func_0038E0F4();            /* extern */
s32 func_0038E4BC();                /* extern */
void func_0038F6A8(void *, s32, f32, f32, f32, f32);
s32 func_0038FCC4(); /* extern */
void **func_0041B800();                      /* extern */
extern void **D_006A3320;
extern M2C_UNK D_006F8650;
extern M2C_UNK D_006F8660;
extern M2C_UNK D_006F8C58;
extern void *D_006F8C60;
extern void *D_006F8C70;
extern void *D_006F8C78;
extern void *D_006F8C80;
extern void *D_006F8C88;
extern void *D_006F8C90;
extern void *D_006F8C98;
extern void *D_006F8CA0;
extern void *D_006F8CA8;

void func_00540CCC(void *arg0) {
    f32 var_f20;
    s32 i;
    s32 *p;

    p = (s32 *)func_0041B800(0x1C);
    p[0] = 0;
    p[2] = 0;
    p[1] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    M2C_FIELD(arg0, s32 **, 0) = p;
    if (D_006A3320 != NULL) {
        goto block_2;
    }
    D_006A3320 = func_0041B800(1);
block_2:
    {
        s32 r;
        void *a = D_006A3320;
        var_f20 = 1.0f;
        r = func_0038FCC4(a, &D_006F8C58, &D_006F8650, &D_006F8660);
        func_0038D2DC(p, r);
    }
    func_0038D610(p, 0xF);
    func_0038DA5C(M2C_FIELD(arg0, void ***, 0), 0xC);
    func_0038E0F4(M2C_FIELD(arg0, void ***, 0), 5);
    func_0038D280(M2C_FIELD(arg0, void ***, 0));
    M2C_FIELD(arg0, f32 *, 4) = M2C_FIELD(*M2C_FIELD(arg0, void ***, 0), f32 *, 8) - var_f20;
    M2C_FIELD(arg0, f32 *, 8) = 0.0f;
    M2C_FIELD(arg0, s32 *, 0x24) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8C60);
    M2C_FIELD(arg0, s32 *, 0x28) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8C70);
    M2C_FIELD(arg0, s32 *, 0x2C) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8C78);
    M2C_FIELD(arg0, s32 *, 0x30) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8C80);
    M2C_FIELD(arg0, s32 *, 0x34) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8C88);
    M2C_FIELD(arg0, s32 *, 0x38) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8C90);
    M2C_FIELD(arg0, s32 *, 0x3C) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8C98);
    M2C_FIELD(arg0, s32 *, 0x40) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8CA0);
    M2C_FIELD(arg0, s32 *, 0x44) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8CA8);
    func_0038F6A8(M2C_FIELD(arg0, void ***, 0), func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8C60), 0.0f, var_f20, 0.0f, 0.0f);
    i = 0;
loop_3:
    {
        f32 fi = (f32) i;
        void *t = arg0 + (i * 4);
        i += 1;
        M2C_FIELD(t, f32 *, 0xC) = (f32) ((fi * 0.1f) + 0.54f);
    }
    if (i < 6) {
        goto loop_3;
    }
    M2C_FIELD(arg0, s8 *, 0x48) = 0;
}
