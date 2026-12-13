struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct String { char *p; } __attribute__((aligned(16)));
struct Param { int a; int b; int c; int d; int e; int f; };
extern "C" {
void func_00627128(String *s, const char *str, Alloc *a);
int func_00627EB0(String *s, const char *str);
void func_00626D48(Rep *r, Alloc *a);
void func_00626C70(Alloc *a);
void func_00626C68(String *s);
int func_001ED660(int id, float f);
int func_001ED344(Param *p);
int func_001ED900(int id, Param *p);
}
static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

extern "C" void func_001EDA1C(const char *str)
{
    String s;
    Alloc a;
    func_00627128(&s, str, &a);
    if (func_00627EB0(&s, "vagrounded_18x18.apefnt") == 0) {
        func_001ED660(0xA7, 2.0f);
    } else if (func_00627EB0(&s, "seurat_20x20_1ff.apefnt") == 0 || func_00627EB0(&s, "seurat_20x20.apefnt") == 0) {
        Param p;
        func_001ED660(0xA7, 2.0f);
        func_001ED344(&p);
        p.e = 0x337; p.f = 7;
        func_001ED900(0xC4, &p);
        func_001ED900(0xC0, &p);
        func_001ED900(0xC1, &p);
        func_001ED900(0xC2, &p);
        p.e = 0x283; p.f = 0x2F;
        func_001ED900(0xE4, &p);
        func_001ED900(0xE0, &p);
        func_001ED900(0xE1, &p);
        func_001ED900(0xE2, &p);
        p.e = 0x2C5; p.f = 0x51;
        func_001ED900(0xCB, &p);
        func_001ED900(0xC8, &p);
        func_001ED900(0xC9, &p);
        func_001ED900(0xCA, &p);
        p.e = 0x2A1; p.f = 0x2E;
        func_001ED900(0xEB, &p);
        func_001ED900(0xE8, &p);
        func_001ED900(0xE9, &p);
        func_001ED900(0xEA, &p);
        p.e = 0x119; p.f = 0;
        func_001ED900(0xCF, &p);
        func_001ED900(0xCC, &p);
        func_001ED900(0xCD, &p);
        func_001ED900(0xCE, &p);
        p.e = 0xF9; p.f = 0;
        func_001ED900(0xEF, &p);
        func_001ED900(0xEC, &p);
        func_001ED900(0xED, &p);
        func_001ED900(0xEE, &p);
        p.e = 0x376; p.f = 0x32;
        func_001ED900(0xD6, &p);
        func_001ED900(0xD2, &p);
        func_001ED900(0xD3, &p);
        func_001ED900(0xD4, &p);
        p.e = 0x2B5; p.f = 0x2E;
        func_001ED900(0xF6, &p);
        func_001ED900(0xF2, &p);
        func_001ED900(0xF3, &p);
        func_001ED900(0xF4, &p);
        p.e = 0x307; p.f = 0x51;
        func_001ED900(0xDC, &p);
        func_001ED900(0xD9, &p);
        func_001ED900(0xDA, &p);
        func_001ED900(0xDB, &p);
        p.e = 0x286; p.f = 0x44;
        func_001ED900(0xFC, &p);
        func_001ED900(0xF9, &p);
        func_001ED900(0xFA, &p);
        func_001ED900(0xFB, &p);
        p.e = 0x280; p.f = 0xA;
        func_001ED900(0xDF, &p);
        p.e = 0x3AD; p.f = 0x2E;
        func_001ED900(0x136, &p);
        p.e = 0x3AA; p.f = 0x32;
        func_001ED900(0x135, &p);
        p.e = 0x3B9; p.f = 7;
        func_001ED900(0xC6, &p);
        p.e = 0x39E; p.f = 0x2F;
        func_001ED900(0xE6, &p);
        p.e = 0x280; p.f = 0x30;
        func_001ED900(0xAB, &p);
        p.e = 0x280; p.f = 0x37;
        func_001ED900(0xBB, &p);
        p.e = 0x2B2; p.f = 0x4D;
        func_001ED900(0x3F, &p);
        p.e = 0x2B2; p.f = 0x59;
        func_001ED900(0xBF, &p);
        p.e = 0x190; p.f = 0x7B;
        func_001ED900(0xA1, &p);
        func_001ED900(0x21, &p);
        p.e = 0x315; p.f = 0x5B;
        func_001ED900(0xF1, &p);
#ifdef VERSION_SCES_53642
        p.e = 0x150; p.f = 0x1A;
        func_001ED900(0xAA, &p);
#endif
    }
    destroy(&s, &a);
}
