#include "common.h"
#include "m2c_macros.h"

typedef struct {
    f32 f;
    u32 *data;
    u32 n, a, b, c;
} Key;

void GsState_construct(Key *);
void *RenderContext_getState(void *, Key *);
s32 RenderContext_useState(void *, void *);
u32 RenderContext_beginPacket(void *, f32);

s32 *getTexDb(void);
s32 TexDb_findText(s32 *, const char *);

s32 drawPacket_allocateData(s32);
s32 packet_drawIndexed(u32, u64, u64, u64, u64, s32 *);
s64 screen_getDrawPage(void);
void RenderContext_endPacket();
extern const char D_006ED740[];

void drawIndexedPicture(void *arg0, u64 arg1, u64 arg2, u64 arg3, s32 *arg4)
{
    Key key __attribute__((aligned(16)));
    u32 value;
    u32 packet;

    GsState_construct(&key);
    value = TexDb_findText(getTexDb(), D_006ED740);
    key.f = 100000.0f;
    key.data = &value;
    key.n = 1;
    RenderContext_useState(arg0, RenderContext_getState(arg0, &key));
    if (arg4 == NULL) {
        s32 *p;
        s32 i = 0;
        s32 *palette = (s32 *)drawPacket_allocateData(0x400);
        p = palette;
        do {
            *p++ = i | ((i << 16) | (i << 8)) | 0x80000000;
            i++;
        } while (i < 256);
        arg4 = palette;
    }
    packet = RenderContext_beginPacket(arg0, 0.0f);
    RenderContext_endPacket(arg0, packet_drawIndexed(packet, screen_getDrawPage(), arg1, arg2, arg3, arg4));
}
