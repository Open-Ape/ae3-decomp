#include "common.h"

extern char D_006F1A10[], D_006F1A30[];
extern void *D_006A3318, *D_006A331C;

void *func_00252E1C(void);
s32 func_00252C18(void *manager);
s32 func_00252B3C(void *manager, const char *path, s32 mode, s32 flags);
void func_00252B8C(void *manager, const char *path);
void func_0026DD4C(void **resource, s32 handle);
void func_0026DF68(void **resource);
void func_0026DDC8(void **resource);
void func_00288530(s32 slot);
void func_002B5AB0(void *object);
void func_0052F9DC(void *object);
void func_0038C3E8(void *object);
void func_002B4490(void *object);
void func_002ABCA0(void *object, f32 target, f32 step);
void func_002B8354(void *object, f32 target, f32 step);

/* Releases the US memory-card UI pack and its screen objects. */
void func_0052E310(u8 *screen) {
    void *resource;
    void *manager;

    if (!screen[6]) return;
    func_002B5AB0(screen + 0x110);
    if (screen[0xF0]) screen[0xF0] = 0;
    func_0052F9DC(screen + 0x188);
    func_0038C3E8(screen + 0x4D0);
    func_002B4490(screen + 0x470);
    func_002B4490(screen + 0x410);
    func_002B4490(screen + 0x3B0);
    func_002B4490(screen + 0x350);
    func_002B4490(screen + 0x2F0);
    func_002B4490(screen + 0x290);
    func_002B4490(screen + 0x230);
    func_00288530(0x1E);
    func_00288530(0x1D);
    if (screen[0x2C]) {
        func_00288530(1);
        screen[0x2C] = 0;
    }
    manager = func_00252E1C();
    func_0026DD4C(&resource, func_00252B3C(manager, D_006F1A10, func_00252C18(manager), 0));
    func_0026DF68(&resource);
    func_0026DDC8(&resource);
    func_00252B8C(manager, D_006F1A30);
    if (*(s32 *)(screen + 0x10) == 0) {
        if (D_006A3318) func_002ABCA0(D_006A3318, 1.0f, 0.03f);
        if (D_006A331C) func_002B8354(D_006A331C, 1.0f, 0.03f);
    }
    screen[6] = 0;
}
