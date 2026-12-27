// sound::ImplResource constructor (object size 0x60).
#include "common.h"

inline void *operator new(unsigned int, void *p) { return p; }

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void allocator_destruct_Char(Alloc *a) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;
extern "C" char D_0072BFB4;

struct Hider {
    char *p;
    Hider(char *d, const Alloc &) : p(d) {}
};
struct Str;
extern "C" void string_constructCopy(Str *self, const Str &o) throw();
struct Str {
    Hider h;
    Str() : h(D_00772900.refcopy(), Alloc()) {}
    s32 size() const { return ((Rep *)h.p)[-1].len; }
    const char *c_str() const { h.p[size()] = D_0072BFB4; return h.p; }
};

struct Tag { Tag() {} };
struct Res {
    Str name;
    s32 i4;
    Str s8;
    Str sC;
    s32 i10;
    s32 i14;
    void *i18;
    bool b1C;
    s128 v20;
    s128 v30;
    bool b40;
    s32 i44;
    Str s48;
    Str s4C;
    s32 i50;
    s32 i54;
    bool b58;
};

extern "C" {
void sound_ImplResource_loadSeDesc(Res *) throw();
void sound_ImplResource_startLoadingHD(Res *) throw();
s32 SoundBdLoader_request(s32, const char *, s32, const char *, const char *, s32) throw();
extern s32 D_006981D8;
void _ZN5sound12ImplResource7allocHDEi(Res *) throw();
extern char D_00713CA8[];
extern char D_00713CB8[];
s32 string_c_str(Res *) throw();
void _ZN8SoundSys8load2spuEPKcj(s32, s32) throw();
void vab_setSpuAddress(s32, s32) throw();
}

/* Loads a set of sounds: the descriptions, the header file and the samples for sound memory, at once or in the
 * background. */
extern "C" void sound_ImplResource_construct(Res *self, const Str &name, s32 a2, void *a3, bool b0, bool b1)
{
    string_constructCopy(&self->name, name);
    new (&self->s8) Str;
    new (&self->sC) Str;
    self->i44 = 0;
    self->v20 = 0;
    self->v30 = 0;
    self->i18 = a3;
    self->b40 = b0;
    self->b1C = 0;
    new (&self->s48) Str;
    new (&self->s4C) Str;
    self->i14 = a2;
    self->i4 = -1;
    self->b58 = b1;
    self->i50 = 0;
    self->i10 = 0;
    self->i54 = 0;
    sound_ImplResource_loadSeDesc(self);
    if (self->b40) {
        self->i44 = SoundBdLoader_request(D_006981D8, self->name.c_str(), self->i14, D_00713CA8, D_00713CB8, 0);
        sound_ImplResource_startLoadingHD(self);
    } else {
        /* allocHD also has an int parameter. It ignores it, and the original does not set it here. */
        _ZN5sound12ImplResource7allocHDEi(self);
        _ZN8SoundSys8load2spuEPKcj(string_c_str(self), self->i14);
        vab_setSpuAddress(self->i4, self->i14);
    }
}
