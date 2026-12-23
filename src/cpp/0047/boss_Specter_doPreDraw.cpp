#include "common.h"

/* The virtual method fills four rows and the owner temporarily swaps its position. */
struct Matrix { s128 row[4]; };
struct Name { s128 x, y; };
struct boss_Specter;
struct Table { u8 pad[0x2C]; void (*get)(Matrix *, boss_Specter *); };
struct Model {
    u8 pad[0x80];
    s128 scale;
    u8 gap[0xF0];
    Matrix transform;
};
struct boss_Specter {
    Table *vt;
    u8 pad[0xDC];
    Model *first;
    u8 gap[12];
    s128 pos, dir, scale;
    u8 gap120[0x10];
    Model *second;
    u8 gap134[0x6C];
    s128 alternate;
    u8 gap1B0[0x1B0];
    u8 effect[0x1D80], part[0x800], tail[4];
};

extern "C" {
extern const char D_006C0850[], D_006C0168[], D_006C0860[];
void func_00246604(void *);
void func_00109514(void *);
void func_00276538(Model *, s128);
void func_00276234(Model *, const s128 *);
void func_0010E794(Model *);
s32 func_0010F894(Model *);
Matrix func_00105710(void *, const char *);
void func_0010D0CC(void *, const Matrix &);
Name Octaword_fromText(const char *);
void func_00108710(s128, const Name &);

void boss_Specter_doPreDraw(boss_Specter *p)
{
    func_00246604(p->part);
    func_00109514(p->tail);
    if (p->first) {
        func_00276538(p->first, p->dir);
        p->first->scale = p->scale;
    }
    if (p->second) {
        func_00276234(p->second, &p->alternate);
        func_00276538(p->second, p->dir);
        Model *model = p->second;
        model->scale = p->scale;
        s128 save = p->pos;
        p->pos = p->alternate;
        Matrix m;
        p->vt->get(&m, p);
        model->transform = m;
        p->pos = save;
        func_0010E794(p->second);
    }
    if (p->second)
        func_0010D0CC(p->effect, func_00105710((void *)func_0010F894(p->second), D_006C0850));
    func_00109514(p->tail);
    if (p->first) {
        s128 point = func_00105710((void *)func_0010F894(p->first), D_006C0168).row[3];
        func_00108710(point, Octaword_fromText(D_006C0860));
    }
}
}
