/* matching device: -mno-check-zero-division keeps the time calculations free of division traps. */
#include "common.h"
#include "m2c_macros.h"

/* Layouts inferred from the 0x1C allocation, frame read and five decimal digit updates. */
struct Data { u8 pad[8]; f32 limit; };
struct Group {
    Data *data;
    s32 a, b, c, d, e, f;
    /* matching device: initialize all six fields before storing the group pointer. */
    Group() { data = 0; b = 0; a = 0; c = 0; d = 0; e = 0; }
};

extern "C" {
void func_0038D280(Group *);
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038E0F4(Group *, s32);
s32 func_0038E4BC(Group *, const char *);
s32 func_0038FCC4(void *, const char *, const char *, const char *);
extern s32 D_00647C58;
extern void *D_006A3320;
extern const char D_006E5D90[], D_006E5DA0[], D_006E6088[];
extern const char D_006E60A0[], D_006E60A8[], D_006E60B0[], D_006E60B8[], D_006E60C0[];
}

extern "C" void func_004EDB48(void *self)
{
    Group *g = new Group;
    M2C_FIELD(self, Group **, 0) = g;
    if (D_006A3320 == NULL) {
        D_006A3320 = ::operator new(1);
    }
    func_0038D2DC(g, func_0038FCC4(D_006A3320, D_006E6088, D_006E5D90, D_006E5DA0));
    func_0038D610(g, 0x11);
    func_0038DA5C(M2C_FIELD(self, Group **, 0), 0xC);
    func_0038E0F4(M2C_FIELD(self, Group **, 0), 5);
    func_0038D280(M2C_FIELD(self, Group **, 0));
    Group *current = M2C_FIELD(self, Group **, 0);
    f32 frame = current->data->limit;
    M2C_FIELD(self, s32 *, 0xC) = 0;
    M2C_FIELD(self, f32 *, 8) = 0;
    M2C_FIELD(self, f32 *, 4) = (f32) (frame - 1.0f);
    M2C_FIELD(self, s32 *, 0x10) = func_0038E4BC(current, D_006E60A0);
    M2C_FIELD(self, s32 *, 0x14) = func_0038E4BC(M2C_FIELD(self, Group **, 0), D_006E60A8);
    M2C_FIELD(self, s32 *, 0x18) = func_0038E4BC(M2C_FIELD(self, Group **, 0), D_006E60B0);
    M2C_FIELD(self, s32 *, 0x1C) = func_0038E4BC(M2C_FIELD(self, Group **, 0), D_006E60B8);
    M2C_FIELD(self, s32 *, 0x20) = func_0038E4BC(M2C_FIELD(self, Group **, 0), D_006E60C0);
    M2C_FIELD(self, bool *, 0x38) = 0;
    M2C_FIELD(self, bool *, 0x3C) = 0;
    M2C_FIELD(self, bool *, 0x3B) = 0;
    M2C_FIELD(self, bool *, 0x3A) = 0;
    M2C_FIELD(self, bool *, 0x39) = 0;
    M2C_FIELD(self, s32 *, 0x24) = D_00647C58 % 100 / 10;
    M2C_FIELD(self, s32 *, 0x28) = D_00647C58 / 100 % 60 % 10;
    M2C_FIELD(self, s32 *, 0x2C) = D_00647C58 / 100 % 60 / 10;
    M2C_FIELD(self, s32 *, 0x30) = D_00647C58 / 6000 % 60 % 10;
    M2C_FIELD(self, s32 *, 0x34) = D_00647C58 / 6000 % 60 / 10;
}
