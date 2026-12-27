#include "game/entity/ConteLauncherEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU transform and the constant W vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec basis asm("vf0");

/* Inferred from the record queries, transform copies and animation calls. */
typedef simd::Octaword Name;
static inline bool operator==(const Name &a, const Name &b) { return sameName(a.lo, b.lo) && sameName(a.hi, b.hi); }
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
extern const char D_006EFA60[], ConteLauncherEntity_vtable[], ConteLauncherPart_vtable[], ConteEvent_vtable[], ConteCamera_vtable[];
extern s128 D_006EF990, D_006EF9A0, D_006EF9B0;
extern Name D_006EF9C0, D_006EF9E0, D_006EFA00;
extern Work::Move D_006EFA20, D_006EFA40;
void Entity_construct_base(ConteLauncherEntity *, const char *, s32, const Name *, s32);
void ConteScreen_construct(void *);
void Matrix_construct(Matrix *);
void boss_HitHistory_construct(void *);
s32 filmLauncher_countMarks(const s128 *);
s32 filmLauncher_collectMarks(const s128 *, ConteCommand **);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
f32 atoff(const char *);
ConteModel *filmLauncher_createMonkey(const Name *, s128 *, Vec *, s128 *);
s32 Puppet_setMotion(ConteModel *, const Name &, u8, u32, f32);
void Puppet_applyMotions(ConteModel *);
f32 Puppet_getMotionLength(ConteModel *, s32, s32);
s32 Puppet_replaceTexture(ConteModel *, const Work::Move *, const Work::Move *);
void *getMotionTable();
s32 MotionTable_find(void *, const Name *);
void Puppet_show(ConteModel *, s32);
void Camera_construct_base(Child *, const Name &);
void cameras_add(Child *);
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
    self->partMethods = ConteLauncherPart_vtable;
    self->partOwner = self;
    ConteScreen_construct(&self->scene);
    self->area.methods = ConteEvent_vtable;
    self->area.scene = &self->scene;
    self->area.wasRunning = 0;
    Matrix_construct((Matrix *)self->area.matrix);
    boss_HitHistory_construct(&self->hits);
    self->triggered = 0;
    self->commandCount = 0;
    self->commands = 0;
    self->cameraCommand = 0;
    self->cameraValue = 0.0f;
    self->modelCount = 0;
    self->models = 0;
    self->secondMotions = 0;
    self->enabled = 0;
    Matrix_construct((Matrix *)self->matrix);
    self->trigger = 0;
    w.type = D_006EF990;
    filmLauncher_countMarks(&w.type);
    ConteCommand **start = new ConteCommand *[1];
    w.query = D_006EF9A0;
    filmLauncher_collectMarks(&w.query, start);
    s128 q = start[0]->rotation;
    Matrix_construct(&w.b);
    w.a = *Matrix_fromQuaternion(&w.b, q);
    *(Matrix *)self->matrix = w.a;
    s128 p = start[0]->pos;
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p));
    self->matrix[3].quad = m2c_ee_pcpyld(zw, p);
    delete[] start;

    w.group = D_006EF9B0;
    self->commandCount = filmLauncher_countMarks(&w.group);
    self->commands = new ConteCommand *[self->commandCount];
    filmLauncher_collectMarks(&w.group, self->commands);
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
            Matrix_construct(&w.a);
            Rows *rows = (Rows *)Matrix_fromQuaternion(&w.a, rotation);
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
            ConteModel *actor = filmLauncher_createMonkey(&row->args[1], &w.pos, (Vec *)&w.dir, &w.scale);
            actor->flag = 0;
            self->models[n] = actor;
            if (Puppet_setMotion(actor, self->commands[i]->args[2], 1, 0, 0.0f))
                Puppet_applyMotions(actor);
            Puppet_getMotionLength(actor, 0, 0);
            w.second = D_006EFA20;
            w.first = D_006EFA40;
            Puppet_replaceTexture(self->models[n], &w.first, &w.second);
            self->models[n]->rate = 0.166666f;
            if (self->commands[i]->count >= 4) {
                Name *args = self->commands[i]->args;
                self->secondMotions[n] = MotionTable_find(getMotionTable(), &args[3]);
            } else {
                self->secondMotions[n] = -1;
            }
            Puppet_show(self->models[n], 0);
            ++n;
        }
    }
    Child *child = (Child *)::operator new(sizeof(Child));
    Camera_construct_base(child, name);
    child->vt = ConteCamera_vtable;
    child->pos = self->cameraCommand->pos;
    child->scale = self->cameraCommand->scale;
    child->rate = self->cameraValue;
    self->area.camera = child;
    cameras_add(child);
}
