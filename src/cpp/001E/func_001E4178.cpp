#include "text_panel.h"

/* String helpers as in func_001EED4C and func_001E04DC. */
struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String { char *p; } __attribute__((aligned(16)));
struct StringField { char *p; };
extern "C" {
extern const char D_0072BFB4;
extern void *D_006AD5E0[];
extern s32 D_006DB830;
void func_00626C68(String *s) throw();
void func_00626C70(Alloc *a) throw();
void func_00626D48(Rep *r, const Alloc *a) throw();
void func_00627128(String *s, const char *str, const Alloc *a) throw();
StringField *func_00627718(StringField *s, const String *o) throw();
const char *func_00627C48(const StringField *s) throw();
/* matching device: the matched definition takes no arguments. */
void func_00627FC0(Rep *r, const Alloc *a) throw();
}

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    s32 len, cap, ref;
    void dispose(const Alloc *a) { if (exchange_and_add(&ref, -1) <= 0) func_00627FC0(this, a); }
};

static inline void destroy_inline(String *s)
{
    Alloc a;
    ((Rep *)s->p - 1)->dispose(&a);
    func_00626C70(&a);
    func_00626C68(s);
}

static inline void destroy_outline(String *s)
{
    Alloc a;
    func_00626D48((Rep *)s->p - 1, &a);
    func_00626C70(&a);
    func_00626C68(s);
}

static inline void assign(char &c1, const char &c2) { c1 = c2; }

static inline const char *c_str(StringField *s)
{
    u32 n = ((Rep *)s->p - 1)->len;
    assign(s->p[n], D_0072BFB4);
    return s->p;
}

extern "C" {
void *_Znwj(u32) throw();
s32 func_003705AC(void) throw();
void func_001EF084(TextLabel *, s32) throw();
void func_004CAF28(TextPanel *, TextLabel *, const TextStyle *) throw();
/* matching device: the returned pointer is not used here. */
void func_004CA8B0(TextStyle *, const TextStyle *) throw();
/* matching device: the arguments are set up here; the matched definition is empty and takes none. */
void func_00370560(s32, s32 *) throw();
/* matching device: the result is a pointer here; the matched definition returns a word. */
void *func_003704E8(s32) throw();
/* matching device: the three results are stored as words; the matched definitions return pointers or take no
   arguments. */
s32 func_001E7B80(void *, const char *) throw();
s32 func_001E7C60(void *, const char *, s32) throw();
s32 func_001E7C40(void *, const char *) throw();
void func_001EE694(void) throw();
void func_001E5FCC(TextLabel *, s32, f32) throw();
}

/* The constructor of a label: makes its panel and stores the two names. */
extern "C" void func_001E4178(TextLabel *self, const char *fileName, const char *key, const TextStyle *style)
{
    func_001EF084(self, func_003705AC());
    self->framesAfterEnd = 0;
    self->table = D_006AD5E0;
    TextPanel *panel = (TextPanel *)_Znwj(sizeof(TextPanel));
    func_004CAF28(panel, self, style);
    self->panel = panel;
    StringField *firstField = (StringField *)&panel->fileName;
    {
        String t;
        Alloc a;
        func_00627128(&t, fileName, &a);
        func_00627718(firstField, &t);
#ifdef VERSION_SCPS_15096
        destroy_outline(&t);
#else
        destroy_inline(&t);
#endif
    }
    StringField *secondField = (StringField *)&self->panel->key;
    {
        String t;
        Alloc a;
        func_00627128(&t, key, &a);
        func_00627718(secondField, &t);
        destroy_outline(&t);
    }
    func_004CA8B0(&self->panel->style, style);
    TextPanel *p = self->panel;
    if (p->style.source == 3) {
        func_00370560(p->style.file, &D_006DB830);
        const char *text = c_str((StringField *)&p->key);
        p->entry = func_001E7B80(func_003704E8(p->style.file), text);
        p->entryCommands = func_001E7C60(func_003704E8(p->style.file), func_00627C48((StringField *)&p->key), 0);
        p->partCount = func_001E7C40(func_003704E8(p->style.file), func_00627C48((StringField *)&p->key));
    }
    func_001EE694();
#ifndef VERSION_SCPS_15096
    func_001E5FCC(self, 0x20, 0.3f);
#endif
}
