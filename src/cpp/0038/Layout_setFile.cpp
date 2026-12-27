#include "common.h"

/* Sets up a group from its layout: one track and one slot per entry, then the key lists that follow the tracks.
   Layout inferred from the group setup, the key search and the cleanup. */
struct Track {
    u8 body[0x98];
    void *keys[5];
    u8 tail[0xB8 - 0xAC];
};

struct Key {
    char name[0x20];
    u8 kind;
    f32 count;
};

struct Slot {
    void *sprite;
    s8 color[4];
    u8 rest[0x10];
};

struct Layout {
    u32 magic;
    u8 tracks, keys;
    u8 pad[10];
};

struct Group {
    Layout *layout;
    Track **tracks;
    Slot *slots;
    s32 field0C, field10, field14;
};

extern "C" {
void bzero(void *, s32);
/* matching device: the caller also passes the key, which the callee does not read. */
Track *Layout_getPictureByName(Group *, Key *);
void Layout_setFile(Group *, Layout *);
}

void Layout_setFile(Group *g, Layout *layout)
{
    s32 i;
    g->slots = 0;
    g->tracks = 0;
    g->field0C = 0;
    g->field10 = 0;
    g->field14 = 0;
    g->layout = layout;
    g->tracks = (Track **)new u8[layout->tracks * sizeof(Track)];
    for (i = 0; i < g->layout->tracks; i++)
        g->tracks[i] = 0;
    g->slots = (Slot *)new u8[g->layout->tracks * sizeof(Slot)];
    bzero(g->slots, g->layout->tracks * sizeof(Slot));

    Track *track = (Track *)(g->layout + 1);
    for (i = 0; i < g->layout->tracks; i++) {
        track->keys[0] = 0;
        track->keys[1] = 0;
        track->keys[2] = 0;
        track->keys[3] = 0;
        track->keys[4] = 0;
        g->tracks[i] = track;
        /* matching device: the integer sum puts the scaled index first. */
        Slot *slot = (Slot *)(i * sizeof(Slot) + (u32)g->slots);
        slot->color[3] = -0x80;
        slot->color[2] = -0x80;
        slot->color[1] = -0x80;
        slot->color[0] = -0x80;
        track++;
    }

    u8 *p = (u8 *)track;
    for (i = 0; i < g->layout->keys; i++) {
        Key *key = (Key *)p;
        p += sizeof(Key);
        track = Layout_getPictureByName(g, key);
        switch (key->kind) {
        case 0: track->keys[0] = p; break;
        case 1: track->keys[1] = p; break;
        case 2: track->keys[2] = p; break;
        case 3: track->keys[3] = p; break;
        case 4: track->keys[4] = p; break;
        }
        switch (key->kind) {
        case 0: p += (s32)key->count * 0xC; break;
        case 1: p += (s32)key->count * 8; break;
        case 2: p += (s32)key->count * 0x14; break;
        case 3: p += (s32)key->count * 0xC; break;
        case 4: p += (s32)key->count * 8; break;
        }
    }
}
