/* matching device: -fforce-addr loads the address of each global into its own register. */
/* Static initialization of a table of ten named entries (the compiler's (initialize, priority) entry). Names are
 * inferred. */
#include "common.h"

struct Name {
    u128 text[2];
};

struct Color {
    s32 value;
    Color(s32 color) : value(color) {}
};

struct Entry {
    Name name;
    Color color;
    s32 alpha;
    f32 distance;
    f32 rate;
};

/* Constructs a table entry in place, as the initializer of a global array does. */
inline void *operator new(__SIZE_TYPE__, void *place)
{
    return place;
}

extern "C" {
extern Name D_006EDF70;
extern Name D_006EDF90;
extern Name D_006EDFB0;
extern Name D_006EDFD0;
extern Name D_006EDFF0;
extern Name D_006EE010;
extern Name D_006EE030;
extern Name D_006EE050;
extern Name D_006EE070;
extern Name D_006EE090;
extern Entry D_0073F950[10];

void func_00283974(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        /* matching device: one expression, so that every entry keeps its own temporary. */
        new (&D_0073F950[0]) Entry((Entry){ D_006EDF70, Color(0x808080), 0x80, 256.0f, 0.3f }),
        new (&D_0073F950[1]) Entry((Entry){ D_006EDF90, Color(0x80FFFF), 0x40, 32.0f, 0.934f }),
        new (&D_0073F950[2]) Entry((Entry){ D_006EDFB0, Color(0x70AABB), 0x40, 48.0f, 0.945f }),
        new (&D_0073F950[3]) Entry((Entry){ D_006EDFD0, Color(0x70AABB), 0x40, 60.0f, 0.975f }),
        new (&D_0073F950[4]) Entry((Entry){ D_006EDFF0, Color(0x70AABB), 0x40, 20.0f, 0.988f }),
        new (&D_0073F950[5]) Entry((Entry){ D_006EE010, Color(0x70AABB), 0x40, 96.0f, 0.997f }),
        new (&D_0073F950[6]) Entry((Entry){ D_006EE030, Color(0x80FFFF), 0x40, 32.0f, 0.999f }),
        new (&D_0073F950[7]) Entry((Entry){ D_006EE050, Color(0x80FFFF), 0x40, 16.0f, 1.0f }),
        new (&D_0073F950[8]) Entry((Entry){ D_006EE070, Color(0x80FFFF), 0x40, 32.0f, 1.001f }),
        new (&D_0073F950[9]) Entry((Entry){ D_006EE090, Color(0x80FFFF), 0x40, 64.0f, 1.002f });
    }
}
}
