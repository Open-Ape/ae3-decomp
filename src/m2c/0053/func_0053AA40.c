#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
s32 func_001E497C(s32);
void func_00202DE8(f32, f32);
void func_00254E68();
void func_00255B34(void);
void func_0036EDFC();
s32 func_003704E8(s32);
void func_0038D9CC();
void func_0038F10C(void **, f32);
void func_0038F3CC(void **, f32);
void func_0038F560(void **, f32);
void func_0038F858(void **, f32, f32, f32);
void func_0049C150();
void func_0053AC18(void *);
void func_0053AF2C(void *);
void func_0053AF98(void *);
void func_0053B81C(void *);
void func_0053B8C0(void *, void *);
extern u8 D_00692610;
extern u8 D_00692611;
extern M2C_UNK D_006F44B0;
extern M2C_UNK D_006F44B8;
extern M2C_UNK D_0073FEF0;

void func_0053AA40(void *self) {
    /* The two tree iterators occupy stack slots 16 bytes apart. */
    struct { void *cur; u8 gap[12]; void *end; } iter;
    f32 value;
    s32 state;
    void *buffer;
    s32 next;
    void **object;
    void *entry;
    void *first;
    void *end;
    void *sentinel;

    state = M2C_FIELD(self, s32 *, 0x10);
    switch (state) {
    case 0:
        if (M2C_FIELD(self, u8 *, 5) != 0) {
            func_00255B34();
            if (D_00692610 != 0) {
                func_0036EDFC(&D_006F44B0);
            }
            buffer = _Znwj(0x40);
            func_00254E68(buffer, &D_006F44B8);
            M2C_FIELD(self, void **, 8) = buffer;
            func_00202DE8(0.4f, 0.33f);
            next = 3;
set_state:
            M2C_FIELD(self, s32 *, 0x10) = next;
        }
        break;
    case 3:
        func_0053AF98(self);
        M2C_FIELD(self, s32 *, 0x10) = 1;
        break;
    case 2:
        func_0053AC18(self);
        break;
    case 1:
        if (D_00692611 != 0) {
            func_0053B8C0(self, &D_0073FEF0);
            D_00692611 = 0;
        }
        sentinel = M2C_FIELD(self, void **, 0xAC);

        first = M2C_FIELD(sentinel, void **, 8);
        iter.end = sentinel;
        iter.cur = first;

        if (first != sentinel) {
            do {
                entry = M2C_FIELD(iter.cur, void **, 0x14);
                object = M2C_FIELD(entry, void ***, 0);
                value = M2C_FIELD(entry, f32 *, 4);
                func_0038D9CC(object, 8);
                func_0038F10C(object, value);
                func_0038F560(object, value);
                func_0038F858(object, value, 1.0f, 1.0f);
                func_0038F3CC(object, value);
                func_0053AF2C(entry);
                func_0049C150(&iter.cur);
                end = M2C_FIELD(self, void **, 0xAC);
                iter.end = end;
            } while (iter.cur != end);
        }

        if (func_001E497C(func_003704E8(M2C_FIELD(self, s32 *, 0xBC))) != 0) {
            func_0053B81C(self);
            next = 2;
            goto set_state;
        }
        break;
    }
}
