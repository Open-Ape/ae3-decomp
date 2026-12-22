// func_0050897C: draws one clamped quad through a batch. Finds the sort group for the texture (creating its packet
// entry on first use), writes the texture and blend registers that changed, the quad itself, then restores the state.
// Names are inferred from use.
#include "common.h"

extern "C" {

/* Key fields inferred from the hash and equality checks in func_003B7A00. */
typedef struct {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
} Key;

void func_003AFC08(Key *);
/* matching device: declared with untyped table and entry pointers; the definition uses its own table types. */
void *func_003B7A00(void *, Key *);
s32 func_003B76D0(void *, void *);
u32 func_003B7740(void *, f32);
/* matching device: called with the packet end as a second argument; the definition declares only the context. */
void func_003B7798(void *, u64 *);
s32 *func_0028A31C(void);
/* matching device: the packet pointer is a quadword pointer here; the definition writes it as doublewords. */
s128 *func_0028A8E8(s32 *, s128 *, s32);
/* matching device: the table pointer is untyped here; the definition uses its own table type. */
s32 func_003AFB68(void *, s32);
/* matching device: takes and returns the packet pointer here; the definition passes it as an integer. */
s128 *func_003AFE00(s128 *, s32);
extern const u64 D_006EB0A0[];

/* Group stride and vector bounds follow the lookup in func_005098B0. */
typedef struct {
    s32 *start, *finish, *end;
    void *entry;
    f32 sort;
    s32 last;
} Group;
typedef struct {
    Group *start, *finish, *end;
    s32 pad;
    f32 sort;
    s32 pad14;
    void *ctx;
} Batch;
typedef struct { u32 xyz, uv, rgba; } Vertex;
typedef struct {
    u8 flags, blend;
    s16 texture;
    Vertex v[4];
} Sprite;

/* matching device: declared with the batch and group types of this file; the definition names them differently. */
s32 func_005098B0(Batch *, void *, Group **, s32 *);

}

static inline s128 pack(u64 lo, u64 hi)
{
    s128 result;
    /* matching device: pack the low doublewords into one quadword. */
    asm volatile("pcpyld %0,%1,%2" : "=r"(result) : "r"(hi), "r"(lo));
    return result;
}

/* matching device: as pack(), as a macro so that the operands are evaluated in place. */
#define PACK(lo, hi) __extension__ ({ \
    s128 packed_; \
    asm volatile("pcpyld %0,%1,%2" : "=r"(packed_) : "r"((u64)(hi)), "r"((u64)(lo))); \
    packed_; \
})

/* matching device: stores through a union with a vector member stay in order with the sprite loads. */
typedef float Vec __attribute__((vector_size(16)));
union Quad { Vec v; s128 q; };
#define AT(p, n) ((Quad *)(p))[n].q

/* Writes one A+D register packet. */
static inline s128 *write_reg(s128 *p, u64 reg, u64 value)
{
    AT(p, 0) = pack(0x10000002, 0x5000000211000000ULL);
    AT(p, 1) = pack((1ULL << 60) | 0x8001, 0xE);
    AT(p, 2) = pack(value, reg);
    return p + 3;
}

/* Creates the group's packet entry on first use. */
static inline void makeEntry(Batch *batch, Group *group)
{
    if (!group->entry) {
        void *ctx = batch->ctx;
        Key key __attribute__((aligned(16)));
        func_003AFC08(&key);
        key.data = group->start;
        key.sort = batch->sort + group->sort;
        key.count = group->finish - group->start;
        group->entry = func_003B7A00(ctx, &key);
    }
}

extern "C" void func_0050897C(Batch *batch, Sprite *s)
{
    Group *group;
    s32 index;
    s128 *p;

    if (s->texture < 0x800) {
        if (!func_005098B0(batch, (void *)(s32)s->texture, &group, &index)) {
            /* matching device: an empty asm keeps the early return next to its test. */
            asm("");
            return;
        }
    } else {
        index = 0;
        group = batch->start;
    }
    makeEntry(batch, group);
    func_003B76D0(batch->ctx, group->entry);
    p = (s128 *)func_003B7740(batch->ctx, 0);
    if (group->last != s->texture) {
        if (s->texture >= 0x800)
            p = func_0028A8E8(func_0028A31C(), p, s->texture);
        else
            p = func_003AFE00(p, func_003AFB68(group->entry, index));
        p = write_reg(p, 0x42, 0x8000000044ULL);
        p = write_reg(p, 8, 0);
        p = write_reg(p, 0x47, 0x50002);
        group->last = s->texture;
    }
    if (s->blend) {
        p = write_reg(p, 0x42, D_006EB0A0[s->blend]);
        if (s->blend >= 9)
            p = write_reg(p, 0x47, 0x5400F);
        else if (s->blend >= 6)
            p = write_reg(p, 0x47, 0x53001);
    }
    u64 flags = s->flags;
    u64 clamped = flags & 1;
    /* matching device: keep the bit in a 64-bit register before it is narrowed for the test. */
    asm("" : "+r"(clamped));
    if ((u8)clamped)
        p = write_reg(p, 8, flags & 15);

    ((u64 *)p)[0] = 0x10000008;
    ((u64 *)p)[1] = 0x5000000800000000ULL;
    p++;
    p[0] = pack((53ULL << 58) | 0x8001, 0x5135135135130ULL);
    if (s->flags & 128)
        p[1] = pack(0x14C, s->v[0].uv);
    else
        p[1] = pack(0x15C, s->v[0].uv);
    u64 z = 0xFFFF000000000000ULL;
    u64 xyz = s->v[0].xyz;
    /* matching device: load the first position before the first color. */
    asm volatile("" : : "r"(xyz));
    AT(p, 2) = PACK(s->v[0].rgba, xyz | z);
    AT(p, 3) = pack(s->v[1].uv, s->v[1].rgba);
    AT(p, 4) = pack(s->v[1].xyz | z, s->v[2].uv);
    AT(p, 5) = pack(s->v[2].rgba, s->v[2].xyz | z);
    AT(p, 6) = pack(s->v[3].uv, s->v[3].rgba);
    AT(p, 7) = pack(s->v[3].xyz | z, 0);
    p += 8;
    if (s->blend)
        p = write_reg(p, 0x42, 0x8000000044ULL);
    if (s->flags & 1)
        p = write_reg(p, 8, 0);
    func_003B7798(batch->ctx, (u64 *)p);
}
