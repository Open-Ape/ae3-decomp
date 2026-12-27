#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct Obj Obj;
typedef struct {
    void *pad[3];
    s32 (*getMatrix)(Obj *self, v4sf arg, v4sf *mtx);
} ObjVtbl;
struct Obj {
    ObjVtbl *vtbl;
};

typedef struct {
    u8 pad[0x30];
    v4sf pos;
} Target;

extern v4sf D_00714CC0;
Obj *getPlayer(void);
void Matrix_construct(v4sf *m);

static inline s32 CallGetMatrix(Obj *o, v4sf arg, v4sf *m)
{
    return o->vtbl->getMatrix(o, arg, m);
}

/* Keeps the position of the player's head, from which sounds can be heard; called once per frame. */
void SoundConfig_updatePlayerPosition(Target **dst)
{
    v4sf m[4];
    register v4sf z asm("vf0");
    v4sf t, r;
    Obj *o = getPlayer();

    if (o) {
        Matrix_construct(m);
        CallGetMatrix(o, D_00714CC0, m);
        t = __builtin_mips5900_vmulbc(15, m[0], z, 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, m[1], z, 2, t);
        t = __builtin_mips5900_vmaddbc(15, t, m[2], z, 4, t);
        r = __builtin_mips5900_vmaddbc(15, t, m[3], z, 8, r);
        (*dst)->pos = r;
    }
}
