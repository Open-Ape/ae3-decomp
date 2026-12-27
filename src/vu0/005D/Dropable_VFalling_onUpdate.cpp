#include "common.h"
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Name { s128 a, b; };
struct Matrix { v4sf c[4]; };
/* Roles inferred from the two transforms and the position update. */
struct Actor {
    u8 pad[0x30];
    s128 pos;
    u8 pad40[0x180];
    Matrix parent;
    v4sf pos200;
    u8 pad210[0x140];
    v4sf rot;
};
struct Dropable_VFalling {
    u8 pad[0x10];
    f32 scale;
    Actor *actor;
    u8 pad18[0x28];
    v4sf velocity;
    u8 ready;
    u8 pad51[0xF];
    v4sf position, previous;
    s32 counter;
    f32 time;
};
extern "C" {
extern f32 game_pictureTime;
extern u8 VIdleState_vtable[];
extern const char D_00717FD0[], D_00718008[], D_00718118[], D_00718120[];
Matrix *EntityTransform_makeMatrix(void *);
void Matrix_construct(void *);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void luaParam_setNamespace(const char *);
Name luaParam_getName(const char *, const char *);
Name Octaword_fromText(const char *);
s32 sound_playAt(const Name &, s128, s32, s32, u8, s32, u8, f32);
void *_Znwj(u32);
void EntityState_construct_base(void *, const Name &);
void EntityState_changeTo(Dropable_VFalling *, void *);
void Entity_kill(Actor *);
}
static inline s128 pack(f32 a, f32 b)
{
    s128 xy;
    /* matching device: pair the float lanes without converting them */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(b), "r"(a));
    return xy;
}
static inline s128 point(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = pack(x, y);
    s128 zw = pack(z, w);
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}
static inline v4sf transform(const Matrix &m, s128 v)
{
    v4sf u = (v4sf)v;
    v4sf acc = u;
    acc = __builtin_mips5900_vmulbc(15, m.c[0], u, 1, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.c[1], u, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.c[2], u, 4, acc);
    return __builtin_mips5900_vmaddbc(15, acc, m.c[3], (v4sf)v, 8, acc);
}
/* Lets the object fall faster and faster; when the fall is finished, plays the breaking sound and removes the object. */
extern "C" void Dropable_VFalling_onUpdate(Dropable_VFalling *self)
{
    Matrix first, temp, second;
    f32 one = 1.0f;
    Actor *actor = self->actor;
    self->counter++;
    self->time += game_pictureTime;
    Matrix *parent = &actor->parent;
    Matrix *offset = EntityTransform_makeMatrix(&actor->pos200);
    Matrix_construct(&temp);
    Matrix_multiply(&temp, parent, offset);
    Matrix *rot = EntityTransform_makeMatrix(&self->actor->rot);
    Matrix_construct(&first);
    Matrix_multiply(&first, &temp, rot);
    s128 origin = point(0, 0, 0, one);
    self->previous = transform(first, origin);
    Actor *next = self->actor;
    s128 delta = point(0, self->scale * -0.05f, 0, one);
    next->pos200 = __builtin_mips5900_vadd(15, next->pos200, self->velocity, next->pos200);
    self->velocity = __builtin_mips5900_vadd(15, self->velocity, (v4sf)delta, self->velocity);
    Matrix *base = &next->parent;
    Matrix *translation = EntityTransform_makeMatrix(&next->pos200);
    Matrix_construct(&second);
    Matrix_multiply(&second, base, translation);
    Matrix *rotation = EntityTransform_makeMatrix(&self->actor->rot);
    Matrix_construct(&temp);
    Matrix_multiply(&temp, &second, rotation);
    self->position = transform(temp, origin);
    if (self->ready) {
        luaParam_setNamespace(D_00717FD0);
        s128 pos = self->actor->pos;
        sound_playAt(luaParam_getName(D_00718118, D_00718008), pos, 64, 64, 0, 0, 0, one);
        Entity_kill(self->actor);
        void **action = (void **)_Znwj(0x40);
        EntityState_construct_base(action, Octaword_fromText(D_00718120));
        *action = VIdleState_vtable;
        EntityState_changeTo(self, action);
    }
}
