#include "common.h"
#include "m2c_macros.h"

void boss_bossBase_destruct_base(void *);
M2C_UNK func_0010A360();
M2C_UNK func_0010C83C();
M2C_UNK func_0010CE28();
M2C_UNK func_0010D608();
M2C_UNK func_00443348();
extern s32 D_006A3010[];
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006A34F0;
extern void _ZdlPv(void *);

/* Offset of a field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes
   later in the others, and is 0x20 bytes smaller between 0x184 and 0x1C0. */
#ifdef VERSION_SCPS_15096
#define AT(offset) ((offset) >= 0x1C0 ? (offset) - 0x30 : (offset) - 0x10)
#else
#define AT(offset) (offset)
#endif

static __inline__ __attribute__((always_inline)) void destroy(void *arg0) {
    M2C_FIELD(arg0, void **, 0) = D_006A3010;
#ifdef VERSION_SCPS_15096
    M2C_FIELD(arg0, void **, 0x124) = &D_006A3010[0x84/4];
    M2C_FIELD(arg0, void **, 0x128) = &D_006A3010[0xB0/4];
    M2C_FIELD(arg0, void **, 0x12C) = &D_006A3010[0xC0/4];
#else
    M2C_FIELD(arg0, void **, 4) = &D_006A3010[0x70/4];
    M2C_FIELD(arg0, void **, 8) = &D_006A3010[0x80/4];
    M2C_FIELD(arg0, void **, 0x10) = &D_006A3010[0xA4/4];
#endif
    M2C_FIELD(arg0, M2C_UNK **, AT(0x1D00)) = &D_006A3280;
    M2C_FIELD(arg0, M2C_UNK **, AT(0x1CE0)) = &D_006A3280;
    func_00443348(arg0 + AT(0x1CA0));
    func_0010A360(arg0 + AT(0x1C80));
    M2C_FIELD(arg0, M2C_UNK **, AT(0x1C00)) = &D_006A3280;
    if (arg0 != (void *)-AT(0x1BC0)) {
        u8 *p = (u8 *)arg0 + AT(0x1BFC);
loop_2:
        if ((u8 *)arg0 + AT(0x1BC0) != p) {
            p -= 0x14;
            M2C_FIELD(*(void **)p, void (**)(void *), 8)(p);
            goto loop_2;
        }
    }
    func_0010D608(arg0 + AT(0x1B40));
    func_0010D608(arg0 + AT(0x1AC0));
    func_0010D608(arg0 + AT(0x1A40));
    func_0010D608(arg0 + AT(0x19C0));
    func_0010D608(arg0 + AT(0x1940));
    func_0010D608(arg0 + AT(0x18C0));
    func_0010D608(arg0 + AT(0x1840));
    func_0010D608(arg0 + AT(0x17C0));
    func_0010D608(arg0 + AT(0x1740));
    func_0010D608(arg0 + AT(0x16C0));
    func_0010D608(arg0 + AT(0x1640));
    func_0010D608(arg0 + AT(0x15C0));
    func_0010D608(arg0 + AT(0x1540));
    func_0010D608(arg0 + AT(0x14C0));
    func_0010D608(arg0 + AT(0x1440));
    func_0010D608(arg0 + AT(0x13C0));
    func_0010D608(arg0 + AT(0x1340));
    func_0010D608(arg0 + AT(0x12C0));
    func_0010D608(arg0 + AT(0x1240));
    func_0010D608(arg0 + AT(0x11C0));
    func_0010D608(arg0 + AT(0x1140));
    func_0010D608(arg0 + AT(0x10C0));
    func_0010D608(arg0 + AT(0x1040));
    M2C_FIELD(arg0, M2C_UNK **, AT(0xFF0)) = &D_006A34F0;
    func_0010C83C(arg0 + AT(0xFF0));
    func_0010CE28(arg0 + AT(0xF10));
    func_0010CE28(arg0 + AT(0xE30));
    func_0010CE28(arg0 + AT(0xD50));
    func_0010CE28(arg0 + AT(0xC70));
    func_0010CE28(arg0 + AT(0xB90));
    func_0010CE28(arg0 + AT(0xAB0));
    func_0010CE28(arg0 + AT(0x9D0));
    func_0010CE28(arg0 + AT(0x8F0));
    func_0010CE28(arg0 + AT(0x810));
    func_0010CE28(arg0 + AT(0x730));
    func_0010CE28(arg0 + AT(0x650));
    func_0010CE28(arg0 + AT(0x570));
    func_0010CE28(arg0 + AT(0x480));
    func_0010CE28(arg0 + AT(0x3A0));
    func_0010CE28(arg0 + AT(0x2C0));
    M2C_FIELD(arg0, M2C_UNK **, AT(0x240)) = &D_006A32A8;
    {
        void (*fp)(void *) = boss_bossBase_destruct_base;
        fp(arg0 + AT(0x10));
    }
}

void func_00444234(void *arg0) {
    destroy(arg0);
}

void func_00444444(void *arg0) {
    destroy(arg0);
    _ZdlPv(arg0);
}
