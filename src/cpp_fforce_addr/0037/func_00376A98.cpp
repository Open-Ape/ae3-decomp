/* matching device: -Os -G0 -fforce-addr. */
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si q[2];
    Name() { q[0] = (v4si)(__int128_t)0; q[1] = (v4si)(__int128_t)0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* matching device: reduce the packed lane comparison in place. */
static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    typedef short v8hi __attribute__((vector_size(16)));
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    s32 r;
    /* matching device: use the EE instruction sequence. */ __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Transform { u128 row[4]; };
struct Params {
    Name id, pos, key;
    u8 matches(const Name &n) {
        return Eq128(key.q[0], n.q[0]) && Eq128(key.q[1], n.q[1]);
    }
};
struct Model { u8 pad[0x30]; u8 visible; };
struct Entry {
    const char *id, *names[3];
    u8 threshold[3], pad;
    u16 start, count;
};
struct Self {
    void *vtable;
    u8 pad[0x5c];
    Transform tr;
    Model *models[3];
    bool active;
    u8 gap[7];
    void *sub;
    Self *owner;
};
struct Data {
    u8 pad[0x306];
    u8 flags[256];
    /* The index is added to the object address first and the member offset second (retail: n + data, then
       0x306 in the load); flags[n] gives data + n. */
    u8 test(int n) { u8 *d = (u8 *)this; d += n; return d[0x306]; }
};
extern "C" {
extern Data D_00649910;
extern void *D_00649D60;
extern Entry D_00699830[];
extern char D_006B5098[], D_006B50D0[];
extern char D_007185C8[], D_00718668[], D_00718678[], D_00718688[];
extern char D_00718698[], D_007186A8[], D_007186B8[], D_007186C8[], D_007186D8[];
void func_0020AE70(Self *, const char *, s32, Params *, s32);
void func_00441F40(Transform *);
void ***func_00281870();
s32 func_00281994(void ****);
s32 func_0027240C(void *, const Name &);
void func_002721C4(Transform *, s32);
/* matching device: load the transform directly into the caller's object. */
static inline Transform &load(Transform &tr, s32 id)
{
    func_002721C4(&tr, id);
    return tr;
}
Name func_0035AB88(const char *) throw();
Model *func_0027F8CC(s32, const Name &, const Transform &, s32);
s32 func_00376A50(Entry *);
int strcmp(const char *, const char *);

void func_00376A98(Self *self, Params *p)
{
    func_0020AE70(self, D_00718668, sizeof(Self), p, 5);
    self->vtable = D_006B5098;
    func_00441F40(&self->tr);
    self->sub = D_006B50D0;
    self->owner = self;
    s32 h = func_00281994((void ****)func_00281870());
    Transform tr;
    func_002721C4(&tr, func_0027240C(D_00649D60, p->pos));
    self->tr = tr;
    self->active = false;
    for (int i = 0; i < 3; ++i)
        self->models[i] = 0;
    Data *data = &D_00649910;
    for (unsigned j = 0; j < 15; ++j) {
        Entry *e = &D_00699830[j];
        if (p->matches(func_0035AB88(e->id))) {
            if (!e->count) {
                self->models[0] = func_0027F8CC(h, func_0035AB88(e->names[0]), self->tr, 0);
                return;
            }
            /* The first index is read once the count is known to be non-zero (retail has the load behind the
               loop's entry test), so the loop is written with its guard. */
            int total = 0;
            int i = 0;
            if (i < e->count) {
                int first = e->start;
                do {
                    if (data->test(i + first))
                        ++total;
                    ++i;
                } while (i < e->count);
            }
            for (int i = 0; i < 3; ++i) {
                if (e->names[i]) {
                    self->models[i] = func_0027F8CC(h, func_0035AB88(e->names[i]), self->tr, 0);
                    if (total < e->threshold[i])
                        self->models[i]->visible = 0;
                }
            }
            if (!strcmp(e->id, D_007185C8)) {
                int clear = 1;
                for (int i = 3; i < 11; ++i) {
                    if (func_00376A50(&D_00699830[i])) {
                        clear = 0;
                        break;
                    }
                }
                s32 id = func_0027240C(D_00649D60, func_0035AB88(clear ? D_00718678 : D_007186D8));
                if (id) {
                    const Name &name = func_0035AB88(D_00718688);
                    func_0027F8CC(h, name, load(tr, id), 0);
                }
                const char *model = D_00718698;
                if (data->flags[0x84])
                    model = D_007186A8;
                id = func_0027240C(D_00649D60, func_0035AB88(clear ? D_007186B8 : D_007186C8));
                if (id) {
                    const Name &name = func_0035AB88(model);
                    func_0027F8CC(h, name, load(tr, id), 0);
                }
            }
            break;
        }
    }
}
}
