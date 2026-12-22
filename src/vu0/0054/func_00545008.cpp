#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Name { f32 v[8]; } __attribute__((aligned(16)));
struct Matrix { Vec x, y, z, pos; };
struct Message {
    Vec direction;
    s128 position;
    f32 strength;
    s128 key;
    s64 serial;
};
struct Obj;
struct VTable {
    u8 pad[12];
    s32 (*lookup)(Obj *, s128, Matrix *);
    u8 gap[8];
    s32 (*notify)(Obj *, Obj *, s32, Message *);
};
struct Entry { Obj *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };
struct Handle { u16 id, generation; };
struct Params {
    u8 pad[0x40];
    s128 key;
    u8 pad50[0x30];
    Name effect;
    u8 padA0[0xC0];
    Name blast;
    u8 pad180[0x24];
    f32 strength, range;
};
struct Obj {
    VTable *vt;
    u8 pad[0x5C];
    Vec position;
    u8 pad70[8];
    Params *params;
    u8 pad7C[4];
    f32 timer;
};
struct Candidate { Vec position; s32 priority; };

extern "C" {
extern const s128 D_006F9930;
extern s64 D_006A2F28;
extern Candidate D_00693E90;
void func_0028552C(List *, Vec, Obj *, s32, f32);
void func_0044BE94(List *);
void func_00441F40(Matrix *);
/* matching device: the point is a vector and the two flags are full words; the definition reads the same registers as a quadword and bytes. */
s32 func_0036252C(const Name *, Vec, s32, s32, s32, s32, s32, f32);
/* matching device: the two points are passed as vectors; the definition reads the same registers as integer quadwords. */
void *func_00165494(Handle *, Name *, Vec, s128, Vec);
/* matching device: the point is passed as a vector; the definition reads the same register as an integer quadword. */
void func_002BD410(Vec);
void func_0020AF68(Obj *);
void func_00545008(Obj *self);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }
static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}
static inline Vec normalized(Vec v)
{
    Vec d = products(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return scale(v, inv);
}
static inline Vec unitZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

void func_00545008(Obj *self)
{
    if (self->timer < 0.0f) {
        Handle handle;
        Name name;
        List nearby;
        Matrix m;
        s64 serial = D_006A2F28++;
        name = self->params->effect;
        /* matching device: pack the effect scale with a zero W lane. */
        s128 size = m2c_ee_vec4_bits(3.0f, 3.0f, 3.0f, 0.0f);
        /* matching device: the position is read as an integer quadword for this
         * call, which lets the load move above the copy of the effect name. */
        func_00165494(&handle, &name, (Vec)*(s128 *)&self->position, size, unitZ());
        func_0036252C(&self->params->blast, self->position, 64, 64, 0, 0, 0, 1.0f);
        func_002BD410(self->position);
        func_0028552C(&nearby, self->position, self, 4, self->params->range);
        for (s32 i = 0; i < nearby.count; ++i) {
            Obj *t = nearby.items[i].target;
            func_00441F40(&m);
            if (t != self) {
                t->vt->lookup(t, D_006F9930, &m);
                Message msg;
                Vec d = sub(m.pos, self->position);
                s32 part = nearby.items[i].part;
                f32 strength = self->params->strength;
                s128 key = self->params->key;
                Vec dir = normalized(d);
                VTable *vt = t->vt;
                msg.position = (s128)self->position;
                msg.strength = strength;
                msg.key = key;
                msg.direction = dir;
                msg.serial = serial;
                vt->notify(t, self, part, &msg);
            }
        }
        func_0020AF68(self);
        Vec blast = self->position;
        if (D_00693E90.priority < 9) {
            D_00693E90.position = blast;
            D_00693E90.priority = 9;
        }
        func_0044BE94(&nearby);
    }
}
