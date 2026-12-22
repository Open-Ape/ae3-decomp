/* matching device: -fforce-addr keeps the address of each slot in a register. */
/* Allocates the two color tables of a texture animation and creates a texture for each of them.
 * Names and layouts are inferred. */
#include "common.h"

struct TexDb;
struct Texture;

extern "C" {
TexDb *func_0028A31C(void);
/* matching device: the matched definition names only its first argument; this call passes four. */
Texture *func_0028A404(TexDb *, const char *, const char *, u32 *);
Texture *func_0028A508(TexDb *, const char *);
void *func_0036EDAC(s32 size, const char *file, const char *func);
void func_004363D8(void *first, void *last);
void *memset(void *, s32, u32);
s32 snprintf(char *, u32, const char *, ...);
}

struct ClutSlot {
    u32 *clut;
    Texture *texture;
};

struct ClutAnimation {
    u8 unk0[0x2C];
    ClutSlot slots[2];
    u8 unk3C[4];
    Texture *source;
    u8 unk44[0xC];
    s32 frame;
    bool full;
    bool loop;
    bool ready;

    void initialize(const char *, bool, bool);
};

void ClutAnimation::initialize(const char *name, bool full, bool loop)
{
    char label[32];
    TexDb *db = func_0028A31C();
    source = func_0028A508(db, name);
    this->full = full;
    s32 count = 256;
    if (!full)
        count = 16;
    this->loop = loop;
    frame = 0;
    s32 size = count * 8;
    slots[0].clut = (u32 *)func_0036EDAC(size, "ClutImage", __PRETTY_FUNCTION__);
    slots[1].clut = slots[0].clut + count;
    memset(slots[0].clut, 0, size);
    func_004363D8(slots[0].clut, (u8 *)slots[0].clut + size - 1);
    for (s32 i = 0; i < 2; i++) {
        snprintf(label, sizeof(label), "clutanim_%08x", slots[i].clut);
        slots[i].texture = func_0028A404(db, label, name, slots[i].clut);
    }
    ready = true;
}
