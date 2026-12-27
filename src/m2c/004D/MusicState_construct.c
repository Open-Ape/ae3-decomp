#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pad8[2];
    u128 unk10;
    u128 unk20;
    s32 unk30;
    u8 unk34;
    u8 pad35[3];
    s32 unk38;
    u8 unk3C;
    u8 pad3D[3];
    s32 unk40;
    s32 pad44;
    s32 unk48;
    f32 unk4C;
    f32 unk50;
    s32 pad54;
    u8 unk58;
    u8 unk59;
    u8 pad5A[2];
    f32 unk5C;
} Obj;

/* Sets up the state of the background music when the game starts: no song, full volume, no boss song. */
void MusicState_construct(Obj *p) {
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk10 = 0;
    p->unk20 = 0;
    p->unk30 = 0;
    p->unk34 = 0;
    p->unk38 = 0;
    p->unk3C = 0;
    p->unk40 = 0;
    p->unk48 = -1;
    p->unk4C = 1.0f;
    p->unk50 = 1.0f;
    p->unk58 = 0;
    p->unk59 = 1;
    p->unk5C = 1.0f;
}
