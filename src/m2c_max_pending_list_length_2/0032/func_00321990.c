/* matching device: -Os -G0 --param max-pending-list-length=2 for the EE instruction schedule. */
#include "common.h"
typedef struct { s128 lo, hi; } Name;

typedef struct { f32 value[26]; } Blob;
typedef struct Host Host;
typedef u8 *(*GetData)(Host *);
struct Host { GetData *vtable; };

extern u8 D_00709670[];
void **func_0032161C(void);
s32 func_001C6498(void);
s32 func_00246F88(void *, s32);
s32 func_001C6454(u8 **, Name);

s32 func_00321990(Blob *out, const Name *input)
{
    Host *host = (Host *)func_0032161C();
    u8 *data = host->vtable[0](host);
    *out = *(const Blob *)(data + 0x26C);

    u8 **table = (u8 **)func_00246F88(D_00709670, func_001C6498());
    Name copy;
    copy.hi = input->hi;
    copy.lo = input->lo;
    f32 *record = (f32 *)func_001C6454(table, copy);
    s32 found = 0;
    if (record) {
        found = 1;
        out->value[7] = record[8];
        out->value[3] = record[10];
        out->value[0] = record[9];
        out->value[7] = record[8];
        out->value[12] = record[22];
        out->value[14] = record[19];
        out->value[15] = record[20];
        out->value[16] = record[21];
        out->value[17] = record[17];
        out->value[18] = record[18];
        out->value[19] = record[23];
        out->value[20] = record[16];
        out->value[21] = record[13];
        out->value[22] = record[14];
        out->value[23] = record[11];
        out->value[24] = record[12];
        out->value[25] = record[15];
    }
    return found;
}
