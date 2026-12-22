#include "common.h"

/* Draws an animated overlay at a given time. Layouts and names are inferred from the accesses. */
struct Matrix {
    u128 row[4];
};

struct ColorKey {
    u32 color;
    f32 time;
};

struct Screen {
    u8 pad[0x2C];
    void *canvas;
};
extern "C" Screen *D_00649434;

/* Holds a pose track, a colour track, visibility events and the blend mode. */
struct Overlay {
    u8 pad[0x20];
    u8 poses[0x30];
    u8 colors[4];
    u8 events[4];
    s32 blend;
};

extern "C" {
s32 func_00260000(void *, Matrix *, bool *, f32);
s32 func_002601BC(void *, s32 *, f32);
s32 func_00260374(void *, ColorKey *, bool, f32);
void func_00441F40(Matrix *);
void func_00272FD4(void *, Matrix *, u64);
void func_00273328(void *, Matrix *, u64);
void func_00273684(void *, Matrix *, u64);
void func_00273A90(void *, Matrix *, u64);
}

extern "C" void func_00264E10(Overlay *self, f32 time)
{
    s32 visible;
    if (!func_002601BC(self->events, &visible, time) || !visible)
        return;

    bool stepped;
    Matrix matrix;
    func_00441F40(&matrix);
    func_00260000(self->poses, &matrix, &stepped, time);
    ColorKey key;
    func_00260374(self->colors, &key, stepped, time);

    void *canvas = D_00649434->canvas;
    u32 color = key.color;
    u32 alpha = color >> 24;
    if (alpha == 0xFF)
        return;
    switch (self->blend) {
    case 0:
        func_00272FD4(canvas, &matrix, (color & 0xFF000000) | 0x808080);
        break;
    case 1:
        func_00273328(canvas, &matrix, color);
        break;
    case 2:
        func_00273684(canvas, &matrix, color);
        break;
    case 3:
        if (alpha)
            func_00273A90(canvas, &matrix, color);
        break;
    }
}
