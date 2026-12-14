#include "m2c_ee_packed.h"

typedef struct { int v[7]; } Object;
typedef union { s128 q[2]; int words[8]; } Params;
typedef struct { s128 q[2]; } Key;
typedef struct { Object *obj; int pad[3]; float scale; int id; float alpha; int state; } Item;
typedef struct {
    Item items[10];
    int unk140;
    int sel[10];
    int pad16C[2];
    int unk174;
    Object *title;
    u8 flag;
    u8 flags[4];
    u8 pad181[3];
    int a[4];
    int b[4];
} Self;
typedef struct { int pad[4]; int id; int pad2[3]; } Row;
typedef struct { Row rows[10]; int sel[10]; int pad168[6]; int a[4]; int b[4]; } Part;
typedef struct { int pad[4]; float alpha; int pad2[3]; } RowF;
typedef struct { int pad[4]; int state; int pad2[3]; } RowS;
typedef struct { char pad[0x170]; bool at[20]; } Bytes;
static inline Part *part(Self *self) { return (Part *)((char *)self + 4); }
static inline RowF *partF(Self *self) { return (RowF *)((char *)self + 8); }
static inline RowS *partS(Self *self) { return (RowS *)((char *)self + 12); }
extern "C" {
extern Key D_006CBD70;
extern char D_006CBD90[], D_006CBDC0[], D_006CBDD0[], D_006CBDA0[], D_006CBDB8[];
extern void *D_006A5B08, *D_006A3320, *D_006A5AA0;
extern float D_00731220;
extern s128 D_00731210;
void *_Znwj(unsigned);
void bzero(void *, unsigned);
int sprintf(char *, const char *, ...);
bool func_00288498(int, int, int);
void func_00153214(void *);
void func_001539A8(void *);
void func_00154198(void *);
void func_001553A0(void *);
void func_00155BD8(void *);
void func_00156A88(void *);
void func_0015721C(void *);
void func_00157AE0(void *);
void func_00158274(void *);
void func_00158A08(void *);
void func_0038ADB4(void *);
void *func_0038FCC4(void *, char *, char *, char *);
void func_0038D2DC(Object *, void *);
void func_0038D610(Object *, int);
void func_0038DA5C(Object *, int);
void func_0038E0F4(Object *, int);
void func_0038D280(Object *);
int *func_001524C0(void *, int);
int func_0038AE10(void *, int, int);
void func_0038B5C0(void *, int, char *, char *, Params *);
int func_0038BB5C(void *, int);
int func_003704E8(int);
void func_001E7458(void *, int);
void func_0038BC98(void *, int, s128);
void func_0038B164(void *, int, float);
void func_0038BC28(void *, int, s128);
void func_0038B954(void *, int, int);
void func_0038B8E4(void *, int, int);
void func_0038B9C4(void *, int, int);
float func_0038BB7C(void *, int, float);
void func_0011587C(void *, int);
void func_00115884(void *, s128);
void func_001158B8(void *, s128);

}
static inline void *manager(void)
{
    if (!D_006A5B08) {
        void *p = _Znwj(4096);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}

static inline void *resource(void)
{
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);
    return D_006A3320;
}

extern "C" void func_00151700(Self *self)
{
    int i;
    char buf[16];
    void *mgr = manager();

    func_00288498(6, 0x20, 0);
    func_00288498(0x1F, 0x20, 0);
    func_00153214(self);
    func_001539A8(self);
    func_00154198(self);
    func_001553A0(self);
    func_00155BD8(self);
    func_00156A88(self);
    func_0015721C(self);
    func_00157AE0(self);
    func_00158274(self);
    func_00158A08(self);
    for (i = 0; i < 10; ++i) {
        Item *e = self->items + i;
        Object *o;
        bzero(e, sizeof(Item));
        o = (Object *)_Znwj(sizeof(Object));
        o->v[0] = 0;
        o->v[2] = 0;
        o->v[1] = 0;
        o->v[3] = 0;
        o->v[4] = 0;
        o->v[5] = 0;
        e->obj = o;
        sprintf(buf, D_006CBD90, i);
        Object *obj = e->obj;
        func_0038D2DC(obj, func_0038FCC4(resource(), buf, D_006CBDA0, D_006CBDB8));
        func_0038D610(obj, 6);
        func_0038DA5C(e->obj, 12);
        func_0038E0F4(e->obj, 5);
        partS(self)[i].state = 0;
        e->scale = 1;
        func_0038D280(e->obj);
        {
            int *state = func_001524C0(self, i);
            Params params;
            Params *name = &params;
            part(self)->rows[i].id = func_0038AE10(mgr, 5, 6);
            name->q[0] = D_006CBD70.q[0];
            name->q[1] = D_006CBD70.q[1];
            func_0038B5C0(mgr, part(self)->rows[i].id, D_006CBDC0, (char *)(state + 1), name);
        }
        func_001E7458((void *)func_003704E8(func_0038BB5C(mgr, part(self)->rows[i].id)), 1);
        func_0038BC98(mgr, part(self)->rows[i].id, m2c_ee_vec4_bits(0, 0, 0, 1));
        func_0038B164(mgr, part(self)->rows[i].id, 0);
        func_0038BC28(mgr, part(self)->rows[i].id, m2c_ee_vec4_bits(.7f, .7f, 1, 1));
        func_0038B954(mgr, part(self)->rows[i].id, 1);
        func_0038B8E4(mgr, part(self)->rows[i].id, 1);
        func_0038B9C4(mgr, part(self)->rows[i].id, 1);
        partF(self)[i].alpha = 0;
        func_0038BB7C(mgr, part(self)->rows[i].id, 0);
        part(self)->sel[i] = -1;
    }
    {
        Object *o = (Object *)_Znwj(sizeof(Object));
        o->v[0] = 0;
        o->v[2] = 0;
        o->v[1] = 0;
        o->v[3] = 0;
        o->v[4] = 0;
        o->v[5] = 0;
        self->title = o;
        func_0038D2DC(o, func_0038FCC4(resource(), D_006CBDD0, D_006CBDA0, D_006CBDB8));
        func_0038D610(o, 0x1F);
    }
    func_0038DA5C(self->title, 12);
    func_0038E0F4(self->title, 5);
    func_0038D280(self->title);
    func_0011587C(D_006A5AA0, 0);
    func_00115884(D_006A5AA0, m2c_ee_vec4_bits(0, 8, 0, 0));
    func_001158B8(D_006A5AA0, m2c_ee_vec4_bits(0, 0, 0, 0));
    D_00731220 = 0;
    D_00731210 = m2c_ee_vec4_bits(0, -220, 0, 0);
    for (i = 0; i < 4; ++i) {
        part(self)->a[i] = 0;
        part(self)->b[i] = 30;
        ((Bytes *)self)->at[i + 13] = 0;
    }
    self->unk174 = 0;
    self->flag = 0;
}
