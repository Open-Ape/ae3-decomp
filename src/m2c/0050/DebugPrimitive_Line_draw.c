#include "common.h"

typedef struct { s128 a, b; } Pair;
typedef struct { s128 pad; Pair key; s128 x, y; } Owner;
extern void *D_00649300;
s128 debugDraw_passColor(s128);
u64 *dmaPacket_addColoredLineStrip(void *, void *, s32, s32, s32, Pair *, Pair *, s32);

/* Adds the line between its two points, with a color for each end, to the drawing packet; returns the new end of the
 * packet. */
u64 *DebugPrimitive_Line_draw(Owner *self, void *arg)
{
  Pair key = self->key;
  Pair copy;
  Pair values;
  values.a = debugDraw_passColor(self->x);
  values.b = debugDraw_passColor(self->y);
  void *g = D_00649300;
  copy.b = values.b;
  copy.a = values.a;
  return dmaPacket_addColoredLineStrip(arg, g, 0, 2, 0, &copy, &key, 0);
}
