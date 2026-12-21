#include "m2c_ee_packed.h"
#include "quadword_pair.h"

namespace MenuSelection {


/* Partial layouts inferred from the selection updates and menu labels. */
struct Entry {
    u8 pad[0x24];
    s32 value;
    u8 pad28[4];
    u8 increasing;
};
struct Controller {
    u8 pad[0x174];
    s32 state;
};

extern "C" {
extern s32 D_00699D38, D_00731234;
extern void *D_006A5B08, *D_00731238;
extern char D_006CBDC0[], D_006CC910[], D_006CC920[];
extern QuadwordPair D_006CC7B0, D_006CC7D0, D_006CC7F0, D_006CC810;
extern QuadwordPair D_006CC830, D_006CC850, D_006CC870, D_006CC890;
extern QuadwordPair D_006CC8B0, D_006CC8D0, D_006CC8F0;
Entry *func_001524C0(Controller *, s16);
s32 func_00152250(Controller *, s32);
s32 func_00362178(const QuadwordPair *);
s32 func_0038AA78(s32 *, s32);
void func_0038ADB4(void *);
s32 func_0038AE10(void *, s32, s32);
void func_0038B5C0(void *, s32, char *, char *, QuadwordPair *);
void *func_0038BB5C(void *, s32);
s32 func_0037052C(void *);
void *func_003704E8(void *);
void func_001E7458(void *, s32);
void func_0038B954(void *, s32, s32);
void func_0038B048(void *, s32);
void func_0038C780(void *);
void func_0038C7A0(void *);
void func_0038C7B4(void *, s32, u8, u8);
void func_0038CB18(void *, s128);
void func_0038CB90(void *, s32, f32);
void func_0038CCB0(void *);
void func_0038CC98(void *);
s32 func_0038CC8C(void *);
}

static inline void *manager()
{
    if (!D_006A5B08) {
        void *p = ::operator new(0x1000);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}

extern "C" s32 func_00159028(Controller *self)
{
    QuadwordPair key;
    Entry *entry = func_001524C0(self, 9);
    void *mgr = manager();
    s32 *input = &D_00699D38;
    if (D_00731234 == -1) {
        if (func_0038AA78(input, 0) == 5) {
            D_00731234 = func_0038AE10(mgr, 4, 6);
            key = D_006CC7B0;
            func_00362178(&key);
            if (entry->value == 0) {
                key = D_006CC7D0;
                func_0038B5C0(mgr, D_00731234, D_006CBDC0, D_006CC910, &key);
            } else if (entry->value == 1) {
                key = D_006CC7F0;
                func_0038B5C0(mgr, D_00731234, D_006CBDC0, D_006CC920, &key);
            }
            if ((u8)func_0037052C(func_0038BB5C(mgr, D_00731234)))
                func_001E7458(func_003704E8(func_0038BB5C(mgr, D_00731234)), 1);
            func_0038B954(mgr, D_00731234, 1);
            void *p = ::operator new(0x30);
            func_0038C780(p);
            D_00731238 = p;
            func_0038C7B4(p, 6, 1, 0);
            /* matching device: pack the four position lanes in an EE argument register. */
            func_0038CB18(D_00731238, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
            func_0038CB90(D_00731238, 1, 1.0f);
        } else if (func_00152250(self, 1)) {
            if (entry->value != 1) {
                key = D_006CC810;
                func_00362178(&key);
                entry->increasing = 1;
                entry->value++;
            }
        } else if (func_00152250(self, 0) && entry->value != 0) {
            key = D_006CC830;
            func_00362178(&key);
            entry->increasing = 0;
            entry->value--;
        }
    } else {
        func_0038CCB0(D_00731238);
        func_0038CC98(D_00731238);
        if (func_0038AA78(input, 0) == 5) {
            func_0038B048(mgr, D_00731234);
            D_00731234 = -1;
            key = D_006CC850;
            func_00362178(&key);
            if (func_0038CC8C(D_00731238)) {
                if (entry->value == 0) {
                    self->state = 1;
                    key = D_006CC870;
                    func_00362178(&key);
                } else if (entry->value == 1) {
                    self->state = 2;
                    key = D_006CC890;
                    func_00362178(&key);
                }
            }
            if (D_00731238) {
                void *p = D_00731238;
                func_0038C7A0(p);
                ::operator delete(p);
            }
        } else if (func_0038AA78(input, 0) == 6) {
            func_0038CB90(D_00731238, 1, 0.2f);
            key = D_006CC8B0;
            func_00362178(&key);
        } else if (func_0038AA78(input, 0) == 3) {
            func_0038CB90(D_00731238, 0, 0.2f);
            key = D_006CC8D0;
            func_00362178(&key);
        } else if (func_0038AA78(input, 0) == 4) {
            func_0038CB90(D_00731238, 1, 0.2f);
            key = D_006CC8F0;
            func_00362178(&key);
        }
    }
    return D_00731234 != -1;
}

} // namespace MenuSelection
