#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

void func_001043E8(void *, s32, u8);
_Bool func_00108AB8(void);
void func_0010CD14(void *);
void *entities_find_0020B130(void *);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
extern const char D_006C0100[];
extern const char D_006C08C0[];

static inline u8 active(void *p) { return M2C_FIELD(p, u32 *, 0x4C) < 2U; }

/* Only the Japanese version uses the part; the later versions pass on -1. */
s32 boss_FakeSpecter_onHit(void *self, void *event, s32 part, s32 value) {
    Name name, lookup;
    /* matching device: keep the default result in t5 across the initial tests. */
    register s32 handled asm("t5");
    s32 equal;
    void **obj;
    void *target;
    typedef s32 (*Test)(void **, void *, s32, s32);

    s32 enabled = func_00108AB8();
    handled = 0;

    if (enabled && active(self)) {
        name = Octaword_fromText(D_006C08C0);
        s128 tag = M2C_FIELD(event, s128 *, 0x10);
        equal = 0;
        /* matching device: clear the equality flag after the first tag load. */
        asm("" : "+r"(equal));
        if (EQ128(tag, name.a) != 0) {
            equal = EQ128((s128) M2C_FIELD(event, s128 *, 0x20), name.b) != 0;
        }
        handled = 0;
        if (!(equal & 0xFF) && M2C_FIELD(self, s32 *, 0x58) != 2) {
#ifdef VERSION_SCPS_15096
            func_001043E8(self, 2, 1);
            if (M2C_FIELD(self, u8 *, 0x130) != 0) {
                lookup = Octaword_fromText(D_006C0100);
                obj = entities_find_0020B130(&lookup);
                Test test = M2C_FIELD(*obj, Test *, 0x18);
                test(obj, event, part, value);
                target = self + 0x540;
            } else {
                target = self + 0x5C0;
            }
            func_0010CD14(target);
#else
            if (M2C_FIELD(self, u8 *, 0x130) != 0) {
                lookup = Octaword_fromText(D_006C0100);
                obj = entities_find_0020B130(&lookup);

                Test test = M2C_FIELD(*obj, Test *, 0x18);
                if ((test(obj, event, -1, value) ^ 1) == 0) {
                    target = self + 0x540;
                    goto activate;
                }
            } else {
                target = self + 0x5C0;
activate:
                func_0010CD14(target);
                func_001043E8(self, 2, 1);
            }
#endif
            handled = 1;
        }
    }
    return handled;
}
