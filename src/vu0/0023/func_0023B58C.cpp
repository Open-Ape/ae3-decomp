/* Resets an animation player: identity matrix, no clips in its four slots (clip -1, speed 1, flags 7) and no
   buffers. Names are inferred. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1) row. */
register v4sf unit asm("vf0");

/* matching device: the second row has the 64-bit lane type its shuffles return; the store order depends on it. */
struct Matrix {
    v4si x;
    v2di y;
    v4si z, w;
};

extern "C" void func_00441F40(Matrix *);

struct Player {
    s32 head[4];
    s32 clip[4];
    f32 speed[4];
    s32 frame[4];
    s32 flags[4];
    s32 pad50[2];
    bool visible;
    bool ready;
    s32 words[6];
    u8 pad74[12];
    v4si x;
    v2di y;
    v4si z, w;
    u8 padC0[0x60];
    s32 f120, f124, f128, f12C, f130, f134;
};

extern "C" void func_0023B58C(Player *self)
{
    Matrix copy, m;
    func_00441F40(&m);
    v2di z = (v2di)(u128)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    self->head[0] = 0;
    s32 *slot = (s32 *)self;
    self->head[1] = 0;
    self->head[2] = 0;
    self->head[3] = 0;
    self->y = r1;
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    /* matching device: the third and fourth rows are held in the original registers t4 and t7. */
    register v4si r2 asm("t4") = __builtin_mips5900_prot3w(r0);
    /* matching device: empty links chain the second row to the third. They emit nothing and only make the scheduler
       start the row store and both rotates before the clears that follow. */
    asm("" : "+r"(r1));
    asm("" : "+r"(r1));
    asm("" : "+r"(r2) : "r"(r1));
    asm("" : "+r"(r2));
    asm("" : "+r"(r2));
    asm("" : "+r"(r2));
    asm("" : "+r"(r2));
    self->words[0] = 0;
    m.y = r1;
    s32 left = 3;
    self->words[1] = 0;
    self->z = r2;
    register v4si row3 asm("t7") = (v4si)r3;
    self->w = row3;
    self->x = r0;
    self->words[2] = 0;
    m.w = row3;
    m.x = r0;
    m.z = r2;
    copy.x = r0;
    copy.y = r1;
    copy.z = r2;
    copy.w = row3;
    self->words[3] = 0;
    self->words[4] = 0;
    self->words[5] = 0;
    self->f134 = 0;
    self->f120 = 0;
    self->f128 = 0;
    self->f124 = 0;
    self->f12C = 0;
    self->f130 = 0;
    /* matching device: keep the rows live past their stores, so no store is moved up as a last use. */
    asm("" : : "r"(r0), "r"(r2), "r"(row3), "r"(r1));
    do {
        slot[4] = -1;
        slot[12] = 0;
        ((f32 *)slot)[8] = 1.0f;
        slot[16] = 7;
        slot++;
    } while (--left >= 0);
    self->ready = false;
    self->visible = false;
}
