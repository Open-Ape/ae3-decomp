#include "common.h"

typedef struct Key Key;
typedef struct Entry Entry;
typedef struct SHandle SHandle;
void func_001E0D74(void *, const char *, ...);
SHandle *func_001E11E8(const char *);
Entry *entities_find_0020B130(const Key *);
s32 func_003704E8(s32);
void SeEntityHolder_kick(void *, void *, Entry *);
extern s128 D_00717930;
extern const char D_00717940[], D_007179F0[], D_00717A60[];

s32 KickEntitySe(u8 *self)
{
    /* matching device: compute the second argument in a1 before branching on the virtual result. */
    register void *data asm("a1");
    const Key *key = (const Key *)(self + 0x70);
    Entry *entry = entities_find_0020B130(key);
    if (entry != 0) {
        void *result = (*(void *(**)(Entry *, s128))(*(u8 **)entry + 8))(entry, D_00717930);
        data = self + 0x50;
        if (result != 0) {
            SeEntityHolder_kick(result, data, entry);
        } else {
            func_001E0D74((void *)func_003704E8((s32)func_001E11E8(D_00717940)), D_007179F0, key);
        }
    } else {
        func_001E0D74((void *)func_003704E8((s32)func_001E11E8(D_00717940)), D_00717A60, key);
    }
    return 1;
}
