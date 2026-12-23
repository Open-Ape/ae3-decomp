#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void *func_00281870(void);
void Octaword_fromText(Name *, const char *);
void func_002818B8(void *, Name *);
void func_0026CB18(void);
void func_0026CAE0(void);
typedef struct {
    u8 pad[5];
    _Bool on;
} Result;

Result *func_0029C2D8(void);
void *func_0031A988(void);
void func_0015A708(void *, void *);
void func_00286EA4(s32);

extern const char D_006F0DC8[];

typedef struct {
    u8 pad[8];
    Result *f8;
    u8 fC[1];
} Object;

void func_0052ADDC(Object *self)
{
    Name name;
    void *p = func_00281870();
    Result *r;
    Octaword_fromText(&name, D_006F0DC8);
    func_002818B8(p, &name);
    func_0026CB18();
    func_0026CAE0();
    r = func_0029C2D8();
    self->f8 = r;
    r->on = 1;
    func_0015A708(self->fC, func_0031A988());
    func_00286EA4(1);
}


