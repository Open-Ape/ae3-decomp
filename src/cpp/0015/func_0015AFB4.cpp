// func_0015AFB4: boot setup of the file/device manager static; registers the device object for the current boot mode.
// Mgr::instance / Obj::instance are function-local statics (names in config/cpp_symbols.txt).
#include "common.h"

extern "C" {
extern s32 D_0063547C;
extern u8 D_006AD4B0[];
extern char D_006CD208[];
extern char D_006CD210[];
extern char D_006CD218[];
}

struct Obj {
    Obj() { vt = D_006AD4B0; f4 = 0; f8 = 0; fC = 0; f28 = 0; b2C = 0; f30 = 0; }
    static Obj &instance() { static Obj s; return s; }
    void setFlag(bool f) { b2C = f; }
    void *vt;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x18];
    s32 f28;
    u8 b2C;
    s32 f30;
};

struct Mgr {
    Mgr();
    static Mgr &instance() { static Mgr s; return s; }
    u8 pad0[4];
    Obj *f4;
    Obj *f8;
    u8 padC[0x3ED - 0xC];
    u8 b3ED;
};

extern "C" {
s32 func_001D9FE0(Mgr *m, const char *s);
s32 func_001DA024(Mgr *m, const char *s);
s32 func_001DA068(Mgr *m, const char *s);
s32 func_001DA0AC(Mgr *m, const char *s);
s32 func_00252E1C(void);
s32 func_00159C20(void);
s32 func_00252AE4(s32, s32);
}

static inline s32 GetMode(void) { return D_0063547C; }

extern "C" void func_0015AFB4(void)
{
    Mgr *m = &Mgr::instance();

    if (GetMode() == 2 || GetMode() == 3) {
        Obj::instance().setFlag(true);
        func_001D9FE0(m, D_006CD208);
        m->f4 = &Obj::instance();
        func_001DA024(m, D_006CD208);
    } else {
        if (GetMode() != 1) {
            if (GetMode() == 4 || GetMode() == 5)
                m->b3ED = 1;
            func_001D9FE0(m, D_006CD210);
            m->f4 = &Obj::instance();
            func_001DA068(m, D_006CD210);
            func_001DA0AC(m, D_006CD218);
            m->f8 = &Obj::instance();
        }
        func_001DA024(m, D_006CD218);
    }
    func_00252AE4(func_00252E1C(), func_00159C20());
}
