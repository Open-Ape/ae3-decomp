#include "record_iterator.h"
#include "text_letter.h"

namespace {
/* matching device: -fforce-addr preserves the address calculations for the lists and packed constants. */

struct Metric { s32 right; s32 pad[3]; s32 advance, left; };
struct Font { u8 pad[0x1C]; void *table; };
typedef int Words __attribute__((vector_size(16)));
typedef long long Doublewords __attribute__((vector_size(16)));

extern "C" {
void func_001E5DBC(TextLabel *, bool);
s32 *func_004CBF4C(s32 *, s32 *, s32 *, s32);
void func_004CBF7C(s32 *, s32 *, s32);
void func_001E2BC8(LetterStyle *);
u128 func_004CB644(TextPanel *);
void func_001E5F48(TextLabel *, u128);
Font *func_001EC440(u16);
Metric *func_001ED83C(u16, void *);
Metric *func_001ED4A0(u16);
unsigned long func_003B11D0(s32, s32, s32, s32, f32);
void func_001E2CDC(LetterStyle *, s32);
s32 func_001E4934(TextLabel *);
void *_Znwj(u32);
s32 func_001EF4CC(TextLabel *, void *);
void func_004CA020(HandleList *, s32 *, const s32 &);
TextLetter *func_003704E8(s32);
s32 func_0037052C(s32);
void func_004CBFB0(HandleList *, const s32 &);
bool func_001E6094(TextLabel *, s32, f32 *);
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

/* The place and the size of the next letter. */
inline u128 nextBox(const TextStyle *s)
{
    return pack(s->x + s->dx + s->offsetX, s->y + s->dy + s->offsetY,
                s->width * s->sizeX * s->scaleX, s->height * s->sizeY * s->scaleY);
}

inline f32 lane(Words v)
{
    f32 f;
    /* matching device: extract the low float from a packed word. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

inline void clearPage(HandleList &v)
{
    /* matching device: reload the letters of the page after updating the line. */
    asm("" : "+m"(v));
    s32 *last = v.last;
    s32 *first = v.first;
    /* matching device: set up the first copy of last before the other arguments. */
    register s32 *dest asm("a0") = last;
    asm("" : "+r"(first) : "r"(dest));
    s32 *tail = func_004CBF4C(dest, last, first, 0);
    func_004CBF7C(tail, v.last, 0);
    s32 count = last - first;
    v.last -= count;
}

/* matching device: keep the empty destruction loop in the caller. */
inline __attribute__((always_inline)) void clearLine(HandleList &v)
{
    typedef record_range::Iterator<s32> Iter;
    s32 *first = v.first;
    s32 *last = v.last;
    /* matching device: retain the original endpoints across the iterator loop. */
    asm("" : : "r"(last), "r"(first));
    Iter begin((s32 *)first);
    /* matching device: reload the loop bound in t5 after saving the initial iterator. */
    register s32 *bound asm("t5");
    asm("lw %0,4(%2)" : "=r"(bound), "+m"(begin) : "r"(&v), "m"(v.last) : "memory");
    Iter it((s32 *)first);
    Iter end((s32 *)bound);
    for (; it != end; ++it)
        (*it).~s32();
    s32 count = last - first;
    v.last -= count;
}

/* Is the letter the picture of a button? */
inline bool isPicture(s32 code) { return (u32)code - 0xFFEB < 4; }
}

/* Adds the next letter to a text, or begins a new line. "special" is true for a letter of a reading.
   The Japanese version turns the code into its full-width form and knows no metrics: a letter moves the position on by
   the full width, a space by half of it. It does not keep a list of all letters either. */
#ifdef VERSION_SCPS_15096
extern "C" s32 func_001DFC3C(s32);
extern "C" void CSpr_construct(void *, s32, const LetterStyle *);

extern "C" void func_001E612C(TextLabel *self, u16 code, bool special)
{
    if (code == 10) {
        if (self->panel->style.centred)
            func_001E5DBC(self, special);
        TextPanel *s = self->panel;
        clearLine(s->line);
        clearPage(s->page);
        TextPanel *line = self->panel;
        line->style.blinks = 0;
        ++line->letter;
        line->column = 0;
        line->style.dx = 0;
        line->style.dy += line->style.height + line->style.leading;
        return;
    }

    s32 fullCode = func_001DFC3C(code);
    /* matching device: the record begins at a quadword boundary. */
    LetterStyle info __attribute__((aligned(16)));
    func_001E2BC8(&info);
    TextPanel *layout = self->panel;
    s32 fadeStart = layout->style.fadeStart;
    s32 effect = layout->effect;
    info.fadeStart = fadeStart;
    s32 motion = layout->style.motion;
    /* matching device: order the first record store and the last parameter load. */
    asm("" : "+m"(layout->style.motion) : "m"(info.fadeStart));
    info.fadeStep = layout->style.fadeStep;
    info.effect = effect;
    info.motion = motion;
    info.column = layout->column;
    u128 box;
    if (special) {
        box = func_004CB644(layout);
        ++self->panel->readingLetter;
    } else {
        box = nextBox(&layout->style);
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
    /* matching device: keep the panel in t4 until the color loads. */
    register TextPanel *panel asm("t4") = self->panel;
    info.colored = panel->colored;
    info.scaleX = panel->style.scaleX;
    /* matching device: copy the X scale before the remaining integer fields. */
    asm("" : "+m"(panel->entrance), "+m"(panel->letterDelay) : "m"(info.scaleX));
    s32 entrance = panel->entrance;
    f32 scaleY = panel->style.scaleY;
    s32 delay;
    /* matching device: issue the last integer load just after the Y scale. */
    asm("lw %0,%1" : "=r"(delay) : "m"(panel->letterDelay), "f"(scaleY));
    info.entrance = entrance;
    info.scaleY = scaleY;
    info.delay = delay;
    if (panel->fadesIn)
        info.fadeIn = 0;
    else
        info.fadeIn = 255;
    /* matching device: keep the panel live across the alpha selection. */
    asm("" : : "r"(panel));
    if (panel->instant || panel->stays)
        info.growX = info.growY = 1.0f;
    /* matching device: keep the packed color in t5 and the red and green channels in t7 and t6. */
    register u64 color asm("t5") = panel->style.color;
    register u64 red asm("t7") = color & 255;
    register u64 green asm("t6") = ((u8 *)&panel->style.color)[1];
    u64 blue = ((u8 *)&panel->style.color)[2];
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
    info.blinks = self->panel->style.blinks;
    if (self->panel->yellow) {
        info.mode = 2;
        info.color = func_003B11D0(128, 128, 0, 128, 1.0f);
    }
    if (self->panel->look != -1)
        func_001E2CDC(&info, self->panel->look);
    if (func_001E4934(self) == 301) {
        info.mode = 1;
        info.color = func_003B11D0(r, g, b, 128, 1.0f);
    }
    if (special)
        info.visible = 0;

    void *letter = _Znwj(sizeof(TextLetter));
    CSpr_construct(letter, fullCode, &info);
    s32 key;
    /* matching device: reserve the temporary key slot before the handle is created. */
    asm("" : "=m"(key));
    s32 id = func_001EF4CC(self, letter);
    s32 *slot = &id;
    TextPanel *owner = self->panel;
    owner->lastLetter = id;
    if (special) {
        /* matching device: reload the handle from its local copy. */
        asm("" : "+m"(id));
        key = id;
        s32 *keyRef = &key;
        func_003704E8(key)->isReading = 1;
        if ((u8)func_0037052C(key)) {
            HandleList &reading = owner->reading;
            s32 *tail = reading.last;
            if (tail != reading.limit) {
                if (tail)
                    *tail = key;
                reading.last = tail + 1;
            } else {
                func_004CA020(&reading, tail, *keyRef);
            }
        }
        func_004CBFB0(&owner->page, *keyRef);
    }
    if (!special) {
        TextPanel *line = self->panel;
        TextStyle *style = &line->style;
        f32 scale = fullCode == 0x20 ? 0.5f : 1.0f;
        /* matching device: use the address of the style as the base for the spacing calculation. */
        asm("" : : "r"(style));
        style->dx += (style->width + style->spacing) * scale * (style->scaleX * style->sizeX);
        if (line->style.centred)
            func_004CBFB0(&line->line, *slot);
    }
    if (self->panel->style.centred)
        func_001E5DBC(self, special);
    ++self->panel->letter;
}
#else
extern "C" u16 func_001E5F60(TextLabel *, s32);
extern "C" void CSpr_construct(void *, u16, const LetterStyle *);

extern "C" void func_001E612C(TextLabel *self, u16 code, bool special)
{
    if (code == 10) {
        if (self->panel->style.centred)
            func_001E5DBC(self, special);
        TextPanel *s = self->panel;
        clearLine(s->line);
        clearPage(s->page);
        TextPanel *line = self->panel;
        line->style.blinks = 0;
        ++line->letter;
        line->column = 0;
        line->style.dx = 0;
        line->style.dy += line->style.height + line->style.leading;
        return;
    }

    code = func_001E5F60(self, code);
    /* matching device: the record begins at a quadword boundary. */
    LetterStyle info __attribute__((aligned(16)));
    func_001E2BC8(&info);
    TextPanel *layout = self->panel;
    s32 fadeStart = layout->style.fadeStart;
    s32 effect = layout->effect;
    info.fadeStart = fadeStart;
    s32 motion = layout->style.motion;
    /* matching device: order the first record store and the last parameter load. */
    asm("" : "+m"(layout->style.motion) : "m"(info.fadeStart));
    info.fadeStep = layout->style.fadeStep;
    info.effect = effect;
    info.motion = motion;
    info.column = layout->column;
    u128 box;
    if (special) {
        box = func_004CB644(layout);
        ++self->panel->readingLetter;
    } else {
        box = nextBox(&layout->style);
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
        info.shift = (metric->right - metric->left) * 0.03125f * self->panel->style.sizeX * self->panel->style.scaleX;
        info.x += info.shift;
    } else {
        info.x = lane((Words)box);
    }
    Words high = (Words)__builtin_mips5900_pcpyud((Doublewords)box, (Doublewords)(u128)0);
    info.width = lane(high);
    info.height = lane(__builtin_mips5900_prot3w(high));
    info.y = lane(__builtin_mips5900_prot3w((Words)box));

    TextPanel *panel = self->panel;
    info.colored = panel->colored;
    info.scaleX = panel->style.scaleX;
    /* matching device: copy the X scale before the remaining integer fields. */
    asm("" : "+m"(panel->entrance), "+m"(panel->letterDelay) : "m"(info.scaleX));
    f32 yScale = panel->style.scaleY;
    s32 delay;
    /* matching device: issue the last integer load just after the Y scale. */
    asm("lw %0,%1" : "=r"(delay) : "m"(panel->letterDelay), "f"(yScale));
    info.scaleY = yScale;
    info.entrance = panel->entrance;
    info.delay = delay;
    if (panel->fadesIn)
        info.fadeIn = 0;
    else
        info.fadeIn = 255;
    if (panel->instant || panel->stays)
        info.growX = info.growY = 1.0f;
    s32 r = panel->style.color & 255, b = ((u8 *)&panel->style.color)[2], g = ((u8 *)&panel->style.color)[1];
    info.color = panel->style.color;
    if ((r | g | b) == 0) {
        info.mode = 3;
        info.color = func_003B11D0(128, 128, 128, 128, 1.0f);
    } else {
        info.mode = 2;
    }
    info.blinks = self->panel->style.blinks;
    if (self->panel->yellow) {
        info.mode = 2;
        info.color = func_003B11D0(128, 128, 0, 128, 1.0f);
    }
    if (self->panel->look != -1)
        func_001E2CDC(&info, self->panel->look);
    if (func_001E4934(self) == 301) {
        info.mode = 1;
        info.color = func_003B11D0(r, g, b, 128, 1.0f);
    }
    if (special)
        info.visible = 0;

    void *letter = _Znwj(sizeof(TextLetter));
    CSpr_construct(letter, code, &info);
    s32 id = func_001EF4CC(self, letter);
    s32 *slot = &id;
    TextPanel *owner = self->panel;
    owner->lastLetter = id;
    HandleList &all = owner->letters;
    s32 *tail = all.last;
    if (tail != all.limit) {
        /* matching device: reload the ID in the null check delay slot. */
        asm("" : "+m"(id));
        if (tail)
            *tail = *slot;
        all.last = tail + 1;
    } else {
        func_004CA020(&all, all.last, *slot);
    }

    if (special) {
        s32 key = id;
        s32 *keyRef = &key;
        TextPanel *lists = self->panel;
        func_003704E8(key)->isReading = 1;
        if ((u8)func_0037052C(key))
            func_004CBFB0(&lists->reading, *keyRef);
        func_004CBFB0(&lists->page, *keyRef);
    } else {
        if ((u32)code < 0x1FF || code == 0x2605) {
            f32 scale = 0.0f;
            if (func_001E6094(self, code, &scale)) {
                TextStyle *narrow = &self->panel->style;
                narrow->dx += (narrow->width + narrow->spacing) * scale * (narrow->scaleX * narrow->sizeX);
            } else {
                Metric *m = metric ? metric : func_001ED4A0(code - 29);
                /* matching device: prepare the font argument in the metric test delay slot. */
                register Font *spacingFont asm("a0") = font;
                if (m) {
                    TextStyle *measured = &self->panel->style;
                    f32 before = measured->dx;
                    f32 width = (m->right - m->left + m->advance) * 0.03125f;
                    f32 gap = func_001EB958(spacingFont) + self->panel->style.gap;
                    measured->dx += width * measured->sizeX * measured->scaleX;
                    measured->dx += gap;
                    f32 advance = self->panel->style.dx - before;
                    func_003704E8(id)->advance = advance;
                }
            }
        } else {
            func_001DE4FC();
            if (isPicture(code)) {
                TextStyle *wide = &self->panel->style;
                wide->dx += (wide->width + wide->spacing) * 1.2f * (wide->scaleX * wide->sizeX);
            } else {
                TextStyle *full = &self->panel->style;
                full->dx += (full->width + full->spacing) * (full->scaleX * full->sizeX);
            }
        }
        if (self->panel->style.centred)
            func_004CBFB0(&self->panel->line, *slot);
    }
    if (self->panel->style.centred)
        func_001E5DBC(self, special);
    ++self->panel->letter;
}
#endif
