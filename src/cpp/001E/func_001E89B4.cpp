struct __attribute__((aligned(16))) Alloc {
    Alloc() throw() {}
    ~Alloc() throw();
};
struct __attribute__((aligned(16))) CtorAlloc {
    CtorAlloc() throw() {}
};
struct Rep;
extern "C" void func_00626D48(Rep *r, const Alloc &a) throw();
extern "C" void func_00626C70(Alloc *a) throw();
extern "C" void func_00626C68(void *a) throw();
inline Alloc::~Alloc() throw() { func_00626C70(this); }

struct Hider {
    char *p;
    ~Hider() { func_00626C68(this); }
};
struct Str;
extern "C" {
void func_00627128(Str *self, const char *s, const CtorAlloc &a) throw();
}
struct __attribute__((aligned(16))) Str {
    Hider h;
    Str(const char *s, const CtorAlloc &a = CtorAlloc()) { func_00627128(this, s, a); }
    Rep *rep() const { return (Rep *)(h.p - 12); }
    ~Str() { func_00626D48(rep(), Alloc()); }
};
Str operator+(const Str &a, const Str &b) throw() __asm__("func_0049BF08");

struct Pair { __uint128_t a, b; };
struct Desc {
#ifdef VERSION_SCPS_15096
    unsigned char pad[0x64];
    int kind, handle;
    unsigned char pad6C[0xE0 - 0x6C];
#else
    unsigned char pad[0x54];
    int kind, handle;
    unsigned char pad5C[0xD0 - 0x5C];
#endif
};
struct Node { int pad[7]; };

extern "C" {
void *_Znwj(unsigned int) throw();
extern char D_006DBA80[], D_006DBA60[], D_006DBAC0[];
int func_001EEE34() throw();
int func_003704E8(int) throw();
void *func_001EFA94(int, const Str &) throw();
int func_0037052C(int) throw();
int func_001E7B80(int, const char *) throw();
int func_001EF82C(int, const char *) throw();
void func_001E3B9C(Desc *, const Pair *) throw();
void func_001E3CE4(Desc *, const Pair *) throw();
void func_001E438C(Node *, const char *, const char *, Desc *) throw();
Node *func_001EF4CC(int, Node *) throw();
void func_001EF708(int, const char *) throw();
int func_003705AC() throw();

int func_001E89B4(const char *name, const char *key, Pair p)
{
    Str s = Str(D_006DBA80) + Str(name);
    int handle = (int)func_001EFA94(func_003704E8(func_001EEE34()), s);
    if ((unsigned char)func_0037052C(handle) && func_001E7B80(func_003704E8(handle), key)) {
        int node = func_001EF82C(func_003704E8(func_001EF82C(func_003704E8(
            func_001EF82C(func_003704E8(func_001EEE34()), D_006DBA60)), D_006DBAC0)), name);
        Desc d;
        func_001E3B9C(&d, &p);
        func_001E3CE4(&d, &p);
        d.kind = 3;
        d.handle = handle;
        int parent = func_003704E8(node);
        Node *o = (Node *)_Znwj(sizeof(Node));
        func_001E438C(o, name, key, &d);
        int r = (int)func_001EF4CC(parent, o);
        func_001EF708(func_003704E8(r), key);
        return r;
    }
    return func_003705AC();
}
}
