#include "common.h"
#include "m2c_macros.h"

/* The table contains eight-byte entries. The first word indexes a byte flag at 0xCC. */
void *func_0025C298(void *, s32);
void func_005339F0(void *);
typedef struct { u8 pad[0xCC]; u8 state[]; } Status;
extern Status D_00649910;

void func_00535B14(void *self, void *table, s32 options)
{
    s32 selected;
    s32 filter;
    s32 id;
    s32 i;
    void *item;
    void *entries;
    void *out;

    M2C_FIELD(self, void **, 0x70) = table;
    filter = options & 0xFF;
    M2C_FIELD(self, s32 *, 0x148) = 1;
    M2C_FIELD(self, s32 *, 0x144) = 0;
    if (table != NULL) {
        if (filter != 0) {
            i = 0;
            if (M2C_FIELD(table, s32 *, 4) > 0) {
loop_3:
                entries = M2C_FIELD(self, void **, 0x70);
                id = *(s32 *)((i * 8) + M2C_FIELD(entries, u8 **, 0));
                if (D_00649910.state[id] != 0) {
                    M2C_FIELD(self, s32 *, 0x74) = id;
                    M2C_FIELD(self, s32 *, 0x148) = (s32) (i + 1);
                    M2C_FIELD(self, s32 *, 0x144) = i;
                } else {
                    i += 1;
                    if (i < M2C_FIELD(entries, s32 *, 4))
                        goto loop_3;
                }
            }
        }
        item = M2C_FIELD(self, void **, 0x68);
        selected = *(s32 *)((M2C_FIELD(self, s32 *, 0x144) * 8) + M2C_FIELD(M2C_FIELD(self, void **, 0x70), u8 **, 0));
        M2C_FIELD(item, s32 *, 0xB4) = selected;
        M2C_FIELD(item, void **, 0xBC) = func_0025C298(M2C_FIELD(item, void **, 0xB8), selected);
        func_005339F0(item);
        out = M2C_FIELD(self, void **, 0x68);
        s32 count = M2C_FIELD(M2C_FIELD(self, void **, 0x70), s32 *, 4);
        s32 index = M2C_FIELD(self, s32 *, 0x144);
        _Bool flag = M2C_FIELD(self, _Bool *, 0x19F);
        M2C_FIELD(out, s32 *, 0xC8) = count;
        M2C_FIELD(out, s32 *, 0xCC) = index;
        M2C_FIELD(out, u8 *, 0xB2) = flag;
    }
}
