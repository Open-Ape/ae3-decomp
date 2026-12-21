/* matching device: -fno-strength-reduce -fforce-addr retain indexed cell and strip loads. */
#include "m2c_ee_packed.h"

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

/* Grid layout inferred from the cell lookup and the counted line strips. */
struct Grid {
    u8 pad[0x18];
    s32 width, height;
    u8 pad20[0x14];
    s32 stripCount;
    u8 pad38[0x18];
    u16 cells[];
};

struct Point { f32 x, y, z, w; };
struct Map {
    void *vt;
    Grid *grid;
    u16 *values;
    u32 pad;
    Point *points;
    u8 pad14[8];
    u16 *strips;
};

struct Cell { u16 count, ids[]; };
struct Entry { u8 pad[0x70]; };
struct Graph { Map *map; Entry *entries; };

extern "C" void func_0021DB64(Entry *, s128, s32) throw();
extern "C" void func_00247A9C(DbgDraw *, s128, s128, s128, s128) throw();

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 raised(const Point &p)
{
    return pack(p.x, p.y + 1.0f, p.z, 0.0f);
}

extern "C" void func_0021E70C(Graph *self, s128, s128 color)
{
    if (!self->entries)
        return;
    DbgDraw &d = GetD_0072C6E0();
    Grid *grid = self->map->grid;
    for (s32 z = 0; z < grid->height; ++z) {
        for (s32 x = 0; x < grid->width; ++x) {
            Map *map = self->map;
            Grid *g = map->grid;
            Cell *cell = (Cell *)(map->values + g->cells[x + z * g->width]);
            for (s32 i = 0; i < cell->count; ++i) {
                s128 black = pack(0.0f, 0.0f, 0.0f, 1.0f);
                func_0021DB64(self->entries + cell->ids[i], black, 1);
            }
        }
    }

    u16 *strip = self->map->strips;
    Point *points = self->map->points;
    for (s32 i = 0; i < grid->stripCount; ++i) {
        for (s32 j = 0; j < strip[0] - 1; ++j) {
            u16 *indices = strip + 1;
            /* matching device: add the byte offset before the point base. */
            s128 a = raised(*(Point *)((indices[j] << 4) + (u32)points));
            s128 b = raised(*(Point *)((indices[j + 1] << 4) + (u32)points));
            func_00247A9C(&d, a, color, b, color);
        }
        strip = strip + strip[0] + 1;
    }
}
