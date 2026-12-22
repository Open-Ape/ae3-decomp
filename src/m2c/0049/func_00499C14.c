#include "m2c_ee_packed.h"
#include "quadword_pair.h"

/* Inferred from the eight handles at 0x18 and the 33-byte name tables. */
typedef struct {
    u8 pad[8];
    s32 page;
    u8 padC[8];
    s32 first;
    s32 handles[8];
} Panel;

s32 func_0012FF24(void *, s32);
void func_001E744C(void *, s32);
u8 func_001E7470(void *);
void func_001E7484(void *, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, m2c_ee_v4si);
#else
void func_001E7614(void *, m2c_ee_v4si, u8);
#endif
void func_001E7708(void *, m2c_ee_v4si);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
void func_001F0268(void *);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
extern void *D_006A5AAC;
extern char D_006CB608[], D_006CBA90[];
extern char D_00633458[][33], D_00633648[][33], D_00633838[][33];
extern QuadwordPair D_006CB9F0, D_006CBA10, D_006CBA30, D_006CBA50, D_006CBA70;

void func_00499C14(Panel *panel, u8 clear)
{
    QuadwordPair row;
    s32 i, index, count;

    for (i = 0; i < 8; i++) {
        if (func_0037052C(panel->handles[i]) & 0xFF) {
            func_001F0268((void *)func_003704E8(panel->handles[i]));
        }
    }
    if (clear)
        return;

    /* matching device: keep the two 15-entry page cases separate. */
    switch (panel->page) {
    case 1: count = 15; break;
    case 2: count = 15; break;
    case 3: count = 30; break;
    default: count = 0; break;
    }
    index = panel->first;
    count -= index;
    if (count >= 8)
        count = 8;

    for (i = 0; i < count; i++) {
        s32 *slot = &panel->handles[i];
        switch (panel->page) {
        case 0:
            return;
        case 1:
            row = D_006CB9F0;
            *slot = func_001E8BE8(D_006CB608, D_00633458[index], row);
            break;
        case 2:
            row = D_006CBA10;
            *slot = func_001E8BE8(D_006CB608, D_00633648[index], row);
            break;
        case 3:
            if (panel->first + i >= 25) {
                if (func_0012FF24(D_006A5AAC, 20)) {
                    row = D_006CBA30;
                    *slot = func_001E8BE8(D_006CB608, D_00633838[index], row);
                } else {
                    row = D_006CBA50;
                    *slot = func_001E8BE8(D_006CB608, D_006CBA90, row);
                }
            } else {
                row = D_006CBA70;
                *slot = func_001E8BE8(D_006CB608, D_00633838[index], row);
            }
            break;
        }
        index++;
        func_001E744C((void *)func_003704E8(*slot), 1);
        func_001E7470((void *)func_003704E8(*slot));
        func_001E7484((void *)func_003704E8(*slot), 1);
#ifdef VERSION_SCPS_15096
        func_001E7614((void *)func_003704E8(*slot),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(48.0f, i * 28 + 164, 1.0f, 1.0f));
#else
        func_001E7614((void *)func_003704E8(*slot),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(48.0f, i * 28 + 164, 1.0f, 1.0f), 0);
#endif
        func_001E7708((void *)func_003704E8(*slot),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(0.5f, 0.48f, 1.0f, 0.0f));
    }
}
