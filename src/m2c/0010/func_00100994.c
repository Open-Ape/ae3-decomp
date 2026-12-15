#include "common.h"

typedef struct DirEntry {
    u16 size;
    u16 unk2;
    u16 name;
    u16 unk6;
    u8 key[1];
} DirEntry;

typedef struct Archive {
    u8 pad0[0x12];
    u16 count;
    u8 pad14[4];
    s32 dir;
} Archive;

s32 func_00100530(u32 hash, u8 *key);
s32 func_001005A4(const char *path, u32 hash);
u32 func_00100600(const char *path);
s32 func_00100654(u8 *base, u8 *name, const char *path, s32 len);

s32 func_00100994(Archive *a, const char *path)
{
    DirEntry *e = (DirEntry *)((u8 *)a + a->dir);
    u8 *base = (u8 *)e;
    u32 hash;
    s32 i;

    while (*path == '/') {
        path++;
    }
    hash = func_00100600(path);
    for (i = 0; i < a->count; i++) {
        if (func_00100530(hash, e->key) == 0) {
            u8 *name = base + e->name;
            s32 len = func_001005A4(path, hash);
            if (func_00100654(base, name, path, len) == 0) {
                return (u8 *)e - base;
            }
        }
        e = (DirEntry *)((u8 *)e + e->size);
    }
    return -1;
}
