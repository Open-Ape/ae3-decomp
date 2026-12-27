/*
 * The base class of the managers of the boss stages (boss::Manager): begins and ends what all bosses share, and reads the
 * debug buttons. The file was also the first one with inline functions of the lights of the scene; they stand at the end.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/manager.h"
#include "game/bosses/pad.h"
#include "m2c_ee_packed.h"

typedef f32 Floats __attribute__((vector_size(16)));

/* The hits of the debug buttons. */
struct DebugHit : Hit {
    void set(Floats towards, f32 strength, u64 number)
    {
        *(s128 *)&direction = (s128)towards;
        *(s128 *)&position = 0;
        power = strength;
        *(s128 *)&kind = 0;
        serial = number;
    }
};

/* Entity::onHit as a plain function. */
typedef s32 (*OnHit)(Entity *self, Entity *source, s32 shape, const Hit *hit);

/* What a search for objects near a point found. */
struct FoundObject {
    Entity *object;
    s32 shape;
};

struct FoundObjects {
    FoundObject *entries;
    s32 count, pad[2];
};

struct Scene_Light;

extern "C" {
extern s32 game_buildKind;                  /* not 0: the player has the second controller */
extern PadInputs pads_states;
extern u8 preference_boss_debug;                   /* the debug functions are switched on */
extern u8 preference_hideAll;                   /* not 0: they do nothing for the moment */
extern u64 D_006A2F28;                  /* the number of the next hit */
extern f32 D_00649918;                  /* the energy of the player: 20 for each biscuit */
extern u8 boss_monkeyPartHidden;
extern const void *Scene_Light_vtable[];        /* the table of virtual functions of Scene_Light */

void *_Znwj(u32);
void _ZdlPv(void *);
Entity *getPlayer();

/* the four tables that all bosses share */
void boss_loadTables();
void boss_forgetTables();
void boss_setEnemiesAllowed(s32 allowed);        /* whether the managers of the enemies may create enemies */
/* the list of all objects of the fight, for the debug menu */
void boss_debugTargets_create();
void boss_debugTargets_destroy();
void boss_debugMenu_close();
void boss_debugMenu_updateSpeed();
void boss_debugMenu_open();                   /* opens the debug menu of the bosses */
void *debugMenu_get();                  /* the debug menu */
s32 DebugMenu_isOpen(void *menu);          /* whether it is open */
/* the list boss_attachments */
void boss_Attachments_construct(void *self);
void boss_Attachments_destruct(void *self);
void boss_Attachments_update(void *self);
void boss_Attachments_preDraw(void *self);

void FoundObjects_constructInSphere(FoundObjects *out, s128 center, f32 radius, Entity *finder, s32 group);
void EntityHitList_destruct(FoundObjects *self); /* its destructor */

boss_Manager::boss_Manager(const simd::Octaword &name) : Entity("boss::Manager", 0x60, name, ENTITY_SYSTEM)
{
    boss_loadTables();
    boss_setEnemiesAllowed(1);
    boss_debugTargets_create();
    void *list = _Znwj(1);
    boss_Attachments_construct(list);
    effects = list;
}

boss_Manager::~boss_Manager() throw()
{
    void *list = effects;
    if (list) {
        boss_Attachments_destruct(list);
        _ZdlPv(list);
    }
    boss_forgetTables();
    boss_debugTargets_destroy();
    boss_debugMenu_close();
}

static inline s32 debugButtonsWork()
{
    s32 work = 0;
    if (preference_boss_debug)
        work = preference_hideAll == 0;
    return work;
}

/* A position without its height, as a direction of length 1. */
static inline Floats horizontalDirection(s128 position)
{
    /* matching device: insert a scalar zero into the second lane. */
    m2c_ee_v4si lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(position));
    m2c_ee_v2di hi = __builtin_mips5900_pcpyud((m2c_ee_v2di)position, (m2c_ee_v2di)position);
    Floats v = (Floats)__builtin_mips5900_pcpyld(hi, (m2c_ee_v2di)lo);
    /* matching device: vf0 supplies the reciprocal numerator. */
    register Floats unit asm("vf0");
    Floats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, d);
}

/* Hits one of the found objects, away from the middle of the stage. */
static inline void hitFound(FoundObjects &found, DebugHit &hit, boss_Manager *self, s32 i, f32 power)
{
    /* matching device: add the byte offset before the list base. */
    FoundObject *entry = (FoundObject *)(i * sizeof(FoundObject) + (u32)found.entries);
    Entity *target = entry->object;
    Floats direction = horizontalDirection(*(s128 *)&target->position);
    s32 shape = entry->shape;
    hit.set(direction, power, D_006A2F28++);
    target->onHit(self, shape, &hit);
}

/*
 * Updates the list of effects and reads the debug buttons:
 *   R1 + SQUARE    hits everything within 3000 of the middle, except the player, with a power of 1000
 *   R1 + TRIANGLE  leaves the player an energy of 10 and hits them with a power of 1000
 *   R1 + CROSS     as R1 + SQUARE with a power of 10 (not in the Japanese version)
 *   one of the four buttons on the right alone: what the manager of this boss does with it
 *   L3             opens the debug menu of the bosses
 */
void boss_Manager::update()
{
    PadInput player;
    PadInput second;
    FoundObjects found;
    DebugHit hit;

    boss_Attachments_update(effects);
    if (game_buildKind) {
        PadInputs *input = &pads_states;
        player = input->second;
        second = input->second;
    } else {
        PadInputs *input = &pads_states;
        player = input->first;
        second = input->second;
    }

    if (debugButtonsWork() == 1) {
        if (player.held & PAD_R1) {
            if (player.pressed & PAD_SQUARE) {
                FoundObjects_constructInSphere(&found, m2c_ee_vec4_bits(0, 0, 0, 0), 3000.0f, this, 4);
                for (s32 i = 0; i < found.count; ++i) {
                    Entity *object = found.entries[i].object;
                    if (object != getPlayer())
                        hitFound(found, hit, this, i, 1000.0f);
                }
                EntityHitList_destruct(&found);
            }
            if (player.pressed & PAD_TRIANGLE) {
                D_00649918 = 10.0f;
                Entity *target = getPlayer();
                u64 serial = D_006A2F28++;
                f32 one = 1.0f;
                /* matching device: keep the zero lane in t6 through both packs. */
                register f32 zero asm("t6") = 0.0f;
                s128 xy = m2c_ee_ppacw_bits(zero, zero);
                s128 zw = m2c_ee_ppacw_bits(zero, one);
                Floats forward = (Floats)m2c_ee_ppacw(zw, xy);
                /* matching device: reuse t6 for the table of virtual functions after packing. */
                register const OnHit *functions asm("t6") = *(const OnHit **)target;
                hit.set(forward, 1000.0f, serial);
                functions[6](target, this, 0, &hit);
            }
#ifndef VERSION_SCPS_15096
            if (player.pressed & PAD_CROSS) {
                FoundObjects_constructInSphere(&found, m2c_ee_vec4_bits(0, 0, 0, 0), 3000.0f, this, 4);
                for (s32 i = 0; i < found.count; ++i) {
                    Entity *object = found.entries[i].object;
                    if (object != getPlayer())
                        hitFound(found, hit, this, i, 10.0f);
                }
                EntityHitList_destruct(&found);
            }
#endif
        } else {
            if (player.pressed & PAD_CIRCLE)
                onDebugCircle();
            if (player.pressed & PAD_TRIANGLE)
                onDebugTriangle();
            if (player.pressed & PAD_CROSS)
                onDebugCross();
            if (player.pressed & PAD_SQUARE)
                onDebugSquare();
        }
    }

    if ((player.held & PAD_L3) || (second.held & PAD_L3)) {
        if (!DebugMenu_isOpen(debugMenu_get()) && debugButtonsWork() == 1)
            boss_debugMenu_open();
    }
}

void boss_Manager::preDraw()
{
    boss_Attachments_preDraw(effects);
    boss_debugMenu_updateSpeed();
}

void boss_hideMonkeyPart()
{
    boss_monkeyPartHidden = true;
}

void boss_showMonkeyPart()
{
    boss_monkeyPartHidden = false;
}

u8 boss_isMonkeyPartHidden()
{
    return boss_monkeyPartHidden;
}

/* What a manager does with a debug button; most do nothing. */
void boss_Manager::onDebugCircle()
{
}

void boss_Manager::onDebugCross()
{
}

void boss_Manager::onDebugSquare()
{
}

void boss_Manager::onDebugTriangle()
{
}

/* The lights of the scene. A light without a direction or a position (Scene_Ambient has neither) ignores the setters. */
void Scene_Light_virtual_08(Scene_Light *, u128)
{
}

u128 Scene_Light_virtual_0C(Scene_Light *)
{
    return 0;
}

void Scene_Light_setDirection(Scene_Light *, u128)
{
}

u128 Scene_Light_getDirection(Scene_Light *)
{
    return 0;
}

void Scene_Light_setPosition(Scene_Light *, u128)
{
}

u128 Scene_Light_getPosition(Scene_Light *)
{
    return 0;
}

/* Sets a value by its name; only the spot light has such values. */
void Scene_Light_setParameter(Scene_Light *, const char *, u128)
{
}

u128 Scene_Light_getParameter(Scene_Light *, const char *)
{
    return 0;
}

struct Scene_DirLight {
    const void **vtable;
    u8 pad04[0x50 - 0x04];
    u128 direction;         /* 0x50 */
};

void Scene_DirLight_destruct(Scene_DirLight *self)
{
    self->vtable = Scene_Light_vtable;
}

void Scene_DirLight_delete(Scene_DirLight *self)
{
    self->vtable = Scene_Light_vtable;
    _ZdlPv(self);
}

void Scene_DirLight_setDirection(Scene_DirLight *self, u128 direction)
{
    self->direction = direction;
}

u128 Scene_DirLight_getDirection(Scene_DirLight *self)
{
    return self->direction;
}

/* The kinds of lights: 1 ambient, 2 directional, 3 point, 5 spot. */
s32 Scene_DirLight_getKind(Scene_DirLight *)
{
    return 2;
}

struct Scene_Ambient {
    const void **vtable;
};

void Scene_Ambient_destruct(Scene_Ambient *self)
{
    self->vtable = Scene_Light_vtable;
}

void Scene_Ambient_delete(Scene_Ambient *self)
{
    self->vtable = Scene_Light_vtable;
    _ZdlPv(self);
}

s32 Scene_Ambient_getKind(Scene_Ambient *)
{
    return 1;
}

}
