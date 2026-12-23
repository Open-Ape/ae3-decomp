#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 a, b; } Key;
s32 func_00165578(void *, const Key *, s128);
M2C_UNK func_0020A7C8();
s32 func_00271764(void);
void func_0027651C(void *, s32);
s32 func_00277D0C(void *, const void *, s128 *);
s32 func_0036252C(const Key *, s128, s32, s32, u8, s32, u8, f32);
void func_00371424(s32 *, s32, s32);
void func_00441F40(void *);
M2C_UNK *func_004A06CC(void);
extern const Key D_006D2760, D_00733390;

s32 func_0019C9E8(void *arg0) {
    s128 sp[4];
    /* matching device: align the temporary with the two key copies. */
    u8 instance[16] __attribute__((aligned(16)));
    Key key;
    Key sound;
    void *child;

    func_00441F40(sp);
    func_00277D0C(M2C_FIELD(arg0, void **, 0x1C), func_004A06CC(), sp);
    key = D_00733390;
    func_00165578(instance, &key, sp[3]);
    sound = D_006D2760;
    func_0036252C(&sound, sp[3], 0x40, 0x40, 0, 0, 0, 1.0f);
    func_0027651C(M2C_FIELD(arg0, void **, 0x1C), 0);
    child = M2C_FIELD(arg0, void **, 0x1C);
    M2C_FIELD(child, s32 *, 0xA4) = 0;
    M2C_FIELD(child, _Bool *, 0xA2) = 0;
    func_0020A7C8(&sp[3], 0, M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s32 *, 0x254), 0);

    func_00371424((s32 *)func_00271764(), M2C_FIELD(arg0, s32 *, 4) + 0x10, 1);
    M2C_FIELD(arg0, _Bool *, 0x7EC) = 0;
    return 0;
}
