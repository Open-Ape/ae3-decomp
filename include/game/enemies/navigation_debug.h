#ifndef GAME_ENEMIES_NAVIGATION_DEBUG_H
#define GAME_ENEMIES_NAVIGATION_DEBUG_H

/* The debug drawing (class DbgDraw), as far as the files navigation_*.cpp use it. Colors are red, green, blue and alpha. */

#include "game/types.h"

struct NavMatrix;
struct DbgDraw;

/* matching device: how a source hands over its vectors, see SIMD_VECTOR_AS_FLOATS in game/types.h. */
#ifdef SIMD_VECTOR_AS_FLOATS
typedef simd::Floats DrawVector;
#else
typedef u128 DrawVector;
#endif

extern "C" {
void DbgDraw_construct(DbgDraw *self) throw();                              /* its constructor */
/* Two switches for everything that is drawn afterwards. What they change is not known; all callers here set both alike. */
void DbgDraw_setDepthWrite(DbgDraw *self, s32 on) throw();
void DbgDraw_setDepthTest(DbgDraw *self, s32 on) throw();
/* A line with a color at each end. */
void DbgDraw_addLine(DbgDraw *self, DrawVector start, DrawVector startColor, DrawVector end, DrawVector endColor) throw();
void DbgDraw_addText(DbgDraw *self, DrawVector position, const char *format, ...);     /* a text as printf makes it */
void DbgDraw_addCylinder(DbgDraw *self, const NavMatrix *matrix, DrawVector color, s32);   /* a cylinder */
void DbgDraw_addMarker(DbgDraw *self, DrawVector center, DrawVector color, f32 radius); /* a ball, probably */
}

struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

/* The one that all files share. */
inline __attribute__((always_inline)) DbgDraw &debugDraw()
{
    static DbgDraw draw;
    return draw;
}

#endif
