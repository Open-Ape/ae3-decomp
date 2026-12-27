#include "common.h"

/* matching device: -fno-strict-aliasing keeps the surface load ahead of the flag and address writes. */

/* Layouts inferred from the accesses here and in the matched packet writers. */
typedef struct { u8 pad[0x1C]; s32 index; } Material;
typedef struct { Material *material; u8 pad[12]; } Surface;
typedef struct { u32 pad; u32 count; Surface *surfaces; } SurfaceList;
typedef struct { void *info; u32 pad; SurfaceList *list; } Object;
typedef struct Modifier Modifier;
typedef struct { u8 pad[0x814]; void *heap; } Context;
typedef struct {
    u8 pad[0xC];
    void *skin;
    u8 pad10[0xC];
    u32 *starts;
    u32 address;
    void *lights;
    void *camera;
    void *fog;
    Object *object;
} Cached;

extern u8 D_007214A0[];

/* matching device: the packet start is returned as a pointer; the definition returns it as an int. */
extern u64 *I3dRender_getWritePointer(void *heap);
/* matching device: the packet end is passed as a pointer; the definition takes it as a word. */
extern s32 I3dRender_setWritePointer(void *heap, u64 *end);
extern s32 GsStateEntry_useTexture(void *table, s32 index);
/* matching device: narrow arguments as in the other packet writers; the definition takes wider ones. */
extern u64 *dmaPacket_addTag(u64 *packet, u16 qwc, u8 tag, s64 address, u32 vif0, s64 vif1);
extern u64 *I3dMaterialPackets_addCamera(u64 *packet, void *camera, void *fog);
extern u64 *I3dMaterialPackets_addLayerState(u64 *packet, Context *context, Surface *surface, void *fog, void *lights, s32 skinned, s32 later);
extern u64 *I3dMaterialPackets_addLights(u64 *packet, Material *material, void *camera, void *lights);
extern u64 *I3dMaterialPackets_addTextureMatrices(u64 *packet, Surface *surface, void *camera, u8 *active);
/* matching device: the fifth argument is a flag here; the definition declares it as a pointer and only tests it. */
extern u64 *I3dMaterialPackets_addColorsAndUv(u64 *packet, Surface *surface, void *fog, Modifier *modifier, s32 skinned, u8 active, f32 time);

static inline u32 physical(void *p)
{
    return ((u32)p << 4) >> 4;
}

/* Writes the packets of every surface of an object and records where each one starts. */
void I3dMaterialPackets_build(Cached *cached, Context *context, Modifier *modifier)
{
    u8 active;
    u32 i = 0;
    void *heap = context->heap;
    void *camera = cached->camera;
    void *fog = cached->fog;
    Object *object = cached->object;
    s32 used = 0;
    void *lights = cached->lights;
    u64 *packet = I3dRender_getWritePointer(heap);
    u32 count;

    cached->address = physical(packet);
    packet = I3dMaterialPackets_addCamera(packet, camera, fog);
    count = (object->list->count << 8) >> 8;
    for (; i < count; i++) {
        Surface *surface = &object->list->surfaces[i];
        Material *material = surface->material;
        s32 skinned = 0;

        active = 0;
        cached->starts[i] = physical(packet);
        if (material->index >= 0) {
            skinned = 1;
            u32 address = GsStateEntry_useTexture(cached->skin, used);
            used++;
            packet = dmaPacket_addTag(packet, 6, 0x30, (s32)address, 0x01000101, 0x6C068001);
            packet = dmaPacket_addTag(packet, 0, 0x10, 0, 0x64018000, 0x11);
            packet = dmaPacket_addTag(packet, 1, 0x30, (s32)(u32)D_007214A0, 6, 0x60028007);
        }
        packet = I3dMaterialPackets_addLayerState(packet, context, surface, fog, lights, skinned, i != 0);
        packet = I3dMaterialPackets_addLights(packet, material, camera, lights);
        packet = I3dMaterialPackets_addTextureMatrices(packet, surface, camera, &active);
        packet = I3dMaterialPackets_addColorsAndUv(packet, surface, fog, modifier, skinned, active, 0.0f);
    }
    I3dRender_setWritePointer(heap, packet);
}
