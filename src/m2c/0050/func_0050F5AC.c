#include "common.h"

typedef struct Hdr {
    u8 pad0[0x18];
    s32 next;
    u8 pad1C[4];
} Hdr;

typedef struct Info {
    u8 pad0[0x24];
    s32 count;
} Info;

typedef struct Res {
    u8 pad0[0x28];
    Info *info;
    u8 pad2C[4];
    Hdr *first;
} Res;

typedef struct Ent {
    u8 pad0[4];
    Res *res;
} Ent;

typedef struct Owner {
    u8 pad0[0x14];
    Ent **ents;
} Owner;

s32 func_0050F5AC(Owner *self, s32 idx, s32 n, Hdr **outHdr, u8 **outData)
{
    Res *res = self->ents[idx]->res;
    Hdr *h;
    u8 *d;
    s32 i;

    if (res->info != 0 && n < res->info->count) {
        h = res->first;
        d = (u8 *)h + 0x20;
        for (i = 0; i < n; i++) {
            h = (Hdr *)(d + h->next * 0x30);
            d = (u8 *)h + 0x20;
        }
        *outHdr = h;
        *outData = d;
        return 1;
    }
    return 0;
}
