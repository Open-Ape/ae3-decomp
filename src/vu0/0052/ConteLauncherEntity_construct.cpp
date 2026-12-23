#include "game/entity/ConteLauncherEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU transform and the constant W vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec basis asm("vf0");

/* matching device: test all four packed word comparisons at once. */
static inline s32 equal(s128 a, s128 b)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

/* Inferred from the record queries, transform copies and animation calls. */
typedef simd::Octaword Name;
static inline bool operator==(const Name &a, const Name &b) { return equal(a.lo, b.lo) && equal(a.hi, b.hi); }
struct Matrix { s128 x, y, z, w; };
struct Rows { Vec x, y, z, w; };
struct ConteCommand {
    u8 pad[0x20];
    s128 pos, rotation, scale;
    s32 pad50, count, pad58;
    Name *args;
};
struct ConteModel {
    u8 pad[0x114];
    f32 rate;
    u8 pad118[9];
    bool flag;
};
struct Child {
    const char *vt;
    u8 pad[0x2C];
    s128 pos, scale;
    u8 pad50[0x30];
    f32 rate;
    u8 pad84[0x1C];
};
static inline bool countAsActor(ConteCommand **records, s32 i, const Name &name, Name *args) {
    /* matching device: keep the count pass flag in t1 across the packed comparison. */
    register bool ok asm("t1") = false;
    if (args[0] == name) {
        /* matching device: reload the slot after comparing the name. */
        s32 count = ((ConteCommand *volatile *)records)[i]->count;
        if (count >= 3)
            ok = true;
    }
    /* matching device: widen the flag into the branch register. */
    register s32 result asm("t7") = ok;
    return result;
}

static inline bool matchesActor(ConteCommand **records, s32 i, const Name &name) {
    /* matching device: the creation pass uses t0 while t1 holds the table. */
    register bool ok asm("t0") = false;
    if (records[i]->args[0] == name) {
        /* matching device: reload the slot after comparing the name. */
        s32 count = ((ConteCommand *volatile *)records)[i]->count;
        if (count >= 3)
            ok = true;
    }
    /* matching device: widen the flag into the branch register. */
    register s32 result asm("t7") = ok;
    return result;
}
struct Work {
    Matrix a, b;
    Name key;
    struct Move { Vec lo, hi; } second, first;
    s128 type, query, group, scale, pos;
    s128 dir;
};

extern "C" {
extern const char D_006EFA60[], ConteLauncherEntity_vtable[], D_006AFBB0[], D_006AFBE8[], D_006AFBC0[];
extern s128 D_006EF990, D_006EF9A0, D_006EF9B0;
extern Name D_006EF9C0, D_006EF9E0, D_006EFA00;
extern Work::Move D_006EFA20, D_006EFA40;
void Entity_construct_base(ConteLauncherEntity *, const char *, s32, const Name *, s32);
void func_005264FC(void *);
void func_00441F40(Matrix *);
void func_004432CC(void *);
s32 func_00291E68(const s128 *);
s32 func_00291EC8(const s128 *, ConteCommand **);
Matrix *func_00359E74(Matrix *, s128);
f32 atoff(const char *);
ConteModel *func_00291F2C(const Name *, s128 *, Vec *, s128 *);
s32 func_00276B68(ConteModel *, const Name &, u8, u32, f32);
void func_002767F4(ConteModel *);
f32 func_002773D4(ConteModel *, s32, s32);
s32 func_00277138(ConteModel *, const Work::Move *, const Work::Move *);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void func_0027651C(ConteModel *, s32);
void func_0020B498(Child *, const Name &);
void func_0020B8F0(Child *);
}

static inline Vec forward(Vec rx, Vec ry, Vec rz, Vec rw)
{
    /* matching device: the first mask writes XYW and the next writes Z before any lane is used. */
    Vec v;
    v = __builtin_mips5900_vsub(11, basis, basis, v);
    v = __builtin_mips5900_vaddbc(4, basis, basis, 8, v);
    Vec acc = __builtin_mips5900_vmulbc(15, rx, v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, ry, v, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, rz, v, 4, acc);
    return __builtin_mips5900_vmaddbc(15, acc, rw, v, 8, acc);
}

extern "C" void ConteLauncherEntity_construct(ConteLauncherEntity *self, const Name &name)
{
    Work w;
    Entity_construct_base(self, D_006EFA60, sizeof(ConteLauncherEntity), &name, 1);
    *(const void **)self = ConteLauncherEntity_vtable;
    self->partMethods = D_006AFBB0;
    self->partOwner = self;
    func_005264FC(&self->scene);
    self->area.methods = D_006AFBE8;
    self->area.scene = &self->scene;
    self->area.wasRunning = 0;
    func_00441F40((Matrix *)self->area.matrix);
    func_004432CC(&self->hits);
    self->triggered = 0;
    self->commandCount = 0;
    self->commands = 0;
    self->cameraCommand = 0;
    self->cameraValue = 0.0f;
    self->modelCount = 0;
    self->models = 0;
    self->secondMotions = 0;
    self->enabled = 0;
    func_00441F40((Matrix *)self->matrix);
    self->trigger = 0;
    w.type = D_006EF990;
    func_00291E68(&w.type);
    ConteCommand **start = new ConteCommand *[1];
    w.query = D_006EF9A0;
    func_00291EC8(&w.query, start);
    s128 q = start[0]->rotation;
    func_00441F40(&w.b);
    w.a = *func_00359E74(&w.b, q);
    *(Matrix *)self->matrix = w.a;
    s128 p = start[0]->pos;
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p));
    *(s128 *)&self->matrix[3] = m2c_ee_pcpyld(zw, p);
    delete[] start;

    w.group = D_006EF9B0;
    self->commandCount = func_00291E68(&w.group);
    self->commands = new ConteCommand *[self->commandCount];
    func_00291EC8(&w.group, self->commands);
    for (s32 i = 0; i < self->commandCount; ++i) {
        if (self->commands[i]->count == 0)
            continue;
        w.key = D_006EF9C0;
        if (self->commands[i]->args[0] == w.key) {
            /* matching device: keep the root assignment and its subsequent read separate. */
            self->cameraCommand = ((ConteCommand *volatile *)self->commands)[i];
            ConteCommand *root = self->commands[i];
            f32 *rate = &self->cameraValue;
            f32 value = root->count >= 2 ? atoff((const char *)&root->args[1]) : 0.0f;
            *rate = value;
        }
        /* matching device: reload the table in t4 and copy the key after reading args. */
        register ConteCommand **list asm("t4") = self->commands;
        Name *args = list[i]->args;
        __builtin_memcpy(&w.key, &D_006EF9E0, sizeof(Name));
        if (countAsActor(list, i, w.key, args))
            ++self->modelCount;
    }

    self->models = new ConteModel *[self->modelCount];
    self->secondMotions = new s32[self->modelCount];
    s32 n = 0;
    for (s32 i = 0; i < self->commandCount; ++i) {
        if (self->commands[i]->count == 0)
            continue;
        w.key = D_006EFA00;
        if (matchesActor(self->commands, i, w.key)) {
            /* matching device: read the slot again to get the rotation for this actor. */
            s128 rotation = ((ConteCommand *volatile *)self->commands)[i]->rotation;
            func_00441F40(&w.a);
            Rows *rows = (Rows *)func_00359E74(&w.a, rotation);
            /* matching device: use vector loads and retain the packed matrix copy. */
            Vec rx = rows->x;
            w.b.x = (s128)rx;
            Vec ry = rows->y;
            w.b.y = (s128)ry;
            Vec rz = rows->z;
            w.b.z = (s128)rz;
            Vec rw = rows->w;
            w.b.w = (s128)rw;
            ConteCommand *row = self->commands[i];
            Vec dir = forward(rx, ry, rz, rw);
            w.dir = (s128)dir;
            w.scale = row->scale;
            w.pos = row->pos;
            ConteModel *actor = func_00291F2C(&row->args[1], &w.pos, (Vec *)&w.dir, &w.scale);
            actor->flag = 0;
            self->models[n] = actor;
            if (func_00276B68(actor, self->commands[i]->args[2], 1, 0, 0.0f))
                func_002767F4(actor);
            func_002773D4(actor, 0, 0);
            w.second = D_006EFA20;
            w.first = D_006EFA40;
            func_00277138(self->models[n], &w.first, &w.second);
            self->models[n]->rate = 0.166666f;
            if (self->commands[i]->count >= 4) {
                Name *args = self->commands[i]->args;
                self->secondMotions[n] = func_0025F14C(func_0025F0CC(), &args[3]);
            } else {
                self->secondMotions[n] = -1;
            }
            func_0027651C(self->models[n], 0);
            ++n;
        }
    }
    Child *child = (Child *)::operator new(sizeof(Child));
    func_0020B498(child, name);
    child->vt = D_006AFBC0;
    child->pos = self->cameraCommand->pos;
    child->scale = self->cameraCommand->scale;
    child->rate = self->cameraValue;
    self->area.camera = child;
    func_0020B8F0(child);
}
