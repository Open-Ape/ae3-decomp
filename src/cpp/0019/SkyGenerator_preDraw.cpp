#include "common.h"

typedef int Words __attribute__((vector_size(16)));

/* Each of the three animation tracks keeps two entries, the selected entry and the joint slot. */
struct Entry { s32 index, value; };
struct Component { u8 data[0xD0]; };
struct Piece { u8 data[0x1E0]; };
struct Model {
    u8 pad[0x40];
    s128 pos;
};
struct Node {
    u8 pad[0x20];
    Words pos;
};
struct Target {
    virtual void v0();
    virtual void v1();
    virtual s32 kind();
};
struct Event {
    s32 value;
    Target *target;
};

struct Actor {
    u8 pad[0x14];
    Model *model;
    u8 pad18[0x4E0 - 0x18];
    Component components[2];
    u8 pad680[0x6AC - 0x680];
    Entry track0[2];
    s32 selected0, slot0;
    u8 pad6C4[0x704 - 0x6C4];
    Entry track1[2];
    s32 selected1, slot1;
    u8 pad71C[0x75C - 0x71C];
    Entry track2[2];
    s32 selected2, slot2;
    u8 pad774[0x828 - 0x774];
    s32 linked;
    void *links[16];
    Node **path;
    s32 capacity, count;
    u8 pad878[0xC14 - 0x878];
    u8 effect[0xC20 - 0xC14];
    Piece pieces[19];
    u8 tail[1];
};

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context is a function-local static built on first use. */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

extern bool preference_hideAll;
extern bool preference_enemy_debug;
extern "C" {
/* matching device: the result of this call is not used here. */
void Puppet_replaceTextureNumber(Model *, s32, s32);
void Zenmai_preDraw(Component *);
void Puppet_onLocalMatricesChanged(Model *);
void LoosePart_preDraw(Piece *);
void NodeFilter_apply(void *);
void Puppet_onNodeMatricesChanged(Model *);
void Puppet_preDraw(Model *);
void ThrownEnemy_preDraw(void *);
void DbgDraw_addMarker(DbgDraw *, Words, Words, f32) throw();
void DbgDraw_addLine(DbgDraw *, Words, Words, Words, Words) throw();
/* matching device: the call also passes a position and a size, which the definition does not name. */
void enemySound_keepAlive(void *, const s128 *, f32);
}

static inline bool DebugShown()
{
    return preference_enemy_debug && !preference_hideAll;
}

static inline Words Vec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the float words in integer registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: form the byte offset before adding the table base. */
static inline s32 entryValue(const Entry *entries, s32 index)
{
    const u8 *base = (const u8 *)entries;
    return ((const Entry *)(base + ((u32)index << 3)))->value;
}

static inline void Apply(Actor *self, s32 slot, s32 selected, const Entry *entries)
{
    Puppet_replaceTextureNumber(self->model, slot, entryValue(entries, selected));
}

/* Prepares textures, winding keys, puppet and projectiles for drawing, applies debris transforms during destruction
 * and keeps the flight sound alive. */
extern "C" s32 SkyGenerator_preDraw(Actor *self, Event *event)
{
    {
        s32 slot = self->slot0;
        Puppet_replaceTextureNumber(self->model, slot, entryValue(self->track0, self->selected0));
    }
    {
        s32 slot = self->slot1;
        Puppet_replaceTextureNumber(self->model, slot, entryValue(self->track1, self->selected1));
    }
    Apply(self, self->slot2, self->selected2, self->track2);
    for (s32 i = 0; i < 2; ++i)
        Zenmai_preDraw(&self->components[i]);
    Puppet_onLocalMatricesChanged(self->model);
    if (event->target->kind() == 2) {
        for (s32 i = 0; i < 19; ++i)
            LoosePart_preDraw(&self->pieces[i]);
        NodeFilter_apply(self->tail);
        Puppet_onNodeMatricesChanged(self->model);
    }
    Puppet_preDraw(self->model);
    for (s32 i = 0; self->linked && i < 16; ++i) {
        if (self->links[i])
            ThrownEnemy_preDraw(self->links[i]);
    }
    if (DebugShown()) {
        DbgDraw &d = GetD_0072C6E0();
        for (s32 i = 0; i < self->count; ++i)
            DbgDraw_addMarker(&d, self->path[i]->pos, Vec4(1.0f, 1.0f, 0.0f, 0.5f), 10.0f);
        for (s32 i = 0; i < self->count - 1; ++i) {
            Words redZW, blueZW;
            /* matching device: pack both high halves together so that the final packs keep their order. */
            asm("ppacw %0,%2,%3\n\tppacw %1,%2,%4" : "=&r"(redZW), "=r"(blueZW) : "r"(0.5f), "r"(0.0f), "r"(1.0f));
            Words blueXY, redXY;
            /* matching device: pack the low halves of the two colours in integer registers. */
            asm("ppacw %0,%1,%1" : "=r"(blueXY) : "r"(0.0f));
            asm("ppacw %0,%1,%2" : "=r"(redXY) : "r"(0.0f), "r"(1.0f));
            Words to = self->path[i + 1]->pos;
            Words from = self->path[i]->pos;
            Words blue = __builtin_mips5900_ppacw(blueZW, blueXY);
            Words red = __builtin_mips5900_ppacw(redZW, redXY);
            DbgDraw_addLine(&d, from, red, to, blue);
        }
    }
    s128 pos = self->model->pos;
    enemySound_keepAlive(self->effect, &pos, 1.0f);
    return 0;
}
