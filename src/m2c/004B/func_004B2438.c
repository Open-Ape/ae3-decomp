typedef struct Obj Obj;
typedef struct Vt {
    int pad00;
    int pad04;
    int (*f08)(Obj *);
    int pad0C;
    int pad10;
    int pad14;
    int pad18;
    int pad1C;
    int pad20;
    int pad24;
    int pad28;
    int pad2C;
    int pad30;
    int pad34;
    int pad38;
    int pad3C;
    int pad40;
    int pad44;
    int pad48;
    int pad4C;
    int pad50;
    int pad54;
    int pad58;
    int pad5C;
    int pad60;
    int pad64;
    int pad68;
    int pad6C;
    int pad70;
    int pad74;
    int pad78;
    int pad7C;
    int pad80;
    int pad84;
    int pad88;
    int pad8C;
    int pad90;
    int pad94;
    int pad98;
    int pad9C;
    int padA0;
    int padA4;
    int padA8;
    int padAC;
    int padB0;
    int padB4;
    int padB8;
    int padBC;
    int (*fN)(Obj *);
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

extern int D_006A85A8[];
extern void func_00181640(int *, int, int, int, unsigned char);

static inline int lookup(Src *src, int x)
{
    if (x == 0) {
        x = src->f4->vt->f08(src->f4);
    }
    return D_006A85A8[x];
}

void func_004B2438(Self *self, Src *src, int b, int a, unsigned char c)
{
    int va = lookup(src, a);
    int vb = lookup(src, b);
    func_00181640(self->f4, src->f0->vt->fN(src->f0), vb, va, c);
}
