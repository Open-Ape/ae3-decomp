/* matching device: -fforce-addr keeps the offset of a light in a register across the calls. */
#include "game/entity/boss_bossBase.h"
#include "m2c_ee_packed.h"

struct Name { s128 part[2]; };
struct Matrix { s128 row[4]; };

/* One light: its value or color, the node it follows and that node's two vectors. */
struct Light {
    s32 value, field4, node, fieldC;
    s128 first, second;
};

/* The names of the nine nodes that carry a light. */
struct Nodes { const char *name[9]; };

extern "C" {
void func_0046C270(Light *);
extern u8 boss_LightCtrl_vtable[];
extern const Nodes D_006BE100;
extern const char D_006BD448[], D_006BE128[];
void Octaword_fromText(Name *, const char *) throw();
void boss_bossBase_construct_base(void *, const Name *, s128, s32);
void *func_00281870();
void *func_0028197C(void *, const Name *);
void func_0027D5CC(void *, Matrix *);
s32 func_0027CDF8(void *, const Name *);
s128 func_0027CF9C(void *, s32);
s128 func_0027CFE4(void *, s32);
}

struct boss_LightCtrl : boss_bossBase {
    u8 pad124[0x130 - 0x124];
    Light lights[16];
    f32 size, offset, count;

    boss_LightCtrl();
};

static inline void initMover(boss_LightCtrl *self, const char *text, s128 position)
{
    Name name;
    Octaword_fromText(&name, text);
    boss_bossBase_construct_base(self, &name, position, 6);
}

static inline void initLights(Light *light)
{
    for (s32 left = 15; left != -1; --left)
        func_0046C270(light++);
}

extern "C" void boss_LightCtrl_construct(boss_LightCtrl *self)
{
    initMover(self, D_006BE128, m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f));
    *(void **)self = boss_LightCtrl_vtable;
    initLights(self->lights);
    Nodes nodes = D_006BE100;
    void *owner = func_00281870();
    Name name;
    Octaword_fromText(&name, D_006BD448);
    void *model = func_0028197C(owner, &name);
    self->count = 9.0f;
    Matrix unused;
    func_0027D5CC(model, &unused);
    for (s32 i = 0; i < self->count; ++i) {
        Octaword_fromText(&name, nodes.name[i]);
        self->lights[i].node = func_0027CDF8(model, &name);
        self->lights[i].first = func_0027CF9C(model, self->lights[i].node);
        self->lights[i].second = func_0027CFE4(model, self->lights[i].node);
    }
    self->lights[0].value = 0;
    self->lights[1].value = 1;
    self->lights[2].value = 0;
    self->lights[3].value = 1;
    self->lights[4].value = 0;
    self->lights[5].value = 1;
    self->lights[6].value = 0;
    self->lights[7].value = 1;
    self->lights[8].value = 0;
    self->lights[9].value = 0;
    self->lights[10].value = 0;
    self->lights[11].value = 0x02C63E21;
    self->lights[12].value = 0xFFE86E14;
    self->lights[13].value = 0x00455FF1;
    self->lights[14].value = 0x0CDCDCDC;
    self->lights[15].value = -1;
    self->size = 1.0f;
    self->offset = 0.0f;
}
