#include "common.h"

typedef struct Block {
    u32 addr;
    s32 f4;
    s32 f8;
    s32 fC;
    u64 pad : 2;
    u64 flag : 1;
    u64 kind : 8;
    u64 rest : 53;
    struct Block *next;
} Block;

extern s32 DIntr(void);
extern s32 EIntr(void);
extern u8 *search_object(Block *b, u32 addr);
extern s32 get_cie_encoding(u8 *p);
extern s32 base_from_object(u8 kind, Block *b);
extern s32 read_encoded_value_with_base_00426F30(u8 kind, s32 a, u8 *src, s32 *dst);

extern s32 D_00769784;
extern Block *D_00769788;
extern Block *D_0076978C;

u8 *_Unwind_Find_FDE(u32 addr, s32 *out) {
    Block *b;
    u8 *res = 0;
    Block **pp;
    s32 kind;

    D_00769784 = DIntr();
    /* the sorted list is in descending address order: only the first block at or below addr can hold it */
    for (b = D_0076978C; b != 0; b = b->next) {
        if (addr < b->addr)
            continue;
        res = search_object(b, addr);
        if (res != 0)
            goto found;
        break;
    }
    /* move pending blocks into the sorted list, searching each one */
    while ((b = D_00769788) != 0) {
        D_00769788 = b->next;
        res = search_object(b, addr);
        for (pp = &D_0076978C; *pp != 0; pp = &(*pp)->next) {
            if ((*pp)->addr < b->addr)
                break;
        }
        b->next = *pp;
        *pp = b;
        if (res != 0)
            break;
    }
found:
    if (D_00769784)
        EIntr();
    if (res != 0) {
        out[0] = b->f4;
        out[1] = b->f8;
        kind = b->kind;
        if (b->flag)
            kind = get_cie_encoding(res - *(s32 *)(res + 4) + 4);
        read_encoded_value_with_base_00426F30(kind, base_from_object(kind, b), res + 8, out + 2);
    }
    return res;
}
