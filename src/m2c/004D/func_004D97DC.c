#include "common.h"

typedef struct {
    u8 pad[8];
    s32 next;
    u8 flag;
    s32 frame;
    s32 pad14;
    s32 data, id;
} State;

extern char D_0062F040[], D_006DFB00[], D_006DFAB8[], D_006DFB10[];
extern s32 D_00635480;
s32 func_0036CC3C(char *);
s32 func_0036EDAC(s32, void *, void *);
void func_0036CC44(void *, s32, s32, s32);
s32 func_001037E0(void);
void func_00435D60(s32);
s32 snprintf(char *, u32, const char *, ...);
s32 *func_0028A31C(void);
s32 func_0028A3D0(s32 *, const char *, s32, s32);
void func_0026CF50(f32);
void func_0028A554(s32 *, s32, s32 *, s32 *);
void func_0031A7D8(s32, s32, s32, s32, s32, s32, u8);
void func_0015B73C(void);
void func_0028A7E8(s32 *, s32, s32);
void func_0036EDE8(s32);

s32 func_004D97DC(State *s)
{
    if (s->frame == 0) {
        char name[32];
        s32 size = func_0036CC3C(D_0062F040);
        s->data = func_0036EDAC(size, D_006DFB00, D_006DFAB8);
        func_0036CC44(D_0062F040, func_001037E0(), s->data, size);
        func_00435D60(0);
        snprintf(name, sizeof(name), D_006DFB10, s->data);
        s->id = func_0028A3D0(func_0028A31C(), name, s->data, 0);
        if (!s->flag)
            func_0026CF50(0.1f);
    } else {
        s32 width, height;
        func_0028A554(func_0028A31C(), s->id, &width, &height);
        /* matching device: keep the selected Y coordinate in a2. */
        register s32 y asm("a2") = 128;
        if (D_00635480 == 1)
            y = 146;
        /* matching device: keep the centered Y in t7 until the fixed-point shift. */
        register s32 pos asm("t7") = 2048 + y;
        s32 scaled;
        asm("sll %0,%1,4" : "=&r"(scaled) : "r"(pos));
        func_0031A7D8(s->id, (2048 - width / 2) * 16, scaled, 0x80808080, -1, 13, 0);
    }
    if (s->frame < 15) {
        s->frame++;
        return 0;
    }
    if (s->flag)
        func_0015B73C();
    func_0028A7E8(func_0028A31C(), s->id, 0);
    func_0036EDE8(s->data);
    return s->next;
}
