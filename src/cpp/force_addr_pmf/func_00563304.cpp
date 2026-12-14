// func_00563304: when not busy and flag bit 0 or 1 is set: unless the pointer-to-member at +8 equals D_00706000,
// passes the owner's object name to func_00276780 (when it is not empty) and the name D_00706120 to
// func_0027679C; returns 1. Otherwise calls the pointer-to-member.
typedef unsigned int u128 __attribute__((mode(TI)));
typedef int s32;
typedef unsigned long long u64;
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    u128 a, b;
    bool IsZero() const { return Eq128(a, 0) && Eq128(b, 0); }
};

struct X;
typedef int (X::*Fn)(int);
extern const Fn D_00706000;
struct Obj {
    char pad[0x2E0];
    Name name;
};
struct Owner {
    int unk0;
    int unk4;
    Obj *obj;
    char padC[8];
    void *f14;
};
struct X {
    int unk0;
    Owner *owner;
    Fn fn;
    int busy;
    bool IsSet() const { return fn != D_00706000; }
};
extern const Name D_00706120;
extern "C" int func_00276780(void *, const Name *);
extern "C" int func_0027679C(void *, const Name &); // checked-in C definition declares only the first parameter
extern "C" int func_00563304(X *self, int flags)
{
    if (self->busy == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1))) {
        if (self->IsSet()) {
            Owner *o = self->owner;
            Obj *obj = o->obj;
            void *s = o->f14;
            if (!obj->name.IsZero())
                func_00276780(s, &obj->name);
            func_0027679C(s, Name(D_00706120));
        }
        return 1;
    }
    Fn &f = self->fn;
    return (self->*f)(flags);
}
