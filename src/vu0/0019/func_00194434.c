#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef struct { u128 name; int pad[2], count; } Event;
typedef struct { u128 name, data[2]; } Arg;
typedef struct { int (**vt)(); char pad[44]; Vec pos; } Target;
typedef struct { Target *obj; int value; } Pair;
typedef struct { Pair *pairs; int count; int pad[2]; } List;
typedef struct { u128 bits; u128 other; float amount; u128 name; long serial; } Message;
typedef struct { u128 data[4]; } Transform;
typedef struct { Transform tr; List list; Message msg; Transform other; } Frame;
typedef struct { char pad[64]; Vec pos; } Origin;
typedef struct { int pad, id; Origin *slots[13]; char pad2[0x720 - 0x3C]; Vec position; u8 pad730[0x21]; u8 done; } Owner;
typedef struct { int pad; Owner *owner; } Handler;
typedef struct { int pad[8]; float radius; int value; } Data;

extern const u128 D_006D1C30, D_006D1C40, D_006D1C50, D_006D1C60;
extern signed char D_00732F50;
extern u128 D_00732F60[];
extern long D_006A2F28;
void func_00441F40(Transform *);
s128 *func_00277D0C(Origin *, u128 *, Transform *);
void *func_0018A09C(u128 *, int);
void func_0028552C(void *, s128, void *, u8, f32);
void func_0044BE94(List *);
extern const u128 D_006D1C70;
typedef long long v2di __attribute__((vector_size(16)));
int func_00221668(int);
int func_00191860(Owner *, u128, u128, int, int);

static inline int is1(int h) { return h == 1; }

static inline Vec normalize(Vec v)
{
    /* matching device: VU constant vector. */
    register Vec vz asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    float inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline int equal(u128 a, u128 b)
{
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    int r;
    /* matching device: pack and compare all four lanes. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

static inline int different(u128 a, u128 b)
{
    int r;
    /* matching device: pack and compare all four lanes. */
    __asm__("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltu %0,$0,%0"
            : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline void init(Message *m, float amount, u128 name)
{
    long serial;
    m->bits = 0;
    m->other = 0;
    m->amount = amount;
    m->name = name;
    serial = D_006A2F28++;
    m->serial = serial;
}

void func_00194434(Handler *self, Event *ev, Arg *args)
{
    Frame f;
    if (different(ev->name, D_006D1C30)) return;
    if (!D_00732F50) {
        D_00732F60[0] = D_006D1C40;
        D_00732F60[1] = D_006D1C50;
        D_00732F50 = 1;
    }
    int i, j, mask = 0;
    u128 *first = 0, *second = 0;
    int count = ev->count;
    for (i = 0; i < count; ++i) {
        for (j = 0; j < 2; ++j) {
            Arg *a = (Arg *)(sizeof(Arg)*i + (unsigned)args);
            u128 key = D_00732F60[j];
            if (equal(key, a->name)) {
                int bit = 1 << j;
                if (mask & bit) continue;
                mask |= bit;
                switch (j) {
                case 0: first = a->data; break;
                case 1: second = a->data; break;
                }
                break;
            }
        }
    }
    if ((mask & 3) != 3) return;
    func_00441F40(&f.tr);
    if (!func_00277D0C(self->owner->slots[9], second, &f.tr)) return;
    Data *data = func_0018A09C(first, 1);
    func_0028552C(&f.list, f.tr.data[3], (void *)self->owner->id, 4, data->radius);
    init(&f.msg, data->value, D_006D1C60);
    int k;
    for (k = 0; k < f.list.count; ++k) {
        Pair *p = (Pair *)(sizeof(Pair)*k + (unsigned)f.list.pairs);
        Target *t = p->obj;
        Vec v = t->pos;
        Vec delta = __builtin_mips5900_vsub(15, v, self->owner->slots[9]->pos, v);
        delta = normalize(delta);
        f.msg.bits = (u128)delta;
        int hit = t->vt[6](t, self->owner->id, p->value, &f.msg);
        if (!self->owner->done && is1(hit) && func_00221668((int)t)) {
            Transform *tr = &f.other;
            func_00441F40(tr);
            t->vt[3](t, D_006D1C70, tr);
            Owner *o = self->owner;
            /* matching device: form a separate zero for the lane clear inside the loop. */
            u128 zero;
            asm volatile("daddu %0,$0,$0" : "=r"(zero) : "r"(o) : "memory");
            Vec pos = (Vec)tr->data[3];
            /* matching device: load the transform before the origin pointer. */
            asm volatile("" : : "j"(pos) : "memory");
            Vec d = __builtin_mips5900_vsub(15, o->slots[9]->pos, pos, pos);
            /* matching device: clear the vertical component using a scalar zero. */
            v4si lo;
            __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(zero), "r"(d));
            v2di hi = __builtin_mips5900_pcpyud((v2di)d, (v2di)d);
            Vec dir = normalize((Vec)__builtin_mips5900_pcpyld(hi, (v2di)lo));
            Vec offset = __builtin_mips5900_vmulf(15, dir, 10.0f, dir);
            Vec dest = __builtin_mips5900_vadd(15, pos, offset, pos);
            o->position = dest;
            /* matching device: write the destination before passing the vector. */
            asm("" : "+j"(dest) : "m"(o->position));
            func_00191860(o, (u128)dest, (u128)dir, 10, 1);
            self->owner->done = 1;
        }
    }
    func_0044BE94(&f.list);
}
