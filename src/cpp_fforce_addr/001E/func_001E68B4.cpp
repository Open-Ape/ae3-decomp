#include "common.h"

namespace {
/* matching device: -fforce-addr keeps the packed name addresses in registers. */
/* Names and offsets inferred from the command queue and the text update. */
struct Name { s128 lo, hi; };
struct String { char *data; };
/* matching device: keep separate quadword slots for the local string and allocator. */
struct LocalString : String { u8 pad[12]; };
struct Alloc { u8 pad[16]; };
struct Rep { u32 length, capacity; s32 refs; };
#ifdef VERSION_SCPS_15096
struct Command { s32 type, unused; s64 color; s32 mode; String text; };
#else
struct Command { s32 type, unused, color, mode; String text; };
#endif
struct List { s32 *first, *last, *limit; };
struct Request { u8 active; u8 pad[47]; u16 code; };
struct State {
    u8 pad00[0x18];
    s32 mode, index;
    u8 paused, hidden, quiet;
    u8 pad23[0x11];
    s32 count;
    u8 pad38[8];
    s128 start, end;
    f32 center;
    List visible;
    Command **cursor, **first, **last;
    u8 pad7C[16];
    u16 **text;
    u8 pad90[12];
    u16 **annotation;
#ifdef VERSION_SCPS_15096
    u8 padA0[0x40];
    s64 color, savedColor;
    s32 changed;
#else
    u8 padA0[0x50];
    s32 color, savedColor, changed;
#endif
    f32 x, y, width, height, spacing, leading, factorX, factorY, dx, dy;
#ifdef VERSION_SCPS_15096
    u8 pad11C[12];
#else
    u8 pad124[4];
#endif
    u8 firstGlyph;
    f32 scaleX, scaleY;
    u8 pad134[8];
    f32 offsetX, offsetY;
    u8 pad144[0x34];
    f32 rate;
    u8 pad17C[0x5C];
    void *resource;
    u8 pad1DC[0x34];
    Name name;
    u8 pad230;
    u8 skip, repeat;
    s32 elapsed;
    u8 pad238, check;
    u8 pad23A[14];
    s32 column;
    u8 ready, locked;
    List pending;
};
struct Object { u8 pad[0x18]; State *state; };

extern "C" {
extern void *D_0063F90C;
extern const char D_0072BFB4;
extern Name D_006DB950, D_006DB970, D_006DB990, D_006DB9B0, D_006DB9D0;
void func_001F05DC(Command *);
s128 func_001E5F54(Object *);
void func_004CAB4C(State *, s128);
s128 func_0044BD3C(f32, f32, f32, f32);
s32 *func_004CBEB8(List *, s32 *, s32 *);
void func_001E49C0(Object *);
void func_00626FB0(String *, const String *);
void func_00626D48(Rep *, const Alloc &);
void func_00626C70(Alloc *);
void func_00626C68(String *);
void func_0035AB88(Name *, const char *);
void func_001E2384(void *, const Name &);
void func_001E234C(void *, const Name &);
void func_00362178(const Name &);
void func_001EE824(const Name &);
s32 func_001EE8E0(const char *);
Name *func_001EE8C0(Name *);
Request *func_001DE4FC();
void func_001E612C(Object *, u16, bool);
s32 func_001EC4FC();
f32 func_0044C39C(s128);
void func_001E6838(Object *);
void func_001E6858(Object *);
s32 *func_004CBF4C(s32 *, s32 *, s32 *, s32);
void func_004CBF7C(s32 *, s32 *, s32);
void func_004CAD1C(State *);
void *func_001EE770(const Name &);
s32 func_001EDFC8(void *);
s32 func_001EC518();
s32 func_001EC534();
void func_0038D4FC(void *);
void _ZdlPv(void *);
}

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

inline bool equal(const Name &a, const Name &b)
{
    return equalHalf(a.lo, b.lo) && equalHalf(a.hi, b.hi);
}

inline const char *copyText(String &local, const Command *cmd)
{
    func_00626FB0(&local, &cmd->text);
    local.data[((Rep *)local.data - 1)->length] = D_0072BFB4;
    return local.data;
}

inline void dispose(String &local, Alloc &alloc)
{
    func_00626D48((Rep *)local.data - 1, alloc);
    func_00626C70(&alloc);
    func_00626C68(&local);
}

inline s128 box(State *s)
{
    return func_0044BD3C(s->x + s->dx + s->offsetX, s->y + s->dy + s->offsetY,
                         s->width * s->factorX * s->scaleX, s->height * s->factorY * s->scaleY);
}

inline void finish(Object *self, s32 mode)
{
    s128 size = func_001E5F54(self);
    func_004CAB4C(self->state, size);
    State *s = self->state;
    s->mode = mode;
    s->repeat = 0;
    s->elapsed = 0;
}

inline void release(State *s)
{
    if (s->resource) {
        func_0038D4FC(s->resource);
        void *item = s->resource;
        if (item) {
            func_0038D4FC(item);
            _ZdlPv(item);
        }
        s->resource = 0;
    }
}

inline void clearPending(List &v)
{
    s32 *last = v.last;
    s32 *first = v.first;
    /* matching device: set up the first copy of last before the other arguments. */
    register s32 *dest asm("a0") = last;
    asm("" : "+r"(first) : "r"(dest));
    s32 *tail = func_004CBF4C(dest, last, first, 0);
    func_004CBF7C(tail, v.last, 0);
    s32 n = last - first;
    v.last -= n;
}
}

extern "C" bool func_001E68B4(Object *self)
{
    Name name;
    LocalString local __attribute__((aligned(16)));
    Alloc alloc __attribute__((aligned(16)));
    Name key;
    State *s = self->state;
    switch (s->mode) {
    case 0: {
        Command **end = s->last;
        if (s->cursor == end) {
            finish(self, 3);
            break;
        }
        Command *cmd = *s->cursor;
        func_001F05DC(cmd);
        switch (cmd->type) {
        case 1: {
            State *line = self->state;
            line->mode = 1;
            line->index = 0;
            s128 start = box(line);
            s32 *first = line->visible.first;
            s32 *last = line->visible.last;
            line->start = start;
            line->count = 0;
            func_004CBEB8(&line->visible, first, last);
            break;
        }
        case 3:
            self->state->firstGlyph = 1;
            func_001E49C0(self);
            break;
        case 4: {
            State *style = self->state;
#ifdef VERSION_SCPS_15096
            s64 color = cmd->color;
#else
            s32 color = cmd->color;
#endif
            if (!style->changed) {
                style->changed = 1;
                style->savedColor = style->color;
            }
            style->color = color;
            /* fall through */
        }
        case 5:
            func_001E49C0(self);
            break;
        case 6:
            if (D_0063F90C) {
                func_0035AB88(&name, copyText(local, cmd));
                func_001E2384(D_0063F90C, name);
                dispose(local, alloc);
            }
            if (!self->state->quiet) {
                name = D_006DB950;
                func_00362178(name);
            }
            func_001E49C0(self);
            break;
        case 7: {
            name = self->state->name;
            func_001EE824(name);
            s32 ok = func_001EE8E0(copyText(local, cmd));
            dispose(local, alloc);
            if (!ok)
                return false;
            func_001EE8C0(&name);
            const Name *source = &D_006DB970;
            s128 lo = source->lo;
            s128 hi;
            /* matching device: load the upper quadword through a separate base register. */
            asm("lq %0,16(%1)" : "=&r"(hi) : "r"(source), "m"(source->hi));
            /* matching device: keep both halves and the address live through the load. */
            asm("" : "+r"(lo), "+r"(hi) : "r"(source));
            key.lo = lo;
            key.hi = hi;
            if (equal(name, key)) {
                finish(self, 4);
                return false;
            }
            Request *request = func_001DE4FC();
            if (request->active) {
                func_001E612C(self, request->code, false);
                request->active = 0;
            }
            func_001E49C0(self);
            break;
        }
        case 8:
            if (D_0063F90C) {
                func_0035AB88(&name, copyText(local, cmd));
                func_001E234C(D_0063F90C, name);
                dispose(local, alloc);
            }
            func_001E49C0(self);
            break;
        case 9:
            self->state->mode = 2;
            self->state->index = 0;
            break;
        }
        break;
    }
    case 1: {
        s32 limit = (s32)s->rate;
        for (s32 i = 0; i < limit; ++i) {
            if (self->state->skip && !self->state->locked && func_001EC4FC())
                self->state->repeat = 1;
            State *line = self->state;
            u16 code = (*line->text)[line->index];
            if (!code) {
                line->end = box(line);
                f32 span = func_0044C39C(line->end) - func_0044C39C(line->start);
                span -= line->spacing * line->factorX * line->scaleX;
                line->center = func_0044C39C(line->start) + span * 0.5f;
                func_001E6838(self);
                self->state->mode = 0;
                return false;
            }
            func_001E612C(self, code, false);
            ++self->state->column;
        }
        break;
    }
    case 2: {
        for (;;) {
            State *line = self->state;
            u16 code = (*line->annotation)[line->index];
            if (!code)
                break;
            func_001E612C(self, code, true);
        }
        func_001E6858(self);
        self->state->mode = 0;
        break;
    }
    case 3: {
        clearPending(s->pending);
        State *wait = self->state;
        wait->repeat = 0;
        if (wait->paused)
            return false;
        func_004CAD1C(wait);
        s32 complete = 0;
        if (self->state->check) {
            key = D_006DB990;
            void *item = func_001EE770(key);
            if (item)
                complete = !func_001EDFC8(item);
        }
        s32 pressed = func_001EC518();
        State *line = self->state;
        if (line->locked)
            pressed = 0;
        if (!pressed && !line->ready && !complete)
            return false;
        line->ready = 0;
        release(line);
        if (!self->state->quiet) {
            key = D_006DB9B0;
            func_00362178(key);
        }
        return true;
    }
    case 4:
        s->repeat = 0;
        if (s->paused)
            return false;
        func_004CAD1C(s);
        if (func_001EC534()) {
            release(self->state);
            if (!self->state->quiet) {
                key = D_006DB9D0;
                func_00362178(key);
            }
            func_001E49C0(self);
        }
        break;
    }
    return false;
}
