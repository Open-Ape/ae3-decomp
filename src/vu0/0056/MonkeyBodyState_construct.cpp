#include "common.h"

/* Constructor. Layout inferred from the stores here and from MonkeyBodyState_setLamp and MonkeyBodyState_update. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the last row of the identity matrix. */
register Vec unit asm("vf0");

struct Matrix { u128 x, y, z, w; Matrix(); };
struct Sound { u8 pad[0x50]; };
struct Handle { s16 low, high; };
struct Track {
    void *vt;
    u8 pad4[0xC];
    u128 point;
    s32 active;
    s32 f14;
    f32 f18;
    f32 f1C;
    s32 f20;
    s32 f24;
};
struct Object {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
    u128 q20;
    Matrix matrix;
    s32 f70;
    u8 pad74[0xC];
    Sound sound;
    f32 height;
    bool visible;
    Handle first;
    Handle second;
#ifndef VERSION_SCPS_15096
    void *owner;
    Handle third;
    u8 padE8[8];
#endif
    Track track;
    bool playing;
    f32 phase;
};

extern "C" {
extern u8 boss_ColorFlashBase_vtable[];
void Matrix_construct(Matrix *) throw();
void MonkeyTransmitter_construct(Sound *) throw();
f32 monkeyProfile_getMentality(void *);
#ifdef VERSION_SCPS_15096
void MonkeyBodyState_construct(Object *self, void *model);
#else
void MonkeyBodyState_construct(Object *self, void *model, void *owner);
#endif
}

inline Matrix::Matrix()
{
    Matrix_construct(this);
}

static inline void setIdentity(Object *self)
{
    /* matching device: one more quadword below the matrix, as in the original frame. */
    u128 unused[1];
    Matrix m;
    Pair zero = (Pair)(__int128_t)0;
    Pair w = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 y = (u128)__builtin_mips5900_pcpyud(w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.w = (u128)w;
    m.y = y;
    m.x = x;
    m.z = z;
    self->matrix = m;
}

#ifdef VERSION_SCPS_15096
void MonkeyBodyState_construct(Object *self, void *model)
#else
void MonkeyBodyState_construct(Object *self, void *model, void *owner)
#endif
{
    self->f10 = 0;
    self->f14 = 0;
    self->f18 = 0;
    self->q20 = 0;
    setIdentity(self);
    self->f70 = 0;
    MonkeyTransmitter_construct(&self->sound);
    self->height = monkeyProfile_getMentality(model);
    self->visible = false;
    self->first.low = -1;
    self->first.high = -1;
    self->second.low = -1;
    self->second.high = -1;
#ifndef VERSION_SCPS_15096
    self->owner = owner;
    self->third.low = -1;
    self->third.high = -1;
#endif
    void *table = boss_ColorFlashBase_vtable;
    /* matching device: store the height before anything that follows the call. */
    __asm__("" : "+r"(table) : "m"(self->height));
    self->track.vt = table;
    self->track.point = 0;
    self->track.active = 0;
    self->track.f14 = 1;
    self->track.f18 = 1.0f;
    self->track.f1C = 1.0f;
    self->track.f20 = 0;
    self->track.f24 = 0;
    self->playing = false;
    self->phase = 0.0f;
}
