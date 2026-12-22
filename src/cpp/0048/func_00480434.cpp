#include "common.h"

struct Object;

/* Layouts inferred from the component initialization calls and the two enable flags. */
struct Part { u8 pad[0xE0]; };
struct Sound { u8 pad[0x7B]; u8 enabled; u8 gap7C[4]; };
struct Object {
    u8 pad[0x130];
    u8 alternate;
    u8 gap131[0xF];
    Part first;
    u8 gap220[0xE0];
    Part second;
    Part third;
    u8 gap4C0[0x80];
    Sound sounds[4];
};

extern "C" {
extern const char D_006BF7D0[], D_006BF7E0[], D_006BF898[], D_006BF8E8[];
extern const char D_006C0480[], D_006C0490[], D_006C04A8[], D_006C0FF0[], D_006C1000[];
/* matching device: pointer types of this caller. */
void func_0010CD14(Part *);
/* matching device: argument types as this caller passes them. */
void func_0010CEF4(Part *, s32);
/* matching device: argument types as this caller passes them. */
void func_0010D13C(Part *, Object *, const char *, s32, s32);
/* matching device: argument types as this caller passes them. */
void func_0010D1AC(Part *, const char *);
/* matching device: argument types as this caller passes them. */
void func_0010D6D4(Sound *, Object *, const char *, s32);
}

static inline void startPart(Part *part, Object *owner, const char *name)
{
    func_0010D13C(part, owner, name, 0, 0x80);
    func_0010CD14(part);
    func_0010CEF4(part, 1);
}

extern "C" void func_00480434(Object *p)
{
    if (p->alternate)
        startPart(&p->first, p, D_006BF7D0);
    else
        startPart(&p->first, p, D_006BF7E0);
    func_0010D13C(&p->second, p, D_006BF898, 8, 8);
    func_0010D1AC(&p->second, D_006C0FF0);
    func_0010D13C(&p->third, p, D_006BF8E8, 0, 0x10);
    func_0010D6D4(&p->sounds[0], p, D_006C0490, 1);
    func_0010D6D4(&p->sounds[1], p, D_006C04A8, 1);
    func_0010D6D4(&p->sounds[2], p, D_006C0480, 1);
    p->sounds[0].enabled = 1;
    p->sounds[2].enabled = 1;
    func_0010D6D4(&p->sounds[3], p, D_006C1000, 0);
}
