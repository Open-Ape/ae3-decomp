#include "text_panel.h"

namespace {
/* matching device: -fforce-addr keeps the packed name addresses in registers. */
struct String { char *data; };
/* matching device: keep separate quadword slots for the local string and allocator. */
struct LocalString : String { u8 pad[12]; };
struct Alloc { u8 pad[16]; };
struct Rep { u32 length, capacity; s32 refs; };
/* The picture of a button that a tag has asked for; it is shown like a letter. */
struct Request { u8 active; u8 pad[47]; u16 code; };

extern "C" {
extern void *D_0063F90C;
extern const char D_0072BFB4;
extern TextName D_006DB950, D_006DB970, D_006DB990, D_006DB9B0, D_006DB9D0;
void func_001F05DC(TextCommand *);
s128 func_001E5F54(TextLabel *);
void func_004CAB4C(TextPanel *, s128);
s128 func_0044BD3C(f32, f32, f32, f32);
s32 *func_004CBEB8(HandleList *, s32 *, s32 *);
void func_001E49C0(TextLabel *);
void func_00626FB0(String *, const String *);
void func_00626D48(Rep *, const Alloc &);
void func_00626C70(Alloc *);
void func_00626C68(String *);
void Octaword_fromText(TextName *, const char *);
void func_001E2384(void *, const TextName &);
void func_001E234C(void *, const TextName &);
void func_00362178(const TextName &);
void func_001EE824(const TextName &);
s32 func_001EE8E0(const char *);
TextName *func_001EE8C0(TextName *);
Request *func_001DE4FC();
void func_001E612C(TextLabel *, u16, bool);
s32 func_001EC4FC();
f32 func_0044C39C(s128);
void func_001E6838(TextLabel *);
void func_001E6858(TextLabel *);
s32 *func_004CBF4C(s32 *, s32 *, s32 *, s32);
void func_004CBF7C(s32 *, s32 *, s32);
void func_004CAD1C(TextPanel *);
void *func_001EE770(const TextName &);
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

inline bool equal(const TextName &a, const TextName &b)
{
    return equalHalf(a.lo, b.lo) && equalHalf(a.hi, b.hi);
}

inline const char *copyText(String &local, const TextCommand *cmd)
{
    func_00626FB0(&local, (const String *)&cmd->word);
    local.data[((Rep *)local.data - 1)->length] = D_0072BFB4;
    return local.data;
}

inline void dispose(String &local, Alloc &alloc)
{
    func_00626D48((Rep *)local.data - 1, alloc);
    func_00626C70(&alloc);
    func_00626C68(&local);
}

/* The place and the size of the next letter. */
inline s128 box(const TextStyle *s)
{
    return func_0044BD3C(s->x + s->dx + s->offsetX, s->y + s->dy + s->offsetY,
                         s->width * s->sizeX * s->scaleX, s->height * s->sizeY * s->scaleY);
}

inline void beginWait(TextLabel *self, s32 step)
{
    s128 size = func_001E5F54(self);
    func_004CAB4C(self->panel, size);
    TextPanel *s = self->panel;
    s->step = step;
    s->hurries = false;
    s->field234 = 0;
}

inline void release(TextPanel *s)
{
    if (s->nextPage) {
        func_0038D4FC(s->nextPage);
        void *item = s->nextPage;
        if (item) {
            func_0038D4FC(item);
            _ZdlPv(item);
        }
        s->nextPage = 0;
    }
}

inline void clearPage(HandleList &v)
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

/* One step of a text with commands. Returns true when a part has ended and the text goes on. */
extern "C" bool func_001E68B4(TextLabel *self)
{
    TextName name;
    LocalString local __attribute__((aligned(16)));
    Alloc alloc __attribute__((aligned(16)));
    TextName key;
    TextPanel *s = self->panel;
    switch (s->step) {
    case 0: {
        TextCommand **end = s->commands.last;
        if (s->command == end) {
            beginWait(self, 3);
            break;
        }
        TextCommand *cmd = *s->command;
        func_001F05DC(cmd);
        switch (cmd->type) {
        case 1: {
            TextPanel *word = self->panel;
            word->step = 1;
            word->letter = 0;
            s128 start = box(&word->style);
            s32 *first = word->reading.first;
            s32 *last = word->reading.last;
            word->wordStart = start;
            word->readingLetter = 0;
            func_004CBEB8(&word->reading, first, last);
            break;
        }
        case 3:
            self->panel->style.blinks = true;
            func_001E49C0(self);
            break;
        case 4: {
            TextPanel *panel = self->panel;
            Color color = cmd->color;
            if (!panel->style.colorChanged) {
                panel->style.colorChanged = 1;
                panel->style.savedColor = panel->style.color;
            }
            panel->style.color = color;
            /* fall through */
        }
        case 5:
            func_001E49C0(self);
            break;
        case 6:
            if (D_0063F90C) {
                Octaword_fromText(&name, copyText(local, cmd));
                func_001E2384(D_0063F90C, name);
                dispose(local, alloc);
            }
            if (!self->panel->quiet) {
                name = D_006DB950;
                func_00362178(name);
            }
            func_001E49C0(self);
            break;
        case 7: {
            name = self->panel->listener;
            func_001EE824(name);
            s32 ok = func_001EE8E0(copyText(local, cmd));
            dispose(local, alloc);
            if (!ok)
                return false;
            func_001EE8C0(&name);
            const TextName *source = &D_006DB970;
            s128 lo = source->lo;
            s128 hi;
            /* matching device: load the upper quadword through a separate base register. */
            asm("lq %0,16(%1)" : "=&r"(hi) : "r"(source), "m"(source->hi));
            /* matching device: keep both halves and the address live through the load. */
            asm("" : "+r"(lo), "+r"(hi) : "r"(source));
            key.lo = lo;
            key.hi = hi;
            if (equal(name, key)) {
                beginWait(self, 4);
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
                Octaword_fromText(&name, copyText(local, cmd));
                func_001E234C(D_0063F90C, name);
                dispose(local, alloc);
            }
            func_001E49C0(self);
            break;
        case 9:
            self->panel->step = 2;
            self->panel->letter = 0;
            break;
        }
        break;
    }
    case 1: {
        s32 limit = (s32)s->style.rate;
        for (s32 i = 0; i < limit; ++i) {
            if (self->panel->canHurry && !self->panel->ignoresButtons && func_001EC4FC())
                self->panel->hurries = true;
            TextPanel *word = self->panel;
            u16 code = (*word->text)[word->letter];
            if (!code) {
                word->wordEnd = box(&word->style);
                f32 span = func_0044C39C(word->wordEnd) - func_0044C39C(word->wordStart);
                span -= word->style.spacing * word->style.sizeX * word->style.scaleX;
                word->wordMiddle = func_0044C39C(word->wordStart) + span * 0.5f;
                func_001E6838(self);
                self->panel->step = 0;
                return false;
            }
            func_001E612C(self, code, false);
            ++self->panel->column;
        }
        break;
    }
    case 2: {
        for (;;) {
            TextPanel *word = self->panel;
            u16 code = (*word->nextReading)[word->letter];
            if (!code)
                break;
            func_001E612C(self, code, true);
        }
        func_001E6858(self);
        self->panel->step = 0;
        break;
    }
    case 3: {
        clearPage(s->page);
        TextPanel *wait = self->panel;
        wait->hurries = false;
        if (wait->stays)
            return false;
        func_004CAD1C(wait);
        s32 complete = 0;
        if (self->panel->followsVoice) {
            key = D_006DB990;
            void *item = func_001EE770(key);
            if (item)
                complete = !func_001EDFC8(item);
        }
        s32 pressed = func_001EC518();
        TextPanel *next = self->panel;
        if (next->ignoresButtons)
            pressed = 0;
        if (!pressed && !next->goesOn && !complete)
            return false;
        next->goesOn = false;
        release(next);
        if (!self->panel->quiet) {
            key = D_006DB9B0;
            func_00362178(key);
        }
        return true;
    }
    case 4:
        s->hurries = false;
        if (s->stays)
            return false;
        func_004CAD1C(s);
        if (func_001EC534()) {
            release(self->panel);
            if (!self->panel->quiet) {
                key = D_006DB9D0;
                func_00362178(key);
            }
            func_001E49C0(self);
        }
        break;
    }
    return false;
}
