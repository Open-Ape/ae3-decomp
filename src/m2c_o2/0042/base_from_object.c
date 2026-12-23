#include "common.h"

struct object {
    void *pc_begin;
    void *tbase;
    void *dbase;
};

void func_00428B28(void) __attribute__((noreturn));

u32 base_from_object(u8 encoding, struct object *ob)
{
    if (encoding == 0xFF) {
        return 0;
    }
    switch (encoding & 0x70) {
    case 0x00:
    case 0x10:
    case 0x50:
        return 0;
    case 0x20:
        return (u32)ob->tbase;
    case 0x30:
        return (u32)ob->dbase;
    }
    func_00428B28();
}
