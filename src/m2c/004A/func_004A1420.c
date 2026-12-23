typedef struct Obj Obj;
typedef struct Vt {
    int pad0;
    int pad4;
    int (*f08)(Obj *);
    int pad0C;
    int pad10;
    int pad14;
    int (*f18)(Obj *);
} Vt;
struct Obj {
    Vt *vt;
};
typedef struct Src {
    Obj *f0;
    Obj *f4;
} Src;
typedef struct Self {
    int f0;
    int *f4;
} Self;

extern int D_006A6B70[];
extern void func_00181640(int *, int, int, int, unsigned char);

static inline int lookup(Src *src, int x)
{
    if (x == 0) {
        x = src->f4->vt->f08(src->f4);
    }
    return D_006A6B70[x];
}

void func_004A1420(Self *self, Src *src, int b, int a, unsigned char c)
{
    int va = lookup(src, a);
    int vb = lookup(src, b);
    func_00181640(self->f4, src->f0->vt->f18(src->f0), vb, va, c);
}
