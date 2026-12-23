#include "text_letter.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

extern u32 CSpr_vtable;
extern char D_006DB780[];
s32 func_003705AC(void);
void func_001EF084(void *, s32);
void func_001EF708(void *, const char *);
void *_Znwj(u32);
void func_001ECDEC(void *, void *);
s32 func_001ECD78(char *);

/* The constructor of a letter. The compiler wrote it twice, for a whole object and for the part of a derived class; the
   other copy is CSpr_construct.
   matching device: enable VU0 registers and set max-pending-list-length=10 for the store order. */
void CSpr_construct_base(TextLetter *self, u16 id, const LetterStyle *style)
{
    void *item;
    /* matching device: preserve the 16-byte local slot below the saves. */
    u128 scratch;
    __asm__("" : "=m"(scratch));
    v4si pair, vector;
    /* matching device: store the VU constant vector directly. */
    register v4sf unit asm("vf0");

    func_001EF084(self, func_003705AC());
    self->table = &CSpr_vtable;
    self->style = *style;
    const int level = 255;
    /* matching device: keep the float stores together after setting up the receiver and the level. */
    __asm__("swc1 %2,%0\n\tswc1 %2,%1"
            : "=m"(self->offsetX), "=m"(self->offsetY)
            : "f"(0.0f), "r"(self), "r"(level)
            : "memory");
    self->code = id;
    self->moves.first = 0;
    self->moves.last = 0;
    self->moves.limit = 0;
    self->frame = 0;
    self->fade = level;
    self->begins = 1;
    func_001EF708(self, D_006DB780);
    self->rest = level;
    self->shown = 1;
    self->pulse = 0;
    /* matching device: duplicate the float bits in both pairs. */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(1.0f));
    vector = __builtin_mips5900_ppacw(pair, pair);
    *(v4si *)&self->tint = vector;
    /* matching device: keep the packed vector live between its two stores. */
    __asm__("" : "+r"(vector));
    self->leaves = 0;
    self->opacity = 1.0f;
    self->field0F0 = 1.0f;
#ifndef VERSION_SCPS_15096
    self->advance = 16.0f;
#endif
    *(v4si *)&self->shade = vector;
    self->centred = 0;
    self->isReading = 0;
    self->alpha = 0;
    *(v4sf *)&self->box = unit;

    if ((void *)self->style.motion) {
        item = _Znwj(4);
        func_001ECDEC(item, (void *)self->style.motion);
        self->motion = item;
        ((s32 *)func_001ECD78(item))[8] = self->style.column;
    } else {
        self->motion = NULL;
    }
}
