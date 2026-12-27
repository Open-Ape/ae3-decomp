/* Creates the shared 32-byte-entry table D_006AF340 on first use (0x464 bytes, constructor DrawListTable_construct),
   initialises entry i with DrawList_addTextureGroup and caches the pointer renderContexts[e->index] in the entry. */
#include "common.h"

typedef struct Entry {
    u8 pad[0x14];
    s32 index;
    void *ptr;
    s32 pad1c;
} Entry;

void *_Znwj(u32);
void DrawListTable_construct(void *);
void DrawList_addTextureGroup(Entry *, s32, s32);
extern Entry *D_006AF340;
extern void **renderContexts;

void drawList_addTextures(s32 i, s32 a, s32 b)
{
    Entry *e;
    if (D_006AF340 == 0) {
        void *p = _Znwj(0x464);
        DrawListTable_construct(p);
        D_006AF340 = p;
    }
    e = D_006AF340 + i;
    DrawList_addTextureGroup(e, a, b);
    e->ptr = renderContexts[e->index];
}
