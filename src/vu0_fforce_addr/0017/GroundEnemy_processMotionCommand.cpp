#include "common.h"
#include "name_compare.h"

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
typedef int Words __attribute__((vector_size(16)));

static inline s32 equalFirstHalf(s128 a, s128 b)
{
    s32 result;
    /* matching device: keep t6 free until the first comparison finishes. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(nameDifference(a, b)) : "t6");
    return result;
}

struct Name {
    s128 lo, hi;
    bool firstMatch(const Name &n) const
    {
        s32 low = equalFirstHalf(lo, n.lo);
        /* matching device: clear t6 in the branch delay slot. */
        register s32 match asm("t6") = 0;
        if (low) {
            /* matching device: the upper mask and the Boolean result use distinct registers. */
            asm("sltu %0,$0,%1" : "=&r"(match) : "r"(equalFirstHalf(hi, n.hi)));
        }
        /* matching device: retain the full result across the byte conversion. */
        s32 flag = (u8)match;
        asm("" : "+r"(flag) : "r"(match));
        return flag;
    }

    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return sameName(lo, n.lo) && sameName(hi, n.hi); }
};

/* matching device: the name copy may alias both the owner and text arguments. */
union NameBlock {
    Name value;
    void *owners[8];
    const char *strings[8];
};

struct Item {
    u8 pad[0xA0], field[0x30];
};

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
void Zenmai_initialize(Item *, void *, const char *, s32, void *);
void Zenmai_show(Item *, s32);
void Zenmai_setDirection(Item *, f32);
void Pulse_start(void *);
}

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic and -fforce-addr keeps the command field addresses separate. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: homogeneous unit vector. */
register Vec unit asm("vf0");
struct Matrix { Vec x, y, z; s128 pos; };
struct Model { u8 pad[64]; s128 pos, forward; };

struct Channel;
struct Slot { Channel *active; u8 data[8]; };
struct Table { u8 pad[52]; s32 (*attach)(Channel *, Slot *); };
struct Channel {
    Table *table;
    Model *model;
    f32 first, second;
    u8 pad[32];
};

struct Motion {
    u8 pad0[80], main[112], base[12];
    s32 active;
    u8 padD0[32], height[224], turn[144];
    Channel first, second, third;
    u8 pad2F0[84];
    Model *model;
    u8 pad348[12];
    f32 x, y, z;
    u8 pad360[64];
    s128 target;
    u8 pad3B0[140];
    void *state0;
    u8 gap440[12];
    void *state1;
    u8 gap450[12];
    void *state2;
    u8 gap460[28];
    void *state3;
    u8 gap480[28];
    void *state4;
    u8 gap4A0[12];
    void *state5;
    u8 gap4B0[36];
    Slot slot0, slot1, slot2;
    u8 gap4F8[24];
    Slot slot3;
    u8 gap51C[12];
    Slot slot4, slot5, slot6;
};

struct Track { u8 data[28]; };
struct Route { u8 data[96]; };
struct Toggle { u8 data[12]; };
struct Action { u8 data[9]; bool enabled; u8 tail[86]; };
struct Switch { u8 data[24]; };

/* Layout inferred from the indexed command groups and motion controls. */
struct Actor {
    void *table, *owner;
    u8 pad08[12];
    Model *model;
    u8 pad18[52];
    void *scene;
    u8 pad50[32];
    Motion *motion;
    u8 pad74[16];
    f32 height;
    u8 pad88[168];
    Name name;
    u8 pad150[24];
    void *param;
    u8 pad16C[52];
    s128 target;
    u8 pad1B0[68];
    f32 amount;
    u8 pad1F8[120];
    s32 effect, sound;
    u8 pad278[920];
    Item items[1];
    Track tracks[2];
    u8 pad718[8];
    Route routes[1];
    Toggle toggles[1];
    u8 pad78C[4];
    Action actions[3];
    Switch switches[1];
    u8 context[4];
};

extern "C" {
extern NameBlock D_006CECD0, D_006CED10, D_006CEDD0, D_006CEE10;
extern Name D_006CEA30, D_006CEA50, D_006CEA70, D_006CEA90, D_006CEAB0, D_006CEAD0, D_006CEAF0;
extern Name D_006CEB10, D_006CEB30, D_006CEB50, D_006CEB70, D_006CEB90, D_006CEBB0, D_006CEBD0, D_006CEBF0;
extern Name D_006CEC10, D_006CEC30, D_006CEC50, D_006CEC70, D_006CEC90, D_006CECB0, D_006CECF0;
extern Name D_006CED30, D_006CED50, D_006CED70, D_006CED90, D_006CEDB0, D_006CEDF0;

extern const char D_006CE928[], D_006CEE30[], D_006CEE38[], D_006CEE40[], D_006CEE48[], D_006CEE50[];
extern const char D_006CEE60[], D_006CEE68[], D_006CEE70[];
extern s8 D_00732180, D_00732190, D_00732198, D_0072C838;
extern void *D_007321A0, *D_007321A8, *D_007321B0, *D_0072CA38;
extern u8 GroundContinuation_EndMotionAfterRush_vtable[], GroundContinuation_BearclawAfterJump_vtable[], GroundContinuation_EndMotionAfterBearclawSpin_vtable[], enemy_ExplodingStoneListener_vtable[];
Matrix *Puppet_getMatrix(Model *);
s32 sound_playAt(Name *, s128, s32, s32, s32, s32, s32, f32);
s32 enemySound_playAt(s32 *, Name *, s128 *, f32);
s32 enemySound_clearHandle(s32 *);
s32 enemyEffect_playWithMatrix(s32 *, Name *, Matrix *, s32);
void EffectHandle_stop(s32 *, s32);
void enemy_Drill_initialize(Track *, Model *, const char *);
void enemy_Drill_show(Track *, s32, u8);
void enemy_Drill_setExpansionRate(Track *, f32);
void enemy_Drill_setRotationSpeed(Track *, f32);
void enemy_Scope_initialize(Route *, Model *, const char *);
void enemy_Scope_show(Route *, s32);
void enemy_Scope_setRotationSpeed(Route *, f32);
void enemy_Propel_initialize(Action *, Model *, const char *);
void enemy_Propel_show(Action *, s32);
void enemy_Propel_setRotationSpeed(Action *, f32);
s32 enemy_ActionMachine_dispatch(Slot *, s32);
void groundEnemy_prepareRush(void *, void *, Model *, f32, f32, f32);
void enemy_Attack_setArc(Channel *, f32, f32);
void groundEnemy_prepareSpin(void *, Model *, f32);
void groundEnemy_prepareLookAt(void *, Model *, const void *, f32);
void enemy_Flame_initialize(Switch *, Model *, const char *);
void enemy_Flame_setActive(Switch *, s32);
void GroundBehavior_jumpTo(Motion *, s128, s32, f32);
s128 NavWalker_limit(void *, s128);
s128 GroundBehavior_findGroundWithin(Motion *, const s128 *, f32);
s128 GroundBehavior_findGround(Motion *, const s128 *);
void enemy_Punch_initialize(Toggle *, Model *, const char *);
void enemy_Punch_show(Toggle *, s32);
s32 Puppet_isOnScreen(Model *, s32);
Matrix Puppet_markMatrixByName(Model *, Name *);
void Puppet_getNodeMatrixByName(Matrix *, Model *, Name *);
void *ThrownStone_create(Name *, const char *, s128, s128, void *);
s32 weapon_setListener(void *, void **);
void Missile_create(Name *, const char *, s128, s128, void *, void *);
void ReturnBullet_create(Name *, const char *, s128, s128, void *, void *);
void Bullet_create(Name *, const char *, s128, s128, void *);
void ShockWave_create(Name *, const char *, s128, void *);
}

static inline void attach(Channel &channel, Slot &slot)
{
    slot.active = &channel;
    channel.table->attach(&channel, &slot);
}

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: extract the rotated low word. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline s128 setY(s128 v, f32 y)
{
    Words xy;
    /* matching device: keep X and the upper pair intact. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)xy);
}

static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 result;
    /* matching device: move the squared length to the scalar FPU. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(d));
    return __builtin_sqrtf(result);
}

/* matching device: keep both projections inline at their effect calls. */
static inline __attribute__((always_inline)) s128 project(s128 target, s128 start, Vec forward)
{
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, (Vec)start, (Vec)target);
    f32 distance = length((Vec)setY((s128)delta, 0.0f));
    Vec offset = __builtin_mips5900_vmulf(15, forward, distance, forward);
    Vec end = __builtin_mips5900_vadd(15, (Vec)start, offset, offset);
    return setY((s128)end, getY(target) + 10.0f);
}

static inline s128 forwardAxis(const Matrix &m)
{
    Vec v, t, result;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    t = __builtin_mips5900_vmulbc(15, m.x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y, v, 2, t);
    result = __builtin_mips5900_vmaddbc(15, t, m.z, v, 4, result);
    return (s128)result;
}

/* Interprets motion commands for sounds, effects, attachments and actions, checking that the puppet is on screen
 * before spawning projectiles or shock waves. */
extern "C" void GroundEnemy_processMotionCommand(Actor *self, s32 count, const char **args)
{
    Name key;
    union { Name name; NameBlock block; };
    Name other;
    Matrix matrix;
    Vec difference;
    s128 facing, nearPoint, farPoint;
    Octaword_fromText(&key, args[0]);
    name = D_006CEA30;
    if (key.firstMatch(name)) {
        f32 scale = count >= 3 ? atoff(args[2]) : 1.0f;
        s128 pos = Puppet_getMatrix(self->model)->pos;
        Octaword_fromText(&other, args[1]);
        sound_playAt(&other, pos, 64, 64, 0, 0, 0, scale);
        return;
    }
    other = D_006CEA50;
    if (key == other) {
        f32 scale = count >= 3 ? atoff(args[2]) : 1.0f;
        s128 *pos = &Puppet_getMatrix(self->model)->pos;
        Octaword_fromText(&name, args[1]);
        enemySound_playAt(&self->sound, &name, pos, scale);
        return;
    }
    other = D_006CEA70;
    if (key == other) {
        Octaword_fromText(&name, args[1]);
        self->name = name;
        self->amount = count >= 3 ? atoff(args[2]) : 0.0f;
        return;
    }
    other = D_006CEA90;
    if (key == other) {
        enemySound_clearHandle(&self->sound);
        return;
    }
    other = D_006CEAB0;
    if (key == other) {
        Octaword_fromText(&name, args[1]);
        enemyEffect_playWithMatrix(&self->effect, &name, Puppet_getMatrix(self->model), args[2][0] == 'k' ? 3 : 1);
        return;
    }
    other = D_006CEAD0;
    if (key == other) {
        EffectHandle_stop(&self->effect, args[1][0] == 'k' ? 3 : 1);
        return;
    }
    other = D_006CEAF0;
    if (key == other) {
        s32 i = atoi(args[1]);
        if (!strcmp(args[2], D_006CEE30)) {
            Zenmai_initialize(&self->items[i], self->model, args[3], atoi(args[4]), self->context);
        } else if (!strcmp(args[2], D_006CEE38)) {
            Zenmai_show(&self->items[i], 1);
            Zenmai_setDirection(&self->items[i], atoff(args[3]));
            Pulse_start(self->items[i].field);
        }
        return;
    }
    other = D_006CEB10;
    if (key == other) {
        s32 i = atoi(args[1]);
        if (!strcmp(args[2], D_006CEE30)) {
            enemy_Drill_initialize(&self->tracks[i], self->model, args[3]);
        } else if (!strcmp(args[2], D_006CEE40)) {
            enemy_Drill_show(&self->tracks[i], 1, 0);
            enemy_Drill_setExpansionRate(&self->tracks[i], atoff(args[3]));
        } else if (!strcmp(args[2], D_006CEE38)) {
            enemy_Drill_show(&self->tracks[i], 1, 0);
            enemy_Drill_setRotationSpeed(&self->tracks[i], atoff(args[3]));
        } else if (!strcmp(args[2], D_006CEE48)) {
            enemy_Drill_show(&self->tracks[i], atoi(args[3]) != 0, 0);
        }
        return;
    }
    other = D_006CEB30;
    if (key == other) {
        s32 i = atoi(args[1]);
        if (!strcmp(args[2], D_006CEE30)) {
            enemy_Scope_initialize(&self->routes[i], self->model, args[3]);
        } else if (!strcmp(args[2], D_006CEE38)) {
            enemy_Scope_show(&self->routes[i], 1);
            enemy_Scope_setRotationSpeed(&self->routes[i], atoff(args[3]));
        }
        return;
    }
    other = D_006CEB50;
    if (key == other) {
        s32 i = atoi(args[1]);
        if (!strcmp(args[2], D_006CEE30)) {
            enemy_Propel_initialize(&self->actions[i], self->model, args[3]);
        } else if (!strcmp(args[2], D_006CEE38)) {
            enemy_Propel_show(&self->actions[i], 1);
            enemy_Propel_setRotationSpeed(&self->actions[i], atoff(args[3]));
        } else if (!strcmp(args[2], D_006CEE50)) {
            Action *a = &self->actions[i];
            a->enabled = atoi(args[3]) != 0;
        }
        return;
    }
    other = D_006CEB70;
    if (key == other) {
        if (!strcmp(args[1], D_006CEE60)) {
            enemy_ActionMachine_dispatch(&self->motion->slot1, 1);
            f32 y = atoff(args[3]);
            f32 x = atoff(args[2]);
            f32 z = atoff(args[4]);
            groundEnemy_prepareRush(self->motion->main, self->motion->base, self->model, x, y, z);
            Motion *m = self->motion;
            m->state0 = 0;
            enemy_ActionMachine_dispatch(&m->slot0, 3);
            if (y != 0.0f) {
                m = self->motion;
                m->state1 = 0;
                enemy_ActionMachine_dispatch(&m->slot1, 3);
            }
        } else if (!strcmp(args[1], D_006CEE68)) {
            Motion *m = self->motion;
            m->state0 = 0;
            enemy_ActionMachine_dispatch(&m->slot0, 1);
            m = self->motion;
            m->state1 = 0;
            enemy_ActionMachine_dispatch(&m->slot1, 1);
        }
        return;
    }
    other = D_006CEB90;
    if (key == other) {
        if (!D_00732180) {
            D_007321A0 = GroundContinuation_EndMotionAfterRush_vtable;
            D_00732180 = 1;
        }
        attach(self->motion->third, self->motion->slot6);
        self->motion->third.model = self->model;
        f32 value = atoff(args[1]);
        enemy_Attack_setArc(&self->motion->third, value, self->height - 10.0f);
        Motion *m = self->motion;
        m->state4 = &D_007321A0;
        enemy_ActionMachine_dispatch(&m->slot6, 3);
        return;
    }
    other = D_006CEBB0;
    if (key == other) {
        if (!strcmp(args[1], D_006CEE60)) {
            enemy_ActionMachine_dispatch(&self->motion->slot2, 1);
            groundEnemy_prepareSpin(self->motion->height, self->model, atoff(args[2]));
            Motion *m = self->motion;
            m->state2 = 0;
            enemy_ActionMachine_dispatch(&m->slot2, 3);
        } else if (!strcmp(args[1], D_006CEE68)) {
            Motion *m = self->motion;
            m->state2 = 0;
            enemy_ActionMachine_dispatch(&m->slot2, 1);
        }
        return;
    }
    other = D_006CEBD0;
    if (key == other) {
        if (!strcmp(args[1], D_006CEE60)) {
            enemy_ActionMachine_dispatch(&self->motion->slot3, 1);
            difference = __builtin_mips5900_vsub(15, (Vec)self->target, (Vec)self->model->pos, difference);
            groundEnemy_prepareLookAt(self->motion->turn, self->model, &difference, atoff(args[2]));
            Motion *m = self->motion;
            m->state3 = 0;
            enemy_ActionMachine_dispatch(&m->slot3, 3);
        } else if (!strcmp(args[1], D_006CEE68)) {
            enemy_ActionMachine_dispatch(&self->motion->slot3, 1);
            facing = self->model->forward;
            groundEnemy_prepareLookAt(self->motion->turn, self->model, &facing, atoff(args[2]));
            Motion *m = self->motion;
            m->state3 = 0;
            enemy_ActionMachine_dispatch(&m->slot3, 3);
        }
        return;
    }
    other = D_006CEBF0;
    if (key == other) {
        attach(self->motion->first, self->motion->slot4);
        Motion *m = self->motion;
        m->first.model = self->model;
        f32 a = atoff(args[1]);
        f32 b = atoff(args[2]);
        m->first.first = a;
        m->first.second = b;
        enemy_ActionMachine_dispatch(&self->motion->slot4, 3);
        return;
    }
    other = D_006CEC10;
    if (key == other) {
        attach(self->motion->second, self->motion->slot5);
        Motion *m = self->motion;
        m->second.model = self->model;
        f32 a = atoff(args[1]);
        f32 b = atoff(args[2]);
        m->second.first = a;
        m->second.second = b;
        enemy_ActionMachine_dispatch(&self->motion->slot5, 3);
        return;
    }
    other = D_006CEC30;
    if (key == other) {
        s32 i = atoi(args[1]);
        if (!strcmp(args[2], D_006CEE30)) {
            enemy_Flame_initialize(&self->switches[i], self->model, args[3]);
        } else if (!strcmp(args[2], D_006CEE48)) {
            enemy_Flame_setActive(&self->switches[i], atoi(args[3]) != 0);
        }
        return;
    }
    other = D_006CEC50;
    if (key == other) {
        if (!strcmp(args[1], D_006CE928)) {
            if (!D_00732190) {
                D_007321A8 = GroundContinuation_BearclawAfterJump_vtable;
                D_00732190 = 1;
            }
            nearPoint = self->model->pos;
            enemy_ActionMachine_dispatch(&self->motion->slot0, 1);
            Motion *cur = self->motion;
            cur->state1 = &D_007321A8;
            cur->state0 = 0;
            GroundBehavior_jumpTo(self->motion, nearPoint, 1, atoff(args[2]));
            self->motion->active = 1;
            nearPoint = NavWalker_limit(self->scene, self->target);
            nearPoint = GroundBehavior_findGroundWithin(self->motion, &nearPoint, 100.0f);
            Motion *m = self->motion;
            m->model = self->model;
            f32 x = atoff(args[3]);
            f32 z = atoff(args[4]);
            m->target = nearPoint;
            m->x = x;
            m->z = z;
            m->y = 32.0f;
        } else if (!strcmp(args[1], D_006CEE70)) {
            if (!D_00732198) {
                D_007321B0 = GroundContinuation_EndMotionAfterBearclawSpin_vtable;
                D_00732198 = 1;
            }
            Motion *cur = self->motion;
            cur->state0 = 0;
            enemy_ActionMachine_dispatch(&cur->slot0, 1);
            farPoint = NavWalker_limit(self->scene, self->target);
            farPoint = GroundBehavior_findGround(self->motion, &farPoint);
            Motion *m = self->motion;
            m->model = self->model;
            f32 x = atoff(args[2]);
            f32 z = atoff(args[3]);
            m->target = farPoint;
            m->x = x;
            m->z = z;
            m->y = 32.0f;
            Motion *next = self->motion;
            next->state5 = &D_007321B0;
            enemy_ActionMachine_dispatch(&next->slot6, 3);
        }
        return;
    }
    other = D_006CEC70;
    if (key == other) {
        s32 i = atoi(args[1]);
        if (!strcmp(args[2], D_006CEE30)) {
            enemy_Punch_initialize(&self->toggles[i], self->model, args[3]);
        } else if (!strcmp(args[2], D_006CEE48)) {
            enemy_Punch_show(&self->toggles[i], atoi(args[3]) != 0);
        }
        return;
    }
    other = D_006CEC90;
    if (key == other) {
        enemy_ActionMachine_dispatch(&self->motion->slot0, 3);
        enemy_ActionMachine_dispatch(&self->motion->slot1, 3);
        return;
    }
    if (!Puppet_isOnScreen(self->model, 0))
        return;
    other = D_006CECB0;
    if (key.firstMatch(other)) {
        Octaword_fromText(&name, args[2]);
        new (&matrix) Matrix(Puppet_markMatrixByName(self->model, &name));
        s128 end = project(self->target, matrix.pos, (Vec)self->model->forward);
        block = D_006CECD0;
        ThrownStone_create(&block.value, args[1], matrix.pos, end, self->owner);
        return;
    }
    other = D_006CECF0;
    if (key == other) {
        Octaword_fromText(&name, args[2]);
        new (&matrix) Matrix(Puppet_markMatrixByName(self->model, &name));
        s128 end = project(self->target, matrix.pos, (Vec)self->model->forward);
        block = D_006CED10;
        void *effect = ThrownStone_create(&block.value, args[1], matrix.pos, end, self->owner);
        if (!D_0072C838) {
            D_0072CA38 = enemy_ExplodingStoneListener_vtable;
            D_0072C838 = 1;
        }
        weapon_setListener(effect, &D_0072CA38);
        return;
    }
    other = D_006CED30;
    if (key == other) {
        Octaword_fromText(&name, args[2]);
        new (&matrix) Matrix(Puppet_markMatrixByName(self->model, &name));
        /* matching device: stage the direction and parameter around the name copy. */
        s128 forward;
        __builtin_memcpy(&forward, &self->model->forward, sizeof(forward));
        name = D_006CED50;
        void *param;
        __builtin_memcpy(&param, &self->param, sizeof(param));
        Missile_create(&name, args[1], matrix.pos, forward, param, self->owner);
        return;
    }
    other = D_006CED70;
    if (key == other) {
        Octaword_fromText(&name, args[2]);
        new (&matrix) Matrix(Puppet_markMatrixByName(self->model, &name));
        /* matching device: stage the direction and parameter around the name copy. */
        s128 forward;
        __builtin_memcpy(&forward, &self->model->forward, sizeof(forward));
        name = D_006CED90;
        void *param;
        __builtin_memcpy(&param, &self->param, sizeof(param));
        ReturnBullet_create(&name, args[1], matrix.pos, forward, self->owner, param);
        return;
    }
    other = D_006CEDB0;
    if (key == other) {
        Octaword_fromText(&name, args[2]);
        new (&matrix) Matrix(Puppet_markMatrixByName(self->model, &name));
        s128 dir = forwardAxis(*Puppet_getMatrix(self->model));
        block = D_006CEDD0;
        Bullet_create(&block.value, args[1], matrix.pos, dir, self->owner);
        return;
    }
    other = D_006CEDF0;
    if (key == other) {
        Octaword_fromText(&name, args[2]);
        Puppet_getNodeMatrixByName(&matrix, self->model, &name);
        /* matching device: load the model pointer before the effect name address. */
        Model *model;
        __builtin_memcpy(&model, &self->model, sizeof(model));
        s128 source = model->pos;
        s128 pos = setY(matrix.pos, getY(source));
        block = D_006CEE10;
        ShockWave_create(&block.value, args[1], pos, self->owner);
    }
}
