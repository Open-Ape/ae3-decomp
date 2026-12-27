#include "common.h"

/* A quadword of a DMA/VIF packet. */
typedef union {
    s128 q;
    u64 d[2];
    u32 w[4];
} QW;

/* Layouts inferred from the accesses here and in the neighbouring packet writers. */
typedef struct {
    u32 index;
    u32 pad;
    u32 value[2], mask[2];
} Setting;

typedef struct {
    Setting *settings;
    u8 count;
} SettingList;

typedef struct {
    QW color;
    u8 pad10[0x20];
    u8 texture;
    u8 pad31;
    u8 mode;
    u8 pad33[3];
    u8 lit;
} Material;

typedef struct { Material *material; } Surface;

typedef struct { u64 value, mask; } Register;

typedef struct {
    u8 pad[0x838];
    Register registers[1];
} Context;

/* 0x4000400000008000: the low half of the GIF tag, with the flags added at bit 47. */
#define TAG 0x4000400000008000ULL

extern QW D_007214B0, D_007214C0, D_007214D0;

/* matching device: the next four functions take and return these addresses as byte pointers or ints where they
 * are defined. */
extern s32 I3dLayer_hasRegisterOverrides(Surface *surface);
extern u8 *I3dLayer_getRegisterOverrides(Surface *surface);
extern s32 I3dNode_type74_hasRegisterSettings(u8 *track);
extern SettingList **I3dNode_type74_getRegisterSettings(u8 *track);
extern QW *I3dMaterialPackets_addTestRegister(QW *p, Material *material);
extern QW *I3dMaterialPackets_addBlendRegister(QW *p, Material *material);
/* matching device: the narrow count and tag types give the retail argument masks. The last word is declared with 32
   bits; the definition takes 64 and uses the low half. */
extern u64 *dmaPacket_addTag(void *packet, u16 qwc, u8 tag, s64 addr, u32 vif0, s32 vif1);

/* matching device: pack a GIF register pair and store it as one quadword. */
static inline void set_pair(QW *p, u64 lo, u64 hi)
{
    u128 pair;
    __asm__ volatile("pcpyld %0,%2,%1\n\tsq %0,0(%3)" : "=&r"(pair) : "r"(lo), "r"(hi), "r"(p) : "memory");
}

static inline void copy(QW *dst, const QW *src)
{
    dst->q = src->q;
}

/* Writes the packet of a surface's drawing state: the GS registers of its material, with the values its tracks
 * override, the GIF tag of its primitives and its colors. Returns the end of the packet. */
QW *I3dMaterialPackets_addLayerState(QW *p, Context *context, Surface *surface, void *fog, QW *lights, u32 skinned, u8 later)
{
    QW *packet = p;
    QW *start;
    Material *material = surface->material;
    u32 mode = material->mode;
    s32 count, size;
    u64 flags, base, tag;
    QW *pair;

    p[1].w[0] = 0x11;
    p += 3;
    start = p;
    p = I3dMaterialPackets_addBlendRegister(I3dMaterialPackets_addTestRegister(p, material), material);
    if (I3dLayer_hasRegisterOverrides(surface)) {
        u8 *track = I3dLayer_getRegisterOverrides(surface);
        if (I3dNode_type74_hasRegisterSettings(track)) {
            SettingList *list = *I3dNode_type74_getRegisterSettings(track);
            Setting *setting = list->settings;
            Setting *end = setting + list->count;
            while (setting < end) {
                /* matching device: the byte offset is added to the context as a word, which keeps the operand order. */
                Register *reg = (Register *)(setting->index * 16 + (u32)context + 0x838);
                u64 mask = setting->mask[0] | (u64)setting->mask[1] << 32;
                mask |= reg->mask;
                p->d[0] = (reg->value & mask) | ((setting->value[0] | (u64)setting->value[1] << 32) & ~mask);
                p->d[1] = setting->index;
                setting++;
                p++;
            }
        }
    }
    count = p - start;
    start[-2].w[1] = count + 1;
    set_pair(&start[-1], (count | 0x8000) | ((u64)1 << 60), 0xE);

    p->w[0] = 0x190;
    p->w[1] = mode == 2 ? 0x3F8 : 0x3F7;
    p->w[2] = 0x3F4;
    base = (u64)skinned << 4;
    flags = base | 0xD;
    if (material->texture == 3)
        flags = base | 5;
    pair = &p[1];
    if (fog)
        tag = ((flags | 0x60) << 47) | TAG;
    else
        tag = ((flags | 0x40) << 47) | TAG;
    set_pair(pair, tag, 0x512A);

    copy(&p[2], skinned ? &D_007214B0 : &D_007214C0);
    if (mode == 0)
        p[3].q = D_007214D0.q;
    else if (material->lit)
        p[3].q = lights->q;
    else
        /* matching device: store (0, 0, 0, 1) from the constant vector register. */
        __asm__ volatile("sqc2 $vf0,0(%0)" : : "r"(&p[3]) : "memory");
    p += 4;
    if (mode == 2) {
        p->q = material->color.q;
        p++;
    }
    if (later) {
        p->w[0] = 0x15E;
        p++;
    }

    size = p - packet;
    p->w[0] = (size - 1) | 0x60028000;
    p->w[1] = 0xA;
    p->w[2] = 0;
    p->w[3] = 0x14000001;
    p++;
    dmaPacket_addTag(packet, size, 0x10, 0, 0x01000101, ((size - 1) << 16) | 0x6C008000);
    return p;
}
