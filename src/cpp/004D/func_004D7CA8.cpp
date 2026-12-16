// func_004D7CA8: chooses how the stage-clear sequence continues: without the flag at +0x10 it fades (0.5) and installs
// D_006DF540 (&X::func_004D7F84); otherwise it starts the result object (func_00235918, the name of the current
// stage's entry through func_0022D188, or func_0020A558) and installs D_006DF548 (&X::func_004D7EA8), or fades and
// returns func_00207AB4(owner, 0) when func_0029105C says so.
typedef unsigned int u128 __attribute__((mode(TI)));
typedef int s32;
typedef unsigned long long u64;
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 IsZero128(u128 a)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)(u128)0);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    u128 a, b;
    bool IsEmpty() const { return IsZero128(a) && IsZero128(b); }
};
struct Obj {
    virtual void v00();
    virtual void v04();
    virtual void Start();
};
struct Info {
    char pad0[0x68];
    int entry;
};
struct X;
typedef int (X::*Fn)();
struct X {
    int unk0;
    int owner;
    Fn fn;
    bool flag;
    bool next;
    char pad12[2];
    Obj *obj;
};
extern "C" void func_0026CF50(float);
extern "C" int func_00236878(void);
extern "C" void func_002037C8(void);
extern "C" Obj *func_00235918(void);
extern "C" int func_00207F78(void);
extern "C" Info *func_00290F68(int);
extern "C" int func_00236928(void);
extern "C" int func_0029105C(int);
extern "C" Name *func_0022D23C(Name *, int);
extern "C" Obj *func_0022D188(Name *);
extern "C" Obj *func_0020A558(void);
extern "C" void *func_00207AB4(int, int);
extern const Fn D_006DF540;
extern const Fn D_006DF548;
extern "C" int func_004D7CA8(X *self)
{
    Obj *o;
    Fn f;
    if (!self->flag) {
        self->next = 1;
        goto fade;
    }
    if (func_00236878()) {
        func_002037C8();
        o = func_00235918();
        goto start;
    } else {
        int entry = func_00290F68(func_00207F78())->entry;
        int done = func_00236928();
        Name n;
        if (done) {
            if ((unsigned char)func_0029105C(entry)) {
                func_002037C8();
                goto done;
            }
            self->next = 1;
            func_002037C8();
            goto fade;
        }
        func_0022D23C(&n, entry);
        if (!n.IsEmpty()) {
            o = func_0022D188(&n);
            goto start;
        }
        func_002037C8();
        if ((unsigned char)func_0029105C(entry))
            goto done;
        self->next = 1;
        o = func_0020A558();
        self->obj = o;
        if (o == 0)
            goto fade;
        o->Start();
        goto next;
    }
start:
    self->obj = o;
    o->Start();
next:
    f = D_006DF548;
    self->fn = f;
    return (self->*self->fn)();
fade:
    func_0026CF50(0.5f);
    f = D_006DF540;
    self->fn = f;
    return (self->*self->fn)();
done:
    func_0026CF50(0.5f);
    return (int)func_00207AB4(self->owner, 0);
}



