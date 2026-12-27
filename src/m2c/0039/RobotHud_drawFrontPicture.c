#include "common.h"
#include "m2c_macros.h"

typedef struct {
    s32 mode;
    void *data;
    s32 count;
    u8 pad[20];
} Key;

void GsState_construct();
s32 RenderContext_useState();
u32 RenderContext_beginPacket(void *, f32);
void RenderContext_endPacket();
void *RenderContext_getState();
extern void *renderContexts;

typedef struct { s128 lo, hi; } Name;
extern Name D_0071EDA0;
s32 getTexDb();
s32 TexDb_find();
s32 GsStateEntry_useTexture();
void *dmaPacket_addTextureSettings(s32, s32);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
u64 *dmaPacket_addUvSprite(u64 *, u64, u64, u64, u64, u64);

/* Draws the picture robo_front near the middle of the screen; not called in this version. */
void RobotHud_drawFrontPicture(void)
{
    Name name = D_0071EDA0;
    Key key;
    s32 id;
    void *table;
    void *entry;
    u64 *packet;

    id = TexDb_find(getTexDb(), &name);
    if (id >= 0) {
        table = M2C_FIELD(renderContexts, void **, 0x34);
        GsState_construct(&key);
        key.mode = 0;
        key.data = &id;
        key.count = 1;
        entry = RenderContext_getState(table, &key);
        RenderContext_useState(table, entry);
        packet = (u64 *)RenderContext_beginPacket(table, 0.0f);
        packet = dmaPacket_addGsRegister(packet, 0x42, 0x8000000048ULL);
        packet = dmaPacket_addGsRegister(packet, 8, 0);
        packet = dmaPacket_addGsRegister(packet, 0x47, 0x30002);
        packet = dmaPacket_addTextureSettings((s32)packet, GsStateEntry_useTexture(entry, 0));
        packet = dmaPacket_addUvSprite(packet, 0x76007800, 0x7E008800, 0, 0x10001000, 0x80808080ULL);
        RenderContext_endPacket(table, packet);
    }
}
