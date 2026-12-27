#include "common.h"

struct Rec_00188A48 { u128 q[5]; };
struct Ring_00188A48 {
    Rec_00188A48 items[8];
    s32 idx;
};
struct Info_00188A48 { u8 pad[0x30]; s32 unk30; };
struct Res_00188A48 { u8 pad[0x38]; Info_00188A48 *info; s32 count; };

struct Obj_00188A48 {
    u8 pad0[8];
    void *model;
    Res_00188A48 *res;
    Ring_00188A48 ring;
};

static inline s32 InfoId(Res_00188A48 *r, s32 n)
{
    return n < r->count ? r->info->unk30 : 0;
}

extern "C" {
s32 boss_HitHistory_isNew(Ring_00188A48 *r, Rec_00188A48 *rec) throw();
void Puppet_play(void *m, s32 a, s32 b, s32 c) throw();
}

/* Rejects duplicate hits and records each new hit before requesting the rider's hit animation and reporting success. */
extern "C" s32 enemy_MonkeyRider_onHit(Obj_00188A48 *self, s32 a1, s32 a2, s32 a3, Rec_00188A48 *rec)
{
    Ring_00188A48 *r = &self->ring;
    if (!boss_HitHistory_isNew(r, rec)) {
        return 0;
    }
    s32 i = self->ring.idx;
    s32 slot = r->idx;
    self->ring.idx = (i == 7) ? 0 : i + 1;
    r->items[slot] = *rec;
    Puppet_play(self->model, InfoId(self->res, 12), 0, 0);
    return 1;
}
