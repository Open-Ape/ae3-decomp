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

extern void *renderContexts;
extern u32 D_00699A04;
extern void *D_00699A08;
extern const char D_0071CE58[];

/* Chooses the texture of the ropes and opens the drawing list for them; called once per frame if there is a rope to
 * draw. */
void trapRender_beginRopes(void)
{
    u32 data[2];
    data[0] = data[1] = 0;
    Key key __attribute__((aligned(16)));
    void *table = M2C_FIELD(renderContexts, void **, 0x28);
    data[0] = TexDb_findText(getTexDb(), D_0071CE58);
    GsState_construct(&key);
    key.data = (u32 *)data;
    key.n = 2;
    key.f = 1500.0f;
    D_00699A08 = RenderContext_getState(table, &key);
    RenderContext_useState(table, D_00699A08);
    D_00699A04 = RenderContext_beginPacket(table, 0.0f);
}
