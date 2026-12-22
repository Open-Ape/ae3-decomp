#include "common.h"
#include "record_iterator.h"

namespace {
/* matching device: -fforce-addr preserves the address calculations for the lists and packed constants. */

/* A color: 8 bits for each part in one word; in the Japanese version the 64 bits of a GS register. */
#ifdef VERSION_SCPS_15096
typedef u64 Color;
#else
typedef u32 Color;
#endif
/* Inferred from the record initialization and the copy into the glyph object. */
struct Record {
    char name[32];
    s32 index;
    f32 x, y, width, height, u, v, adjustment;
    Color color;
    s32 alpha, field48, field4C;
    s16 mode;
    bool flag;
    f32 scaleX, scaleY;
    Color components[5];
    u8 first, normal;
    s32 field74, field78, field7C, field80, field84, field88;
};
struct List { s32 *begin, *end, *limit; };
struct Metric { s32 right; s32 pad[3]; s32 advance, left; };
struct Font { u8 pad[0x1C]; void *table; };
/* The older glyph object has 32 bytes more in front of the flag, and its advance is not stored. */
#ifdef VERSION_SCPS_15096
struct Glyph { u8 pad[0x114]; bool active; };
#else
struct Glyph { u8 pad[0xF4]; bool active; u8 gap[0x3F]; f32 advance; };
#endif
/* The text panel that src/vu0/004C/func_004CAF28.cpp builds. */
struct State {
    u8 pad00[0x1C];
    s32 index;
    bool paused, hidden, quiet, transparent, highlight, flag;
    s32 style;
    u8 pad2C[8];
    s32 count;
    u8 pad38[0x2C];
    List visible;
    u8 pad70[0x30];
#ifndef VERSION_SCPS_15096
    List glyphs; /* not in the Japanese version */
#endif
    List line;
    u8 padB8[8];
    s32 fieldC0;
    u8 padC4[0x1C];
#ifndef VERSION_SCPS_15096
    s32 frame;   /* not in the Japanese version */
#endif
    u8 padE4[12];
    union { Color color; u8 rgba[sizeof(Color)]; };
    Color fieldF4;
    u8 padF8[4];
    f32 x, y, width, height, spacing, leading, factorX, factorY, dx, dy;
    Color field124;
    bool first;
    f32 scaleX, scaleY;
    u8 pad134[8];
    f32 offsetX, offsetY;
    u8 pad144[0x2C];
    s32 field170;
    bool track;
    u8 pad175[0x37];
    s32 field1AC, field1B0;
    u8 pad1B4[4];
    f32 extra;
    u8 pad1BC[0x80];
    s32 field23C;
    u8 pad240[8];
    s32 column;
    u8 pad24C[4];
    List pending;
    u8 pad25C[0x18];
    s32 current;
    u8 pad278[0x10];
    s32 field288;
};
struct Object { u8 pad[0x18]; State *state; };
typedef int Words __attribute__((vector_size(16)));
typedef long long Doublewords __attribute__((vector_size(16)));

extern "C" {
void func_001E5DBC(Object *, bool);
s32 *func_004CBF4C(s32 *, s32 *, s32 *, s32);
void func_004CBF7C(s32 *, s32 *, s32);
void func_001E2BC8(Record *);
u128 func_004CB644(State *);
void func_001E5F48(Object *, u128);
Font *func_001EC440(u16);
Metric *func_001ED83C(u16, void *);
Metric *func_001ED4A0(u16);
unsigned long func_003B11D0(s32, s32, s32, s32, f32);
void func_001E2CDC(Record *, s32);
s32 func_001E4934(Object *);
void *_Znwj(u32);
s32 func_001EF4CC(Object *, void *);
void func_004CA020(List *, s32 *, const s32 &);
Glyph *func_003704E8(s32);
s32 func_0037052C(s32);
void func_004CBFB0(List *, const s32 &);
bool func_001E6094(Object *, s32, f32 *);
f32 func_001EB958(Font *);
void *func_001DE4FC();
}

inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words lo, hi;
    /* matching device: pack the float bits in two word pairs. */
    asm("ppacw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(hi, lo);
}

inline f32 lane(Words v)
{
    f32 f;
    /* matching device: extract the low float from a packed word. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

inline void clearPending(List &v)
{
    /* matching device: reload the pending range after updating the line. */
    asm("" : "+m"(v));
    s32 *last = v.end;
    s32 *first = v.begin;
    /* matching device: set up the first copy of last before the other arguments. */
    register s32 *dest asm("a0") = last;
    asm("" : "+r"(first) : "r"(dest));
    s32 *tail = func_004CBF4C(dest, last, first, 0);
    func_004CBF7C(tail, v.end, 0);
    s32 count = last - first;
    v.end -= count;
}

/* matching device: keep the empty destruction loop in the caller. */
inline __attribute__((always_inline)) void clearLine(List &v)
{
    typedef record_range::Iterator<s32> Iter;
    s32 *first = v.begin;
    s32 *last = v.end;
    /* matching device: retain the original endpoints across the iterator loop. */
    asm("" : : "r"(last), "r"(first));
    Iter begin((s32 *)first);
    /* matching device: reload the loop bound in t5 after saving the initial iterator. */
    register s32 *bound asm("t5");
    asm("lw %0,4(%2)" : "=r"(bound), "+m"(begin) : "r"(&v), "m"(v.end) : "memory");
    Iter it((s32 *)first);
    Iter end((s32 *)bound);
    for (; it != end; ++it)
        (*it).~s32();
    s32 count = last - first;
    v.end -= count;
}

inline bool narrow(s32 code) { return (u32)code - 0xFFEB < 4; }
}

/* The Japanese version turns the code into its full-width form and knows no metrics: a glyph moves the position on by the
   full width, a space by half of it. It does not keep a list of all glyphs either. */
#ifdef VERSION_SCPS_15096
extern "C" s32 func_001DFC3C(s32);
extern "C" void func_001E2F5C(void *, s32, const Record *);

extern "C" void func_001E612C(Object *self, u16 code, bool special)
{
    if (code == 10) {
        if (self->state->track)
            func_001E5DBC(self, special);
        State *s = self->state;
        clearLine(s->line);
        clearPending(s->pending);
        State *line = self->state;
        line->first = 0;
        ++line->index;
        line->column = 0;
        line->dx = 0;
        line->dy += line->height + line->leading;
        return;
    }

    s32 glyphCode = func_001DFC3C(code);
    /* matching device: the record begins at a quadword boundary. */
    Record info __attribute__((aligned(16)));
    func_001E2BC8(&info);
    State *layout = self->state;
    s32 field80 = layout->field1AC;
    s32 field78 = layout->field23C;
    info.field80 = field80;
    s32 field7C = layout->field170;
    /* matching device: order the first record store and the last parameter load. */
    asm("" : "+m"(layout->field170) : "m"(info.field80));
    info.field84 = layout->field1B0;
    info.field78 = field78;
    info.field7C = field7C;
    info.index = layout->column;
    u128 box;
    if (special) {
        box = func_004CB644(layout);
        ++self->state->count;
    } else {
        box = pack(layout->x + layout->dx + layout->offsetX, layout->y + layout->dy + layout->offsetY,
                   layout->width * layout->factorX * layout->scaleX, layout->height * layout->factorY * layout->scaleY);
    }
    if (!special)
        func_001E5F48(self, box);

    Words high = (Words)__builtin_mips5900_pcpyud((Doublewords)box, (Doublewords)(u128)0);
    f32 width;
    /* matching device: extract width from the low word of the upper pair. */
    asm("sll %0,%1,0" : "=r"(width) : "r"(high));
    info.width = width;
    Words heightVec = __builtin_mips5900_prot3w(high);
    Words yVec = __builtin_mips5900_prot3w((Words)box);
    f32 y;
    /* matching device: transfer Y through a general register after rotating the packed vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(yVec));
    info.y = y;
    f32 height;
    /* matching device: extract height from the rotated upper pair. */
    asm("sll %0,%1,0" : "=r"(height) : "r"(heightVec));
    info.height = height;
    /* matching device: extract X through t5 while the other lanes are stored. */
    register f32 x asm("t5");
    asm("sll %0,%1,0" : "=r"(x) : "r"(box));
    info.x = x;
    /* matching device: keep the state pointer in t4 until the color loads. */
    register State *style asm("t4") = self->state;
    info.flag = style->flag;
    info.scaleX = style->scaleX;
    /* matching device: copy the X scale before the remaining integer fields. */
    asm("" : "+m"(style->fieldC0), "+m"(style->field288) : "m"(info.scaleX));
    s32 field74 = style->fieldC0;
    f32 scaleY = style->scaleY;
    s32 field88;
    /* matching device: issue the last integer load just after the Y scale. */
    asm("lw %0,%1" : "=r"(field88) : "m"(style->field288), "f"(scaleY));
    info.field74 = field74;
    info.scaleY = scaleY;
    info.field88 = field88;
    if (style->transparent)
        info.alpha = 0;
    else
        info.alpha = 255;
    /* matching device: keep the state pointer live across the alpha selection. */
    asm("" : : "r"(style));
    if (style->hidden || style->paused)
        info.u = info.v = 1.0f;
    /* matching device: keep the packed color in t5 and the red and green channels in t7 and t6. */
    register u64 color asm("t5") = style->color;
    register u64 red asm("t7") = color & 255;
    register u64 green asm("t6") = style->rgba[1];
    u64 blue = style->rgba[2];
    /* matching device: finish both byte loads before narrowing the channels. */
    asm("" : "+r"(green), "+r"(blue));
    s32 r = red;
    s32 g = green;
    s32 b = blue;
    info.color = color;
    if ((r | g | b) == 0) {
        info.mode = 3;
        info.color = func_003B11D0(128, 128, 128, 128, 1.0f);
    } else {
        info.mode = 2;
    }
    info.first = self->state->first;
    if (self->state->highlight) {
        info.mode = 2;
        info.color = func_003B11D0(128, 128, 0, 128, 1.0f);
    }
    if (self->state->style != -1)
        func_001E2CDC(&info, self->state->style);
    if (func_001E4934(self) == 301) {
        info.mode = 1;
        info.color = func_003B11D0(r, g, b, 128, 1.0f);
    }
    if (special)
        info.normal = 0;

    void *glyph = _Znwj(0x160);
    func_001E2F5C(glyph, glyphCode, &info);
    s32 key;
    /* matching device: reserve the temporary key slot before the handle is created. */
    asm("" : "=m"(key));
    s32 id = func_001EF4CC(self, glyph);
    s32 *slot = &id;
    State *owner = self->state;
    owner->current = id;
    if (special) {
        /* matching device: reload the handle from its local copy. */
        asm("" : "+m"(id));
        key = id;
        s32 *keyRef = &key;
        func_003704E8(key)->active = 1;
        if ((u8)func_0037052C(key)) {
            List &visible = owner->visible;
            s32 *tail = visible.end;
            if (tail != visible.limit) {
                if (tail)
                    *tail = key;
                visible.end = tail + 1;
            } else {
                func_004CA020(&visible, tail, *keyRef);
            }
        }
        func_004CBFB0(&owner->pending, *keyRef);
    }
    if (!special) {
        State *line = self->state;
        f32 *metrics = (f32 *)&line->color;
        f32 scale = glyphCode == 0x20 ? 0.5f : 1.0f;
        /* matching device: use the color field as the base for the spacing calculation. */
        asm("" : : "r"(metrics));
        metrics[13] += (metrics[7] + metrics[9]) * scale * (metrics[19] * metrics[11]);
        if (line->track)
            func_004CBFB0(&line->line, *slot);
    }
    if (self->state->track)
        func_001E5DBC(self, special);
    ++self->state->index;
}
#else
extern "C" u16 func_001E5F60(Object *, s32);
extern "C" void func_001E2F5C(void *, u16, const Record *);

extern "C" void func_001E612C(Object *self, u16 code, bool special)
{
    if (code == 10) {
        if (self->state->track)
            func_001E5DBC(self, special);
        State *s = self->state;
        clearLine(s->line);
        clearPending(s->pending);
        State *line = self->state;
        line->first = 0;
        ++line->index;
        line->column = 0;
        line->dx = 0;
        line->dy += line->height + line->leading;
        return;
    }

    code = func_001E5F60(self, code);
    /* matching device: the record begins at a quadword boundary. */
    Record info __attribute__((aligned(16)));
    func_001E2BC8(&info);
    State *layout = self->state;
    s32 field80 = layout->field1AC;
    s32 field78 = layout->field23C;
    info.field80 = field80;
    s32 field7C = layout->field170;
    /* matching device: order the first record store and the last parameter load. */
    asm("" : "+m"(layout->field170) : "m"(info.field80));
    info.field84 = layout->field1B0;
    info.field78 = field78;
    info.field7C = field7C;
    info.index = layout->column;
    u128 box;
    if (special) {
        box = func_004CB644(layout);
        ++self->state->count;
    } else {
        box = pack(layout->x + layout->dx + layout->offsetX, layout->y + layout->dy + layout->offsetY,
                   layout->width * layout->factorX * layout->scaleX, layout->height * layout->factorY * layout->scaleY);
    }
    if (!special)
        func_001E5F48(self, box);

    Font *font = func_001EC440(code);
    Metric *metric = 0;
    if (font && font->table)
        metric = func_001ED83C(code - 29, font->table);
    if (!metric)
        metric = func_001ED4A0(code - 29);
    if (metric) {
        info.x = lane((Words)box);
        info.adjustment = (metric->right - metric->left) * 0.03125f * self->state->factorX * self->state->scaleX;
        info.x += info.adjustment;
    } else {
        info.x = lane((Words)box);
    }
    Words high = (Words)__builtin_mips5900_pcpyud((Doublewords)box, (Doublewords)(u128)0);
    info.width = lane(high);
    info.height = lane(__builtin_mips5900_prot3w(high));
    info.y = lane(__builtin_mips5900_prot3w((Words)box));

    State *style = self->state;
    info.flag = style->flag;
    info.scaleX = style->scaleX;
    /* matching device: copy the X scale before the remaining integer fields. */
    asm("" : "+m"(style->fieldC0), "+m"(style->field288) : "m"(info.scaleX));
    f32 yScale = style->scaleY;
    s32 field88;
    /* matching device: issue the last integer load just after the Y scale. */
    asm("lw %0,%1" : "=r"(field88) : "m"(style->field288), "f"(yScale));
    info.scaleY = yScale;
    info.field74 = style->fieldC0;
    info.field88 = field88;
    if (style->transparent)
        info.alpha = 0;
    else
        info.alpha = 255;
    if (style->hidden || style->paused)
        info.u = info.v = 1.0f;
    s32 r = style->color & 255, b = style->rgba[2], g = style->rgba[1];
    info.color = style->color;
    if ((r | g | b) == 0) {
        info.mode = 3;
        info.color = func_003B11D0(128, 128, 128, 128, 1.0f);
    } else {
        info.mode = 2;
    }
    info.first = self->state->first;
    if (self->state->highlight) {
        info.mode = 2;
        info.color = func_003B11D0(128, 128, 0, 128, 1.0f);
    }
    if (self->state->style != -1)
        func_001E2CDC(&info, self->state->style);
    if (func_001E4934(self) == 301) {
        info.mode = 1;
        info.color = func_003B11D0(r, g, b, 128, 1.0f);
    }
    if (special)
        info.normal = 0;

    void *glyph = _Znwj(0x140);
    func_001E2F5C(glyph, code, &info);
    s32 id = func_001EF4CC(self, glyph);
    s32 *slot = &id;
    State *owner = self->state;
    owner->current = id;
    List &all = owner->glyphs;
    s32 *tail = all.end;
    if (tail != all.limit) {
        /* matching device: reload the ID in the null check delay slot. */
        asm("" : "+m"(id));
        if (tail)
            *tail = *slot;
        all.end = tail + 1;
    } else {
        func_004CA020(&all, all.end, *slot);
    }

    if (special) {
        s32 key = id;
        s32 *keyRef = &key;
        State *lists = self->state;
        func_003704E8(key)->active = 1;
        if ((u8)func_0037052C(key))
            func_004CBFB0(&lists->visible, *keyRef);
        func_004CBFB0(&lists->pending, *keyRef);
    } else {
        if ((u32)code < 0x1FF || code == 0x2605) {
            f32 scale = 0.0f;
            if (func_001E6094(self, code, &scale)) {
                State *scaled = self->state;
                scaled->dx += (scaled->width + scaled->spacing) * scale * (scaled->scaleX * scaled->factorX);
            } else {
                Metric *m = metric ? metric : func_001ED4A0(code - 29);
                /* matching device: prepare the font argument in the metric test delay slot. */
                register Font *spacingFont asm("a0") = font;
                if (m) {
                    State *measured = self->state;
                    f32 before = measured->dx;
                    f32 width = (m->right - m->left + m->advance) * 0.03125f;
                    f32 gap = func_001EB958(spacingFont) + self->state->extra;
                    measured->dx += width * measured->factorX * measured->scaleX;
                    measured->dx += gap;
                    f32 advance = self->state->dx - before;
                    func_003704E8(id)->advance = advance;
                }
            }
        } else {
            func_001DE4FC();
            if (narrow(code)) {
                State *wide = self->state;
                wide->dx += (wide->width + wide->spacing) * 1.2f * (wide->scaleX * wide->factorX);
            } else {
                State *regular = self->state;
                regular->dx += (regular->width + regular->spacing) * (regular->scaleX * regular->factorX);
            }
        }
        if (self->state->track)
            func_004CBFB0(&self->state->line, *slot);
    }
    if (self->state->track)
        func_001E5DBC(self, special);
    ++self->state->index;
}
#endif
