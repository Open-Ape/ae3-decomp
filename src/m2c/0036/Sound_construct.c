#include "common.h"

typedef struct Rep { s32 len; s32 cap; s32 ref; } Rep;
extern Rep D_00772900;
extern s32 D_00697F10;
extern char D_007141D8[];
extern char D_007141F8[];
s32 allocator_destruct_Char(void *);
s32 allocator_destruct_base_Char(void *);
s32 string_Rep_M_dispose(void *, void *);
s32 string_constructWithCString(void *, const char *, void *);
s32 string_assign(void *, void *);
s32 NameMap_construct(void *);
s32 deque_constructIterator_SoundObject(void *);
s32 deque_initializeMap_SoundObject(void *, s32);

/* Sets up the only object of the sound system on its first use: two test folders, an empty map of names and an empty
 * list. */
void Sound_construct(char **self) {
    u8 a[0x10];
    u8 pad[0x10];
    char *tmp[4];
    u8 b[0x10];
    Rep *r = &D_00772900;
    char *e = (char *)r + 0xC;
    char **s1 = self + 1;
    void *d = self + 3;

    self[0] = e;
    r->ref++;
    allocator_destruct_Char(a);
    *s1 = e;
    r->ref++;
    allocator_destruct_Char(a);
    NameMap_construct(self + 2);
    self[3] = 0;
    self[4] = 0;
    deque_constructIterator_SoundObject(self + 5);
    deque_constructIterator_SoundObject(self + 9);
    deque_initializeMap_SoundObject(d, 0);
    D_00697F10 = 0;
    string_constructWithCString(tmp, D_007141D8, a);
    string_assign(self, tmp);
    string_Rep_M_dispose(tmp[0] - 0xC, b);
    allocator_destruct_Char(b);
    allocator_destruct_base_Char(tmp);
    string_constructWithCString(tmp, D_007141F8, b);
    string_assign(s1, tmp);
    string_Rep_M_dispose(tmp[0] - 0xC, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(tmp);
}
