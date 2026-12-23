#include "m2c_ee_packed.h"

typedef struct { int v[7]; } Object;
typedef struct { char name[64]; Object *obj; float pos; int size, id; float alpha; } Entry;
typedef struct { s128 data[2]; } Params;
extern char D_006CBDC0[], D_006CBED0[], D_006CBDA0[], D_006CBDB8[];
extern float D_00633EA0[];
extern void *D_006A5B08, *D_006A3320;
void *_Znwj(unsigned);
void func_0038ADB4(void *);
void *func_0038FCC4(void *, char *, char *, char *);
void func_0038D2DC(Object *, void *);
void func_0038D610(Object *, int);
void func_0038DA5C(Object *, int);
void func_0038F560(Object *, float);
void func_0038E0F4(Object *, int);
int *func_001524C0(void *, int);
int func_0038AE10(void *, int, int);
void func_0038B5C0(void *, int, char *, char *, Params *);
void *func_0038BB5C(void *, int);
void *func_003704E8(void *);
void func_001E7458(void *, int);
void func_0038BC98(void *, int, s128);
void func_0038B164(void *, int, float);
void func_0038BC28(void *, int, s128);
void func_0038B954(void *, int, int);
void func_0038B8E4(void *, int, int);
float func_0038BB7C(void *, int, float);
void func_0038EBB8(Object *, float, float);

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

extern Entry D_00633F38[];
extern Params D_006CBF60;

void func_001539A8(void *self)
{
    int i;
    void *mgr = manager();

    for (i = 0; i < 2; ++i) {
        Entry *e = &D_00633F38[i];
        Object *o = _Znwj(sizeof(Object));
        o->v[0] = 0;
        o->v[2] = 0;
        o->v[1] = 0;
        o->v[3] = 0;
        o->v[4] = 0;
        o->v[5] = 0;
        e->obj = o;
        func_0038D2DC(o, func_0038FCC4(resource(), D_006CBED0, D_006CBDA0, D_006CBDB8));
        func_0038D610(o, 6);
        func_0038DA5C(e->obj, 12);
        func_0038F560(e->obj, e->size);
        func_0038E0F4(e->obj, 5);
        e->id = func_0038AE10(mgr, 5, 6);
        Params params;
        Params *name = &params;
        *name = D_006CBF60;
        func_0038B5C0(mgr, e->id, D_006CBDC0, e->name, name);
        func_001E7458(func_003704E8(func_0038BB5C(mgr, e->id)), 1);
        func_0038BC98(mgr, e->id, m2c_ee_vec4_bits(0, 0, 0, 1));
        func_0038B164(mgr, e->id, 0);
        func_0038BC28(mgr, e->id, m2c_ee_vec4_bits(.5f, .5f, 1, 1));
        func_0038B954(mgr, e->id, 1);
        func_0038B8E4(mgr, e->id, 1);
        e->alpha = 0;
        func_0038BB7C(mgr, e->id, 0);
    }
    int *state = func_001524C0(self, 1);
    D_00633F38[state[9]].alpha = 1;
    for (i = 0; i < 2; ++i) {
        int n = i - state[9] + 3;
        if (n <= 0) n = 0;
        else if (n >= 7) n = 7;
        Entry *e = &D_00633F38[i];
        e->pos = D_00633EA0[n];
        func_0038EBB8(e->obj, 0, e->pos);
    }
}
