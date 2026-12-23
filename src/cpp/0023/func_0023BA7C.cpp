/* Binds the model of one detail level: grows the matrix arrays to its joint count and maps each joint name to an
   index, or -1. Some names are inferred. */
#include "common.h"

struct Key { u128 lo, hi; };
struct Animator {
    struct LodHndl {
        s32 count;
        s16 *indices;
        s32 size;
        void *data;
        LodHndl() : count(0), indices(0), size(0), data(0) {}
        ~LodHndl();
        void reserveModelMtxArray(s32);
    };
    u8 pad[0x59];
    bool ready;
    u8 pad5A[0x6A];
    s32 capacity;
    u8 padC8[0x68];
    LodHndl *levels;
    s32 pad134;
    void *resource;
    void reserveLocalMtxArray(s32);
    void reserveModelMtxArray(s32);
};

extern "C" {
void func_0023B680(Animator *) throw();
void *func_002689E8(void *, s32) throw();
s32 func_00253680(void *) throw();
void func_0023B460(Animator::LodHndl *, s32) throw();
const char *func_00253698(void *, s32) throw();
Key Octaword_fromText(const char *) throw();
s32 func_0023C194(Animator *, const Key &, s32) throw();

void func_0023BA7C(Animator *self, s32 level)
{
    if (!self->ready)
        func_0023B680(self);
    Animator::LodHndl **slot = &self->levels;
    void *model = func_002689E8(self->resource, level);
    s32 old = self->capacity;
    s32 n = func_00253680(model);
    if (!*slot)
        *slot = new Animator::LodHndl[2];
    if (old < n) {
        self->reserveLocalMtxArray(n);
        self->reserveModelMtxArray(n);
    }
    func_0023B460(&self->levels[level - 1], n);
    self->levels[level - 1].reserveModelMtxArray(n);
    s16 *index = self->levels[level - 1].indices;
    for (s32 i = 0; i < n; ++i, ++index) {
        *index = -1;
        s32 id = func_0023C194(self, Octaword_fromText(func_00253698(model, i)), 0);
        if (id >= 0)
            *index = id;
    }
}
}
