#include "common.h"
#include "m2c_macros.h"

s32 drawZoomedPicture(s32, s32, u32, f32);
f32 Tween_update(f32 *);
void ModelNode_setMaterial(void *, s32);
extern void *renderContexts;
extern const f32 D_00712CF8, D_00712CFC, D_00712D00;

/* matching device: keep the address of each threshold in its own register. */
#define LOAD_FLOAT(symbol, base) ({ \
    register const f32 *addr asm(base); \
    asm("lui %0,%%hi(%1)\n\taddiu %0,%0,%%lo(%1)" : "=r"(addr) : "i"(&(symbol))); \
    *addr; \
})

/* Blends a magnified copy of the last frame into the picture and changes the player's material as the catch progresses. */
void CatchAction_drawBlur(u8 *self, u8 skip)
{
    void *parent = M2C_FIELD(self, void **, 0x20);
    Tween_update((f32 *)(self + 0x128));
    s32 amount = 0x80 - (s32)M2C_FIELD(self, f32 *, 0x104);
    void *context = renderContexts;
    s32 state = M2C_FIELD(self, s32 *, 0x180);
    f32 scale = 1.005f;
    /* matching device: build the packed color in a2 across the state test. */
    register u32 color asm("a2") = 0x80808080;
    if (state != 1) {
        /* matching device: retain the separate branches for states one and two. */
        asm("" : "+r"(state));
        if (state != 2)
            goto draw;
    }
    scale = LOAD_FLOAT(D_00712CF8, "t6"); /* 1.05 */
draw:
    drawZoomedPicture(M2C_FIELD(context, s32 *, 0x30), amount, color, scale);
    Tween_update((f32 *)(self + 0xF8));
    /* matching device: load the receiver into t7 before either threshold test. */
    register void *owner asm("t7") = M2C_FIELD(M2C_FIELD(parent, void **, 0x2E4), void **, 4);
    s32 action = 13;
    f32 value = M2C_FIELD(self, f32 *, 0x134);
    asm("" : "+r"(owner));
    if (!skip && !(value > LOAD_FLOAT(D_00712CFC, "t4"))) { /* 0.85 */
        action = 11;
        if (!(value > LOAD_FLOAT(D_00712D00, "t6"))) /* 0.1 */
            return;
    }
    ModelNode_setMaterial(owner, action);
}
