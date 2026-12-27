#include "common.h"

typedef struct Handle {
    s32 v;
    s32 pad[2];
} Handle;

typedef struct Args {
    s32 f0;
    Handle *f4;
    s32 f8;
    s32 pad[5];
} Args;

typedef struct Ctx {
    u8 pad[0x38];
    void *f38;
} Ctx;

extern Ctx *renderContexts;
extern s32 D_0063F938;
extern char D_006DBC00[];

s32 getTexDb(void);
s32 TexDb_findText(s32, char *);
void GsState_construct(Args *);
s32 RenderContext_getState(void *, Args *);
s32 RenderContext_useState(void *, s32);

/* Makes the texture with the cached letters the current one before the texts are drawn. */
void textSystem_selectFontTexture(void) {
    Handle h;

    h.v = TexDb_findText(getTexDb(), D_006DBC00);
    {
        Args a;
        void *m;

        GsState_construct(&a);
        a.f4 = &h;
        m = renderContexts->f38;
        a.f8 = 1;
        D_0063F938 = RenderContext_getState(m, &a);
        RenderContext_useState(m, D_0063F938);
    }
}
