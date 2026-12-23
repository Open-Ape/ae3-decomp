#include "game/entity/boss_bossBase.h"
#include "m2c_ee_packed.h"

/* Constructor of a boss character: base object, 12 effects, 46 emitters, state machine, model,
 * two shadows and a child object that carries its own model. */

typedef s128 Vec4;
struct Name { s128 lo, hi; };

static inline Vec4 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

struct Info;
struct boss_Dragon;
struct boss_UFO;
struct Data { u8 pad[0x48]; f32 time; };

/* matching device: names are passed by value or by reference here as each call copies them or not;
 * the matched definitions take pointers. */
extern "C" {
extern u8 boss_Dragon_vtable[], D_006A34F0[], D_006A3348[], D_006A31C0[], boss_UFO_vtable[];
extern Info D_00631268, D_00631418;
extern const Name D_0072DE00, D_0072DE20, D_006C2380, D_006C23A0, D_006C23C0, D_006C23E0;
extern const char D_006C2400[], D_006C2408[], D_006C2428[], D_006C2448[], D_006C2468[], D_006C2488[];
extern const char D_006C24A8[], D_006C2348[], D_006C24B8[], D_006C24C8[], D_006C24D0[], D_006C24D8[];
extern Data *D_00631638;
void boss_bossBase_construct_base(void *, const Name &, Vec4, s32) throw();
s32 func_00103E60(void *, const char *, const char *) throw();
void func_00105300(void *) throw();
void func_001081A8(void *, boss_Dragon *, void *) throw();
void func_0010A24C(void *, const char *, s32, f32) throw();
void func_0010A6C8(void *) throw();
void func_0010B234(void *) throw();
void func_0010C6E4(void *) throw();
void func_0010CD14(void *) throw();
void func_0010D3DC(void *) throw();
void func_0010D530(void *) throw();
void func_0010E4CC(void *, boss_UFO *, const Name &, Info *, s32) throw();
void func_0010E670(void *, boss_Dragon *, Vec4, Vec4, const Name &, Info *, s32) throw();
s32 func_0010F894(void *) throw();
s32 func_001C5D7C() throw();
void *func_00208F2C(const Name &) throw();
s32 func_00246F88(const char *, s32) throw();
void *func_00271764() throw();
void func_00275DD8(void *, const Name &) throw();
void func_00275E64(void *, const Name &) throw();
Name Octaword_fromText(const char *) throw();
s32 func_003713F8(void *, Name) throw();
void func_00371424(void *, Name, s32) throw();
void func_00441F40(void *) throw();
void func_004432CC(void *) throw();
Vec4 func_0044BD3C(f32, f32, f32, f32) throw();
void func_00487AB4(s32 *, const char *) throw();
void func_00487B4C(s32 *, const char *) throw();
void boss_bossBase_006A54E8_construct(void *, Name, boss_Dragon *) throw();
void func_00487D70(boss_Dragon *) throw();
}

struct Flags {
    /* The byte result is masked before it is inverted. */
    s32 Missing(Name n) throw() { return (func_003713F8(this, n) & 0xFF) ^ 1; }
    void Set(Name n, s32 v) throw() { func_00371424(this, n, v); }
};
static inline Flags *flags() { return (Flags *)func_00271764(); }

struct Model {
    u8 pad000[0xF2];
    bool shown;
    u8 padF3[0x21];
    f32 speed;
    u8 pad118[0xD8];
    Model(boss_Dragon *owner, Vec4 a, Vec4 b, const Name &n, Info *i, s32 d) throw() { func_0010E670(this, owner, a, b, n, i, d); }
    Model(boss_UFO *owner, const Name &n, Info *i, s32 d) throw() { func_0010E4CC(this, owner, n, i, d); }
};
struct Shadow {
    u8 bytes[0x1E0];
    Shadow(Name n, boss_Dragon *owner) throw() { boss_bossBase_006A54E8_construct(this, n, owner); }
};
struct boss_UFO : boss_bossBase {
    u8 pad124[0x130 - 0x124];
    u8 turn[0x40];

    boss_UFO();
    void init(Vec4 pos, const char *text) throw()
    {
        /* matching device: the unused slot keeps the looked-up name in the second stack slot. */
        Name spare;
        Name n = Octaword_fromText(text);
        boss_bossBase_construct_base(this, n, pos, 6);
        *(u8 **)this = boss_UFO_vtable;
        func_00441F40(turn);
    }
};
struct Bone { s32 id; Bone(const char *n) throw() { func_00487AB4(&id, n); } };
struct ChildBone { s32 id; ChildBone(const char *n) throw() { func_00487B4C(&id, n); } };

struct boss_Dragon : boss_bossBase {
    u8 *vt124, *vt128;
    u8 pad12C[4];
    f32 f130, f134;
    u8 pad138;
    bool f139;
    u8 pad13A[6];
    u8 track[0x60];
    Shadow *shadow0, *shadow1;
    s32 f1A8;
    boss_UFO *child;
    s32 f1B0;
    u8 pad1B4[0xC];
    u8 effects[12][0xE0];
    u8 emitters[46][0x80];
    u8 *groupVt;
    u8 pad2344[0x48];
    u8 *stateVt;
    f32 f2390, f2394, f2398;
    s32 f239C;
    bool f23A0;
    u8 pad23A1[0xF];
    u8 *motionVt;
    u8 pad23B4[0xC];
    Vec4 f23C0;
    s32 f23D0, f23D4;
    f32 f23D8, f23DC;
    s32 f23E0, f23E4, frames;
    u8 pad23EC[4];
    u8 queue[0x20];
    s32 bones[5];
    u8 pad2424[0xC];
    u8 f2430[0x290];
    void *f26C0;
    u8 f26C4[4];

    boss_Dragon();
};

extern "C" void boss_Dragon_construct(boss_Dragon *self, const Name &name)
{
    boss_bossBase_construct_base(self, name, vec4(0.0f, 0.0f, 0.0f, 0.0f), 6);
    *(u8 **)self = boss_Dragon_vtable;
    self->vt124 = boss_Dragon_vtable + 0x58;
    self->vt128 = boss_Dragon_vtable + 0x7C;
    func_00105300(self->track);
    func_0010D3DC(self->effects[0]);
    func_0010D3DC(self->effects[1]);
    func_0010D3DC(self->effects[2]);
    func_0010D3DC(self->effects[3]);
    func_0010D3DC(self->effects[4]);
    func_0010D3DC(self->effects[5]);
    func_0010D3DC(self->effects[6]);
    func_0010D3DC(self->effects[7]);
    func_0010D3DC(self->effects[8]);
    func_0010D3DC(self->effects[9]);
    func_0010D3DC(self->effects[10]);
    func_0010D3DC(self->effects[11]);
    func_0010D530(self->emitters[0]);
    func_0010D530(self->emitters[1]);
    func_0010D530(self->emitters[2]);
    func_0010D530(self->emitters[3]);
    func_0010D530(self->emitters[4]);
    func_0010D530(self->emitters[5]);
    func_0010D530(self->emitters[6]);
    func_0010D530(self->emitters[7]);
    func_0010D530(self->emitters[8]);
    func_0010D530(self->emitters[9]);
    func_0010D530(self->emitters[10]);
    func_0010D530(self->emitters[11]);
    func_0010D530(self->emitters[12]);
    func_0010D530(self->emitters[13]);
    func_0010D530(self->emitters[14]);
    func_0010D530(self->emitters[15]);
    func_0010D530(self->emitters[16]);
    func_0010D530(self->emitters[17]);
    func_0010D530(self->emitters[18]);
    func_0010D530(self->emitters[19]);
    func_0010D530(self->emitters[20]);
    func_0010D530(self->emitters[21]);
    func_0010D530(self->emitters[22]);
    func_0010D530(self->emitters[23]);
    func_0010D530(self->emitters[24]);
    func_0010D530(self->emitters[25]);
    func_0010D530(self->emitters[26]);
    func_0010D530(self->emitters[27]);
    func_0010D530(self->emitters[28]);
    func_0010D530(self->emitters[29]);
    func_0010D530(self->emitters[30]);
    func_0010D530(self->emitters[31]);
    func_0010D530(self->emitters[32]);
    func_0010D530(self->emitters[33]);
    func_0010D530(self->emitters[34]);
    func_0010D530(self->emitters[35]);
    func_0010D530(self->emitters[36]);
    func_0010D530(self->emitters[37]);
    func_0010D530(self->emitters[38]);
    func_0010D530(self->emitters[39]);
    func_0010D530(self->emitters[40]);
    func_0010D530(self->emitters[41]);
    func_0010D530(self->emitters[42]);
    func_0010D530(self->emitters[43]);
    func_0010D530(self->emitters[44]);
    func_0010D530(self->emitters[45]);
    func_0010C6E4(&self->groupVt);
    self->groupVt = D_006A34F0;
    self->f2390 = 0.0f;
    self->f2398 = 0.0f;
    self->f2394 = 0.0f;
    self->f23A0 = false;
    self->stateVt = D_006A3348;
    self->f239C = 0;
    self->f23C0 = 0;
    self->f23D0 = 0;
    self->f23D4 = 1;
    self->f23D8 = 1.0f;
    self->f23DC = 1.0f;
    self->f23E0 = 0;
    self->motionVt = D_006A31C0;
    self->f23E4 = 0;
    self->frames = 0;
    func_0010A6C8(self->queue);
    func_004432CC(self->f2430);
    self->f26C0 = func_00208F2C(Octaword_fromText(D_006C2400));
    func_0010B234(self->f26C4);
    self->bones[0] = func_00246F88(D_006C2408, func_001C5D7C());
    self->bones[1] = Bone(D_006C2428).id;
    self->bones[2] = ChildBone(D_006C2448).id;
    self->bones[3] = ChildBone(D_006C2468).id;
    self->bones[4] = ChildBone(D_006C2488).id;
    f32 time = D_00631638->time;
    /* matching device: the byte offset is formed apart so that the item address adds it to self. */
    s32 off = self->partCount * 4;
    *(void **)((u8 *)self + off + 0x9C) = &self->stateVt;
    self->partCount++;
    *(Vec4 *)&self->origin = vec4(0.0f, 0.0f, 270.0f, 0.0f);
    *(s32 *)&self->scenery = 0;
    self->model = new Model(self, *(Vec4 *)&self->origin, vec4(0.0f, 0.0f, 1.0f, 0.0f), D_0072DE20, &D_00631268, 0x1B);
    func_00275DD8(self->model, Octaword_fromText(D_006C24A8));
    func_00275E64(self->model, Octaword_fromText(D_006C2348));
    ((Model *)self->model)->speed = 0.2f;
    self->f139 = false;
    self->frames = func_0010F894(self->model);
    if (flags()->Missing(D_006C2380))
        self->f139 = true;
    self->f7B = false;
    flags()->Set(D_006C23A0, 1);
    self->f1A8 = 0;
    func_0010A24C(&self->stateVt, D_006C24B8, 0, time);
    self->shadow0 = new Shadow(D_006C23C0, self);
    self->shadow1 = new Shadow(D_006C23E0, self);
    boss_UFO *child = (boss_UFO *)operator new(sizeof(boss_UFO));
    child->init(func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f), D_006C24C8);
    child->model = new Model(child, D_0072DE00, &D_00631418, 0x1B);
    self->child = child;
    self->f130 = 0.0f;
    ((Model *)self->model)->shown = true;
    ((Model *)child->model)->shown = true;
    func_001081A8(&self->stateVt, self, &self->f94);
    func_0010CD14(self->emitters[0]);
    func_00487D70(self);
    self->f134 = 0.0f;
    self->f1B0 = func_00103E60(self, D_006C24D0, D_006C24D8);
}
