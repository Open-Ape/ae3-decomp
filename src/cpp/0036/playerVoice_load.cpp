// playerVoice_load: picks one of two sound bank file names by mode, builds a COW std::string from it and
// uploads the file to SPU memory with SoundSys::load2spu (GCC 3.2 libstdc++ string shape).
#include "common.h"

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));

struct SoundSys {
    static s32 load2spu(const char *name, u32 addr);
};

extern "C" {
void string_constructWithCString(String *s, const char *str, Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
extern char D_0072BFB4;
extern u32 D_00697F44;
extern char D_00714290[];
extern char D_007142A0[];
}

static inline const char *c_str(String *s) { s->p[((Rep *)s->p - 1)->len] = D_0072BFB4; return s->p; }

extern "C" void playerVoice_load(s32 mode)
{
    String s;
    Alloc a;
    Alloc &ra = a;
    const char *name;
    switch (mode) {
    case 2: name = D_007142A0; break;
    case 1: name = D_00714290; break;
    default: name = D_00714290; break;
    }
    string_constructWithCString(&s, name, &ra);
    SoundSys::load2spu(c_str(&s), D_00697F44);
    string_Rep_M_dispose((Rep *)s.p - 1, &a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(&s);
}
