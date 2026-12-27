/* A function of particle.cpp in a file of its own, because it needs other options of the compiler. */
#include "common.h"

/* The parts of BaseParticle and Emitter (game/effects/particle.h and emitter.h, for C++) that are used here. */
typedef struct BaseParticle {
    u8 unknown_00[0x18];
    f32 uvSpeed;                /* 0x18: how often the animation runs during the life */
    s32 firstPicture;           /* 0x1C */
    u8 unknown_20[0xA0 - 0x20];
    f32 left, top, right, bottom;   /* 0xA0: the part of the texture that is shown, 0 to 1 */
} BaseParticle;

typedef struct Emitter {
    u8 unknown_00[0x368];
    u8 textureColumns;          /* 0x368: pictures side by side, */
    u8 textureRows;             /* 0x369: and one above the other */
    u8 unknown_36A[0x374 - 0x36A];
    void *texture;              /* 0x374: or 0 */
} Emitter;

/* The number without its fraction. */
/* matching device: converts in the floating-point unit. */
static inline f32 wholeNumber(f32 number)
{
    f32 whole;
    __asm__ ("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(whole) : "f"(number));
    return (f32)whole;
}

/* Chooses the picture of the animation for this time of the life (0 to 1). The pictures are counted from left to right and then
 * from top to bottom, and begin again after the last one. Without a texture or a division it is the whole texture. */
void BaseParticle_updatePicture(BaseParticle *self, Emitter *element, f32 time) {
    f32 width;
    f32 place;
    f32 height;
    f32 pictures;
    f32 number;
    f32 left;
    f32 top;
    f32 bottom;
    f32 right;
    s32 picture;
    u8 columns;
    u8 rows;

    bottom = 1.0f;
    top = 0.0f;
    left = 0.0f;
    right = 1.0f;
    if (element->texture != 0) {
        columns = element->textureColumns;
        rows = element->textureRows;
        pictures = (f32) (columns * rows);
        number = 0.0f;
        if (pictures > 0.0f) {
            place = (f32) self->firstPicture + (pictures * self->uvSpeed * time);
            number = place - (wholeNumber(place / pictures) * pictures);
        }
        if (columns != 0) {
            if (rows != 0) {
                picture = (s32) number;
                width = 1.0f / (f32) columns;
                height = 1.0f / (f32) rows;
                left = (f32) (picture % (s32) columns) * width;
                top = (f32) (picture / (s32) columns) * height;
                right = left + width;
                bottom = top + height;
            }
        }
    }
    self->bottom = bottom;
    self->left = left;
    /* matching device: two of the stores are finished before the other two. */
    __asm__("" : "+r"(self) :  : "memory");
    self->top = top;
    self->right = right;
}
