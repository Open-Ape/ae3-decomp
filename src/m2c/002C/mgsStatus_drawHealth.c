#include "common.h"

typedef struct { s32 id; u8 pad[12]; } Entry;
void Layout_setPictureFlags(void *, int, u32);
void Layout_setPictureFrame(s32, s32, f32);

/* Shows the health of the player as up to five pictures of two points each, the last one half full if the number is odd. */
void mgsStatus_drawHealth(void *group, Entry *entries, s32 n)
{
    s32 i;
    for (i = 0; i < (n / 2); ++i) {
        Entry *entry = &entries[i];
        Layout_setPictureFlags(group, entry->id, 8);
        Layout_setPictureFrame((s32)group, entry->id, 0.0f);
    }
    u8 odd = n & 1;
    if (odd) {
        Entry *entry = (Entry *)((i * 16) + (u32)entries);
        Layout_setPictureFlags(group, entry->id, 8);
        Layout_setPictureFrame((s32)group, entry->id, 1.0f);
    }
    Layout_setPictureFlags(group, entries[5].id, 8);
}
