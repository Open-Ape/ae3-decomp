#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the four signed slot numbers and 0x54-byte entry stride. */
struct SlotTable { u8 pad[0x64]; s16 slots[4]; s8 flag; };
struct Object { int v[7]; };
struct Entry { char name[64]; Object *obj; float pos; int size, id; float alpha; };
struct Params { s128 data[2]; };
struct State { int group; char name[32]; int selected; float x; u8 forward; u8 pad[3]; };
struct Menu { u8 pad[0x17c]; u8 active; };

extern "C" {
extern Entry D_00633FE0[];
extern Params D_006CC080;
extern char D_006CC040[], D_006CC050[], D_006CC058[], D_006CC068[];
/* The first argument is the result buffer for the pair of quadwords. */
void Octaword_fromText(Params *, const char *);
extern void *D_006A5AAC, *D_006A5B08;
extern char D_006CBDC0[], D_006CC350[], D_006CC360[];
extern Entry D_00634918[];
extern Params D_006CC310, D_006CC330, D_006CC370;
extern void *D_006A3320;
extern Entry D_00634970[];
extern float D_00633EA0[], D_00633EC0[];
extern char D_006CBED0[], D_006CBDA0[], D_006CBDB8[];
extern int D_0073122C, D_00731230;
void func_0038BA34(void *, int, s128);
void func_0038B164(void *, int, float);
void func_0038EBB8(Object *, float, float);
void *func_0038FCC4(void *, char *, char *, char *);
void func_0038D2DC(Object *, void *);
void func_0038D610(Object *, int);
void func_0038DA5C(Object *, int);
void func_0038F560(Object *, float);
void func_0038E0F4(Object *, int);
State *func_001524C0(Menu *, int);
int func_0038AE10(void *, int, int);
SlotTable *func_0012FB3C(void *);
int sprintf(char *, const char *, ...);
void *_Znwj(unsigned);
void func_0038ADB4(void *);
void func_0038B5C0(void *, int, char *, char *, Params *);
void *func_0038BB5C(void *, int);
void *func_003704E8(void *);
void func_001E7458(void *, int);
void func_0038BC28(void *, int, s128);
float func_0038BB7C(void *, int, float);
void func_0038BC98(void *, int, s128);
void func_0038B954(void *, int, int);
void func_0038B8E4(void *, int, int);
}

static inline void *manager()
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

static inline void formatLabel()
{
    SlotTable *table = func_0012FB3C(D_006A5AAC);
    /* matching device: Keep both halves of each format address in the argument register. */
    register const char *fmt asm("a1");
    if (!table->flag)
        fmt = D_006CC360;
    else
        fmt = D_006CC350;

    sprintf(D_00634918[0].name, fmt);
}

static inline void initEntry(void *mgr, Entry *e, Params *name, const Params &key)
{
    e->id = func_0038AE10(mgr, 5, 6);
    *name = key;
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

}

extern "C" void func_00155BD8(Menu *self)
{
    formatLabel();
    void *mgr = manager();
    Params params;
    for (int i = 0; i < 1; ++i) {
        Entry *e = &D_00634918[i];
        Object *o = (Object *)_Znwj(sizeof(Object));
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
        func_001524C0(self, i);
        initEntry(mgr, e, &params, D_006CC310);
    }

    /* matching device: Keep the manager and the single entry index live across both lookups. */
    int row = 0;
    asm("" : "+r"(mgr), "+r"(row));
    D_00634918[func_001524C0(self, 4)->selected].alpha = 1;

    {
        State *state = func_001524C0(self, 4);
        int index = -state->selected;
        /* matching device: Keep the shifted index in v0 through the clamp. */
        register int value asm("v0") = index + 3;
        asm("" : "+r"(value) : "r"(index));
        int n = value;
        if (n <= 0) n = 0;
        else if (n >= 7) n = 7;
        Entry *e = &D_00634918[row];
        e->pos = D_00633EA0[n];
        /* matching device: Reuse the row register for the direction across the position call. */
        register int one asm("s1") = 1;
        func_0038EBB8(e->obj, 0, e->pos);
        D_0073122C = 0;
        D_00731230 = one;
    }
    for (int i = 0; i < 1; ++i) {
        Entry *e = &D_00634970[i];
        initEntry(mgr, e, &params, D_006CC330);
        int n = i - D_0073122C + 3;
        if (n <= 0) n = 0;
        else if (n >= 6) n = 6;
        Entry *item = &D_00634970[i];
        item->pos = D_00633EC0[n];
        func_0038BC98(mgr, item->id, m2c_ee_vec4_bits(.5f, item->pos, 0, 1));
        func_0038BA34(mgr, item->id, m2c_ee_vec4_bits(1, 1, 0, 1));
    }
}

extern "C" void func_001560B0(Menu *menu)
{
    formatLabel();
    void *mgr = manager();
    for (int i = 0; i < 1; ++i) {
        Entry *e = &D_00634918[i];
        Params params;
        Params *name = &params;
        *name = D_006CC370;
        func_0038B5C0(mgr, e->id, D_006CBDC0, e->name, name);
        func_001E7458(func_003704E8(func_0038BB5C(mgr, e->id)), 1);
        func_0038BC28(mgr, e->id, m2c_ee_vec4_bits(.5f, .5f, 1, 1));
        func_0038BB7C(mgr, e->id, e->alpha);
        func_0038BC98(mgr, e->id, m2c_ee_vec4_bits(0, 0, 1, 1));
        func_0038B954(mgr, e->id, 1);
        func_0038B8E4(mgr, e->id, 1);
    }
    menu->active = 0;
}

extern "C" void func_00154760(Menu *menu)
{
    SlotTable *table = func_0012FB3C(D_006A5AAC);
    for (int i = 0; i < 4; ++i) {
        if (table->slots[i] == -1)
            sprintf(D_00633FE0[i].name, D_006CC040);
        else
            sprintf(D_00633FE0[i].name, D_006CC068, table->slots[i]);
    }

    void *mgr = manager();
    for (int i = 0; i < 4; ++i) {
        Params params;
        Params *name = &params;
        if (table->slots[i] == -1) {
            Entry *e = &D_00633FE0[i];
            *name = D_006CC080;
            func_0038B5C0(mgr, e->id, D_006CBDC0, e->name, name);
            func_001E7458(func_003704E8(func_0038BB5C(mgr, e->id)), 1);
            func_0038B954(mgr, e->id, 1);
            func_0038B8E4(mgr, e->id, 1);
        } else {
            Octaword_fromText(name, D_006CC050);
            Entry *e = &D_00633FE0[i];
            func_0038B5C0(mgr, e->id, D_006CC058, e->name, name);
            func_001E7458(func_003704E8(func_0038BB5C(mgr, e->id)), 1);
            func_0038BC28(mgr, e->id, m2c_ee_vec4_bits(.5f, .5f, 1, 1));
        }
        /* matching device: Build XY first to keep the final pack in the call delay slot. */
        s128 xy = m2c_ee_ppacw_bits(0.0f, 0.0f);
        Entry *e = &D_00633FE0[i];
        func_0038BC98(mgr, e->id, m2c_ee_ppacw(m2c_ee_ppacw_bits(1.0f, 1.0f), xy));
        func_0038BB7C(mgr, e->id, e->alpha);
    }
    menu->active = 0;
}
