#include "common.h"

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

/* Inferred from the allocation size and the accesses below. */
struct Model {
    s32 unk0;
    StringField first, second;
#ifdef VERSION_SCPS_15096
    u8 padC[0xAC];
#else
    u8 padC[0xB8];
#endif
    s32 c4, c8, cc;
#ifdef VERSION_SCPS_15096
    u8 padC4[0x1C];
    u8 sub[0x64];
#else
    u8 padD0[0x20];
    u8 sub[0x54];
#endif
    s32 kind;
    s32 entry;
#ifdef VERSION_SCPS_15096
    u8 pad14C[0x144];
#else
    u8 pad14C[0x164];
#endif
};

struct Self {
    void **vtable;
    u8 pad4[0x10];
    s32 f14;
    Model *model;
};

extern "C" {
void *_Znwj(u32) throw();
s32 func_003705AC(void) throw();
void func_001EF084(Self *, s32) throw();
/* matching device: the matched definition takes the owner as a word and the context as a style. */
void func_004CAF28(Model *, Self *, void *) throw();
/* matching device: the returned pointer is not used here. */
void func_004CA8B0(void *, void *) throw();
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
void func_001E5FCC(Self *, s32, f32) throw();
}

/* Constructor: builds the model and stores its two names. */
extern "C" void func_001E4178(Self *self, const char *first, const char *second, void *context)
{
    func_001EF084(self, func_003705AC());
    self->f14 = 0;
    self->vtable = D_006AD5E0;
    Model *model = (Model *)_Znwj(sizeof(Model));
    func_004CAF28(model, self, context);
    self->model = model;
    StringField *firstField = &model->first;
    {
        String t;
        Alloc a;
        func_00627128(&t, first, &a);
        func_00627718(firstField, &t);
#ifdef VERSION_SCPS_15096
        destroy_outline(&t);
#else
        destroy_inline(&t);
#endif
    }
    StringField *secondField = &self->model->second;
    {
        String t;
        Alloc a;
        func_00627128(&t, second, &a);
        func_00627718(secondField, &t);
        destroy_outline(&t);
    }
    func_004CA8B0(self->model->sub, context);
    Model *m = self->model;
    if (m->kind == 3) {
        func_00370560(m->entry, &D_006DB830);
        const char *text = c_str(&m->second);
        m->c4 = func_001E7B80(func_003704E8(m->entry), text);
        void *box = func_003704E8(m->entry);
        m->c8 = func_001E7C60(box, func_00627C48(&m->second), 0);
        box = func_003704E8(m->entry);
        m->cc = func_001E7C40(box, func_00627C48(&m->second));
    }
    func_001EE694();
#ifndef VERSION_SCPS_15096
    func_001E5FCC(self, 0x20, 0.3f);
#endif
}
