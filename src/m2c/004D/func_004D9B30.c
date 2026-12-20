#include "common.h"
#include "m2c_macros.h"

void func_00159C04(s32);
void *func_00159C20(void);
void *func_00208C38(void);
void func_00252AE4(void *, void *);
int func_00252B3C(void *, void *, int, int);
s32 func_00252B8C(void *, void *);
int func_00252C18(void *);
void *func_00252E1C(void);
void func_0026DD4C(void *, int);
void func_0026DDC8(void *);
void func_0026DF50(void *);
void func_0026DF68(void *);
u8 func_00288498(int, int, int);
void func_00288530(int);
void func_00288798(void);
void func_002B43A0(void *, void *, void *, int);
void func_002B4490(void *);
u128 func_002B508C(void *, const char *, int);
void func_002B5248(void *);
void func_002B5588(void *);
s32 func_0038AA78(void *, s32);
void func_0038C1A0(void *, int, void *, void *);
void func_0038C3E8(void *);
void func_0038C444(void *, int);
void func_0038C44C(void *, f32, f32, f32);
void func_0038C618(void *, f32, f32);
void func_0038C638(void *);
void func_0038C6B4(void *);
f32 func_0044C39C(u128);
f32 func_0044C3A8(u128);
extern u8 D_00647930;
extern M2C_UNK D_00699D38;
extern const char *D_006ADAC0[];
extern M2C_UNK D_006DFB60;
extern M2C_UNK D_006DFB80;
extern M2C_UNK D_006DFB90;
extern M2C_UNK D_006DFBA0;
extern M2C_UNK D_006DFBA8;
extern M2C_UNK D_006DFBB8;
extern s32 D_0072B968[];
extern s32 D_0072B980[];

/* The offsets and 0..4 clamp suggest a menu with a movable selection. */
void *func_004D9B30(void *self)
{
    u8 handle[0x10] __attribute__((aligned(16)));
    void *input;
    f32 initialY;
    f32 y;
    void *manager;
    void *initialContext;
    u128 initialPoint;
    u128 point;
    void *context;
    void *result;
    void *activeCursor;
    void *initialCursor;
    void *cursor;
    void *initialPanel;
    void *panel;

    if (M2C_FIELD(self, s32 *, 8) == 0) {
        initialPanel = self + 0x10;
        initialContext = func_00252E1C();
        initialCursor = self + 0x70;
        func_0026DD4C(handle, func_00252B3C(initialContext, &D_006DFB60, func_00252C18(initialContext), 0));
        func_0026DF50(handle);
        func_0026DDC8(handle);
        func_00288498(0x1D, 0x40, 0x40);
        func_00288498(0x1E, 0x40, 0x40);
        func_002B43A0(initialPanel, &D_006DFB80, &D_006DFB90, 0x1E);
        func_0038C1A0(initialCursor, 0x1E, &D_006DFBA8, &D_006DFBA0);
        func_0038C618(initialCursor, 1.0f, 0.2f);
        initialPoint = func_002B508C(initialPanel, D_006ADAC0[M2C_FIELD(self, s32 *, 0xD0)], 4);
        initialY = func_0044C3A8(initialPoint) + 0.1f;
        func_0038C44C(initialCursor, func_0044C39C(initialPoint), initialY, 0.0f);
        func_0038C444(initialCursor, 1);
        func_002B5588(initialPanel);
        ++M2C_FIELD(self, s32 *, 8);
        goto update;
    }
    input = &D_00699D38;
    if (func_0038AA78(input, 0) == 3) {
        if (--M2C_FIELD(self, s32 *, 0xD0) < 0)
            M2C_FIELD(self, s32 *, 0xD0) = 0;
    } else if (func_0038AA78(input, 0) == 4) {
        if (++M2C_FIELD(self, s32 *, 0xD0) > 4)
            M2C_FIELD(self, s32 *, 0xD0) = 4;
    }
    panel = self + 0x10;
    cursor = self + 0x70;
    point = func_002B508C(panel, D_006ADAC0[M2C_FIELD(self, s32 *, 0xD0)], 4);
    y = func_0044C3A8(point) + 0.1f;
    func_0038C44C(cursor, func_0044C39C(point), y, 0.0f);
    if (func_0038AA78(input, 0) == 5) {
        func_0038C3E8(cursor);
        func_002B4490(panel);
        func_00288530(0x1E);
        func_00288530(0x1D);
        context = func_00252E1C();
        func_0026DD4C(handle, func_00252B3C(context, &D_006DFB60, func_00252C18(context), 0));
        func_0026DF68(handle);
        func_0026DDC8(handle);
        func_00252B8C(context, &D_006DFBB8);
        s32 index = M2C_FIELD(self, s32 *, 0xD0);
        u32 offset = (u32)index << 2;
        /* matching device: keep the selected table in t7 and scale the index separately. */
        register s32 *table asm("t7") = D_00647930 ? D_0072B968 : D_0072B980;
        func_00159C04(*(s32 *)(offset + (u32)table));
        manager = func_00252E1C();
        func_00252AE4(manager, func_00159C20());
        result = func_00208C38();
    } else {
update:
        activeCursor = self + 0x70;
        func_002B5248(self + 0x10);
        func_0038C638(activeCursor);
        func_0038C6B4(activeCursor);
        func_00288798();
        result = 0;
    }
    return result;
}
