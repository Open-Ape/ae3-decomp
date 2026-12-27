#include "common.h"

/* Key fields inferred from the hash and equality checks in RenderContext_getState. */
typedef struct {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
} Key;

void GsState_construct(Key *);
void *RenderContext_getState(void *, Key *);
s32 RenderContext_useState(void *, void *);
u32 RenderContext_beginPacket(void *, f32);
void RenderContext_endPacket(void *, u64 *);
s32 *getTexDb(void);
s32 GsStateEntry_useTexture(void *, s32);
u64 *dmaPacket_addTextureSettings(u64 *, s32);
u64 *dmaPacket_addUvSprite(u64 *, u64, u64, u64, u64, u64);
u64 gs_packRgbaq(s32, s32, s32, s32, f32);
u64 gs_packUv(s32, s32);
u64 gs_packXyz(s32, s32, s32);

extern void **renderContexts;
extern s32 pictureHeight;
s32 TexDb_findText(s32 *, const char *);
f32 TrapConfig_getNumber(s32, const char *);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);

extern s32 D_00699A00;
extern void *D_006ADCF0;
extern const char D_006DFFA0[], D_006DFFB0[];

/* Stack layout inferred from the key, UV and edge stores for two columns. */
typedef struct {
    s32 id;
    u8 pad04[12];
    Key key;
    u8 pad28[8];
    s32 uv[4];
    s32 y[4];
    s32 edge[4];
} SpriteWork;

/* Draws a strip of film running along both sides of the picture with the given opacity, 0 to 127. */
void DemoFilmStrip_draw(f32 *state, s32 alpha)
{
    SpriteWork work;
    void *table;
    u64 *p;
    s32 i, top;

    work.id = TexDb_findText(getTexDb(), D_006DFFA0);
    table = renderContexts[13];
    GsState_construct(&work.key);
    work.key.data = &work.id;
    work.key.count = 1;
    D_006ADCF0 = RenderContext_getState(table, &work.key);
    RenderContext_useState(table, D_006ADCF0);
    void *manager = renderContexts[13];
    p = (u64 *)RenderContext_beginPacket(manager, 0.0f);
    p = dmaPacket_addGsRegister(p, 0x47, 0x7000D);
    p = dmaPacket_addGsRegister(p, 0x42, 0x44);
    p = dmaPacket_addTextureSettings(p, GsStateEntry_useTexture(D_006ADCF0, 0));
    top = 0x800 - pictureHeight / 2;
    work.uv[1] = work.uv[0] = 8;
    work.uv[2] = 0x408;
    work.uv[3] = 0x3E8;
    p = dmaPacket_addGsRegister(p, 8, 0xF80010000AULL);
    work.y[1] = work.y[0] = ((s32)(state[2] * TrapConfig_getNumber(D_00699A00, D_006DFFB0) * 960.0f) & 0x3FF) - 0x400;

    for (i = 0; i < 2; i++) {
        s32 x = i ? 0x1C00 : 0;
        for (; work.y[i] < 0x1E00; work.y[i] += 0x400) {
            u64 xyz0, xyz1, uv0, uv1, rgba;
            work.edge[0] = work.y[i];
            work.edge[1] = work.y[i] + 0x400;
            xyz0 = gs_packXyz(x + 0x7000, top * 16 + work.edge[0], 0x2FFFFFF);
            xyz1 = gs_packXyz(x + 0x7400, top * 16 + work.edge[1], 0x2FFFFFF);
            uv0 = gs_packUv(work.uv[0], work.uv[1]);
            uv1 = gs_packUv(work.uv[2], work.uv[3]);
            rgba = gs_packRgbaq(128, 128, 128, alpha, 1.0f);
            p = dmaPacket_addUvSprite(p, xyz0, xyz1, uv0, uv1, rgba);
        }
    }
    RenderContext_endPacket(manager, p);
}
