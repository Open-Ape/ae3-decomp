// Picks the clip whose name starts the object's own name, then plays the frame that the time list gives.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    /* matching device: test all packed comparison flags at once. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Clip;
struct Clips { u8 pad[0x20]; Clip **items; Clip *&At(u32 n) { return *(items + n); } };
struct Obj {
    Name n0, n1, n2, n3;
    void *times;
    s32 index;
    s32 frames;
    bool EndsAt(const Name &k) const { return Eq128(n3.a, k.a) && Eq128(n3.b, k.b); }
};

extern "C" {
extern const char D_006EC648[], D_006EC650[], D_006EC658[], D_006EC7B0[], D_006EC8D8[], D_006EC8E0[], D_006EC8E8[];
extern const char D_006EC900[], D_006EC910[], D_006EC918[];
extern Clips *D_006496D8;
Name Octaword_fromText(const char *);
/* matching device: untyped list pointers in place of the types used at the definitions. */
s32 func_005136FC(void *, const char *);
s32 func_002601BC(void *, s32 *, f32);
s32 strncmp(const char *, const char *, u32);
s32 sprintf(char *, const char *, ...);
/* matching device: names passed by reference; the definition elsewhere takes plain words. */
void func_0026B06C(void *, const Name &, const Name &, const Name &, s32);
}

struct Clip {
    u8 pad[0x40]; void *track;
    void Play(const Name &from, const Name &key, const Name &to) { if (track) func_0026B06C(track, from, key, to, 0); }
};

extern "C" void func_002650D8(Obj *self, f32 time)
{
    if (self->index < 0) {
        const char *name = (const char *)&self->n1;
        const char *s;
        if (strncmp(name, s = D_006EC648, 4) == 0 || strncmp(name, s = D_006EC650, 4) == 0) {
            self->index = func_005136FC(D_006496D8, s);
        } else { const char *base = D_006EC658; if (strncmp(name, base, 7) == 0) {
            self->index = func_005136FC(D_006496D8, D_006EC8D8);
            if (self->index < 0) {
                self->index = func_005136FC(D_006496D8, base);
                if (self->EndsAt(Octaword_fromText(D_006EC7B0)))
                    self->n2 = Octaword_fromText(D_006EC900);
                else
                    self->n2 = Octaword_fromText(D_006EC8E8);
            }
        } else { const char *other = D_006EC8E0; if (strncmp(name, other, 7) == 0) {
            self->index = func_005136FC(D_006496D8, other);
        } else {
            const char *last = D_006EC918;
            if (strncmp(name, last, 7) == 0)
                self->index = func_005136FC(D_006496D8, last);
        }}}
    }
    if (self->index >= 0) {
        s32 value;
        if (func_002601BC(&self->times, &value, time)) {
            char text[64];
            sprintf(text, D_006EC910, &self->n1, value);
            Clip *clip = D_006496D8->At(self->index);
            clip->Play(self->n2, Octaword_fromText(text), self->n3);
        }
    } else if (self->frames <= 0) {
        self->frames++;
    }
}
