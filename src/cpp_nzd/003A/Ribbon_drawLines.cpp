// Ribbon_drawLines: walks a ring of trail points backwards from the cursor and joins each pair of neighbouring points
// that are both active with a line in the colour D_00649110.
/* matching device: -mno-check-zero-division (retail has no break after the two divisions). */
#include "common.h"

struct TrailPoint {
    u128 position;
    u128 unk10;
};

struct TrailRing {
    s32 count;
    s32 cursor;
    s32 unk8;
    TrailPoint *points;
    u8 unk10[8];
    s32 *active;
    s32 &isActive(s32 i) { return active[i]; }
    TrailPoint &point(s32 i) { return points[i]; }
};

extern "C" {
extern s8 D_0072C6C8;   /* guard of the function-local static D_0072C6E0 */
extern u8 D_0072C6E0[]; /* line drawing object */
extern u128 D_00649110;
void DbgDraw_construct(void *line);
void DbgDraw_addLine(void *line, u128 from, u128 fromColour, u128 to, u128 toColour);
void Ribbon_drawLines(TrailRing *ring);
}

void Ribbon_drawLines(TrailRing *ring)
{
    if (!D_0072C6C8) {
        DbgDraw_construct(D_0072C6E0);
        D_0072C6C8 = 1;
    }
    u8 *line = D_0072C6E0;
    for (s32 i = 0; i < ring->count - 1; ++i) {
        s32 a = (ring->cursor + ring->count - i - 1) % ring->count;
        s32 b = (a + ring->count - 1) % ring->count;
        if (ring->isActive(a) && ring->isActive(b)) {
            /* The second point is read first: this decides which index gets t5. */
            TrailPoint &second = ring->point(b);
            u128 to = second.position;
            TrailPoint &first = ring->point(a);
            DbgDraw_addLine(line, first.position, D_00649110, to, D_00649110);
        }
    }
}
