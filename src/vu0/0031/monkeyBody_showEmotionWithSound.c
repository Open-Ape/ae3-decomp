/* matching device: enable VU0 and limit the pending list to 10 for the joint copy. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 lo, hi; } Name;
typedef struct { Vec row[4]; } Matrix;

/* The destination at +0xDA only has halfword alignment. */
typedef struct { u32 word; } __attribute__((packed)) Handle;
typedef struct {
    Matrix matrix;
    Name joint;
    Handle handle;
    Name effect;
} Work;

extern Name D_00706330;
Matrix Puppet_markMatrixByName(void *, const Name *);
u128 multiplyMatrixVector(Vec *, u128);
void EffectHandle_remove(u16 *);
void *EffectHandle_playback(u16 *);
void effects_playAt(Handle *, const Name *, u128);

s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);

/* Shows an effect for a feeling above the head of a monkey and plays a voice sound at the same place. */
void monkeyBody_showEmotionWithSound(void **self, const Name *name, const Name *sound)
{
    Work work;
    s128 lo = D_00706330.lo;
    s128 hi = D_00706330.hi;

    void *arg = self[5];
    /* matching device: store the two joint quadwords in order after loading the receiver. */
    asm("sq %1,%0" : "=m"(work.joint.lo) : "r"(lo), "r"(arg));
    /* matching device: keep the high store after the low store. */
    asm("sq %1,%0" : "=m"(work.joint.hi) : "r"(hi), "m"(work.joint.lo));
    /* matching device: prepare a2 with the low quadword still live. */
    register Name *joint asm("a2") = &work.joint;
    asm("" : "+r"(joint) : "r"(lo));
    /* matching device: load the owner in s3 once the joint copy is complete. */
    asm("" : "+r"(self) : "m"(work.joint));
    register u8 *owner asm("s3") = (u8 *)*self;
    u16 *slot = (u16 *)(owner + 0xDA);
    work.matrix = Puppet_markMatrixByName(arg, joint);
    /* matching device: read the homogeneous origin from vf0. */
    register Vec origin asm("vf0");
    u128 position = multiplyMatrixVector(work.matrix.row, (u128)origin);
    EffectHandle_remove(slot);
    work.effect = *name;
    effects_playAt(&work.handle, &work.effect, position);
    *(Handle *)(owner + 0xDA) = work.handle;
    ((u8 *)EffectHandle_playback(slot))[1] = 1;
    sound_playAt(sound, (s128)position, 64, 64, 0, 0, 0, 1.0f);
}
