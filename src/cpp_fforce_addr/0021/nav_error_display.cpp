/* matching device: -fforce-addr keeps the cell base ahead of the scaled index in the link loads. */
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

namespace simd {
struct Vector { s128 q; };
}

/* Grid layout inferred from the cell lookup. */
struct Grid {
    u8 pad[0x18];
    s32 width, height;
    u8 pad20[0x30];
    u16 cells[];
};

struct Map {
    void *vt;
    Grid *grid;
    u16 *values;
};

struct Cell { u16 count, ids[]; };
struct Entry { u8 pad[0x70]; };
struct Actor { u8 pad[0x30]; s128 position; };

struct NavGraph {
    Map *map;
    Entry *entries;
    s32 current;
    s32 errorCount; /* -1 until the graph has been checked */
    Entry **errors;

    void dispErrNavigation(simd::Vector color, simd::Vector errorColor);
};

extern "C" {
extern const char D_006E3EA0[], D_006E3EE0[];
void *func_0036EDAC(u32, const char *, const char *) throw();
Actor *func_00221644() throw();
Entry *func_0021D898(NavGraph *, s128) throw();
void func_0021DB64(Entry *, s128, s32) throw();
bool func_0021DFAC(Entry *, bool draw, s128 color) throw();
void func_00248B10(DbgDraw *, s32) throw();
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* An entry is in error when the walk test over its outline fails. */
static inline bool hasError(Entry *entry)
{
    return !func_0021DFAC(entry, false, pack(1.0f, 0.0f, 0.0f, 0.5f));
}

/* Clears a draw option for the enclosing scope and sets it again at the end. */
struct ScopedOption {
    DbgDraw &draw;
    ScopedOption(DbgDraw &d) : draw(d) { func_00248B10(&draw, 0); }
    ~ScopedOption() { func_00248B10(&draw, 1); }
};

/*
 * Counts and lists the failing entries on the first call, then outlines them all. The entry under the actor shows
 * its failing segments; when the actor stands on none of them, the listed entries take turns.
 */
void NavGraph::dispErrNavigation(simd::Vector color, simd::Vector errorColor)
{
    if (!entries)
        return;
    Entry *entry;
    if (errorCount == -1) {
        Grid *grid = map->grid;
        s32 z, x;
        errorCount = 0;
        for (z = 0; z < grid->height; ++z) {
            for (x = 0; x < grid->width; ++x) {
                Map *m = map;
                Grid *g = m->grid;
                Cell *cell = (Cell *)(m->values + g->cells[x + z * g->width]);
                for (s32 i = 0; i < cell->count; ++i) {
                    entry = entries + cell->ids[i];
                    if (hasError(entry))
                        ++errorCount;
                }
            }
        }
        if (errorCount > 0) {
            errors = (Entry **)func_0036EDAC(errorCount * sizeof(Entry *), D_006E3EE0, D_006E3EA0);
            current = 0;
            for (z = 0; z < grid->height; ++z) {
                for (x = 0; x < grid->width; ++x) {
                    Map *m = map;
                    Grid *g = m->grid;
                    Cell *cell = (Cell *)(m->values + g->cells[x + z * g->width]);
                    for (s32 i = 0; i < cell->count; ++i) {
                        entry = entries + cell->ids[i];
                        if (hasError(entry)) {
                            errors[current] = entry;
                            ++current;
                        }
                    }
                }
            }
        }
    }
    if (errorCount > 0) {
        bool found = false;
        DbgDraw &d = GetD_0072C6E0();
        Entry *here = func_0021D898(this, func_00221644()->position);
        for (s32 i = 0; i < errorCount; ++i) {
            func_0021DB64(errors[i], color.q, 0);
            entry = errors[i];
            if (entry == here) {
                func_0021DFAC(entry, true, errorColor.q);
                found = true;
            }
        }
        if (!found) {
            if (++current >= errorCount)
                current = 0;
            ScopedOption option(d);
            entry = errors[current];
            func_0021DFAC(entry, true, errorColor.q);
        }
    }
}
