/*
 * The pink boss with its stage and its weapons. The header explains the classes and the states.
 *
 * The song decides the course of the fight (boss_Pink::songTime): the boss dances until second 88, transforms at second 96
 * and attacks until second 140. After a last electric attack it throws the player off the stage when the song reaches
 * second 150, and the fight begins again with the first half.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/pink_local.h"

/* A light of the scene, as the scene copies it into its lists (Scene::Ambient and Scene::DirLight). */
struct SceneLight {
    const void *table;
    Octaword name;
    u128 color;
    bool disabled;
    s32 mask;               /* which models it lights */
    SceneLight(const Octaword &name, u128 color) : name(name), color(color), disabled(false), mask(15) {}
};

struct Scene;

extern "C" {
extern const void *Scene_Ambient_vtable[], *Scene_DirLight_vtable[];
f32 boss_getGeneralFloat(s32 row, s32 column);             /* a number of the table of the light colors of the bosses */
Scene *SceneManager_getFirst(void *scenes);                 /* the present scene */
void Scene_buildLightTree(Scene *);
s32 Scene_addDirLight(Scene *, const SceneLight &);     /* adds a directional light */
s32 Scene_addAmbient(Scene *, const SceneLight &);     /* adds an ambient light */
}

struct AmbientLight : SceneLight {
    AmbientLight(const Octaword &name, u128 color) : SceneLight(name, color) { table = Scene_Ambient_vtable; }
};

struct DirectionalLight : SceneLight {
    u128 direction;
    DirectionalLight(const Octaword &name, u128 color, u128 direction) : SceneLight(name, color)
    {
        table = Scene_DirLight_vtable;
        this->direction = direction;
    }
};

static inline u128 bossLightColor(s32 row)
{
    f32 red = boss_getGeneralFloat(row, 0);
    f32 green = boss_getGeneralFloat(row, 1);
    f32 blue = boss_getGeneralFloat(row, 2);
    f32 alpha = boss_getGeneralFloat(row, 3);
    return vector(red, green, blue, alpha);
}

extern "C" {

/* Adds the lights that shine only on the boss (mask 16): two ambient and two directional ones, one pair for the bright
 * stage and one for the dark one. boss_LightCtrl changes them later by their names. */
void boss_ManagerPink_createLights()
{
    u128 brightAmbient = bossLightColor(0);
    u128 brightDirect = bossLightColor(1);
    u128 darkAmbient = bossLightColor(2);
    u128 darkDirect = bossLightColor(3);
    Scene *scene = SceneManager_getFirst(getSceneManager());

    AmbientLight ambient0(Octaword_fromText("amb0"), brightAmbient);
    AmbientLight ambient1(Octaword_fromText("amb1"), darkAmbient);
    ambient0.mask = 16;
    ambient1.mask = 16;
    Scene_addAmbient(scene, ambient0);
    Scene_addAmbient(scene, ambient1);

    u128 forward = vector(0.0f, 0.0f, 1.0f, 0.0f);
    DirectionalLight direct0(Octaword_fromText("dir0"), brightDirect, forward);
    DirectionalLight direct1(Octaword_fromText("dir1"), darkDirect, forward);
    direct0.mask = 16;
    direct1.mask = 16;
    Scene_addDirLight(scene, direct0);
    Scene_addDirLight(scene, direct1);
    Scene_buildLightTree(scene);
}

/* The create function of the stage: boss_createManager calls it for the boss name pink. */
boss_ManagerPink *boss_ManagerPink_create(void *parent)
{
    boss_ManagerPink *self = (boss_ManagerPink *)_Znwj(sizeof(boss_ManagerPink));
    boss_ManagerPink_construct(self, parent);
    return self;
}

}

/* One line of the motion tables. matching device: macros, because inline functions compute the address of each line first. */
#define MOTION(line, itsName, itsResource, itsNext, itLoops)\
    line.name = itsName;                                    \
    line.resource = itsResource;                            \
    line.next = itsNext;                                    \
    line.loops = itLoops
/* begins again when it is over */
#define LOOP(line, name, resource) MOTION(line, name, resource, 0, true)
/* stays at its last frame */
#define ONCE(line, name, resource) MOTION(line, name, resource, 0, false)
/* goes over into another motion */
#define THEN(line, name, resource, next) MOTION(line, name, resource, next, !next)

extern "C" {

/* Fills the static objects of this file: two places and the motions of the boss and of the curtain. bos_pnk1_ are the
 * motions of the first half, bos_pnk2_ those of the second. */
void boss_pink_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        boss_Motion *boss = boss_Pink_motions;
        boss_Motion *curtain = boss_Curtain_motions;
        boss_Pink_throwPlace = vector(0.0f, 13.0f, -250.0f, 1.0f);
        boss_Pink_startPlace = boss_Pink_throwPlace;
        LOOP(boss[0], "WAIT", "bos_pnk2_taiki1_m");
        THEN(boss[1], "FrontS", "bos_pnk2_moveF1_o", "Front");
        LOOP(boss[2], "Front", "bos_pnk2_moveF2_o");
        THEN(boss[3], "FrontE", "bos_pnk2_moveF3_o", "WAIT");
        LOOP(boss[4], "ObjAttack", "bos_pnk2_OBJnage_o");
        LOOP(boss[5], "ObjAttackDown", "bos_pnk2_bre2_o");
        THEN(boss[6], "Elec", "bos_pnk2_elec1_o", "Elec0");
        THEN(boss[7], "Elec0", "bos_pnk2_elec2_o", "Elec1");
        ONCE(boss[8], "Elec1", "bos_pnk2_elec3_o");
        THEN(boss[9], "Elec2", "bos_pnk2_bre1_o", "Elec3");
        LOOP(boss[10], "Elec3", "bos_pnk2_bre2_o");
        THEN(boss[11], "ElecE", "bos_pnk2_bre3_o", "WAIT");
        THEN(boss[12], "Teleport", "bos_pnk2_tele1_o", "Teleport0");
        THEN(boss[13], "Teleport0", "bos_pnk2_tele2_o", "WAIT");
        THEN(boss[14], "Damage", "bos_pnk2_dmg_o", "WAIT");
        THEN(boss[15], "Damage2", "bos_pnk2_dmg2_o", "WAIT");
        THEN(boss[16], "Counter", "bos_pnk2_iya1_o", "CounterL");
        LOOP(boss[17], "CounterL", "bos_pnk2_iya2_o");
        THEN(boss[18], "CounterE", "bos_pnk2_iya3_o", "WAIT");
        LOOP(boss[19], "DANCE", "bos_pnk1_dance1_m");
        THEN(boss[20], "DANCE0", "bos_pnk1_dance0_o", "DANCE1");
        LOOP(boss[21], "DANCE1", "bos_pnk1_dance1_o");
        LOOP(boss[22], "DANCE2", "bos_pnk1_dance2_o");
        LOOP(boss[23], "DANCE3", "bos_pnk1_dance3_o");
        LOOP(boss[24], "DANCE4", "bos_pnk1_dance4_o");
        LOOP(boss[25], "DANCE5", "bos_pnk1_dance5_o");
        LOOP(boss[26], "DANCE6", "bos_pnk1_dance6_o");
        LOOP(boss[27], "DANCE7", "bos_pnk1_dance7_o");
        LOOP(boss[28], "DANCE8", "bos_pnk1_dance8_o");
        LOOP(boss[29], "DANCE9", "bos_pnk1_dance9_o");
        LOOP(boss[30], "DANCETrap", "bos_pnk1_majin1_o");
        THEN(boss[31], "MAJIN0", "bos_pnk1_majin1_m", "MAJIN1");
        THEN(boss[32], "MAJIN1", "bos_pnk1_majin2_m", "MAJIN2");
        THEN(boss[33], "MAJIN2", "bos_pnk1_majin3_m", "MAJINA");
        LOOP(boss[34], "MAJINA", "bos_pnk1_mjdance1_m");
        ONCE(boss[35], "MAJINFIN", "bos_pnk1_mjpose1_m");
        ONCE(boss[36], "Metamo", "bos_pnk2_hyouhen_o");
        LOOP(boss[37], "Buybuy", "bos_pnk1_buybuy1_m");
        THEN(boss[38], "Hajiki", "bos_pnk2_elec2_o", "Hajiki1");
        ONCE(boss[39], "Hajiki1", "bos_pnk2_elec3_o");
        THEN(boss[40], "KO", "bos_pnk2_ko_o", "Getyou");
        LOOP(boss[41], "Getyou", "bos_pnk2_getyou_o");
        THEN(boss[42], "Tobashi", "bos_pnk2_tobasi_o", "Buybuy");
        LOOP(boss[43], "BariaOpen", "bos_pnk1_dance_b_o");
        THEN(boss[44], "DownDamage", "bos_pnk2_get_dmg_o", "Getyou");
        LOOP(curtain[0], "WAIT", "a_boss4_a_curtain_path");
        ONCE(curtain[1], "Open", "a_boss4_a_curtain_open");
    }
}
#undef LOOP
#undef ONCE
#undef THEN
#undef MOTION

/* The entry of this file in the list of static constructors. */
void boss_pink_constructStatics()
{
    boss_pink_initStatics(1, 0xFFFF);
}

}

extern "C" {

/* Sets up the stage: the lights, the boss, the cameras (boss_createCamerasPink) and the list of its effects. It begins with the
 * camera "near". */
void boss_ManagerPink_construct(boss_ManagerPink *self, void *parent)
{
    boss_Manager_construct_base(self, parent);
    *(const void ***)self = boss_ManagerPink_vtable;
    construct(&self->standPoints);
    boss_ManagerPink_createLights();

    ConstantName stage = {"boss_pink"};
    stageSounds_ignoreStageName((Octaword *)&stage);
    boss_debugMenu_setBossName("boss_pink");
    boss_Pink *boss = (boss_Pink *)_Znwj(sizeof(boss_Pink));
    boss_Pink_construct(boss);
    self->boss = boss;
    boss_createCamerasPink();
    boss_switchCamera("near", 0.0f);
    boss_debugMenu_setEffects(boss_Pink_effectNames, 16);
    collectStandPoints(self, "pink_stand");
}

void std_allocator_Octaword_destruct(void *) {}
void std_allocator_Vector_destruct(void *) {}

void std_vector_Vector_construct(void *self, const void *) throw()
{
    QuadwordVector *v = (QuadwordVector *)self;
    v->start = 0;
    v->finish = 0;
    v->limit = 0;
}

}

template <class Iterator>
static inline void destroyRange(Iterator first, Iterator last)
{
    for (; first != last; ++first)
        ;
}

extern "C" {

PositionIterator std_vector_Vector_erase(QuadwordVector *self, PositionIterator first, PositionIterator last)
{
    PositionIterator tail(std_copy_Vector(last.base(), self->finish, first.base(), RandomAccess()));
    destroyRange(tail, PositionIterator(self->finish));
    self->finish -= last - first;
    return first;
}

void std_vector_Octaword_construct(void *self, const void *) throw()
{
    OctawordVector *v = (OctawordVector *)self;
    v->start = 0;
    v->finish = 0;
    v->limit = 0;
}

void std_destroyRange_Octaword(NameIterator first, NameIterator last, FalseType) throw()
{
    destroyRange(first, last);
}

Octaword *std_copy_Octaword(const Octaword *first, const Octaword *last, Octaword *out, RandomAccess)
{
    for (s32 count = last - first; count > 0; --count) {
        *out = *first;
        ++first;
        ++out;
    }
    return out;
}

Quadword *std_copy_Vector(const Quadword *first, const Quadword *last, Quadword *out, RandomAccess)
{
    for (s32 count = last - first; count > 0; --count) {
        *out = *first;
        ++first;
        ++out;
    }
    return out;
}

}

static inline void destroy(boss_ManagerPink *self, s32 calledByDelete)
{
    *(const void ***)self = boss_ManagerPink_vtable;
    boss_StagePoints_destruct(&self->standPoints);
    boss_Manager_destruct_base(self);
    if (calledByDelete)
        _ZdlPv(self);
}

extern "C" {

void boss_ManagerPink_destruct(boss_ManagerPink *self)
{
    destroy(self, 0);
}

void boss_ManagerPink_delete(boss_ManagerPink *self)
{
    destroy(self, 1);
}

/* The base class of the lights of the scene. */
void Scene_Light_destruct(const void **self)
{
    *self = Scene_Light_vtable;
}

void Scene_Light_delete(const void **self)
{
    *self = Scene_Light_vtable;
    _ZdlPv(self);
}

}

static inline void destroy(boss_StagePoints *self)
{
    Quadword *firstPosition = self->positions.start, *lastPosition = self->positions.finish;
    self->table = boss_StagePoints_vtable;
    std_destroyPointers_Vector(firstPosition, lastPosition, FalseType());
    Quadword *positions = self->positions.start;
    std_deallocate_Vector(positions, self->positions.limit - positions);
    std_destroyPointers_Octaword(self->names.start, self->names.finish, FalseType());
    Octaword *names = self->names.start;
    std_deallocate_Octaword(names, self->names.limit - names);
    self->table = boss_PlaceVisitor_vtable;
}

extern "C" {

void boss_StagePoints_delete(boss_StagePoints *self)
{
    destroy(self);
    _ZdlPv(self);
}

void boss_StagePoints_destruct(boss_StagePoints *self)
{
    destroy(self);
}

}

typedef VuWords NameWords;

/* 1 if the first 16 bytes of a name begin with prefix: only the bytes of prefix that are not 0 count. */
static inline s32 beginsWith(NameWords name, NameWords prefix)
{
    NameWords zeros, used;
    /* matching device: the comparison with register $zero, which the builtin does not make */
    asm("pceqb %0,%1,$0" : "=r"(zeros) : "r"(prefix));
    asm("pceqb %0,%1,$0" : "=r"(used) : "r"(zeros));
    name = (NameWords)__builtin_mips5900_pand((VuDoublewords)name, (VuDoublewords)used);
    NameWords equal = __builtin_mips5900_pceqw(name, prefix);
    s32 result;
    /* matching device: turns the mask of four words into 0 or 1 */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

static inline u8 differsFrom(NameWords name, NameWords prefix) { return beginsWith(name, prefix) ^ 1; }

extern "C" {

/* Called for each point of the stage; keeps the ones with the prefix. */
void boss_StagePoints_visit(boss_StagePoints *self, const StagePoint *point)
{
    NameWords name = (NameWords)point->name.lo;
    Octaword prefix = Octaword_fromText(self->prefix);
    if (!differsFrom(name, (NameWords)prefix.lo)) {
        std_vector_Octaword_pushBack(&self->names, point->name);
        Quadword position;
        (u128 &)position = point->position;
        std_vector_Vector_pushBack(&self->positions, position);
    }
}

}

extern "C" {

/* Shows one of the two faces of the model (boss_PinkFace) and hides the other. */
void boss_Pink_showFace(boss_Pink *self, s32 face)
{
    TextName sweet[4] = {"pink1_headShape", "pink1_eyesShape", "pink1_matugeShape", "pink1_hairShape"};
    TextName angry[4] = {"pink2_headShape", "pink2_eyesShape", "pink2_teethShape", "pink2_hairShape"};
    bool angryHair = false;
    if (face == PINK_FACE_SWEET_ANGRY_HAIR) {
        angryHair = true;
        face = PINK_FACE_SWEET;
    }
    for (u32 i = 0; i < 4; i++)
        Puppet_showShape(self->model, &sweet[i], face == PINK_FACE_SWEET);
    for (u32 i = 0; i < 4; i++)
        Puppet_showShape(self->model, &angry[i], face == PINK_FACE_ANGRY);
    if (angryHair) {
        Puppet_showShape(self->model, &sweet[3], 0);
        Puppet_showShape(self->model, &angry[3], 1);
    }
}

/* Two buttons of the debug pad: triangle defeats the boss, circle hits it once with power 1. */
void boss_ManagerPink_onDebugTriangle(boss_ManagerPink *self)
{
    boss_bossBase_setState(self->boss, PINK_DEFEATED, true);
}

void boss_ManagerPink_onDebugCircle(boss_ManagerPink *self)
{
    Hit hit;
    fillHit(&hit, 0, 0, 1.0f);
    self->boss->onHit(self, 0, &hit);
}

void std_vector_Octaword_pushBack(OctawordVector *self, const Octaword &value)
{
    if (self->finish != self->limit) {
        new (self->finish) Octaword(value);
        ++self->finish;
    } else
        std_vector_Octaword_insertAux(self, NameIterator(self->finish), value);
}

void std_vector_Vector_pushBack(QuadwordVector *self, const Quadword &value)
{
    if (self->finish != self->limit) {
        new (self->finish) Quadword(value);
        ++self->finish;
    } else
        std_vector_Vector_insertAux(self, PositionIterator(self->finish), value);
}

}

static inline void *allocateBytes(u32 size)
{
    void *memory = malloc(size);
    if (memory == 0)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}

template <class T>
static inline T *allocate(u32 count)
{
    return count == 0 ? 0 : (T *)allocateBytes(count * sizeof(T));
}

template <class T>
static inline void deallocate(T *memory, u32 count)
{
    if (count != 0)
        free(memory);
}

extern "C" {

/* push_back in the middle, or with twice the memory if there is no place left. */
void std_vector_Octaword_insertAux(OctawordVector *self, NameIterator place, const Octaword &value)
{
    if (self->finish != self->limit) {
        new (self->finish) Octaword(self->finish[-1]);
        ++self->finish;
        Octaword copy = value;
        std_copyBackward_Octaword(place.base(), self->finish - 2, self->finish - 1, RandomAccess());
        *place = copy;
    } else {
        const u32 oldCount = self->finish - self->start;
        const u32 count = oldCount != 0 ? 2 * oldCount : 1;
        NameIterator start(allocate<Octaword>(count));
        NameIterator finish(start);
        finish = NameIterator(std_uninitializedCopy_Octaword(NameIterator(self->start), place, start.base(), FalseType()));
        new (finish.base()) Octaword(value);
        ++finish;
        finish = NameIterator(std_uninitializedCopy_Octaword(place, NameIterator(self->finish), finish.base(), FalseType()));
        if (false) {
            /* what the library does after an exception; the game is compiled without them */
            std_destroyRange_Octaword(start, finish, FalseType());
            deallocate(start.base(), count);
        }
        std_destroyRange_Octaword(NameIterator(self->start), NameIterator(self->finish), FalseType());
        deallocate(self->start, self->limit - self->start);
        self->start = start.base();
        self->finish = finish.base();
        self->limit = start.base() + count;
    }
}

void std_vector_Vector_insertAux(QuadwordVector *self, PositionIterator place, const Quadword &value)
{
    if (self->finish != self->limit) {
        new (self->finish) Quadword(*(self->finish - 1));
        ++self->finish;
        Quadword copy = value;
        std_copyBackward_Vector(place.base(), self->finish - 2, self->finish - 1, RandomAccess());
        *place = copy;
    } else {
        const u32 oldCount = self->finish - self->start;
        const u32 count = oldCount != 0 ? 2 * oldCount : 1;
        PositionIterator start(allocate<Quadword>(count));
        PositionIterator finish(start);
        finish = PositionIterator(
            std_uninitializedCopy_Vector(PositionIterator(self->start), place, start.base(), FalseType()));
        new (finish.base()) Quadword(value);
        ++finish;
        finish = PositionIterator(
            std_uninitializedCopy_Vector(place, PositionIterator(self->finish), finish.base(), FalseType()));
        if (false) {
            /* what the library does after an exception; the game is compiled without them */
            destroyRange(start, finish);
            deallocate(start.base(), count);
        }
        destroyRange(PositionIterator(self->start), PositionIterator(self->finish));
        deallocate(self->start, self->limit - self->start);
        self->start = start.base();
        self->finish = finish.base();
        self->limit = start.base() + count;
    }
}

void std_destroyPointers_Octaword(Octaword *first, Octaword *last, FalseType)
{
    for (; first != last; ++first)
        ;
}

void std_destroyPointers_Vector(Quadword *first, Quadword *last, FalseType)
{
    for (; first != last; ++first)
        ;
}

void std_deallocate_Octaword(Octaword *memory, u32 count)
{
    deallocate(memory, count);
}

void std_deallocate_Vector(Quadword *memory, u32 count)
{
    deallocate(memory, count);
}

}

template <class T>
static inline void constructCopy(T *place, const T &value)
{
    new (place) T(value);
}

extern "C" {

Octaword *std_uninitializedCopy_Octaword(NameIterator first, NameIterator last, Octaword *out, FalseType) throw()
{
    for (; first != last; ++first, ++out)
        constructCopy(out, *first);
    return out;
}

Quadword *std_uninitializedCopy_Vector(PositionIterator first, PositionIterator last, Quadword *out, FalseType) throw()
{
    for (; first != last; ++first, ++out)
        constructCopy(out, *first);
    return out;
}

Octaword *std_copyBackward_Octaword(Octaword *first, Octaword *last, Octaword *out, RandomAccess) throw()
{
    for (s32 count = last - first; count > 0; --count)
        *--out = *--last;
    return out;
}

Quadword *std_copyBackward_Vector(Quadword *first, Quadword *last, Quadword *out, RandomAccess) throw()
{
    for (s32 count = last - first; count > 0; --count)
        *--out = *--last;
    return out;
}

}

static inline void addMusic(boss_GimmickManager *self)
{
    boss_BGMCtrl *music = (boss_BGMCtrl *)_Znwj(sizeof(boss_BGMCtrl));
    Octaword name = Octaword_fromText("BGMCtrl");
    boss_bossBase_construct_base(music, asName(name), 0, ENTITY_SYSTEM);
    *(const void ***)music = boss_BGMCtrl_vtable;
    music->stopped = true;
    music->drawnSinceUpdate = false;
    music->playing = false;
    music->ownsSong = false;
    music->track = 0;
    self->music = music;
}

static inline void addEnemies(boss_GimmickManager *self)
{
    boss_EnemyManagerPink *enemies = (boss_EnemyManagerPink *)_Znwj(sizeof(boss_EnemyManagerPink));
    Octaword name = Octaword_fromText("EnemyManager");
    boss_bossBase_construct_base(enemies, asName(name), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS);
    *(const void ***)enemies = boss_EnemyManagerPink_vtable;
    boss_EnemyDance_construct(&enemies->dance);
    self->enemies = enemies;
}

extern "C" {

/* Builds the stage behind the boss: four pillars at the points hashira_..., the curtain (closed and invisible until it
 * opens), the music, the lights and the dancing enemies. */
void boss_GimmickManager_construct(boss_GimmickManager *self)
{
    {
        u128 zero = vector(0.0f, 0.0f, 0.0f, 0.0f);
        Octaword name = Octaword_fromText("GimmickManager");
        boss_bossBase_construct_base(self, asName(name), zero, ENTITY_BOSS);
    }
    *(const void ***)self = boss_GimmickManager_vtable;
    boss_Sound_construct(&self->pillarsRise);
    boss_Sound_construct(&self->pillarsReset);
    boss_Sound_init(&self->pillarsReset, self, "bpnk_obj_reset", 0);
    boss_Sound_init(&self->pillarsRise, self, "bpnk_obj_fly", 0);
    StagePointTable *points = stagePlaceholders;
    boss_PillarPoints places;
    boss_PillarPoints_construct(&places);
    PlaceholderTable_visit(points, &places);
    for (s32 i = 0; i < 4; i++) {
        boss_Pillar *pillar = (boss_Pillar *)_Znwj(sizeof(boss_Pillar));
        u128 place = places.position[i];
        Octaword name = Octaword_fromText("Pillar");
        boss_bossBase_construct_base(pillar, asName(name), simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS);
        *(const void ***)pillar = boss_Pillar_vtable;
        pillar->scenery = boss_bossBase_createScenery(pillar, "default", "a_boss4_a_hasira");
        self->pillars[i] = pillar;
        (u128 &)pillar->home = place;
        (u128 &)pillar->origin = place;
        pillar->acceleration = 150.0f;
        pillar->duration = 1.5f;
        pillar->unknown_79 = true;
    }
    {
        boss_Curtain *curtain = (boss_Curtain *)_Znwj(sizeof(boss_Curtain));
        Octaword name = Octaword_fromText("Curtain");
        boss_bossBase_construct_base(curtain, asName(name), simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS);
        *(const void ***)curtain = boss_Curtain_vtable;
        PinkPuppet *model = (PinkPuppet *)_Znwj(sizeof(PinkPuppet));
        Octaword resource = Octaword_fromText("a_boss4_a_curtain");
        boss_Puppet_construct((PuppetModel *)model, curtain, resource, boss_Curtain_motions, 2);
        curtain->model = (PuppetModel *)model;
        model->castsShadow = false;
        void *collisions = getCollisionMeshes();
        Octaword key = Octaword_fromText("a_boss4_a_curtain");
        CollisionMeshes_attachTo(collisions, key, boss_Puppet_getModel(curtain->model));
        curtain->unknown_79 = true;
        StagePath path;
        boss_Motion_construct(&path, "a_boss4_a_curtain_path");
        (u128 &)curtain->origin = boss_Motion_getPosition(&path, 0);
        boss_Curtain_open(curtain);
        self->curtain = curtain;
    }
    addMusic(self);
    boss_LightCtrl *lights = (boss_LightCtrl *)_Znwj(sizeof(boss_LightCtrl));
    boss_LightCtrl_construct(lights);
    self->lights = lights;
    addEnemies(self);
}

/* Gives all effects and sounds of the boss their names. A voice that interrupts ends the one that is still to be heard. */
void boss_Pink_createEffects(boss_Pink *self)
{
    boss_Effect_init(&self->effects.transform, self, "fx_bs4_metamo_m", 8, 1);
    boss_Attachment_setNode(&self->effects.transform, "mark_pnk_center");
    boss_Effect_init(&self->effects.transform2, self, "fx_bs4_metamo2_m", 1, 1);
    boss_Attachment_setNode(&self->effects.transform2, "mark_pnk_center");
    boss_Effect_init(&self->effects.magicCircle, self, "fx_bs4_metamo3_m", 1, 1);
    boss_Effect_init(&self->effects.fingerLeft, self, "fx_bs4_laser5_m", 8, 1);
    boss_Attachment_setNode(&self->effects.fingerLeft, "mark_pnk_fingerL");
    boss_Effect_init(&self->effects.fingerRight, self, "fx_bs4_laser5_m", 8, 1);
    boss_Attachment_setNode(&self->effects.fingerRight, "mark_pnk_fingerR");
    boss_Effect_init(&self->effects.damage, self, "fx_bs4_yarare_m", 1, 1);
    boss_Effect_init(&self->effects.defeat, self, "fx_bs4_ko_m", 1, 1);
    boss_Effect_init(&self->effects.vanish, self, "fx_bs4_warp1_m", 0, 0x10);
    boss_Effect_init(&self->effects.appear, self, "fx_bs4_warp2_m", 8, 1);
    boss_Attachment_setNode(&self->effects.appear, "mark_pnk_center");
    boss_Effect_init(&self->effects.power, self, "fx_bs4_power_m", 0, 0x30);

    boss_Sound_init(&self->sounds.fun, self, "bpnk_vo_fun", 1);
    boss_Sound_init(&self->sounds.nfu, self, "bpnk_vo_nfu", 1);
    boss_Sound_init(&self->sounds.chu, self, "bpnk_vo_chu", 1);
    boss_Sound_init(&self->sounds.ahn, self, "bpnk_vo_ahn", 1);
    boss_Sound_init(&self->sounds.yeh, self, "bpnk_vo_yeh", 1);
    boss_Sound_init(&self->sounds.kya, self, "bpnk_vo_kya", 1);
    boss_Sound_init(&self->sounds.ittai, self, "bpnk_vo_ittai", 1);
    boss_Sound_init(&self->sounds.iyahn, self, "bpnk_vo_iyahn", 1);
    boss_Sound_init(&self->sounds.mataatode, self, "bpnk_vo_mataatode", 1);
    boss_Sound_init(&self->sounds.ueen, self, "bpnk_vo_ueen", 1);
    boss_Sound_init(&self->sounds.dancing, self, "bpnk_vo_dancing", 1);
    boss_Sound_init(&self->sounds.konoboke, self, "bpnk_vo_konoboke", 1);
    boss_Sound_init(&self->sounds.soryaa, self, "bpnk_vo_soryaa", 1);
    boss_Sound_init(&self->sounds.fun2, self, "bpnk_vo_fun2", 1);
    boss_Sound_init(&self->sounds.gora, self, "bpnk_vo_gora", 1);
    boss_Sound_init(&self->sounds.goraa, self, "bpnk_vo_goraa", 1);
    boss_Sound_init(&self->sounds.kuchipaku, self, "bpnk_vo_kuchipaku", 1);
    boss_Sound_init(&self->sounds.kotchizya, self, "bpnk_vo_kotchizya", 1);
    boss_Sound_init(&self->sounds.odorega, self, "bpnk_vo_odorega", 1);
    boss_Sound_init(&self->sounds.daryaa, self, "bpnk_vo_daryaa", 1);
    boss_Sound_init(&self->sounds.ikinone, self, "bpnk_vo_ikinone", 1);
    boss_Sound_init(&self->sounds.gya, self, "bpnk_vo_gya", 1);
    boss_Sound_init(&self->sounds.ita, self, "bpnk_vo_ita", 1);
    boss_Sound_init(&self->sounds.uwa, self, "bpnk_vo_uwa", 1);
    boss_Sound_init(&self->sounds.yamenka, self, "bpnk_vo_yamenka", 1);
    boss_Sound_init(&self->sounds.hitonoyume, self, "bpnk_vo_hitonoyume", 1);
    boss_Sound_init(&self->sounds.zyama, self, "bpnk_vo_zyama", 1);
    boss_Sound_init(&self->sounds.kakatte, self, "bpnk_vo_kakatte", 1);
    boss_Sound_init(&self->sounds.itekomasu, self, "bpnk_vo_itekomasu", 1);
    boss_Sound_init(&self->sounds.washino, self, "bpnk_vo_washino", 1);
    boss_Sound_init(&self->sounds.gahaha, self, "bpnk_vo_gahaha", 1);
    boss_Sound_init(&self->sounds.kikannwa, self, "bpnk_vo_kikannwa", 1);
    boss_Sound_init(&self->sounds.odoruka, self, "bpnk_vo_odoruka", 1);
    boss_Sound_init(&self->sounds.gyaaa, self, "bpnk_vo_gyaaa", 1);
    boss_Sound_init(&self->sounds.kecchaku, self, "bpnk_vo_kecchaku", 1);

    boss_Sound_init(&self->sounds.heartbeamShot, self, "bpnk_heartbeam_shot", 0);
    boss_Sound_init(&self->sounds.vanish, self, "bpnk_telepo_vanish", 0);
    boss_Sound_init(&self->sounds.appear, self, "bpnk_telepo_appear", 0);
    boss_Sound_init(&self->sounds.barrierAppear, self, "bpnk_barrier_appear", 0);
    boss_Sound_init(&self->sounds.barrierVanish, self, "bpnk_barrier_vanish", 0);
    boss_Sound_init(&self->sounds.laserCharge, self, "bpnk_laser_pre", 0);
    boss_Sound_init(&self->sounds.laserShot, self, "bpnk_laser_shot", 0);
    boss_Sound_init(&self->sounds.laserEnd, self, "bpnk_laser_end", 0);
    boss_Sound_init(&self->sounds.electricCharge, self, "bpnk_telepo_pre", 0);
    boss_Sound_init(&self->sounds.electricShot, self, "bpnk_telepo_shot", 0);
    boss_Sound_init(&self->sounds.pillarFly, self, "bpnk_obj_fly", 0);
    boss_Sound_init(&self->sounds.pillarBounce, self, "bpnk_obj_bound", 0);
    boss_Sound_init(&self->sounds.pillarBreak, self, "bpnk_obj_break", 0);
    boss_Sound_init(&self->sounds.pillarReset, self, "bpnk_obj_reset", 0);
    boss_Sound_init(&self->sounds.bodyAttack, self, "bpnk_body_attack", 0);
    boss_Sound_init(&self->sounds.cheer, self, "bpnk_cheer", 0);
    boss_Sound_init(&self->sounds.booing, self, "bpnk_booing", 0);
    boss_Sound_init(&self->sounds.transformSpark, self, "COM2_PC_Damage_Electric", 0);
    boss_Sound_init(&self->sounds.spiritRelease, self, "COM3_KF_Spilit_Release", 0);
    boss_Sound_init(&self->sounds.electricAttack, self, "ZAKO_buta_attack", 0);
    self->sounds.kya.interrupts = true;
    self->sounds.ittai.interrupts = true;
    self->sounds.iyahn.interrupts = true;
    self->sounds.dancing.interrupts = true;
    self->sounds.gya.interrupts = true;
    self->sounds.ita.interrupts = true;
    self->sounds.uwa.interrupts = true;
    self->sounds.yamenka.interrupts = true;
    self->sounds.gahaha.interrupts = true;
    self->sounds.kikannwa.interrupts = true;
    self->sounds.odoruka.interrupts = true;
    self->sounds.gyaaa.interrupts = true;
    self->sounds.kuchipaku.interrupts = true;
    boss_Sound_init(&self->sounds.stunned, self, "COM2_Saru_PiyoPiyo", 0);
    self->sounds.stunned.positional = false;
    self->sounds.spiritRelease.positional = false;
    self->sounds.transformSpark.positional = false;
}

const char *boss_Pink_getStateName(boss_Pink *, s32 state)
{
    if (state < 18)
        return boss_Pink_stateNames[state];
    return 0;
}

}

/* matching device: always_inline, because the function is too long for the compiler to put it into both destructors by itself */
static inline __attribute__((always_inline)) void destroy(boss_Pink *self, s32 calledByDelete)
{
    *(const void ***)self = boss_Pink_vtable;
    self->monkeyPart = boss_Pink_vtable + 0x22;
    self->damagePart = boss_Pink_vtable + 0x2D;
    self->playerPart = boss_Pink_vtable + 0x36;
    boss_Cue *stunned = &self->sounds.stunned;
    boss_bossBase_releaseModels(self);
    boss_Lamp_remove(&self->aura);
    boss_Attachment_stop(stunned);
    self->reaction.table = boss_Part_vtable;
    self->height.table = boss_Part_vtable;
    self->opacity.table = boss_Part_vtable;
    boss_ColorFlash_destruct(&self->flash);
    *(const void **)&self->slide = boss_Part_vtable;
    boss_Energy_destruct(&self->health);
    boss_Sound_destruct(&self->sounds.electricAttack);
    boss_Sound_destruct(&self->sounds.stunned);
    boss_Sound_destruct(&self->sounds.spiritRelease);
    boss_Sound_destruct(&self->sounds.transformSpark);
    boss_Sound_destruct(&self->sounds.booing);
    boss_Sound_destruct(&self->sounds.cheer);
    boss_Sound_destruct(&self->sounds.bodyAttack);
    boss_Sound_destruct(&self->sounds.pillarReset);
    boss_Sound_destruct(&self->sounds.pillarBreak);
    boss_Sound_destruct(&self->sounds.pillarBounce);
    boss_Sound_destruct(&self->sounds.pillarFly);
    boss_Sound_destruct(&self->sounds.electricShot);
    boss_Sound_destruct(&self->sounds.electricCharge);
    boss_Sound_destruct(&self->sounds.laserEnd);
    boss_Sound_destruct(&self->sounds.laserShot);
    boss_Sound_destruct(&self->sounds.laserCharge);
    boss_Sound_destruct(&self->sounds.barrierVanish);
    boss_Sound_destruct(&self->sounds.barrierAppear);
    boss_Sound_destruct(&self->sounds.appear);
    boss_Sound_destruct(&self->sounds.vanish);
    boss_Sound_destruct(&self->sounds.heartbeamShot);
    boss_Sound_destruct(&self->sounds.kecchaku);
    boss_Sound_destruct(&self->sounds.gyaaa);
    boss_Sound_destruct(&self->sounds.odoruka);
    boss_Sound_destruct(&self->sounds.kikannwa);
    boss_Sound_destruct(&self->sounds.gahaha);
    boss_Sound_destruct(&self->sounds.washino);
    boss_Sound_destruct(&self->sounds.itekomasu);
    boss_Sound_destruct(&self->sounds.kakatte);
    boss_Sound_destruct(&self->sounds.zyama);
    boss_Sound_destruct(&self->sounds.hitonoyume);
    boss_Sound_destruct(&self->sounds.yamenka);
    boss_Sound_destruct(&self->sounds.uwa);
    boss_Sound_destruct(&self->sounds.ita);
    boss_Sound_destruct(&self->sounds.gya);
    boss_Sound_destruct(&self->sounds.ikinone);
    boss_Sound_destruct(&self->sounds.daryaa);
    boss_Sound_destruct(&self->sounds.odorega);
    boss_Sound_destruct(&self->sounds.kotchizya);
    boss_Sound_destruct(&self->sounds.kuchipaku);
    boss_Sound_destruct(&self->sounds.goraa);
    boss_Sound_destruct(&self->sounds.gora);
    boss_Sound_destruct(&self->sounds.fun2);
    boss_Sound_destruct(&self->sounds.soryaa);
    boss_Sound_destruct(&self->sounds.konoboke);
    boss_Sound_destruct(&self->sounds.dancing);
    boss_Sound_destruct(&self->sounds.ueen);
    boss_Sound_destruct(&self->sounds.mataatode);
    boss_Sound_destruct(&self->sounds.iyahn);
    boss_Sound_destruct(&self->sounds.ittai);
    boss_Sound_destruct(&self->sounds.kya);
    boss_Sound_destruct(&self->sounds.yeh);
    boss_Sound_destruct(&self->sounds.ahn);
    boss_Sound_destruct(&self->sounds.chu);
    boss_Sound_destruct(&self->sounds.nfu);
    boss_Sound_destruct(&self->sounds.fun);
    boss_Effect_destruct(&self->effects.power);
    boss_Effect_destruct(&self->effects.appear);
    boss_Effect_destruct(&self->effects.vanish);
    boss_Effect_destruct(&self->effects.defeat);
    boss_Effect_destruct(&self->effects.damage);
    boss_Effect_destruct(&self->effects.fingerRight);
    boss_Effect_destruct(&self->effects.fingerLeft);
    boss_Effect_destruct(&self->effects.magicCircle);
    boss_Effect_destruct(&self->effects.transform2);
    boss_Effect_destruct(&self->effects.transform);
    boss_StagePoints_destruct(&self->standPoints);
    self->cameraHold.table = ModelEvent_vtable;
    boss_Effect_destruct(&self->aura.blue);
    boss_Effect_destruct(&self->aura.yellow);
    boss_Effect_destruct(&self->aura.red);
    boss_bossBase_destruct_base(self);
    if (calledByDelete)
        _ZdlPv(self);
}

extern "C" {

void boss_Pink_destruct(boss_Pink *self)
{
    destroy(self, 0);
}

void boss_Pink_delete(boss_Pink *self)
{
    destroy(self, 1);
}

/* The boss is removed: its model, the lamp and the sound of a stunned monkey end at once. */
void boss_Pink_onKill(boss_Pink *self)
{
    boss_bossBase_releaseModels(self);
    boss_Lamp_remove(&self->aura);
    boss_Attachment_stop(&self->sounds.stunned);
}

/* The functions of damagePart. boss_DamageReaction decides which of them a hit calls, always in the next update. Each has a
 * second function for the call through the pointer to the part. */

/* A hit with power 5 up to 14: the boss stands still for a tenth of a second. */
void boss_Pink_onDamageStop(boss_Pink *self)
{
    self->pause = 0.1f;
}

void boss_Pink_onDamageStop_thunk(u8 *damagePart)
{
    boss_Pink_onDamageStop((boss_Pink *)(damagePart - 0x128));
}

}

/* A hit ends what the boss was doing: it is visible again and all signs of an attack are gone. */
static inline void beginDamage(boss_Pink *self, s32 state)
{
    if (self->bossState != PINK_DEFEATED) {
        boss_bossBase_setState(self, state, true);
        self->opacity.duration = 0.0f;
        self->opacity.value = 1.0f;
        boss_Lamp_show(&self->aura, 1);
    }
    boss_Attachment_stop(&self->effects.transform);
    boss_Attachment_stop(&self->effects.transform2);
    boss_Attachment_stop(&self->effects.magicCircle);
    boss_Attachment_stop(&self->sounds.laserCharge);
    boss_Attachment_stop(&self->sounds.laserShot);
    boss_Attachment_stop(&self->sounds.laserEnd);
    boss_Attachment_stop(&self->sounds.electricCharge);
    boss_Attachment_stop(&self->sounds.electricShot);
    asm("");    /* matching device: keeps the last call from becoming a jump */
}

extern "C" {

/* A hit with power 5 up to 14: the state PINK_DAMAGE. */
void boss_Pink_onDamageStagger(boss_Pink *self)
{
    beginDamage(self, PINK_DAMAGE);
}

void boss_Pink_onDamageStagger_thunk(u8 *damagePart)
{
    boss_Pink_onDamageStagger((boss_Pink *)(damagePart - 0x128));
}

/* A hit with power 14 or more, or several in quick succession with a sum of 10: the state PINK_DAMAGE_2. */
void boss_Pink_onDamageFall(boss_Pink *self)
{
    beginDamage(self, PINK_DAMAGE_2);
}

void boss_Pink_onDamageFall_thunk(u8 *damagePart)
{
    boss_Pink_onDamageFall((boss_Pink *)(damagePart - 0x128));
}

/* Every hit: the model flashes, stronger from power 10 on. */
void boss_Pink_onDamageFlash(boss_Pink *self, f32 power)
{
    if (self->bossState == PINK_DEFEATED)
        return;
    if (power >= 10.0f)
        boss_ColorFlash_start(&self->flash, colorFlash_getDamageKeys(), 0.65f, 1.0f);
    else
        boss_ColorFlash_start(&self->flash, colorFlash_getDamageKeys(), 0.5f, 1.0f);
}

void boss_Pink_onDamageFlash_thunk(u8 *damagePart, f32 power)
{
    boss_Pink_onDamageFlash((boss_Pink *)(damagePart - 0x128), power);
}

/* A hit while the reactions are allowed (allowStagger): the boss cries, in the second half with a rough voice, and the audience
 * boos. */
void boss_Pink_onDamageVoice(boss_Pink *self)
{
    boss_Sound *voice;
    /* matching device: a second register for the boss */
    register boss_Pink *boss asm("s0") = self;
    asm("" : "+r"(boss));
    if (!boss->transformed) {
        boss_Sound *ittai = &self->sounds.ittai;
        voice = boss_pickSound(0, &self->sounds.kya, ittai, 0, 0, 0);
    } else
        voice = boss_pickSound(0, &boss->sounds.gya, &boss->sounds.ita, &boss->sounds.uwa, &boss->sounds.yamenka, 0);
    boss_Attachment_start(voice);
    boss_Attachment_start(&boss->sounds.booing);
}

void boss_Pink_onDamageVoice_thunk(u8 *damagePart)
{
    boss_Pink_onDamageVoice((boss_Pink *)(damagePart - 0x128));
}

/* The functions of playerPart. */

/* The player has lost health: the audience cheers. */
void boss_Pink_onPlayerHurt(boss_Pink *self)
{
    boss_Attachment_start(&self->sounds.cheer);
}

void boss_Pink_onPlayerHurt_thunk(u8 *playerPart)
{
    boss_Pink_onPlayerHurt((boss_Pink *)(playerPart - 0x12C));
}

/* The health of the player is 0: the boss laughs and the song ends. */
void boss_Pink_onPlayerDefeated(boss_Pink *self)
{
    boss_Attachment_start(&self->sounds.gahaha);
    boss_bossBase_setState(self->gimmicks, GIMMICKS_STOP_SONG, true);
}

void boss_Pink_onPlayerDefeated_thunk(u8 *playerPart)
{
    boss_Pink_onPlayerDefeated((boss_Pink *)(playerPart - 0x12C));
}

/* Calls the function of the state, then keeps everything up to date that does not depend on the state. */
void boss_Pink_doUpdate(boss_Pink *self)
{
    boss_HitReaction_report(&self->reaction, &self->damagePart);
    boss_PlayerEnergy_watch(&self->playerWatch, &self->playerPart);
    Puppet_updateSimulations(self->model);
    if (self->laser != 0 && self->bossState != PINK_LASER) {
        /* a hit has interrupted the laser attack */
        boss_bossBase_setState(self->laser, LASER_END, true);
        self->laser = 0;
        boss_Attachment_stop(&self->effects.fingerLeft);
        boss_Attachment_stop(&self->effects.fingerRight);
    }
    switch ((u32)self->bossState) {
    case PINK_READY:
        break;
    case PINK_DANCE:
        boss_Pink_stateDance(self);
        break;
    case PINK_WARP:
        boss_Pink_stateWarp(self);
        break;
    case PINK_GENIE_DANCE:
        boss_Pink_stateGenieDance(self);
        break;
    case PINK_WAIT_TRANSFORM:
        boss_Pink_stateWaitTransform(self);
        break;
    case PINK_CHASE:
        boss_Pink_stateChase(self);
        break;
    case PINK_THROW:
        boss_Pink_stateThrow(self);
        break;
    case PINK_ELECTRIC:
        boss_Pink_stateElectric(self);
        break;
    case PINK_LASER:
        boss_Pink_stateLaser(self);
        break;
    case PINK_DAMAGE:
        boss_Pink_stateDamage(self);
        break;
    case PINK_DAMAGE_2:
        boss_Pink_stateDamage2(self);
        break;
    case PINK_DEFEATED:
        boss_Pink_stateDefeated(self);
        break;
    case PINK_START:
        boss_Pink_stateStart(self);
        break;
    case PINK_TRANSFORM:
        boss_Pink_stateTransform(self);
        break;
    case PINK_ENDING:
        boss_Pink_stateEnding(self);
        break;
    case PINK_CAUGHT:
        boss_Pink_stateCaught(self);
        break;
    }
    if (self->model != 0) {
        boss_ColorFlash_update(&self->flash);
        f32 opacity = self->opacity.value;
        if (opacity != 1.0f) {
            /* while it warps the boss is mixed with white */
            Model_enableTint(boss_Puppet_getModel(self->model), 1);
            Model_setTintShare(boss_Puppet_getModel(self->model), 1.0f - opacity);
            Model_setTintColor(boss_Puppet_getModel(self->model), vectorZwFirst(1.0f, 1.0f, 1.0f, 0.0f));
        } else {
            Model_enableTint(boss_Puppet_getModel(self->model), 0);
        }
    }
    self->songTime = music_getStreamTime();
    boss_Lamp_setEnergy(&self->aura, self->health.value / self->health.maximum);
    if (self->transformed)
        self->specialAttackTime += self->frameTime;
    if (self->model != 0)
        ((PinkPuppet *)self->model)->shadowSize = self->opacity.value * 5.0f;
}

/* The functions of monkeyPart: the boss as a monkey that the net of the player can catch. The functions with a number return
 * constants; what the game asks with them is not known. */

/* The row of this monkey in monkeyprofile.exdb. */
void *boss_Pink_getMonkeyProfile(boss_Pink *)
{
    ConstantName monkey = {"ape_bs4_00"};
    s32 table = configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName());
    return ExdbMonkeyProfile_findRow(table, (const Octaword &)monkey);
}

void *boss_Pink_getMonkeyProfile_thunk(u8 *monkeyPart)
{
    return boss_Pink_getMonkeyProfile((boss_Pink *)(monkeyPart - 0x124));
}

s32 boss_Pink_virtual_60(boss_Pink *) { return 2; }

s32 boss_Pink_virtual_60_thunk(u8 *monkeyPart)
{
    return boss_Pink_virtual_60((boss_Pink *)(monkeyPart - 0x124));
}

f32 boss_Pink_virtual_64(boss_Pink *) { return -1.0f; }

f32 boss_Pink_virtual_64_thunk(u8 *monkeyPart)
{
    return boss_Pink_virtual_64((boss_Pink *)(monkeyPart - 0x124));
}

f32 boss_Pink_virtual_68(boss_Pink *) { return -1.0f; }

f32 boss_Pink_virtual_68_thunk(u8 *monkeyPart)
{
    return boss_Pink_virtual_68((boss_Pink *)(monkeyPart - 0x124));
}

void boss_Pink_virtual_6C(boss_Pink *) {}

void boss_Pink_virtual_6C_thunk(u8 *monkeyPart)
{
    boss_Pink_virtual_6C((boss_Pink *)(monkeyPart - 0x124));
}

s32 boss_Pink_virtual_70(boss_Pink *) { return 0; }

s32 boss_Pink_virtual_70_thunk(u8 *monkeyPart)
{
    return boss_Pink_virtual_70((boss_Pink *)(monkeyPart - 0x124));
}

void boss_Pink_virtual_74(boss_Pink *) {}

void boss_Pink_virtual_74_thunk(u8 *monkeyPart)
{
    boss_Pink_virtual_74((boss_Pink *)(monkeyPart - 0x124));
}

/* The net has caught the boss: it disappears, and the game remembers this monkey as caught. */
void boss_Pink_onCaught(boss_Pink *self)
{
    boss_bossBase_setState(self, PINK_CAUGHT, true);
    Puppet_setContext(self->model, 13);
    TextName monkey("ape_bs4_00");
    boss_markMonkey(&monkey);
    self->unknown_7B = false;
}

void boss_Pink_onCaught_thunk(u8 *monkeyPart)
{
    boss_Pink_onCaught((boss_Pink *)(monkeyPart - 0x124));
}

/* Moves the boss to the place of a matrix. */
void boss_Pink_setPlace(boss_Pink *self, s32, const WorldMatrix *matrix)
{
    (u128 &)self->origin = matrix->row[3].q;
}

void boss_Pink_setPlace_thunk(u8 *monkeyPart, s32 unused, const WorldMatrix *matrix)
{
    boss_Pink_setPlace((boss_Pink *)(monkeyPart - 0x124), unused, matrix);
}

}

/* A 16-byte name of a part of an object, of a point or of a kind of hit. */
struct ShortName {
    char text[16];
} __attribute__((aligned(16)));

static const ShortName nameTarget0 = {"target0"};
static const ShortName nameMonkey = {"monkey"};
static const ShortName nameBash = {"bash"};

static inline u128 bits(const ShortName &name) { return (const u128 &)name; }

/* A matrix without turn. The row types fix the order of the stores. */
struct IdentityMatrix {
    VuDoublewords x, y, z;
    VuWords w;
};

static inline void setIdentity(IdentityMatrix *m)
{
    Matrix_construct(m);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords w = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    m->w = (VuWords)w;
    VuDoublewords y = __builtin_mips5900_pcpyud(w, zero);
    m->y = y;
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    m->x = (VuDoublewords)x;
    VuWords z = __builtin_mips5900_prot3w(x);
    m->z = (VuDoublewords)z;
}

extern "C" VuWords simd_withW(VuWords v, f32 w);     /* v with another fourth float */

extern "C" {

/* Moves the barrier along and makes the boss known to others: as something to catch once it is defeated (only in the
 * three modes in which a boss is fought again) and as the monkey ape_bs4_00. */
void boss_Pink_doPreDraw(boss_Pink *self)
{
    IdentityMatrix matrix;

    if (EffectHandle_isAlive(&self->barrier)) {
        matrixOfMark(&matrix, self->model, "mark_pnk_center");
        VuWords center = matrix.w;
        boss_RunningEffect *effect = EffectHandle_placement(&self->barrier);
        (VuWords &)effect->position = simd_withW(center, 1.0f);
    }
    boss_ColorFlash_apply(&self->flash);
    if (self->bossState == PINK_DEFEATED && (gameProgress_isSecondRound() || gameProgress_isSurvival() || gameMode_isTimeAttack()) && !screenFade_isBusy()) {
        u128 size = vector(10.0f, 20.0f, 10.0f, 0.0f);
        IdentityMatrix identity;
        setIdentity(&identity);
        matrix.x = identity.x;
        matrix.y = identity.y;
        matrix.z = identity.z;
        matrix.w = identity.w;
        collision_addBox(8, self->origin, (WorldMatrix *)&matrix, size, self, 0);
    }
    if (self->opacity.value == 1.0f && self->showsMonkey) {
        WorldMatrix body;
        matrixOfBodyMark(&body, boss_Puppet_getModel(self->model), "mark_pnk_center");
        Vec center = (Vec)body.row[3].q;
        TextName monkey("ape_bs4_00");
        boss_enterMonkey(center, &monkey);
    }
}

}

/* matching device: the comparison of two 16-byte names ends in asm, because the builtins need one more register */
static inline s32 isSame(u128 a, u128 b)
{
    VuWords equal = __builtin_mips5900_pceqw((VuWords)a, (VuWords)b);
    s32 result;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

/* matching device: rows with the types of the instructions that make them; they fix the order of the stores. */
struct PlaceRows {
    VuDoublewords x, y;
    s128 z;
    Vec w;
    PlaceRows() {}
    PlaceRows(const PlaceRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline PlaceRows placeMatrix(Vec place)
{
    PlaceRows m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, place, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(s128)0;
    VuDoublewords unit = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(unit, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (VuDoublewords)x;
    m.z = (s128)z;
    m.y = y;
    return PlaceRows(m);
}

/* matching device: the source is taken by value and its rows are stored in the order y, z, x, w. */
static inline void setMatrix(WorldMatrix *out, PlaceRows m)
{
    out->row[1].q = (u128)m.y;
    out->row[2].q = (u128)m.z;
    out->row[0].q = (u128)m.x;
    out->row[3].q = (u128)m.w;
}

extern "C" {

/* The point "target0", at which the player and the gadgets aim: 10 above the feet, or far below the stage while the boss is
 * not fully visible. */
s32 boss_Pink_getMatrix(boss_Pink *self, u128 point, WorldMatrix *out)
{
    if (isSame(point, bits(nameTarget0))) {
        Vec offset = (Vec)vector(0.0f, 10.0f, 0.0f, 0.0f);
        setMatrix(out, placeMatrix(__builtin_mips5900_vadd(15, self->origin, offset, self->origin)));
        if (self->opacity.value != 1.0f)
            setMatrix(out, placeMatrix((Vec)vector(0.0f, -10000.0f, 0.0f, 0.0f)));
        return 1;
    }
    return 0;
}

}

static inline Vec sum(const Vec &a, const Vec &b) { return __builtin_mips5900_vadd(15, a, b, a); }

/* matching device: the same number as D_006A2F28, but volatile, so that it is read and written in the order of the source */
extern "C" volatile s64 hitSerialInOrder __asm__("D_006A2F28");

extern "C" {

/* While the barrier is on, everything within 10 units of the boss gets a hit of power 20. In the chase that also ends the
 * attack when it was the player. */
void boss_Pink_interact(boss_Pink *self)
{
    if (self->shielded) {
        ShapeHits found = FoundObjects_constructInSphere(sum(self->origin, (Vec)vector(0, 10.0f, 0, 0)), 10.0f, self, 4);
        if (found.any) {
            for (s32 i = 0; i < found.count; i++) {
                found.hits[i].object->onHit(self, found.hits[i].shape, &self->touchHit);
                Entity *target = found.hits[i].object;
                if (target == getPlayer() && self->bossState == PINK_CHASE) {
                    PlainHit next;
                    /* matching device: the empty kind waits in t4 until the serial number is read; the volatile access and the
                     * empty asm statements keep the order of the stores, and the copy below reads kind and serial number
                     * again */
                    register u128 noKind asm("t4");
                    s64 serial = hitSerialInOrder;
                    noKind = 0;
                    next.kind = noKind;
                    *(volatile bool *)&self->hasHitPlayer = true;
                    next.position = (u128 &)self->origin;
                    next.serial = serial;
                    next.power = ((PlainHit &)self->touchHit).power;
                    asm("" : "+m"(self->hasHitPlayer) : "m"(next.position));
                    asm("" : "+r"(noKind), "+m"(next.serial));
                    next.direction = vector(0, 1.0f, 0, 0);
                    serial++;
                    hitSerialInOrder = serial;
                    (PlainHit &)self->touchHit = next;
                }
            }
        }
    }
}

/* The parts of the boss that others can ask for: only "monkey", and that not while boss_hideMonkeyPart is in effect. */
void *boss_Pink_query(boss_Pink *self, u128 part)
{
    if (isSame(part, bits(nameMonkey)))
        return boss_isMonkeyPartHidden() ? 0 : &self->monkeyPart;
    return 0;
}

}

static inline bool isAlive(boss_Pink *self) { return (u32)self->state < ENTITY_DEAD; }
static inline bool canBeHit(boss_Pink *self) { return self->unknown_7B && self->cooldown <= 0.0f; }

/* Only the strongest hit of a frame counts, because all are subtracted from the same number: false if this one is weaker. */
static inline bool lowerHealth(boss_Pink *self, f32 health)
{
    if (self->health.value < health)
        return false;
    self->health.value = health;
    return true;
}

/* Keeps a hit in the list of the last eight. */
static inline void remember(boss_HitHistory &history, s32 &next, const Hit &hit)
{
    ((PlainHit *)history.hits)[history.next] = (const PlainHit &)hit;
    next = next == 7 ? 0 : next + 1;
}

extern "C" {

/* Somebody hits the boss. Without effect (0): when the fight is over or has not begun, while the boss warps or is untouchable,
 * and for a hit that it has already taken. The barrier throws the player back and blocks everything else (2). A hit that
 * counts (1) lowers the health by its power; below 0 the boss is defeated. */
s32 boss_Pink_onHit(boss_Pink *self, Entity *source, s32, const Hit *hit)
{
    /* matching device: the result waits in t2, so that each way sets it again after its calls */
    register s32 result asm("t2");
    if (!boss_isPlayerAlive()) {
        result = 0;
        goto done;
    }
    if (!isAlive(self)) {
        result = 0;
        goto done;
    }
    if (!canBeHit(self)) {
        result = 0;
        goto done;
    }
    if (self->opacity.value != 1.0f) {
        result = 0;
        goto done;
    }
    {
        boss_HitHistory &history = self->hitHistory;
        if (!boss_HitHistory_isNew(&history, hit)) {
            result = 0;
            goto done;
        }
        remember(history, self->hitHistory.next, *hit);
        s32 state = self->bossState;
        if (state == PINK_CAUGHT) {
            result = 0;
            goto done;
        }
        if (state == PINK_DEFEATED) {
            boss_Puppet_play(self->model, "DownDamage");
            result = 1;
            goto done;
        }
        if (source->kind == ENTITY_SHOT && !self->transformed) {
            /* shots do nothing in the first half, but the boss stops dancing and warps away */
            if (state == PINK_DANCE)
                boss_bossBase_setState(self, PINK_WARP, true);
            result = 0;
            goto done;
        }
        boss_ColorFlash_stop(&self->flash);
        boss_Attachment_stop(&self->sounds.laserCharge);
        boss_Attachment_stop(&self->sounds.laserShot);
        boss_Attachment_stop(&self->sounds.laserEnd);
        boss_Attachment_stop(&self->sounds.electricCharge);
        boss_Attachment_stop(&self->sounds.electricShot);
        if (self->shielded) {
            if (isPlayer(source)) {
                f32 power = 5.0f;
                Hit back;
                fillHitOfKind(&back, bits(nameBash), vector(0.0f, 1.0f, 0.0f, 0.0f), boss_getPlayerPosition(), power);
                source->onHit(self, 0, &back);
                result = 0;
                goto done;
            }
            result = 2;
            goto done;
        }
        DamageReceiver_getReaction(self->resistances, hit);
        f32 power = hit->power;
        if (lowerHealth(self, self->health.before - power)) {
            boss_HitReaction_hit(&self->reaction, power);
            if (self->health.value / self->health.maximum < 0.0f) {
                boss_bossBase_setState(self, PINK_DEFEATED, true);
                result = 1;
                goto done;
            }
        }
        result = 1;
    }
done:
    return result;
}

}

/* How likely each of the nine dances is. */
struct DanceWeights {
    s32 weight[9];
};

/* How visible the boss is and how high it hovers; the seconds say how long the change takes. */
static inline void setOpacity(boss_Pink *self, f32 value)
{
    self->opacity.value = value;
    self->opacity.duration = 0.0f;
}

static inline void fadeOutOpacity(boss_Pink *self, f32 seconds)
{
    self->opacity.goal = 0.0f;
    self->opacity.duration = seconds;
    self->opacity.rate = -self->opacity.value / self->opacity.duration;
}

static inline void fadeInOpacity(boss_Pink *self, f32 seconds)
{
    self->opacity.goal = 1.0f;
    self->opacity.duration = seconds;
    self->opacity.rate = (1.0f - self->opacity.value) / self->opacity.duration;
}

static inline void lowerHeight(boss_Pink *self, f32 seconds)
{
    self->height.goal = 0.0f;
    self->height.duration = seconds;
    self->height.rate = -self->height.value / self->height.duration;
}

static inline void raiseHeight(boss_Pink *self, f32 height, f32 seconds)
{
    self->height.goal = height;
    self->height.duration = seconds;
    self->height.rate = (height - self->height.value) / self->height.duration;
}

/* The barrier goes away. shielded is a value of its own. */
static inline void dropBarrier(boss_Pink *self)
{
    if (EffectHandle_isAlive(&self->barrier)) {
        EffectHandle_stop(&self->barrier, 1);
        boss_Attachment_start(&self->sounds.barrierVanish);
    }
}

/* Puts an effect to the middle of the body. */
static inline void placeAtBody(boss_Pink *self, boss_Effect *effect)
{
    WorldMatrix body;
    matrixOfBodyMark(&body, boss_Puppet_getModel(self->model), "mark_pnk_center");
    boss_Effect_setPosition(effect, body.row[3].q);
}

/* What a hit does besides the damage: with 1 the boss staggers and falls, with 0 it only flashes. A warp
 * switches it off, and it stays off until the next dance, throwing or laser. */
static inline void allowStagger(boss_Pink *self, s32 on)
{
    boss_HitReaction_setAddsUp(&self->reaction, on);
    boss_HitReaction_setFlinches(&self->reaction, on);
}

/* matching device: add and scaled for vectors that stay in general registers between the steps */
static inline s128 addWords(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 subWords(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 scaleWords(s128 v, f32 factor) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, factor, (Vec)v); }

/* Creates one of the three waves of a dance, 10 above and 10 in front of the boss. */
static inline void shootWave(boss_Pink *self, Octaword *name, const char *kind, u128 direction)
{
    s128 place = (s128 &)self->origin;
    place = addWords(place, (s128)simd_Vector_make(0.0f, 10.0f, 0.0f, 0.0f));
    place = addWords(place, scaleWords((s128)direction, 10.0f));
    octawordFromText(name, "test");
    Paralyzer_create(name, kind, (u128)place, direction, self);
}

/* matching device: the turn is made in one matrix and copied to another. */
static inline void setTurn(WorldMatrix *out, WorldMatrix *work, f32 radians)
{
    Matrix_construct(work);
    f32 s = fastSin(radians);
    f32 c = fastCos(radians);
    u128 x = simd_Vector_make(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    work->row[0].q = x;
    work->row[1].q = y;
    work->row[2].q = z;
    work->row[3].q = w;
    *out = *work;
}

static inline const Quadword &elementAt(Quadword *first, s32 index) { return first[index]; }

extern "C" {

/* PINK_DANCE, the first half of the fight: the boss dances at one of its places on the stage. Half a second after a dance
 * began it may send out three waves that paralyze the player (a chance of 100 in 270, not while the player is in state
 * 0x1C). It warps to another place as soon as the player is nearer than 35 or the genie nearer than 50; otherwise the next
 * state comes when the motion ends. */
void boss_Pink_stateDance(boss_Pink *self)
{
    char motion[16];
    DanceWeights weights;
    /* matching device: the unused names keep the place on the stack that the game leaves before each used one */
    Octaword unused0, name0;
    WorldMatrix turnA, turnB;
    Octaword unused1, name1, unused2, name2;
    switch (self->activeStep()) {
    case 0: {
        /* one of the nine dances, the first ones more often */
        static const DanceWeights danceWeights = {{150, 150, 100, 100, 50, 50, 50, 50, 50}};
        weights = danceWeights;
        sprintf(motion, "DANCE%d", boss_pickWeighted(weights.weight, 9) + 1);
        ((PinkPuppet *)self->model)->blendTime = 0.3f;
        boss_Puppet_play(self->model, motion);
        boss_bossBase_advance(self, BOSS_STEP);
        allowStagger(self, 1);
        break;
    }
    case 1:
        if (boss_bossBase_getTime(self, BOSS_STEP) >= 0.5f) {
            boss_bossBase_advance(self, BOSS_STEP);
            Entity *player = getPlayer();
            PlayerPart *part = (PlayerPart *)player->query(boss_Pink_namePlayer);
            if (part && part->getState() != 0x1C && Random_int(gameRandom, 0, 270) < 100) {
                u128 forward = boss_getDirectionToPlayer((u128 &)self->origin);
                shootWave(self, &name0, "pink_paralyzer", forward);
                setTurn(&turnA, &turnB, 0.4f);
                u128 left = multiplyMatrixVector(&turnA, forward);
                shootWave(self, &name1, "pink_paralyzer_silent", left);
                setTurn(&turnB, &turnA, -0.4f);
                u128 right = multiplyMatrixVector(&turnB, forward);
                shootWave(self, &name2, "pink_paralyzer_silent", right);
            }
        }
        /* fall through */
    case 2:
        s32 index = Random_int(gameRandom, 0, self->standPoints.positions.finish - self->standPoints.positions.start);
        (Quadword &)self->warpGoal = elementAt(self->standPoints.positions.start, index);
        if (boss_getDistanceToPlayer((u128 &)self->origin) < 35.0f && boss_bossBase_getTime(self, BOSS_STATE) >= 0.5f)
            boss_bossBase_setState(self, PINK_WARP, true);
        f32 genieDistance = boss_getDistanceToGenie((u128 &)self->origin);
        if (genieDistance != 0.0f && genieDistance <= 50.0f)
            boss_bossBase_setState(self, PINK_WARP, true);
        if (boss_Puppet_hasPlayed(self->model, 0)
            || boss_Puppet_getLength(self->model, 0) - boss_Puppet_getTime(self->model, 0) < 2.0f * self->frameTime)
            boss_bossBase_setState(self, boss_Pink_chooseNextState(self), true);
        else if (boss_isGenieDancing() && boss_isInGenieReach((u128 &)self->origin))
            boss_bossBase_setState(self, PINK_GENIE_DANCE, true);
        break;
    }
}

/* PINK_WARP: the boss fades away and appears again at warpGoal. The barrier goes away on the way. */
void boss_Pink_stateWarp(boss_Pink *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: /* the smoke; nothing to do if it stands there already */
        if (!isSame((u128 &)self->origin, (u128 &)self->warpGoal)) {
            self->unknown_7B = false;
            allowStagger(self, 0);
            if (self->opacity.value == 0.0f) {
                boss_bossBase_setStep(self, 2);
            } else {
                placeAtBody(self, &self->effects.vanish);
                boss_Attachment_start(&self->effects.vanish);
                boss_Attachment_start(&self->sounds.vanish);
                boss_bossBase_advance(self, BOSS_STEP);
                self->stepDelay = 0.3f;
            }
        } else {
arrived:
            self->unknown_7B = true;
            boss_bossBase_setState(self, boss_Pink_chooseNextState(self), true);
        }
        break;
    case 4:
        goto arrived;
    case 1: /* fades away */
        fadeOutOpacity(self, 0.1f);
        boss_Lamp_show(&self->aura, 0);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.15f;
        break;
    case 2: /* the smoke at the new place */
        (u128 &)self->origin = (u128 &)self->warpGoal;
        boss_Attachment_start(&self->sounds.appear);
        boss_Attachment_startAfterFrames(&self->effects.appear, 1);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.3f;
        break;
    case 3: { /* appears and looks to the audience */
        f32 opaque = 1.0f;
        s128 xy = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 zw = m2c_ee_ppacw_bits(0.0f, opaque);
        s128 forward = m2c_ee_ppacw(zw, xy);
        s128 zero = m2c_ee_ppacw(xy, xy);
        (s128 &)self->direction = forward;
        (s128 &)self->unknown_130 = zero;
        dropBarrier(self);
        self->shielded = false;
        self->opacity.goal = opaque;
        f32 duration = 0.5f;
        self->opacity.duration = duration;
        self->unknown_7B = true;
        self->opacity.rate = (opaque - self->opacity.value) / duration;
        boss_Lamp_show(&self->aura, 1);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = duration;
        break;
    }
    }
}

/* PINK_DEFEATED: the boss lies on the stage and all other enemies die. In the story the picture turns black and
 * boss_DemoProxy takes over; in the three modes in which a boss is fought again, the player has to catch the boss with the net. */
void boss_Pink_stateDefeated(boss_Pink *self)
{
    switch (self->activeStep()) {
    case -1:
    case 4: /* waits for the net */
        break;
    case 0: /* falls, white flash */
        if (boss_isPlayerAlive() == 0) {
            boss_bossBase_setState(self, PINK_READY, true);
        } else {
            boss_bossBase_advance(self, BOSS_STEP);
            boss_Puppet_play(self->model, "KO");
            boss_Attachment_start(&self->effects.defeat);
            boss_Sound *voice = &self->sounds.iyahn;
            if (self->transformed) {
                asm("" : "+r"(self) :  : "memory");     /* matching device: no address from before this point is used again */
                voice = &self->sounds.gyaaa;
            }
            boss_Attachment_start(voice);
            asm volatile("" ::: "memory");              /* matching device: the constants come after the call */
            screenGhost_start(2.0f, 0.4f);
            boss_resetPlayCamera(0.2f);
            self->height.goal = 0.0f;
            f32 zero = self->height.goal;
            f32 duration = 0.5f;
            self->height.duration = duration;
            self->height.rate = -self->height.value / duration;
            boss_holdPlayer();
            boss_setEnemiesAllowed(0);
            screenFade_toWhite(0.8f);
            boss_beginFlagEvent();
            self->stepDelay = 1.0f;
            boss_Attachment_stop(&self->sounds.laserCharge);
            boss_Attachment_stop(&self->sounds.laserShot);
            boss_Attachment_stop(&self->sounds.laserEnd);
            boss_Attachment_stop(&self->sounds.electricCharge);
            boss_Attachment_stop(&self->sounds.electricShot);
            self->opacity.duration = zero;
            asm volatile("" : : : "memory");            /* matching device: keeps the order of the two stores */
            self->opacity.value = 1.0f;
        }
        break;
    case 1: { /* onto the ground, behind the white picture */
        WorldMatrix hit;
        /* matching device: t7 holds the zero for both halves before it takes the lower half */
        register s32 zero asm("t7") = 0;
        register s32 fifty asm("t6") = 0x42480000;      /* 50.0f */
        s128 zw = m2c_ee_ppacw_bits(zero, zero);
        s128 xy = m2c_ee_ppacw_bits(fifty, zero);
        s128 down = m2c_ee_ppacw(zw, xy);
        s128 from = (s128 &)self->origin;
        LineHit_construct((RayHit *)&hit, (u128)from, (u128)subWords(from, down), 0, 0, 0);
        if (((RayHit *)&hit)->hit)
            (u128 &)self->origin = ((RayHit *)&hit)->point;
        screenFade_fromWhite(0.5f);
        boss_endFlagEvent();
        s32 *kinds = (s32 *)&hit.row[3];
        EntityKinds_constructFromFour(kinds, ENTITY_ENEMY, 0, 0, 0);
        entities_killKinds(*kinds);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 3.0f;
    }
        /* fall through */
    case 2: /* cries, and either waits for the net or goes on to the demo */
        boss_Attachment_start(&self->sounds.ueen);
        if (gameProgress_isSecondRound() != 0 || gameProgress_isSurvival() != 0 || gameMode_isTimeAttack() != 0) {
            boss_releasePlayer();
            boss_bossBase_setStep(self, 4);
        } else {
            boss_bossBase_advance(self, BOSS_STEP);
            self->stepDelay = 0.5f;
            screenFade_toBlack(0.5f);
            boss_beginFlagEvent();
        }
        break;
    case 3:
        boss_endFlagEvent();
        boss_DemoProxy_construct((boss_DemoProxy *)_Znwj(sizeof(boss_DemoProxy)));
        break;
    }
}

}

/* Whether another place has to be drawn: the genie would reach the boss there. */
static inline bool drawAgain(boss_Pink *self, s32 tries)
{
    /* matching device: the answer stays in s2 during the call and is read back as a byte */
    register bool again asm("s2") = false;
    if (boss_isInGenieReach((u128 &)self->warpGoal) && tries < 5)
        again = true;
    register s32 result asm("t7") = (u8)again;
    return result;
}

static inline void moveForward(boss_Pink *self)
{
    self->origin = add(self->origin, scaled(scaled(self->direction, self->chaseSpeed), self->frameTime));
}

/* PINK_CHASE: the boss flies at the player behind its barrier, 80 units per second, and slowly turns after him. The attack ends
 * after three seconds, 30 before a wall, when it has passed the player or when it has hit him. Then the boss brakes, disappears
 * and warps: in the second half to its pillars, in the first to a place that the dance of the genie does not reach. */
extern "C" void boss_Pink_stateChase(boss_Pink *self)
{
    boss_EffectHandle effect;
    Octaword copy, name;
    RayHit hit;
    WorldMatrix body;
    switch (self->activeStep()) {
    case 0: /* takes off; the angry face comes only in the first half */
        self->direction = (Vec)boss_getDirectionToPlayer((u128)self->origin);
        boss_Puppet_play(self->model, "FrontS");
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        setOpacity(self, 1.0f);
        self->chaseSpeed = 80.0f;
        if (!EffectHandle_isAlive(&self->barrier)) {
            octawordFromText(&name, "fx_bs4_barrier_m");
            /* matching device: s2 is taken here, so that the boss stays in s1 */
            register s32 reserved asm("s2");
            asm volatile("" : "=r"(reserved));
            copy = name;
            effects_playScaled(&effect, &copy, (u128)self->origin, simd_Vector_make(0.5f, 0.5f, 0.5f, 0.0f));
            self->barrier = effect;
            boss_Attachment_start(&self->sounds.barrierAppear);
        }
        self->shielded = true;
        self->unknown_7B = false;
        boss_Attachment_start(&self->sounds.barrierAppear);
        self->hasHitPlayer = false;
        if (self->transformed) {
            boss_Attachment_start(&self->sounds.gora);
        } else {
            boss_Attachment_start(&self->sounds.kuchipaku);
            boss_Pink_showFace(self, PINK_FACE_ANGRY);
        }
        boss_Attachment_start(&self->sounds.bodyAttack);
        break;
    case 1: {
        /* matching device: the way of this frame is worked out in vf1 before it is added */
        register Vec way asm("vf1") = self->direction;
        way = __builtin_mips5900_vmulf(15, way, self->chaseSpeed, way);
        way = __builtin_mips5900_vmulf(15, way, self->frameTime, way);
        self->origin = __builtin_mips5900_vadd(15, self->origin, way, way);
        if (boss_getCosine((u128)self->direction, boss_getDirectionToPlayer((u128)self->origin)) < 0.0f)
            boss_bossBase_advance(self, BOSS_STEP);     /* flew past the player */
        Vec from = add(self->origin, (Vec)vector(0.0f, 5.0f, 0.0f, 0.0f));
        Vec to = add(from, scaled(self->direction, 30.0f));
        LineHit_construct(&hit, (u128)from, (u128)to, self, 0, 0);
        if (hit.hit)
            boss_bossBase_advance(self, BOSS_STEP);     /* a wall */
        if (boss_bossBase_getTime(self, BOSS_STEP) >= 3.0f)
            boss_bossBase_advance(self, BOSS_STEP);
        if (self->hasHitPlayer == true)
            boss_bossBase_advance(self, BOSS_STEP);
        Vec wanted = (Vec)boss_getDirectionToPlayer((u128)self->origin);
        self->direction = add(scaled(scaled(sub(wanted, self->direction), 1.5f), self->frameTime), self->direction);
        self->direction = normalized(self->direction);
        /* once more towards the player, now up and down as well */
        /* matching device: two values share vf2, one after the other */
        register Vec toPlayer asm("vf2") = sub((Vec)boss_getPlayerPosition(), self->origin);
        Vec look = normalized(toPlayer);
        asm("" : "+j"(look) : "j"(toPlayer));
        register Vec old asm("vf2") = self->direction;
        Vec turn = sub(look, old);
        turn = scaled(scaled(turn, 1.5f), self->frameTime);
        self->direction = add(turn, old);
        break;
    }
    case 2:
        matrixOfBodyMark(&body, boss_Puppet_getModel(self->model), "mark_pnk_center");
        boss_Effect_setPosition(&self->effects.vanish, body.row[3].q);
        boss_Attachment_start(&self->effects.vanish);
        boss_Attachment_start(&self->sounds.vanish);
        self->unknown_7B = false;
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 3: /* brakes and disappears */
        moveForward(self);
        self->chaseSpeed -= self->frameTime * 160.0f;
        matrixOfBodyMark(&body, boss_Puppet_getModel(self->model), "mark_pnk_center");
        boss_Effect_setPosition(&self->effects.vanish, body.row[3].q);
        if (boss_bossBase_getTime(self, BOSS_STEP) >= 0.3f) {
            fadeOutOpacity(self, 0.25f);
            boss_Lamp_show(&self->aura, 0);
            boss_bossBase_advance(self, BOSS_STEP);
            dropBarrier(self);
            self->shielded = false;
            self->unknown_7B = false;
        }
        break;
    case 4:
        moveForward(self);
        self->chaseSpeed -= self->frameTime * 160.0f;
        matrixOfBodyMark(&body, boss_Puppet_getModel(self->model), "mark_pnk_center");
        boss_Effect_setPosition(&self->effects.vanish, body.row[3].q);
        if (self->chaseSpeed <= 0.0f) {
            self->chaseSpeed = 0.0f;
            setOpacity(self, 0.0f);
            boss_Lamp_show(&self->aura, 0);
            self->unknown_7B = true;
            if (self->transformed) {
                (u128 &)self->warpGoal = boss_Pink_throwPlace;
                boss_bossBase_setState(self, PINK_WARP, true);
            } else {
                self->direction = (Vec)vector(0.0f, 0.0f, 1.0f, 0.0f);
                boss_bossBase_setState(self, boss_Pink_chooseNextState(self), true);
                boss_Puppet_play(self->model, "WAIT");
                boss_Pink_showFace(self, PINK_FACE_SWEET);
                self->stepDelay = 3.0f;
                s32 tries = 0;
                do {
                    s32 index = Random_int(gameRandom, 0,
                                              self->standPoints.positions.finish - self->standPoints.positions.start);
                    (u128 &)self->warpGoal = *(u128 *)((u8 *)self->standPoints.positions.start + (index << 4));
                    ++tries;
                } while (drawAgain(self, tries));
            }
        }
        break;
    case 5:
        break;
    }
}

extern "C" {

/* PINK_DAMAGE: the boss staggers and cannot be hit until the motion is over. A chase follows. */
void boss_Pink_stateDamage(boss_Pink *self)
{
    switch (self->activeStep()) {
    case 0:
        boss_Puppet_play(self->model, "Damage");
        boss_Attachment_start(&self->effects.damage);
        boss_bossBase_advance(self, BOSS_STEP);
        self->unknown_7B = false;
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        return;
    case -1:
        return;
    case 1:
        boss_bossBase_setState(self, boss_Pink_chooseNextState(self), true);
        return;
    }
}

/* PINK_DAMAGE_2: the same after a hard hit; the boss falls out of the air and rises again slowly. */
void boss_Pink_stateDamage2(boss_Pink *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: {
        boss_Puppet_play(self->model, "Damage2");
        boss_Attachment_start(&self->effects.damage);
        boss_bossBase_advance(self, BOSS_STEP);
        bool *awaitsMotion = &self->awaitsMotion;
        self->awaitedMotion = 0;
        self->unknown_7B = false;
        lowerHeight(self, 0.5f);
        *awaitsMotion = true;
        break;
    }
    case 1:
        raiseHeight(self, 5.0f, 8.0f);
        boss_bossBase_setState(self, boss_Pink_chooseNextState(self), true);
        break;
    }
}

}

extern "C" {

/* PINK_ELECTRIC: three volleys of six electric balls towards the player or, if there is one, towards the genie. Between
 * two volleys the boss warps to a new place at elecWarpDistance from its target. From second 140 of the song on this attack
 * is the last one: it goes on until second 146, without counting. */
void boss_Pink_stateElectric(boss_Pink *self)
{
    boss_EffectHandle effect;
    Octaword copy, name;
    WorldMatrix body;
    f32 opacity;
    f32 songTime;
    /* matching device: the delay stays in f20 */
    register f32 delay asm("$f20");
    u128 direction;
    u128 newDirection;
    s32 left;
    s32 step;
    boss_EffectHandle *barrier;
    boss_Effect *vanish;
    boss_Effect *appear;
    boss_EffectHandle *lastBarrier;
    u128 *look;

    step = -1;
    delay = 0.5f;
    if (!self->awaitsMotion && !(self->stepDelay > 0.0f))
        step = self->step;
    switch (step) {
    case 0: /* raises the barrier */
        opacity = self->opacity.value;
        if (opacity != 1.0f) {
            f32 duration = 0.5f;    /* matching device: not taken from delay */
            self->opacity.goal = 1.0f;
            self->opacity.duration = duration;
            self->opacity.rate = (1.0f - opacity) / duration;
            boss_Lamp_show(&self->aura, 1);
        }
        boss_Puppet_play(self->model, "Elec");
        boss_bossBase_advance(self, BOSS_STEP);
        self->volleysLeft = 3;
        if (EffectHandle_isAlive(&self->barrier) == 0) {
            octawordFromText(&name, "fx_bs4_barrier_m");
            copy = name;
            effects_playScaled(&effect, &copy, (u128 &)self->origin, simd_Vector_make(0.5f, 0.5f, 0.5f, 0.0f));
            self->barrier = effect;
            boss_Attachment_start(&self->sounds.barrierAppear);
        }
        self->unknown_7B = false;
        self->shielded = true;
        boss_Attachment_start(&self->sounds.barrierAppear);
        break;

    case 1: /* turns to the target until the motion has come to the throw */
        look = (u128 *)&self->direction;
        if (boss_isGenieThere() != 0)
            direction = boss_getDirection((u128 &)self->origin, boss_getGeniePosition());
        else
            direction = boss_getDirectionToPlayer((u128 &)self->origin);
        *look = boss_rotateToward((u128 &)self->direction, direction, 0.8f);
        if (boss_Puppet_hasPlayed(self->model, "Elec0") != 0)
            boss_bossBase_advance(self, BOSS_STEP);
        break;

    case 2: /* the barrier falls: now the boss can be hit */
        barrier = &self->barrier;
        boss_Puppet_play(self->model, "Elec1");
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.6f;
        if (EffectHandle_isAlive(barrier) != 0) {
            EffectHandle_stop(barrier, 1);
            boss_Attachment_start(&self->sounds.barrierVanish);
        }
        self->shielded = false;
        self->unknown_7B = true;
        boss_Attachment_start(&self->sounds.electricCharge);
        break;

    case 3: /* shoots */
        boss_Pink_shootElectricBalls(self);
        boss_Attachment_start(&self->sounds.electricShot);
        boss_Attachment_start(&self->sounds.electricAttack);
        boss_Attachment_start(boss_pickSound(0, &self->sounds.konoboke, &self->sounds.kotchizya, &self->sounds.odorega, 0, 0));
        songTime = self->songTime;
        left = self->volleysLeft - 1;
        self->volleysLeft = left;
        if (140.0f <= songTime ? 146.0f <= songTime : left <= 0) {
            boss_bossBase_setStep(self, 8);
            self->awaitedMotion = 0;
            self->awaitsMotion = true;
        } else {
            boss_bossBase_advance(self, BOSS_STEP);
            self->stepDelay = delay;
        }
        break;

    case 4: /* warps */
        vanish = &self->effects.vanish;
        boss_Attachment_start(&self->sounds.vanish);
        matrixOfBodyMark(&body, boss_Puppet_getModel(self->model), "mark_pnk_center");
        boss_Effect_setPosition(vanish, body.row[3].q);
        boss_Attachment_start(vanish);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.3f;
        break;

    case 5:
        fadeOutOpacity(self, 0.2f);
        boss_Lamp_show(&self->aura, 0);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.3f;
        break;

    case 6:
        look = (u128 *)&self->direction;
        (u128 &)self->origin = boss_Pink_findSpotAround(self, self->elecWarpDistance);
        if (boss_isGenieThere() != 0)
            newDirection = boss_getDirection((u128 &)self->origin, boss_getGeniePosition());
        else
            newDirection = boss_getDirectionToPlayer((u128 &)self->origin);
        *look = newDirection;
        boss_Attachment_start(&self->sounds.appear);
        appear = &self->effects.appear;
        matrixOfBodyMark(&body, boss_Puppet_getModel(self->model), "mark_pnk_center");
        boss_Effect_setPosition(appear, body.row[3].q);
        boss_Attachment_startAfterFrames(appear, 1);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.3f;
        break;

    case 7: /* and shoots again */
        boss_bossBase_setStep(self, 2);
        fadeInOpacity(self, 0.22f);
        boss_Lamp_show(&self->aura, 1);
        self->stepDelay = 0.3f;
        break;

    case 8:
        lastBarrier = &self->barrier;
        if (EffectHandle_isAlive(lastBarrier) != 0) {
            EffectHandle_stop(lastBarrier, 1);
            boss_Attachment_start(&self->sounds.barrierVanish);
        }
        self->unknown_7B = true;
        self->shielded = false;
        boss_Puppet_play(self->model, "WAIT");
        (u128 &)self->warpGoal = boss_Pink_throwPlace;
        boss_bossBase_setState(self, PINK_WARP, true);
        break;
    }
}

/* PINK_CAUGHT: the boss trembles for a moment, then it is drawn out long and thin, spins four times and is gone after 1.3
 * seconds. */
void boss_Pink_stateCaught(boss_Pink *self)
{
    f32 time = boss_bossBase_getTime(self, BOSS_STATE);
    if (time < 0.3f) {
        f32 angle = fastSin(time * 5.235987f) * 6.2831855f;
        f32 width = 1.25f - fastCos(angle) * 0.25f;
        f32 height = fastCos(angle) * 0.25f + 0.75f;
        (u128 &)self->scale = vector(width, height, width, 1.0f);
    } else if (time < 0.9f) {
        (u128 &)self->scale = vectorOf(1.0f);
    } else if (time < 1.3f) {
        Puppet_setContext(self->model, 11);
        f32 angle = (time - 0.9f) * 3.9269905f;     /* 0 to a quarter turn */
        f32 side = fastCos(angle);
        f32 width = side * side * 0.5f;
        f32 upright = fastCos(angle);
        f32 height = 4.0f - upright * upright * 3.0f;
        (u128 &)self->scale = vector(width, height, width, 1.0f);
        Puppet_setAngle(self->model, (1.0f - fastCos(angle)) * 25.132742f);
        (u128 &)self->direction = ((PinkPuppet *)self->model)->direction;
    } else {
        Entity_kill(self);
        asm("");    /* matching device: keeps the call from becoming a jump */
    }
}

/* PINK_THROW: the boss stands in front of its four pillars, untouchable behind the barrier. They rise into the air, and four
 * others fall onto the stage and jump around. Then it needs five seconds to come to itself: the best time to hit it. */
void boss_Pink_stateThrow(boss_Pink *self)
{
    u128 place = vectorZwFirst(0.0f, 13.0f, -250.0f, 1.0f);
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: {
        boss_HitReaction_setAddsUp(&self->reaction, 1);
        boss_HitReaction_setFlinches(&self->reaction, 1);
        self->opacity.value = 1.0f;
        self->opacity.duration = 0.0f;
        boss_bossBase_advance(self, BOSS_STEP);
        (u128 &)self->origin = place;
        /* matching device: xy first; the pair of zeros is used for both vectors */
        s128 xy = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 zw = m2c_ee_ppacw_bits(0.0f, 1.0f);
        (s128 &)self->direction = m2c_ee_ppacw(zw, xy);
        (s128 &)self->unknown_130 = m2c_ee_ppacw(xy, xy);
        boss_Puppet_play(self->model, "ObjAttack");
        if (!EffectHandle_isAlive(&self->barrier)) {
            boss_EffectHandle effect;
            Octaword name;
            Octaword original = Octaword_fromText("fx_bs4_barrier_m");
            name = original;
            effects_playScaled(&effect, &name, (u128 &)self->origin, simd_Vector_make(0.5f, 0.5f, 0.5f, 0.0f));
            self->barrier = effect;
            boss_Attachment_start(&self->sounds.barrierAppear);
        }
        self->unknown_7B = false;
        self->shielded = true;
        boss_Attachment_start(&self->sounds.barrierAppear);
        boss_Attachment_start(&self->effects.magicCircle);
        boss_switchCamera("far", 1.0f);
        self->stepDelay = 1.5f;
        break;
    }
    case 1: { /* the pillars rise */
        f32 zero = 0.0f;
        self->cooldown = 3.0f;
        boss_Cutin_create("UI_pnk_cutin1_m", 1, 1.5f);
        boss_Attachment_startAfter(&self->sounds.ikinone, 1.6f);
        boss_GimmickManager *gimmicks = self->gimmicks;
        boss_Attachment_start(&gimmicks->pillarsRise);
        gimmicks->pillars[0]->pause = zero;
        boss_bossBase_setState(gimmicks->pillars[0], PILLAR_RISE, true);
        gimmicks->pillars[1]->pause = zero;
        boss_bossBase_setState(gimmicks->pillars[1], PILLAR_RISE, true);
        gimmicks->pillars[2]->pause = zero;
        boss_bossBase_setState(gimmicks->pillars[2], PILLAR_RISE, true);
        gimmicks->pillars[3]->pause = zero;
        boss_bossBase_setState(gimmicks->pillars[3], PILLAR_RISE, true);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 2.5f;
        break;
    }
    case 2: { /* four come down */
        boss_Attachment_stop(&self->effects.magicCircle);
        boss_Attachment_start(&self->sounds.daryaa);
        void *memory = _Znwj(sizeof(boss_ThrowObjectPink));
        boss_ThrowObjectPink_construct((boss_ThrowObjectPink *)memory, vectorZwFirst(-50.0f, 100.0f, -200.0f, 0.0f), self);
        memory = _Znwj(sizeof(boss_ThrowObjectPink));
        boss_ThrowObjectPink_construct((boss_ThrowObjectPink *)memory, vectorZwFirst(-20.0f, 100.0f, -200.0f, 0.0f), self);
        memory = _Znwj(sizeof(boss_ThrowObjectPink));
        boss_ThrowObjectPink_construct((boss_ThrowObjectPink *)memory, vectorZwFirst(20.0f, 100.0f, -200.0f, 0.0f), self);
        memory = _Znwj(sizeof(boss_ThrowObjectPink));
        boss_ThrowObjectPink_construct((boss_ThrowObjectPink *)memory, vectorZwFirst(50.0f, 100.0f, -200.0f, 0.0f), self);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.5f;
        break;
    }
    case 3:
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        break;
    case 4: /* out of breath */
        dropBarrier(self);
        self->unknown_7B = true;
        self->shielded = false;
        boss_Puppet_play(self->model, "ObjAttackDown");
        boss_bossBase_advance(self, BOSS_STEP);
        boss_bossBase_setState(self->gimmicks, GIMMICKS_SINK_PILLARS, true);
        self->stepDelay = 5.0f;
        break;
    case 5:
        boss_switchCamera("near", 2.0f);
        boss_bossBase_setState(self, boss_Pink_chooseNextState(self), true);
        break;
    }
}

}

/* A ray hit that is asked the other way round. */
struct PaddedRayHit : RayHit {
    bool missed() const { return !hit; }
} __attribute__((aligned(16)));

/* One float of a vector: the vector and the number of the axis. */
struct Component {
    u128 *value;
    s32 axis;
};

extern "C" {
extern s8 D_0072C6F0;       /* whether boss_Pink_laserAim has been constructed */
}

/* PINK_LASER: a camera shows the boss from near while the light in its hands grows. Then a ray comes out of the left hand
 * for five seconds; it follows the player with a delay (2.5 times the distance per second). */
extern "C" void boss_Pink_stateLaser(boss_Pink *self)
{
    WorldMatrix hand;
    boss_EffectHandle effect;
    Octaword copy, name;
    PaddedRayHit ground;
    Component readY, writeY;
    WorldMatrix source;
    Matrix_construct(&hand);
    if (!D_0072C6F0)
        D_0072C6F0 = 1;
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: {
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Puppet_play(self->model, "Counter");
        if (!EffectHandle_isAlive(&self->barrier)) {
            octawordFromText(&name, "fx_bs4_barrier_m");
            copy = name;
            effects_playScaled(&effect, &copy, (u128 &)self->origin, simd_Vector_make(0.5f, 0.5f, 0.5f, 0.0f));
            self->barrier = effect;
            boss_Attachment_start(&self->sounds.barrierAppear);
        }
        self->unknown_7B = false;
        self->shielded = true;
        boss_Attachment_start(&self->sounds.barrierAppear);
        boss_Attachment_startAfter(&self->effects.fingerLeft, 2.2f);
        boss_Attachment_startAfter(&self->effects.fingerRight, 2.2f);
        boss_Attachment_start(&self->effects.magicCircle);
        boss_Attachment_start(&self->sounds.soryaa);
        boss_Attachment_start(&self->sounds.laserCharge);
        boss_holdPlayer();
        boss_Util_MotionCamera *camera = (boss_Util_MotionCamera *)_Znwj(sizeof(boss_Util_MotionCamera));
        boss_Util_MotionCamera_constructOne(camera, "cam_sp4_laser_m", "cam_sp4_laser");
        self->camera = camera;
        stageCommand_beginModelEvent(&self->cameraHold);
        boss_switchCamera("CtrlCam", 0.5f);
        boss_setEnemiesAllowed(0);
        break;
    }
    case 1: /* until the camera has made its way */
        if (self->camera->ended) {
            boss_DemoEvent_end(&self->cameraHold);
            boss_Util_MotionCamera_remove(self->camera);
            boss_bossBase_advance(self, BOSS_STEP);
            boss_switchCamera("near", 0.5f);
            boss_setEnemiesAllowed(1);
        }
        break;
    case 2: { /* sinks to the ground by 0.2 in each frame */
        u128 *origin = (u128 *)&self->origin;
        castRay(&ground, add(self->origin, (Vec)vector(0, 10, 0, 0)), add(self->origin, (Vec)vector(0, -1, 0, 0)), 0, 0, 0);
        if (ground.missed()) {
            readY.value = origin;
            readY.axis = 1;
            f32 height = lane((u128 &)self->origin, readY.axis);
            writeY.value = origin;
            writeY.axis = 1;
            (u128 &)self->origin = simd_Vector_with((u128 &)self->origin, writeY.axis, height - 0.2f);
        }
        if (boss_Puppet_hasPlayed(self->model, 0))
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 3: { /* the ray begins */
        boss_Attachment_stop(&self->effects.fingerLeft);
        boss_Attachment_stop(&self->effects.fingerRight);
        boss_HitReaction_setAddsUp(&self->reaction, 1);
        boss_HitReaction_setFlinches(&self->reaction, 1);
        dropBarrier(self);
        self->shielded = false;
        self->unknown_7B = true;
        boss_LaserPink *laser = (boss_LaserPink *)_Znwj(sizeof(boss_LaserPink));
        boss_LaserPink_construct(laser, self);
        self->laser = laser;
        boss_Pink_laserAim = (Vec)boss_getPlayerPosition();
        boss_Attachment_start(&self->sounds.laserShot);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 4: {
        matrixOfMark(&source, self->model, "mark_pnk_fingerL");
        hand = source;
        Vec player = (Vec)boss_getPlayerPosition();
        Vec lift = (Vec)vector(0, 5, 0, 0);
        Vec way = __builtin_mips5900_vsub(15, player, boss_Pink_laserAim, player);
        f32 frameTime = self->frameTime;
        way = __builtin_mips5900_vmulf(15, way, 2.5f, way);
        way = __builtin_mips5900_vmulf(15, way, frameTime, way);
        boss_Pink_laserAim
            = __builtin_mips5900_vadd(15, boss_Pink_laserAim, way, boss_Pink_laserAim);
        Vec aim = __builtin_mips5900_vadd(15, boss_Pink_laserAim, lift, lift);
        aim = __builtin_mips5900_vsub(15, aim, (Vec)hand.row[3].q, aim);
        /* the same as normalized; matching device: written out, because the pointer to the laser is loaded in between */
        Vec square = __builtin_mips5900_vmul(15, aim, aim, aim);
        square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
        square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
        (s128 &)self->laser->direction = (s128)__builtin_mips5900_vmulf(
            15, aim, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, square, 1)), aim);
        (u128 &)self->laser->start = (u128 &)self->laser->origin = hand.row[3].q;
        (u128 &)self->direction
            = boss_slerpDirection((u128 &)self->direction, boss_getDirectionToPlayer((u128 &)self->origin), frameTime + frameTime);
        if (boss_bossBase_getTime(self, BOSS_STEP) > 5.0f) {
            boss_Attachment_stop(&self->effects.magicCircle);
            boss_bossBase_setState(self->laser, LASER_END, true);
            self->laser = 0;
            boss_Attachment_start(&self->sounds.laserEnd);
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    }
    case 5:
        boss_bossBase_setState(self, boss_Pink_chooseNextState(self), true);
        break;
    }
}

extern "C" {

/* PINK_START: a first motion, while the curtain opens and the song begins. */
void boss_Pink_stateStart(boss_Pink *self)
{
    switch (self->activeStep()) {
    case 0:
        boss_Puppet_play(self->model, "DANCE0");
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        boss_bossBase_setState(self->gimmicks, GIMMICKS_START, true);
        boss_Pink_showFace(self, PINK_FACE_SWEET);
        self->showsMonkey = true;
        return;
    case 1:
        boss_bossBase_setState(self, PINK_DANCE, true);
        return;
    }
}

/* PINK_WAIT_TRANSFORM: the boss fades away and comes back only at second 96 of the song. */
void boss_Pink_stateWaitTransform(boss_Pink *self)
{
    switch (self->activeStep()) {
    case 0:
        self->unknown_7B = false;
        allowStagger(self, 0);
        if (self->opacity.value == 0.0f) {
            boss_bossBase_setStep(self, 2);
        } else {
            placeAtBody(self, &self->effects.vanish);
            boss_Attachment_start(&self->effects.vanish);
            boss_Attachment_start(&self->sounds.vanish);
            boss_bossBase_advance(self, BOSS_STEP);
            self->stepDelay = 0.3f;
        }
        break;
    case 1:
        *(s32 *)&self->opacity.goal = 0;
        self->opacity.duration = 0.1f;
        self->opacity.rate = -self->opacity.value / 0.1f;
        boss_Lamp_show(&self->aura, 0);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.15f;
        break;
    case 2:
        self->unknown_7B = false;
        if (self->songTime >= 96.0f)
            boss_bossBase_setState(self, PINK_TRANSFORM, true);
        break;
    }
}

/* PINK_TRANSFORM: the boss gets its angry face and the rough voice, with a camera of its own. The bright lights of the stage go
 * out. After this it attacks. */
void boss_Pink_stateTransform(boss_Pink *self)
{
    boss_EffectHandle effect;
    Octaword copy, name;
    WorldMatrix body;
    switch (self->activeStep()) {
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        (u128 &)self->origin = vectorZwFirst(0.0f, 13.0f, -250.0f, 0.0f);
        if (EffectHandle_isAlive(&self->barrier) == 0) {
            octawordFromText(&name, "fx_bs4_barrier_m");
            copy = name;
            effects_playScaled(&effect, &copy, (u128 &)self->origin, simd_Vector_make(0.5f, 0.5f, 0.5f, 0));
            self->barrier = effect;
            boss_Attachment_start(&self->sounds.barrierAppear);
        }
        self->unknown_7B = false;
        self->shielded = true;
        boss_Attachment_start(&self->sounds.barrierAppear);
        break;
    case -1:
        break;
    case 1: { /* appears in the middle of the stage */
        boss_Effect *appear = &self->effects.appear;
        boss_EffectHandle *barrier = &self->barrier;
        Skeleton *skeleton = (Skeleton *)boss_Puppet_getModel(self->model);
        /* matching device: the zero of the vectors is loaded next to the store of the flag */
        register s32 zero asm("t6");
        register s32 on asm("t5") = 1;
        asm("move %0,$0\n\tsb %2,48(%1)" : "=&r"(zero) : "r"(skeleton), "r"(on) : "memory");    /* unknown_30 = true */
        s128 zeros = m2c_ee_ppacw_bits(zero, zero);
        (s128 &)self->unknown_130 = m2c_ee_ppacw(zeros, zeros);
        (s128 &)self->direction = m2c_ee_ppacw_bits(m2c_ee_ppacw_bits(zero, 1.0f), zeros);
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        matrixOfBodyMark(&body, boss_Puppet_getModel(self->model), "mark_pnk_center");
        boss_Effect_setPosition(appear, body.row[3].q);
        boss_Attachment_startAfterFrames(appear, 1);
        if (EffectHandle_isAlive(barrier) != 0) {
            EffectHandle_stop(barrier, 1);
            boss_Attachment_start(&self->sounds.barrierVanish);
        }
        self->unknown_7B = false;
        self->shielded = false;
        fadeInOpacity(self, 0.2f);
        break;
    }
    case 2: {
        boss_Puppet_play(self->model, "Metamo");
        boss_Attachment_start(&self->effects.magicCircle);
        boss_Attachment_start(&self->effects.transform);
        boss_Attachment_start(&self->effects.transform2);
        boss_Attachment_startAfter(&self->sounds.transformSpark, 0.1f);
        boss_Pink_showFace(self, PINK_FACE_SWEET);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.5f;
        boss_Attachment_start(&self->sounds.itekomasu);
        boss_Attachment_start(&self->sounds.laserCharge);
        boss_holdPlayer();
        boss_Util_MotionCamera *camera = (boss_Util_MotionCamera *)_Znwj(sizeof(boss_Util_MotionCamera));
        boss_Util_MotionCamera_constructOne(camera, "cam_sp4_hyouhen_m", "cam_sp4_hyouhen");
        self->camera = camera;
        stageCommand_beginModelEvent(&self->cameraHold);
        boss_switchCamera("CtrlCam", 0.5f);
        boss_setEnemiesAllowed(0);
        boss_bossBase_setState(self->gimmicks, GIMMICKS_BREAK, true);
        break;
    }
    case 3:
        boss_Pink_showFace(self, PINK_FACE_ANGRY);
        boss_Attachment_startAfter(&self->sounds.pillarBreak, 3.5f);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 4: /* until the camera has made its way */
        if (self->camera->ended) {
            boss_DemoEvent_end(&self->cameraHold);
            boss_Util_MotionCamera_remove(self->camera);
            boss_bossBase_advance(self, BOSS_STEP);
            boss_switchCamera("near", 0.5f);
            boss_setEnemiesAllowed(1);
        }
        break;
    case 5:
        boss_Attachment_stop(&self->effects.magicCircle);
        self->transformed = true;
        self->unknown_7B = true;
        boss_bossBase_setState(self, PINK_LASER, true);     /* without effect, the next line overwrites it */
        boss_bossBase_setState(self, boss_Pink_chooseNextState(self), true);
        break;
    }
}

}

static inline u128 withHeight(u128 v, f32 height)
{
    s128 low;
    /* matching device: puts the new height beside the old x */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(height), "r"(v));
    return (u128)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), low);
}

static inline u128 withZ(u128 v, f32 z)
{
    s128 high;
    /* matching device: puts the new z beside the old w */
    asm("pextlw %0,%1,%2" : "=r"(high) : "r"(z), "r"(m2c_ee_pcpyud((s128)v, (s128)v)));
    return (u128)m2c_ee_pcpyld(m2c_ee_prot3w(high), (s128)v);
}

static inline s128 withW(s128 v, f32 w) { return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v); }

/* Whether the boss stands at a place; the fourth float does not count. */
static inline s64 standsAt(boss_Pink *self, u128 place)
{
    s128 from = withW((s128)(u128 &)self->origin, 0.0f);
    s128 to = withW((s128)place, 0.0f);
    return m2c_ee_eq128(from, to);
}

/* matching device: an inline function keeps this 1 apart from the one that follows. */
static inline void setHittable(boss_Pink *self, s32 on) { *(u8 *)&self->unknown_7B = on; }

extern "C" {

/* PINK_ENDING: the song is over and the boss still stands. It warps to its pillars and throws the player off the stage with
 * a wave of force; then the curtain closes and the fight begins again with the first half. The health of the boss stays as
 * it is. */
void boss_Pink_stateEnding(boss_Pink *self)
{
    u128 home = vectorZwFirst(0.0f, 13.0f, -250.0f, 1.0f);
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: /* warps to its pillars */
        if (self->opacity.value == 0.0f) {
            boss_bossBase_setStep(self, 2);
        } else if (standsAt(self, home)) {
            boss_bossBase_setStep(self, 4);
        } else {
            allowStagger(self, 0);
            self->unknown_7B = 0;
            placeAtBody(self, &self->effects.vanish);
            boss_Attachment_start(&self->effects.vanish);
            boss_Attachment_start(&self->sounds.vanish);
            boss_bossBase_advance(self, BOSS_STEP);
            self->stepDelay = 0.3f;
        }
        break;
    case 1:
        fadeOutOpacity(self, 0.25f);
        boss_Lamp_show(&self->aura, 0);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.3f;
        break;
    case 2:
        (u128 &)self->origin = home;
        boss_Attachment_start(&self->sounds.appear);
        placeAtBody(self, &self->effects.appear);
        boss_Attachment_startAfterFrames(&self->effects.appear, 1);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.3f;
        break;
    case 3:
        fadeInOpacity(self, 0.25f);
        boss_Lamp_show(&self->aura, 1);
        dropBarrier(self);
        self->shielded = 0;
        setHittable(self, 1);
        (u128 &)self->direction = vectorZwFirst(0.0f, 0.0f, 1.0f, 0.0f);
        (u128 &)self->unknown_130 = vectorZwFirst(0.0f, 0.0f, 0.0f, 0.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        self->awaitedMotion = 0;
        self->awaitsMotion = 1;
        allowStagger(self, 0);
        break;
    case 4: /* until the last seconds of the song */
        self->unknown_7B = 0;
        if (self->songTime > 150.0f || !self->transformed)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 5: { /* the wave of force */
        boss_DemoEvent_reset(&self->cameraHold);
        boss_Attachment_startAfter(&self->effects.power, 0.8f);
        Vec above = add(self->origin, vecZwFirst(0.0f, 25.0f, 0.0f, 0.0f));
        boss_Effect_setPosition(&self->effects.power, (u128)above);
        Vec ahead = normalized(vecZwFirst(0.0f, 0.0f, 1.0f, 0.0f));
        boss_Effect_setDirection(&self->effects.power, (u128)ahead);
        boss_Attachment_startAfter(&self->sounds.spiritRelease, 0.8f);
        stageCommand_beginModelEvent(&self->cameraHold);
        boss_setEnemiesAllowed(0);
        boss_Puppet_play(self->model, "Tobashi");
        self->showsMonkey = 0;
        (Vec &)self->slide.start = self->origin;
        (Vec &)self->slide.goal = vecZwFirst(0.0f, 30.0f, -250.0f, 0.0f);
        self->slide.duration = 4.0f;
        (Vec &)self->slide.velocity = scaled(sub((Vec &)self->slide.goal, (Vec &)self->slide.start), 0.25f);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.8f;
        break;
    }
    case 6: { /* the player flies towards the audience, higher if he is far away */
        boss_Drag *drag = (boss_Drag *)::operator new(sizeof(boss_Drag));
        boss_Drag_construct(drag, getPlayer(), 0, 2.0f);
        if (boss_getDistanceToPlayer((u128 &)self->origin) < 200.0f)
            drag->velocity = vecZwFirst(0.0f, 100.0f, 250.0f, 0.0f);
        else
            drag->velocity = vecZwFirst(0.0f, 60.0f, 100.0f, 0.0f);
        screenGhost_start(2.0f, 0.4f);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 7: { /* and is kept near the edge of the stage */
        boss_holdPlayer();
        (u128 &)self->origin = self->slide.start;
        Point player;
        player.q = boss_getPlayerPosition();
        if (player[2] > -20.0f)
            boss_pushPlayerTo(withZ(boss_getPlayerPosition(), -20.0f));
        if (boss_bossBase_getTime(self, BOSS_STEP) > 2.0f)
            boss_bossBase_setStep(self, 8);
        break;
    }
    case 8:
        boss_switchCamera("near", 4.0f);
        boss_bossBase_setState(self->gimmicks, GIMMICKS_SECOND_HALF_END, true);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 2.0f;
        break;
    case 9:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.5f;
        break;
    case 10:
        boss_bossBase_advance(self, BOSS_STEP);
        boss_DemoEvent_end(&self->cameraHold);
        boss_releasePlayer();
        boss_setEnemiesAllowed(1);
        self->stepDelay = 0.2f;
        break;
    case 11: /* from the beginning */
        self->transformed = 0;
        (u128 &)self->origin = boss_Pink_startPlace;
        dropBarrier(self);
        self->shielded = 0;
        self->unknown_7B = 1;
        allowStagger(self, 1);
        boss_Pink_showFace(self, PINK_FACE_SWEET);
        boss_bossBase_setState(self, PINK_START, true);
        break;
    }
    /* in all steps: the player never gets higher than 75 */
    Point player;
    player.q = boss_getPlayerPosition();
    if (player[1] >= 80.0f)
        boss_pushPlayerTo(withHeight(player.q, 75.0f));
}

/* PINK_GENIE_DANCE: the genie of the player makes the boss dance along until its own dance is over. */
void boss_Pink_stateGenieDance(boss_Pink *self)
{
    switch (self->activeStep()) {
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Puppet_play(self->model, "DANCETrap");
        return;
    case 2:
        boss_bossBase_setState(self, boss_Pink_chooseNextState(self), true);
        return;
    case 1:
        if (boss_isGenieDancing() != 0) {
            if (boss_isInGenieReach((u128 &)self->origin) == 0) {
                boss_bossBase_advance(self, BOSS_STEP);
                return;
            }
            return;
        }
        boss_bossBase_advance(self, BOSS_STEP);
        return;
    }
}

/*
 * The state that follows the present one, asked at the end of nearly every state.
 *
 * First half: after damage a chase, after a chase a warp; otherwise the boss dances. From one dance it goes to the next with a
 * chance of 101 in 150, else it warps to another place. From second 88 of the song on it waits for the transformation.
 *
 * Second half: from second 140 to 145 the last electric attack, later the end. After damage a chase. If the genie is there,
 * the electric attack. After an electric attack or a chase it warps back to its pillars. If the last throwing was more than
 * specialAttackInterval seconds ago, it throws again. Otherwise boss_Pink_chooseAttack draws.
 */
s32 boss_Pink_chooseNextState(boss_Pink *self)
{
    /* matching device: t6 holds the state and later the result */
    register s32 choice asm("t6");

    if (!self->transformed) {
        choice = PINK_WAIT_TRANSFORM;
        if (self->songTime >= 88.0f)
            goto result;
        s32 state = self->bossState;
        if (state == PINK_DAMAGE)
            goto chase;
        if (state == PINK_DAMAGE_2)
            goto chase;
        choice = PINK_DANCE;
        if (state == PINK_GENIE_DANCE)
            goto result;
        choice = PINK_WARP;
        if (state == PINK_CHASE)
            goto result;
        choice = PINK_DANCE;
        if (state == PINK_WARP)
            goto result;
        if (state == PINK_DANCE)
            choice = Random_int(gameRandom, 0, 150) < 101 ? state : PINK_WARP;
        goto result;
    }

    {
        f32 songTime = self->songTime;
        if (songTime >= 140.0f) {
            choice = PINK_ELECTRIC;
            if (!(songTime <= 145.0f))
                choice = PINK_ENDING;
            goto result;
        }
    }

    choice = self->bossState;
    if (choice == PINK_DAMAGE)
        goto chase;
    if (choice == PINK_DAMAGE_2) {
        choice = PINK_CHASE;
        goto result;
    }
    if (boss_isGenieThere() != 0)
        return PINK_ELECTRIC;

    {
        s32 previous = self->previousState;
        if (previous == PINK_ELECTRIC || previous == PINK_CHASE) {
            choice = PINK_WARP;
            (u128 &)self->warpGoal = boss_Pink_throwPlace;
            goto result;
        }
    }
    {
        f32 time = self->specialAttackTime;
        f32 interval = self->specialAttackInterval;
        if (time > interval) {
            choice = PINK_THROW;
            self->specialAttackTime = 0.0f;
            goto result;
        }
    }
    return boss_Pink_chooseAttack(self);

chase:
    choice = PINK_CHASE;
result:
    asm("" : "+r"(choice));     /* matching device: the result stays in t6 up to here */
    return choice;
}

}

/* matching device: matrices with the types of the instructions that make their rows; the row types fix the order of the
 * stores. boss_matrix.h has the same functions for boss_bossBase. */
struct PlacedRows {
    VuDoublewords x, y, z;
    Vec w;
    PlacedRows() {}
    PlacedRows(const PlacedRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline PlacedRows placedAt(u128 place)
{
    PlacedRows m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)place, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords unit = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(unit, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (VuDoublewords)x;
    m.y = y;
    m.z = (VuDoublewords)z;
    return PlacedRows(m);
}

struct ScaledRows {
    Vec row[4];
    ScaledRows() {}
};

struct PlainRows {
    Vec x, y, z, w;
};

static inline PlainRows scaledBy(u128 scale)
{
    ScaledRows m;
    PlainRows result;
    Matrix_construct(&m);
    result.w = vuUnitW;
    Vec v = (Vec)scale;
    Vec z = __builtin_mips5900_vsub(11, v, v, v);
    Vec x = __builtin_mips5900_vsub(14, v, v, v);
    v = __builtin_mips5900_vsub(13, v, v, v);
    m.row[1] = v;
    m.row[0] = x;
    m.row[2] = z;
    m.row[3] = vuUnitW;
    result.x = m.row[0];
    result.y = m.row[1];
    result.z = m.row[2];
    return result;
}

struct TurnRows {
    Vec row[4];
};
extern "C" void turnTowards(TurnRows *out, Vec direction) __asm__("boss_makeLookMatrix");

static inline TurnRows turnedTo(u128 direction)
{
    TurnRows m;
    turnTowards(&m, (Vec)direction);
    return m;
}

template <class Left, class Right>
static inline WorldMatrix product(const Left &left, const Right &right)
{
    WorldMatrix m;
    Matrix_construct(&m);
    Matrix_multiply(&m, &left, &right);
    return m;
}

/* Where the model stands: height above origin. */
extern "C" WorldMatrix boss_Pink_getWorldMatrix(boss_Pink *self)
{
    return product(product(product(placedAt((u128 &)self->origin), placedAt(vector(0, self->height.value, 0, 0))),
                           turnedTo((u128 &)self->direction)),
                   scaledBy((u128 &)self->scale));
}

/* A turn around the vertical axis. matching device: the matrix is made in one place and copied to another. */
static inline void makeTurnY(WorldMatrix &out, f32 radians)
{
    WorldMatrix m;
    Matrix_construct(&m);
    f32 s = fastSin(radians);
    f32 c = fastCos(radians);
    u128 x = vector(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    out = m;
}

/* A matrix times a point. matching device: all four rows are read before the first product. */
static inline Vec transformed(const WorldMatrix &m, Vec v)
{
    s128 r0 = (s128)m.row[0].q, r1 = (s128)m.row[1].q, r2 = (s128)m.row[2].q, r3 = (s128)m.row[3].q;
    Vec sum, result;
    sum = __builtin_mips5900_vmulbc(15, (Vec)r0, v, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)r1, v, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)r2, v, 4, sum);
    result = __builtin_mips5900_vmaddbc(15, sum, (Vec)r3, v, 8, result);
    return result;
}

extern "C" {

/* Six balls fly off 10 above the ground, one every 9.5 degrees (1/6 radian), from half a radian on one side of the direction of
 * the boss to a third of a radian on the other. */
void boss_Pink_shootElectricBalls(boss_Pink *self)
{
    f32 middle = angleOfXY((*(Point *)&self->direction)[2], (*(Point *)&self->direction)[0]);
    for (s32 i = 0; i < 6; i++) {
        f32 angle = middle - 0.5f + (f32)i * 0.1666666567f;
        u128 forward = vector(0.0f, 0.0f, 1.0f, 0.0f);
        WorldMatrix turn;
        makeTurnY(turn, angle);
        Vec direction = transformed(turn, (Vec)forward);
        boss_ElectricBall *ball = (boss_ElectricBall *)::operator new(sizeof(boss_ElectricBall));
        Vec place = __builtin_mips5900_vadd(15, self->origin, vec(0.0f, 10.0f, 0.0f, 0.0f), place);
        boss_ElectricBall_construct(ball, (u128)place, (u128)direction, self);
    }
}

}

extern "C" {

/* A place on the ground at a distance from the genie or, without one, from the player, in a random direction. It must have
 * ground (the first 50 tries) and nothing between it and the target (75 tries); after 100 tries any place will do. */
u128 boss_Pink_findSpotAround(boss_Pink *, f32 distance)
{
    s128 target;
    if (boss_isGenieThere())
        target = (s128)boss_getGeniePosition();
    else
        target = (s128)boss_getPlayerPosition();
    bool found = false;
    s32 tries = 0;
    Point spot;
    do {
        WorldMatrix turn;
        f32 high = 3.1415927f, low = -3.1415927f;
        makeTurnY(turn, Random_float(gameRandom, low, high));
        s128 ahead = (s128)vector(0.0f, 0.0f, -distance, 0.0f);
        Vec offset = transformed(turn, (Vec)ahead);
        Vec sum = add((Vec)target, offset);
        s128 place = (s128)sum;
        s128 up = (s128)vector(0.0f, 100.0f, 0.0f, 0.0f);
        RayHit ground;
        Vec below = sub((Vec)place, (Vec)up);
        s128 bottom = (s128)below;
        Vec above = add((Vec)place, (Vec)up);
        LineHit_construct(&ground, (u128)above, (u128)bottom, 0, 0, 0);
        spot.q = (u128)place;
        if (!ground.hit && tries < 50) {
            tries++;
        } else {
            spot.q = ground.point;
            if (spot[1] < 0.0f)
                spot[1] = 0.0f;
            s128 lift = (s128)vector(0.0f, 20.0f, 0.0f, 0.0f);
            Vec from = add((Vec)target, (Vec)lift);
            Vec to = add((Vec)spot.q, (Vec)lift);
            RayHit wall;
            LineHit_construct(&wall, (u128)from, (u128)to, 0, 0, 0);
            if (wall.hit) {
                if (tries < 75)
                    tries++;
                else
                    found = true;
            } else {
                found = true;
            }
        }
    } while (!found && tries < 100);
    return spot.q;
}

/* Draws the next attack of the second half by the weights in the row "Berserk": chase (twice in the list), throwing,
 * electric attack or laser, but never the present state. With the genie there: PINK_READY. */
s32 boss_Pink_chooseAttack(boss_Pink *self)
{
    if (boss_isGenieThere())
        return PINK_READY;
    if (self->songTime >= 150.0f) {
        self->songTime = 0.0f;
        return PINK_ENDING;
    }
    s32 attacks[5] = {PINK_CHASE, PINK_CHASE, PINK_THROW, PINK_ELECTRIC, PINK_LASER};
    s32 attack;
    do {
        attack = attacks[boss_pickModeByName("Berserk")];
    } while (attack == self->bossState);
    return attack;
}

}

extern "C" {

/* The angle of the point (x, y) seen from (0, 0), in radians from -pi to pi, like atan2(y, x).
 * It lies between the functions of the manager in the executable, but its numbers lie here. */
f32 angleOfXY(f32 x, f32 y)
{
    f32 unused = 0.0f;      /* matching device: takes a register that is saved like the two others */
    f32 angle;
    if (x == 0.0f) {
        angle = -1.57079632679f;
        if (!(y < 0.0f))
            angle = 1.57079632679f;
    } else {
        angle = fastAtan(y / x);
        if (x < 0.0f)
            angle += y < 0.0f ? -3.14159265359f : 3.14159265359f;
    }
    return angle;
}

}

extern "C" {

/* A matrix times a vector with all four floats; a direction has w = 0. */
u128 multiplyMatrixVector(const WorldMatrix *m, u128 vector)
{
    Vec v = (Vec)vector;
    const Vec *row = (const Vec *)m;
    Vec sum, result;
    sum = __builtin_mips5900_vmulbc(15, row[0], v, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, row[1], v, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, row[2], v, 4, sum);
    result = __builtin_mips5900_vmaddbc(15, sum, row[3], v, 8, result);
    return (u128)result;
}

}

extern "C" {

/* Pushes target away for some seconds; the caller sets velocity. boss_Drag.h has the meaning of mode. */
void boss_Drag_construct(boss_Drag *self, Entity *target, s32 mode, f32 seconds)
{
    Octaword name = Octaword_fromText("");
    Entity_construct_base(self, "boss::Drag", 4, &name, ENTITY_SYSTEM);
    *(const void ***)self = boss_Drag_vtable;
    EntityHandle_constructOrEmpty(&self->target, target);
    self->mode = mode;
    s128 zeros = m2c_ee_ppacw_bits(0, 0);
    s128 zero = m2c_ee_ppacw_bits(zeros, zeros);
    self->time = seconds;
    (s128 &)self->velocity = zero;
}

void boss_EnemyDance_construct(boss_EnemyDance *self)
{
    self->table = boss_EnemyDance_vtable;
}

const char *boss_Pillar_getStateName(boss_Pillar *, s32 state)
{
    if (state < 3)
        return boss_Pillar_stateNames[state];
    return 0;
}

}

/* The end of every destructor: the compiler adds "and frees the memory if it was called by delete" to it, which is false here
 * and leaves no code, but keeps the call of the base class from becoming a jump. */
static inline void destroyBase(boss_bossBase *self)
{
    s32 calledByDelete = 0;
    boss_bossBase_destruct_base(self);
    if (calledByDelete)
        _ZdlPv(self);
}

extern "C" {

void boss_Pillar_destruct(boss_Pillar *self)
{
    *(const void ***)self = boss_Pillar_vtable;
    destroyBase(self);
}

void boss_Pillar_delete(boss_Pillar *self)
{
    *(const void ***)self = boss_Pillar_vtable;
    boss_bossBase_destruct_base(self);
    _ZdlPv(self);
}

void boss_Pillar_doUpdate(boss_Pillar *self)
{
    switch (self->bossState) {
    case PILLAR_READY:
        break;
    case PILLAR_RISE:
        boss_Pillar_stateRise(self);
        break;
    case PILLAR_SINK:
        boss_Pillar_stateSink(self);
        break;
    }
}

/* PILLAR_RISE: flies up from home, faster and faster, for 1.5 seconds. */
void boss_Pillar_stateRise(boss_Pillar *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        self->speed = 0.0f;
        (u128 &)self->origin = (u128 &)self->home;
        self->height = 0.0f;
        break;
    case 1: {
        f32 frameTime = self->frameTime;
        self->speed += self->acceleration * frameTime;
        self->height += self->speed * frameTime;
        self->origin = add(self->home, vec(0.0f, self->height, 0.0f, 0.0f));
        if (self->duration < boss_bossBase_getTime(self, BOSS_STEP)) {
            boss_bossBase_advance(self, BOSS_STEP);
            asm("");    /* matching device: keeps the call from becoming a jump */
        }
        break;
    }
    }
}

/* PILLAR_SINK: the same backwards: it comes down from the height that it reached and lands softly at home. */
void boss_Pillar_stateSink(boss_Pillar *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: {
        boss_bossBase_advance(self, BOSS_STEP);
        f32 duration = self->duration;
        self->speed = self->acceleration * duration;
        self->height = self->speed * duration * 0.5f;
        self->origin = add(self->home, vec(0.0f, self->height, 0.0f, 0.0f));
        break;
    }
    case 1: {
        f32 frameTime = self->frameTime;
        self->speed -= self->acceleration * frameTime;
        self->height -= self->speed * frameTime;
        self->origin = add(self->home, vec(0.0f, self->height, 0.0f, 0.0f));
        if (self->duration < boss_bossBase_getTime(self, BOSS_STEP)) {
            boss_bossBase_advance(self, BOSS_STEP);
            asm("");    /* matching device: keeps the call from becoming a jump */
        }
        break;
    }
    }
}

const char *boss_Curtain_getStateName(boss_Curtain *, s32 state)
{
    if (state < 3)
        return boss_Curtain_stateNames[state];
    return 0;
}

void boss_Curtain_destruct(boss_Curtain *self)
{
    *(const void ***)self = boss_Curtain_vtable;
    destroyBase(self);
}

void boss_Curtain_delete(boss_Curtain *self)
{
    *(const void ***)self = boss_Curtain_vtable;
    boss_bossBase_destruct_base(self);
    _ZdlPv(self);
}

void boss_Curtain_doUpdate(boss_Curtain *)
{
}

/* Opens the curtain at a fifth of the normal speed, unless it is open already. */
void boss_Curtain_open(boss_Curtain *self)
{
    if (self->bossState != CURTAIN_OPEN) {
        boss_Puppet_play(self->model, "Open");
        Puppet_setRate(self->model, 0, 0.2f);
        boss_bossBase_setState(self, CURTAIN_OPEN, true);
    }
}

const char *boss_EnemyManagerPink_getStateName(boss_EnemyManagerPink *, s32 state)
{
    if (state < 1)
        return boss_EnemyManagerPink_stateNames[state];
    return 0;
}

void boss_EnemyManagerPink_destruct(boss_EnemyManagerPink *self)
{
    *(const void ***)self = boss_EnemyManagerPink_vtable;
    destroyBase(self);
}

void boss_EnemyManagerPink_delete(boss_EnemyManagerPink *self)
{
    *(const void ***)self = boss_EnemyManagerPink_vtable;
    boss_bossBase_destruct_base(self);
    _ZdlPv(self);
}

}

/* The names of the four enemies. */
struct EnemyNames {
    const char *name[4];
};
static const EnemyNames enemyNames = {{"zako0", "zako1", "zako2", "zako3"}};

static inline Entity *findEntity(Octaword *name, const char *text)
{
    octawordFromText(name, text);
    return entities_find(name);
}

/* boss_EnemyManagerPink_getDance; the place for the result is its hidden first argument. */
extern "C" void getDanceInto(Octaword *out, boss_EnemyManagerPink *, s32 index) __asm__("boss_EnemyManagerPink_getDance");

extern "C" {

/* Keeps the four enemies in motion: a new dance every three seconds; a dancing enemy on the ground can be touched, and stops
 * dancing to fight when the player comes nearer than 30; one that is dead for five seconds is replaced. Not while a camera
 * shows the boss. */
void boss_EnemyManagerPink_doUpdate(boss_EnemyManagerPink *manager)
{
    /* matching device: fixed registers for the object and the counter */
    register boss_EnemyManagerPink *self asm("s2") = manager;
    struct Names {
        Octaword motion;
        EnemyNames enemies;
    } names;
    Octaword other;
    struct {
        const u128 *vector;
        s32 axis;
    } height;
    u128 place;

    if (boss_areEnemiesAllowed() != 0) {
        f32 danceTime = self->danceTime + self->frameTime;
        asm("" : "+r"(self));
        self->danceTime = danceTime;
        if (danceTime >= 3.0f) {
            self->danceTime = 0.0f;
            getDanceInto(&names.motion, self, Random_int(gameRandom, 0, 6));
            s128 lo = (s128 &)names.motion.lo;
            s128 hi = (s128 &)names.motion.hi;
            (s128 &)self->dance.motion.lo = lo;
            (s128 &)self->dance.motion.hi = hi;
        }
        register s32 i asm("s5") = 0;
        Names *next = &names;   /* moves on by one name in each round: next->enemies.name[0] is the name of enemy i */
        s32 offset = 0;
        __builtin_memcpy(&names.enemies, &enemyNames, sizeof(enemyNames));
        do {
            if (boss_EnemyManagerPink_isDancing(self, next->enemies.name[0])) {
                Entity *enemy = findEntity(&other, next->enemies.name[0]);
                f32 heightNow = 0.0f;
                if (enemy != 0) {
                    height.vector = &place;
                    place = (u128 &)enemy->position;
                    height.axis = 1;
                    heightNow = simd_Vector_get(place, 1);
                }
                if (heightNow == 0.0f) {
                    enemy = findEntity(&names.motion, next->enemies.name[0]);
                    if (enemy != 0) {
                        s128 ground = (s128 &)enemy->position;
                        castCylinder((Vec)addWords(ground, (s128)simd_Vector_make(0, 1.0f, 0, 0)), enemy, 6.0f, 20.0f);
                    }
                    enemy = findEntity(&names.motion, next->enemies.name[0]);
                    f32 distance = 2000000.0f;
                    if (enemy != 0)
                        distance = boss_getDistanceToPlayer((u128 &)enemy->position);
                    if (distance < 30.0f)
                        boss_EnemyManagerPink_stopDance(self, next->enemies.name[0]);
                }
            }
            if (findEntity(&names.motion, next->enemies.name[0]) == 0) {
                f32 *missingTime = (f32 *)((u32)offset + (u32)self) + 0x134 / 4;    /* &self->missingTime[i] */
                *missingTime += self->frameTime;
                if (*missingTime >= 5.0f) {
                    boss_EnemyManagerPink_throwIn(self, next->enemies.name[0]);
                    *missingTime = 0.0f;
                }
            }
            i++;
            next = (Names *)((const char **)next + 1);
            offset += 4;
        } while (i < 4);
    }
}

}

static inline StagePoint *findPoint(const char *text)
{
    StagePointTable *points = stagePlaceholders;
    TextName name(text);
    return PlaceholderTable_find(points, &name);
}

extern "C" {

/* Creates an enemy at the point <name>_point beside the stage; it jumps in an arc 40 above that point to <name>_target. */
void boss_EnemyManagerPink_throwIn(boss_EnemyManagerPink *, const char *name)
{
    char targetName[32], pointName[32];
    sprintf(targetName, "%s%s", name, "_target");
    sprintf(pointName, "%s%s", name, "_point");
    StagePoint *targetPoint = findPoint(targetName);
    StagePoint *startPoint = findPoint(pointName);
    Point target(targetPoint->position);
    Point start(startPoint->position);
    Throw flight;
    flight.end = target[1];
    flight.start = start[1];
    flight.peak = start[1] + 40.0f;
    boss_Throw_solve(&flight, 2);
    Vec way = sub((Vec)target.q, (Vec)start.q);
    way = scaled(way, 1.0f / flight.time);
    Point velocity((u128)way);
    u128 direction = vector(0.0f, 0.0f, 1.0f, 0.0f);
    u128 scale = vectorZwFirst(1.0f, 1.0f, 1.0f, 0.0f);
    velocity[1] = 0.0f;
    TextName key(name);
    Entity *enemy = EnemyEntity_create(&key, "zak_gnd_arb", "", start.q, direction, scale);
    EnemyPart *part = (EnemyPart *)enemy->query(boss_EnemyManagerPink_nameEnemy);
    part->start();
    EnemyJumpMoveEntity_construct(_Znwj(0xB0), enemy, start.q, velocity.q, &flight);
}

/* Whether the enemy with this name still dances; false if it is gone. */
u8 boss_EnemyManagerPink_isDancing(boss_EnemyManagerPink *, const char *name)
{
    TextName key(name);
    Entity *enemy = entities_find(&key);
    if (enemy == 0)
        return 0;
    EnemyPart *part = (EnemyPart *)enemy->query(boss_EnemyManagerPink_nameEnemy);
    if (part == 0)
        return 0;
    return part->isDancing();
}

/* The enemy begins to fight. */
void boss_EnemyManagerPink_stopDance(boss_EnemyManagerPink *, const char *name)
{
    TextName key(name);
    Entity *enemy = entities_find(&key);
    if (enemy != 0) {
        EnemyPart *part = (EnemyPart *)enemy->query(boss_EnemyManagerPink_nameEnemy);
        if (part != 0)
            part->setDancing(0);
    }
}

/* The name of one of the six dances of the enemies, index 0 to 5. */
Octaword boss_EnemyManagerPink_getDance(boss_EnemyManagerPink *, s32 index)
{
    TextName dances[6] = {"zak_gnd_arb_danceA_o", "zak_gnd_arb_danceB_o", "zak_gnd_arb_danceC_o",
                          "zak_gnd_arb_danceD_o", "zak_gnd_arb_danceE_o", "zak_gnd_arb_danceF_o"};
    return dances[index];
}

}

/* Three names that the constructor of the boss or the list of its effects has as well. */
static const char electricBallEffect[] = "fx_bs4_dengeki_m";
static const char dustEffect[] = "fx_bs4_hashira1_m";
static const char paramFile[] = "b_PinkParam.exdb";

/* An empty hit with a serial number, as the constructor of Hit makes it. */
template <class Owner>
static inline void clearHit(Owner *self)
{
    (u128 &)self->hit.direction = 0;
    (u128 &)self->hit.position = 0;
    self->hit.power = 0.0f;
    self->hit.kind = 0;
    self->hit.serial = nextSerial();
}

extern "C" {

/* A shot of the electric attack: 100 units of length per second, effect fx_bs4_dengeki_m. */
void boss_ElectricBall_construct(boss_ElectricBall *self, u128 position, u128 direction, boss_Pink *boss)
{
    u128 zero = vector(0.0f, 0.0f, 0.0f, 0.0f);
    Octaword name = Octaword_fromText("ElectricBall");
    boss_bossBase_construct_base(self, asName(name), zero, ENTITY_BOSS);
    self->effect.slot = -1;
    self->effect.serial = -1;
    self->boss = boss;
    *(const void ***)self = boss_ElectricBall_vtable;
    boss_HitList_construct(&self->hits);
    boss_Effect_construct(&self->unusedEffect);
    (u128 &)self->origin = position;
    (u128 &)self->direction = direction;
    self->speed = 100.0f;
    self->radius = 5.0f;
    boss_EffectHandle effect;
    octawordFromText(&name, electricBallEffect);
    /* matching device: the first half of the name is copied before the position is loaded */
    u128 half = name.lo;
    asm("" : "+r"(half) : : "a2");
    Octaword copy;
    copy.lo = half;
    copy.hi = name.hi;
    effects_playAt(&effect, &copy, (u128 &)self->origin);
    self->effect = effect;
    self->serial = nextSerial();
}

/* A pillar that falls onto the stage at position. Its gravity and the speed along the stage come from b_PinkParam.exdb. */
void boss_ThrowObjectPink_construct(boss_ThrowObjectPink *self, u128 position, boss_Pink *boss)
{
    f32 zero = 0.0f;
    /* matching device: all three vectors use the same pair of zeros */
    s128 zeros = m2c_ee_ppacw_bits(zero, zero);
    s128 origin = m2c_ee_ppacw(zeros, zeros);
    boss_bossBase_construct_base(self, asName(boss_ThrowObjectPink_findName(self)), (u128)origin, ENTITY_BOSS);
    *(const void ***)self = boss_ThrowObjectPink_vtable;
    self->boss = boss;
    clearHit(self);
    boss_HitList_construct(&self->hits);
    boss_Effect_construct(&self->dust);
    boss_Sound_construct(&self->bounce);
    boss_Effect_init(&self->dust, self, dustEffect, 0, 16);
    boss_Sound_init(&self->bounce, self, "bpnk_obj_bound", 0);

    s32 table = configPool_findTable(paramFile, Exdbb_PinkParam_getTypeName());
    PinkParam *param = Exdbb_PinkParam_getRow(table, boss_isRematch());
    (u128 &)self->origin = position;
    self->boundRandom = param->objectBoundRandom;
    self->initialZSpeed = param->objectInitialZSpeed;
    self->gravity = param->objectGravity;
    self->entersShapes = true;
    s128 zw = m2c_ee_ppacw_bits(zero, self->initialZSpeed);
    (s128 &)self->velocity = m2c_ee_ppacw(zw, zeros);
    self->unknown_5F0 = 0.5f;
    self->radius = 10.0f;
    self->riseAcceleration = 150.0f;
    self->scenery = boss_bossBase_createScenery(self, "default", "a_boss4_a_hasira");
    boss_bossBase_setState(self, THROWN_BOUNCE, true);

    PlainHit hit;
    s128 xy = m2c_ee_ppacw_bits(1.0f, zero);
    hit.direction = (u128)m2c_ee_ppacw(zeros, xy);
    hit.position = (u128 &)self->origin;
    hit.power = 20.0f;
    hit.kind = 0;
    hit.serial = nextSerial();
    (PlainHit &)self->hit = hit;
}

/* The ray of the laser: one unit wide, up to 1000 long; it grows by 400 per second. */
void boss_LaserPink_construct(boss_LaserPink *self, boss_Pink *boss)
{
    u128 zero = vector(0.0f, 0.0f, 0.0f, 0.0f);
    Octaword name = Octaword_fromText("Laser");
    boss_bossBase_construct_base(self, asName(name), zero, ENTITY_BOSS);
    *(const void ***)self = boss_LaserPink_vtable;
    self->boss = boss;
    clearHit(self);
    boss_HitList_construct(&self->hits);
    boss_Effect_construct(&self->endEffect);
    boss_Effect_construct(&self->startEffect);
    boss_Effect_construct(&self->endEffect2);
    boss_Effect_construct(&self->hitEffect);
    self->scenery = boss_bossBase_createScenery(self, "default", "fx_bs4_laser1_m");
    self->length = 0.0f;
    self->width = 1.0f;
    self->maxLength = 1000.0f;
    self->growth = 400.0f;
    boss_bossBase_setState(self, LASER_SHOOT, true);
    boss_Effect_init(&self->endEffect, self, "fx_bs4_laser2_m", 0, 16);
    boss_Attachment_setStopsWithIt(&self->endEffect, 1);
    boss_Attachment_start(&self->endEffect);
    boss_Effect_init(&self->startEffect, self, "fx_bs4_laser3_m", 1, 16);
    boss_Attachment_setStopsWithIt(&self->startEffect, 1);
    boss_Attachment_start(&self->startEffect);
    boss_Effect_init(&self->endEffect2, self, "fx_bs4_laser4_m", 0, 16);
    boss_Attachment_setStopsWithIt(&self->endEffect2, 1);
    boss_Attachment_start(&self->endEffect2);
    boss_Effect_init(&self->hitEffect, self, "fx_bs4_laser6_m", 0, 16);
    boss_Attachment_setStopsWithIt(&self->hitEffect, 1);

    PlainHit hit;
    u128 up = vector(0.0f, 1.0f, 0.0f, 0.0f);
    hit.direction = up;
    hit.position = (u128 &)self->origin;
    hit.power = 20.0f;
    hit.kind = 0;
    hit.serial = nextSerial();
    (PlainHit &)self->hit = hit;
}

const char *boss_BGMCtrl_getStateName(boss_BGMCtrl *, s32 state)
{
    if (state < 1)
        return boss_BGMCtrl_stateNames[state];
    return 0;
}

void boss_BGMCtrl_destruct(boss_BGMCtrl *self)
{
    *(const void ***)self = boss_BGMCtrl_vtable;
    music_playStream(0);
    destroyBase(self);
}

void boss_BGMCtrl_delete(boss_BGMCtrl *self)
{
    *(const void ***)self = boss_BGMCtrl_vtable;
    music_playStream(0);
    boss_bossBase_destruct_base(self);
    _ZdlPv(self);
}

/* Stops the song while the game is paused (two calls without an update between them) and in the player state 0x2B. */
void boss_BGMCtrl_doPreDraw(boss_BGMCtrl *self)
{
    if (!self->stopped) {
        Entity *player = getPlayer();
        PlayerPart *part = (PlayerPart *)player->query(boss_Pink_namePlayer);
        if (self->drawnSinceUpdate == 1 || part->getState() == 0x2B) {
            music_pauseStream();
            self->playing = false;
        } else if (!self->playing) {
            music_resumeStream();
            self->playing = true;
        }
        self->drawnSinceUpdate = true;
    }
}

/* Moves volume to volumeGoal and counts the time. */
void boss_BGMCtrl_doUpdate(boss_BGMCtrl *self)
{
    f32 fadeTime = self->fadeTime;
    self->drawnSinceUpdate = false;
    if (fadeTime > 0.0f) {
        f32 frameTime = self->frameTime;
        f32 left = fadeTime - frameTime;
        self->fadeTime = left;
        self->volume += self->fadeRate * frameTime;
        if (left < 0.0f) {
            self->fadeTime = 0.0f;
            self->volume = self->volumeGoal;
        }
    }
    self->time += self->frameTime;
}

void boss_PillarPoints_construct(boss_PillarPoints *self)
{
    self->table = boss_PillarPoints_vtable;
    s32 left = 3;
    do {
        --left;     /* the constructors of the four positions do nothing */
    } while (left != -1);
    self->count = 0;
}

const char *boss_GimmickManager_getStateName(boss_GimmickManager *, s32 state)
{
    if (state < 5)
        return boss_GimmickManager_stateNames[state];
    return 0;
}

void boss_GimmickManager_destruct(boss_GimmickManager *self)
{
    *(const void ***)self = boss_GimmickManager_vtable;
    boss_Sound_destruct(&self->pillarsReset);
    boss_Sound_destruct(&self->pillarsRise);
    destroyBase(self);
}

void boss_GimmickManager_delete(boss_GimmickManager *self)
{
    *(const void ***)self = boss_GimmickManager_vtable;
    boss_Sound_destruct(&self->pillarsReset);
    boss_Sound_destruct(&self->pillarsRise);
    boss_bossBase_destruct_base(self);
    _ZdlPv(self);
}

void boss_GimmickManager_doUpdate(boss_GimmickManager *self)
{
    switch (self->bossState) {
    case GIMMICKS_START:
        boss_GimmickManager_stateStart(self);
        return;
    case GIMMICKS_BREAK:
        boss_GimmickManager_stateBreak(self);
        return;
    case GIMMICKS_SECOND_HALF_END:
        boss_GimmickManager_stateSecondHalfEnd(self);
        return;
    case GIMMICKS_GAME_END:
        boss_GimmickManager_stateGameEnd(self);
        return;
    case GIMMICKS_SINK_PILLARS:
        boss_GimmickManager_stateSinkPillars(self);
        return;
    case GIMMICKS_STOP_SONG:
        if (self->activeStep() == 0) {
            boss_BGMCtrl_stop(self->music);
            boss_bossBase_advance(self, BOSS_STEP);
            return;
        }
    default:
        return;
    }
}

}

/* The same as boss_Curtain_open. */
static inline void openCurtain(boss_Curtain *self)
{
    if (self->bossState != CURTAIN_OPEN) {
        boss_Puppet_play(self->model, "Open");
        Puppet_setRate(self->model, 0, 0.2f);
        boss_bossBase_setState(self, CURTAIN_OPEN, true);
    }
}

extern "C" {

/* GIMMICKS_START: the curtain opens, the four enemies appear and the song begins. */
void boss_GimmickManager_stateStart(boss_GimmickManager *self)
{
    if (self->activeStep() == 0) {
        openCurtain(self->curtain);
        boss_EnemyManagerPink_createDancers(self->enemies);
        boss_BGMCtrl *before = self->music;
        music_playStream("pink_song");
        boss_BGMCtrl *music = self->music;
        before->ownsSong = true;
        *(s32 *)&before->time = 0;
        music->stopped = false;
        music->volume = 100.0f;
        *(s32 *)&music->time = 0;
        boss_bossBase_advance(self, BOSS_STEP);
    }
}

/* GIMMICKS_BREAK: the boss transforms, the stage gets dark. The volume goes down as well, but nothing uses it. */
void boss_GimmickManager_stateBreak(boss_GimmickManager *self)
{
    switch (self->activeStep()) {
    case 0: {
        boss_BGMCtrl *music = self->music;
        f32 seconds = 1.0f;
        f32 volume = 0.0f;
        music->volumeGoal = volume;
        /* matching device: an inline function compared the time and the present volume, which is the same constant */
        if (seconds <= volume || volume == volume) {
            music->volume = volume;
            music->fadeTime = volume;
        } else {
            music->fadeTime = seconds;
            music->fadeRate = volume;
        }
        boss_bossBase_setState(self->lights, LIGHTS_SWITCH_TO_DARK, true);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 1.0f;
        break;
    }
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 3.0f;
        break;
    case 2:
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case -1:
    case 3:
    default:
        break;
    }
}

/* GIMMICKS_SECOND_HALF_END: the curtain closes (its motion runs backwards), then the lights change back and the song ends. */
void boss_GimmickManager_stateSecondHalfEnd(boss_GimmickManager *self)
{
    s32 step = self->activeStep();
    switch (step) {
    case 0: {
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Curtain *curtain = self->curtain;
        if (curtain->bossState != CURTAIN_CLOSE) {
            boss_Puppet_play(curtain->model, "Open");
            Puppet_setRate(curtain->model, 0, -0.1f);
            boss_bossBase_setState(curtain, CURTAIN_CLOSE, true);
        }
        self->stepDelay = 1.5f;
        return;
    }
    case -1:
        break;
    case 1: {
        boss_bossBase_setState(self->lights, LIGHTS_FADE_TO_BRIGHT, true);
        boss_BGMCtrl *music = self->music;
        if (music->ownsSong) {
            music_playStream(0);
            music->stopped = step;      /* 1 */
            music->track = 0;
            music->ownsSong = false;
        }
        boss_bossBase_advance(self, BOSS_STEP);
        return;
    }
    }
}

/* GIMMICKS_GAME_END: only counts its two steps. */
void boss_GimmickManager_stateGameEnd(boss_GimmickManager *self)
{
    switch (self->activeStep()) {
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 1.0f;
        break;
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case -1:
        break;
    }
}

/* GIMMICKS_SINK_PILLARS: five seconds after the throwing the pillars come back. */
void boss_GimmickManager_stateSinkPillars(boss_GimmickManager *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 5.0f;
        break;
    case 1:
        boss_Pillar *first = self->pillars[0];
        {
            f32 none = 0.0f;    /* matching device: a variable for the first zero, which stays in f20 */
            first->pause = none;
        }
        boss_bossBase_setState(first, PILLAR_SINK, true);
        boss_Pillar *second = self->pillars[1];
        second->pause = 0.0f;
        boss_bossBase_setState(second, PILLAR_SINK, true);
        boss_Pillar *third = self->pillars[2];
        third->pause = 0.0f;
        boss_bossBase_setState(third, PILLAR_SINK, true);
        boss_Pillar *fourth = self->pillars[3];
        fourth->pause = 0.0f;
        boss_bossBase_setState(fourth, PILLAR_SINK, true);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_start(&self->pillarsRise);
        break;
    }
}

}

extern "C" {

/* The fight is won: removes all bosses and enemies, stops the music and starts the demo s008a_b or s008a_g, for the one or the
 * other of the two heroes. */
void boss_DemoProxy_construct(boss_DemoProxy *self)
{
    struct {
        Octaword name;
        s32 kinds[2];
    } local;
    boss_CameraHold *camera = &self->camera;

    octawordFromText(&local.name, "demoProxy");
    Entity_construct_base(self, "boss::DemoProxy", sizeof(boss_DemoProxy), &local.name, ENTITY_SYSTEM);
    *(const void ***)self = boss_DemoProxy_vtable;
    boss_DemoEvent_construct(camera);
    music_stop();
    music_endAll();
    EntityKinds_constructFromFour(&local.kinds[0], ENTITY_BOSS, 0, 0, 0);
    entities_killKinds(local.kinds[0]);
    EntityKinds_constructFromFour(&local.kinds[1], ENTITY_ENEMY, 0, 0, 0);
    entities_killKinds(local.kinds[1]);
    boss_DemoEvent_reset(camera);
    stageCommand_beginModelEvent(camera);
    boss_DemoEvent_keepPlayer(camera);

    if (!boss_getHero())
        octawordFromText(&local.name, "s008a_b");
    else
        octawordFromText(&local.name, "s008a_g");
    self->demo = strDemo_createEvent(&local.name);
    asm volatile("" : : : "memory");    /* matching device: the demo is read back from the object */
    self->demo->start();
}

/* The motion of an enemy is over (probably; the model calls it): begins the present dance, if the enemy still dances. */
void boss_EnemyDance_onMotionEnd(boss_EnemyDance *self, PuppetModel *model)
{
    Entity *enemy = ((PinkPuppet *)model)->owner;
    EnemyPart *part = (EnemyPart *)enemy->query(boss_EnemyManagerPink_nameEnemy);
    if (part->isDancing() & 0xFF) {
        if (Puppet_setMotion(model, &self->motion, 1, 0, 0.0f) != 0)
            Puppet_applyMotions(model);
        Puppet_getMotionLength(model, 0, 0);
    }
}

static const EnemyNames enemyNamesAtStart = {{"zako0", "zako1", "zako2", "zako3"}};

/* Puts the four enemies on the stage, in place of the ones that are still there, and lets them dance. */
void boss_EnemyManagerPink_createDancers(boss_EnemyManagerPink *self)
{
    struct {
        EnemyNames enemies;
        Octaword first;     /* the dance of the first moment */
        Octaword name;
    } local;
    const char **text;
    /* matching device: the counter stays in s6 */
    register s32 i asm("s6");

    __builtin_memcpy(&local.enemies, &enemyNamesAtStart, sizeof(enemyNamesAtStart));
    boss_EnemyManagerPink *slot = self;     /* moves on by one enemy in each round */
    text = local.enemies.name;
    i = 0;
    do {
        octawordFromText(&local.name, *text);
        Entity *old = entities_find(&local.name);
        if (old != 0) {
            EnemyPart *oldPart = (EnemyPart *)old->query(boss_EnemyManagerPink_nameEnemy);
            if (oldPart != 0)
                oldPart->remove(1);
        }
        Entity *enemy = boss_EnemyManagerPink_createEnemy(self, *text);
        slot->enemies[0] = enemy;
        text++;
        EnemyPart *part = (EnemyPart *)enemy->query(boss_EnemyManagerPink_nameEnemy);
        i += 1;
        part->setDancing(1);
        ((PinkPuppet *)part->getModel())->onMotionEnd = &self->dance;
        PuppetModel *model = part->getModel();
        getDanceInto(&local.first, self, 1);
        boss_playMotion(model, &local.first, 0, 1, 0.0f);
        slot->missingTime[0] = 0.0f;
        slot = (boss_EnemyManagerPink *)((u8 *)slot + 4);
    } while (i < 4);
    getDanceInto(&local.name, self, Random_int(gameRandom, 0, 6));
    self->danceTime = 0.0f;
    (s128 &)self->dance.motion.hi = (s128 &)local.name.hi;
    (s128 &)self->dance.motion.lo = (s128 &)local.name.lo;
}

/* Creates an enemy at the point <name>_target. Without such a point it stands at (0, 0, 0), with a size that nobody has set. */
Entity *boss_EnemyManagerPink_createEnemy(boss_EnemyManagerPink *self, const char *name)
{
    char pointName[0x20] __attribute__((aligned(16)));
    VuWords position, scale;    /* matching device: this type decides their registers */

    sprintf(pointName, "%s%s", name, "_target");
    StagePointTable *points = stagePlaceholders;
    StagePoint *point = PlaceholderTable_find(points, addressOf(Octaword_fromText(pointName)));
    if (point) {
        position = (VuWords)point->position;
        (u128 &)self->direction = vector(0.0f, 0.0f, 1.0f, 0.0f);
        scale = (VuWords)vector(1.0f, 1.0f, 1.0f, 0.0f);
    } else {
        position = (VuWords)vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
    Entity *enemy = EnemyEntity_create(addressOf(Octaword_fromText(name)), "zak_gnd_arb", "", (u128)position,
                                       (u128 &)self->direction, (u128)scale);
    ((EnemyPart *)enemy->query(boss_EnemyManagerPink_nameEnemy))->start();
    return enemy;
}

void boss_ElectricBall_destruct(boss_ElectricBall *self)
{
    *(const void ***)self = boss_ElectricBall_vtable;
    EffectHandle_remove(&self->effect);
    boss_Effect_destruct(&self->unusedEffect);
    destroyBase(self);
}

void boss_ElectricBall_delete(boss_ElectricBall *self)
{
    *(const void ***)self = boss_ElectricBall_vtable;
    EffectHandle_remove(&self->effect);
    boss_Effect_destruct(&self->unusedEffect);
    boss_bossBase_destruct_base(self);
    _ZdlPv(self);
}

void boss_ElectricBall_onKill(boss_ElectricBall *self)
{
    EffectHandle_remove(&self->effect);
}

/* Flies on and hits everything within its radius with power 20, kind "flame". Ends at a wall or after 20 seconds. */
void boss_ElectricBall_doUpdate(boss_ElectricBall *self)
{
    PlainHit hit;
    RayHit wall;
    hit.power = 20.0f;
    hit.serial = self->serial;
    hit.position = (u128 &)self->origin;
#ifdef VERSION_SCPS_15096
    hit.direction = vectorZwFirst(0.0f, 1.0f, 0.0f, 0.0f);
#else
    hit.direction = (u128 &)self->direction;
#endif
    hit.kind = boss_ElectricBall_nameFlame;
    hitBall(&self->hits, hit.position, self->boss, hit, self->radius);
    boss_RunningEffect *effect = EffectHandle_placement(&self->effect);
    s128 place = (s128 &)self->origin;
    (s128 &)effect->position = withW(place, 1.0f);
    Vec way = self->direction;
    way = __builtin_mips5900_vmulf(15, way, self->speed, way);
    way = __builtin_mips5900_vmulf(15, way, self->frameTime, way);
    Vec from = self->origin;
    Vec to = __builtin_mips5900_vadd(15, from, way, from);
    self->origin = to;
    castRay(&wall, from, to, 0, 0, 0);
    if (wall.hit)
        Entity_kill(self);
    else if (boss_bossBase_getTime(self, BOSS_STEP) >= 20.0f)
        Entity_kill(self);
}

void boss_ElectricBall_interact(boss_ElectricBall *self)
{
    boss_HitList_deliver(&self->hits);
}

const char *boss_ThrowObjectPink_getStateName(boss_ThrowObjectPink *, s32 state)
{
    if (state < 2)
        return boss_ThrowObjectPink_stateNames[state];
    return 0;
}

/* The first of the names ThrowObject00 to 99 that no object has at the moment. */
Octaword boss_ThrowObjectPink_findName(boss_ThrowObjectPink *)
{
    for (s32 number = 0; number < 100; number++) {
        char text[32];
        sprintf(text, "ThrowObject%02d", number);
        Octaword name = Octaword_fromText(text);
        if (entities_find(&name) == 0)
            return name;
    }
    return Octaword_fromText("ThrowObject");
}

void boss_ThrowObjectPink_destruct(boss_ThrowObjectPink *self)
{
    *(const void ***)self = boss_ThrowObjectPink_vtable;
    boss_bossBase_releaseModels(self);
    boss_Sound_destruct(&self->bounce);
    boss_Effect_destruct(&self->dust);
    destroyBase(self);
}

void boss_ThrowObjectPink_delete(boss_ThrowObjectPink *self)
{
    *(const void ***)self = boss_ThrowObjectPink_vtable;
    boss_bossBase_releaseModels(self);
    boss_Sound_destruct(&self->bounce);
    boss_Effect_destruct(&self->dust);
    boss_bossBase_destruct_base(self);
    _ZdlPv(self);
}

void boss_ThrowObjectPink_onKill(boss_ThrowObjectPink *self)
{
    boss_bossBase_releaseModels(self);
}

/* Enters its shape for others: a cone from its place (radius 12) to 200 below (radius 15). */
void boss_ThrowObjectPink_doPreDraw(boss_ThrowObjectPink *self)
{
    Point top, bottom;
    Vec height = vecZwFirst(0.0f, 200.0f, 0.0f, 0.0f);
    Vec place = self->origin;
    Vec below = sub(place, height);
    self->position = place;
    top.q = (u128)place;
    bottom.q = (u128)below;
    top[3] = 12.0f;
    bottom[3] = 15.0f;
    shadow_addAlongRay(top.q, bottom.q, self, 1.0f, 0.0f);
}

/* Moves on and hits everything between its foot and 60 above it, 10 around, with power 20. It is removed when it is more than
 * 3000 away from the middle of the stage. */
void boss_ThrowObjectPink_doUpdate(boss_ThrowObjectPink *self)
{
    switch (self->bossState) {
    case THROWN_READY:
        break;
    case THROWN_BOUNCE:
        boss_ThrowObjectPink_stateBounce(self);
        break;
    case THROWN_DROP:
        boss_ThrowObjectPink_stateDrop(self);
        break;
    case THROWN_FALL:
        boss_ThrowObjectPink_stateFall(self);
        break;
    case THROWN_RISE:
        boss_ThrowObjectPink_stateRise(self);
        break;
    }
#ifndef VERSION_SCPS_15096
    ((HitRows &)self->hit).row[0] = (s128 &)self->direction;
#endif
    Vec height = vec(0.0f, 60.0f, 0.0f, 0.0f);
    Vec place = self->origin;
    Vec top = __builtin_mips5900_vadd(15, place, height, place);
#ifdef VERSION_SCPS_15096
    /* matching device: the registers in which the rows are loaded */
    s128 row0 = ((HitRows &)self->hit).row[0];
    s128 row1 = ((HitRows &)self->hit).row[1];
    register s128 row3 asm("t5") = ((HitRows &)self->hit).row[3];
    register s128 row2 asm("t6") = ((HitRows &)self->hit).row[2];
    HitRows copy;
    copy.row[0] = row0;
#else
    /* matching device: the registers in which the rows are loaded */
    s128 row2 = ((HitRows &)self->hit).row[2];
    register s128 row1 asm("t4") = ((HitRows &)self->hit).row[1];
    register s128 row3 asm("t5") = ((HitRows &)self->hit).row[3];
    HitRows copy;
    copy.row[0] = ((HitRows &)self->hit).row[0];
#endif
    copy.row[1] = row1;
    copy.row[2] = row2;
    copy.row[3] = row3;
    copy.row[4] = ((HitRows &)self->hit).row[4];
    hitCylinder(&self->hits, (u128)place, (u128)top, self->boss, 10.0f, copy);
    if (length(self->origin) > 3000.0f)
        Entity_kill(self);
    else
        boss_ThrowObjectPink_pushApart(self);
}

/* Pushes the object away from the first ten ThrowObjects, if their distance along the ground is less than two radii. */
void boss_ThrowObjectPink_pushApart(boss_ThrowObjectPink *self)
{
    char name[32];
    for (s32 i = 0; i < 10; ++i) {
        sprintf(name, "ThrowObject%02d", i);
        TextName key(name);
        boss_ThrowObjectPink *other = (boss_ThrowObjectPink *)entities_find(&key);
        if (other && other != self) {
            Point there = (u128 &)other->position;
            Point here = (u128 &)self->origin;
            there[1] = 0.0f;
            Vec b = (Vec)(here[1] = 0.0f);
            Vec a = (Vec)there.q;
            f32 distance = length(sub(a, b));
            f32 diameter = self->radius * 2.0f;
            if (distance < diameter) {
                Vec away = sub(b, a);
                /* each product is a new value, so it gets a register of its own */
                Vec push;
                push = __builtin_mips5900_vmulf(15, away, diameter, push);
                Vec step;
                step = __builtin_mips5900_vmulf(15, push, 1.0f / distance, step);
                step = __builtin_mips5900_vmulf(15, step, self->frameTime, step);
                self->origin = __builtin_mips5900_vadd(15, self->origin, step, self->origin);
            }
        }
    }
}

void boss_ThrowObjectPink_interact(boss_ThrowObjectPink *self)
{
    boss_HitList_deliver(&self->hits);
}

}

/* The part of the way that was free, as the ray leaves it in the fourth float. */
static inline f32 freePart(u128 point)
{
    Point copy;
    copy.q = point;
    return copy[3];
}

/* matching device: normalized with one value for sum and result */
static inline Vec normalizedInPlace(Vec v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 factor = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, factor, d);
    return d;
}

static inline Point &velocityOf(boss_ThrowObjectPink *self) { return (Point &)self->velocity; }

extern "C" {

/* THROWN_BOUNCE: jumps over the stage. On the ground it keeps its speed, but turns into a random direction, with dust and a
 * quake; from a wall it bounces back with 95 percent, and 20 towards the audience. After five seconds it rises. */
void boss_ThrowObjectPink_stateBounce(boss_ThrowObjectPink *self)
{
    if (self->activeStep() == -1)
        return;

    Vec old = self->origin;
    Vec moved = add(old, scaled((Vec)velocityOf(self).q, self->frameTime));
    (u128 &)self->origin = (u128)moved;
    Vec lift = vecZwFirst(0.0f, 5.0f, 0.0f, 0.0f);
    RayHit hit;
    Vec from = add(old, lift);
    Vec to = add(moved, lift);
    LineHit_constructThick(&hit, (u128)from, (u128)to, self, 0, 0, 5.0f);
    if (hit.hit) {
        Vec normal = (Vec)hit.normal;
        Vec up = vecZwFirst(0.0f, 1.0f, 0.0f, 0.0f);
        if (dot(normal, up) > 0.0f) {
            if (velocityOf(self)[1] < 0.0f) {
                s128 words = (s128)velocityOf(self).q;  /* matching device: read as in the comparison before */
                Vec velocity = (Vec)words;
                f32 speed = dot(up, velocity);
                Vec landed = add(old, scaled(scaled(velocity, 1.0f - freePart(hit.point)), self->frameTime));
                (u128 &)self->origin = (u128)landed;
                boss_Attachment_start(&self->bounce);
                boss_Effect_setPosition(&self->dust, (u128 &)self->origin);
                boss_Attachment_start(&self->dust);
                WorldMatrix turn;
                makeTurnY(turn, Random_float(gameRandom, -3.1415927f, 3.1415927f));
                Vec turned = (Vec)multiplyMatrixVector(&turn, velocityOf(self).q);
                Vec bounced = add(turned, scaled(up, speed * -2.0f));
                velocityOf(self).q = (u128)bounced;
                cameras_shake(0.5f, 5.0f, 0.5f, 0.0f);
            }
        } else {
            Vec velocity = (Vec)velocityOf(self).q;
            f32 speed = dot(normal, velocity);
            Vec landed = add(old, scaled(scaled(velocity, 1.0f - freePart(hit.point)), self->frameTime));
            (u128 &)self->origin = (u128)landed;
            Vec bounced = scaled(add(velocity, scaled(normal, speed * -2.0f)), 0.95f);
            velocityOf(self).q = (u128)bounced;
            f32 side = Random_float(gameRandom, -2.0f, 2.0f);
            Vec push = scaled(normalizedInPlace(vec(side, 0.0f, 1.0f, 0.0f)), 20.0f);
            Vec pushed = add((Vec)velocityOf(self).q, push);
            velocityOf(self).q = (u128)pushed;
        }
    }
    velocityOf(self)[1] = velocityOf(self)[1] - self->gravity * self->frameTime;
    if (boss_bossBase_getTime(self, BOSS_STATE) >= 5.0f)
        boss_bossBase_setState(self, THROWN_RISE, true);
}

/* THROWN_DROP (never used): falls from the height 150 onto the player; on the ground its speed is halved and turned round. */
void boss_ThrowObjectPink_stateDrop(boss_ThrowObjectPink *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0: {
        Vec top = add((Vec)boss_getPlayerPosition(), vecZwFirst(0.0f, 0.0f, -1.0f, 0.0f));
        (u128 &)self->origin = (u128)top;
        (*(Point *)&self->origin)[1] = 150.0f;
        velocityOf(self).q = vectorZwFirst(0.0f, 0.0f, 0.0f, 0.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 1: {
        Vec velocity = (Vec)(velocityOf(self)[1] = velocityOf(self)[1] - self->gravity * self->frameTime * 0.5f);
        Vec old = self->origin;
        Vec moved = add(old, scaled(velocity, self->frameTime));
        (u128 &)self->origin = (u128)moved;
        RayHit hit;
        LineHit_construct(&hit, (u128)old, (u128)moved, self, 0, 0);
        if (hit.hit) {
            /* matching device: freePart written out, because its copy of the point lies between the vector steps; the
             * volatile stores and the asm statements keep that order */
            Point blocked;
            struct {
                Point *p;
                s32 axis;
            } part;
            Vec back = scaled((Vec)velocityOf(self).q, -0.5f);
            Vec point = (Vec)hit.point;
            Vec step = scaled(back, self->frameTime);
            part.p = &blocked;
            *(volatile s128 *)&self->velocity = (s128)back;
            f32 rest = 1.0f - lane((u128)point, 3);
            Vec landed = add(point, scaled(step, rest));
            asm("" : "+j"(landed));
            *(volatile Vec *)&blocked = point;
            asm("" : "+j"(landed));
            (u128 &)self->origin = (u128)landed;
            part.axis = 3;
        }
        break;
    }
    }
}

/* THROWN_FALL (never used): falls from where it is and bounces off everything with 95 percent. */
void boss_ThrowObjectPink_stateFall(boss_ThrowObjectPink *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        self->falls = true;
        velocityOf(self).q = vectorZwFirst(0.0f, 0.0f, 0.0f, 0.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1: {
        Vec velocity = (Vec)(velocityOf(self)[1] = velocityOf(self)[1] - self->gravity * self->frameTime * 0.5f);
        s128 from = (s128 &)self->origin;
        Vec old = (Vec)from;
        Vec moved = add((Vec)from, scaled(velocity, self->frameTime));
        (u128 &)self->origin = (u128)moved;
        RayHit hit;
        LineHit_construct(&hit, (u128)from, (u128)moved, self, 0, 0);
        if (hit.hit) {
            velocity = (Vec)velocityOf(self).q;
            Vec landed = add(old, scaled(scaled(velocity, 1.0f - freePart(hit.point)), self->frameTime));
            Vec up = vecZwFirst(0.0f, 1.0f, 0.0f, 0.0f);
            Vec bounced = scaled(add(velocity, scaled(up, dot((Vec)hit.normal, velocity) * -2.0f)), 0.95f);
            (u128 &)self->origin = (u128)landed;
            velocityOf(self).q = (u128)bounced;
        }
        break;
    }
    }
}

/* THROWN_RISE: goes up into the sky, faster and faster. */
void boss_ThrowObjectPink_stateRise(boss_ThrowObjectPink *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        self->riseSpeed = 0.0f;
        self->riseHeight = 0.0f;
        break;
    case 1: {
        f32 frameTime = self->frameTime;
        self->riseSpeed += self->riseAcceleration * frameTime;
        self->riseHeight += self->riseSpeed * frameTime;
        /* adds the whole height in each frame, not only what came to it */
        self->origin = add(self->origin, vec(0.0f, self->riseHeight, 0.0f, 0.0f));
        break;
    }
    }
}

const char *boss_LaserPink_getStateName(boss_LaserPink *, s32 state)
{
    if (state < 1)
        return boss_LaserPink_stateNames[state];
    return 0;
}

void boss_LaserPink_destruct(boss_LaserPink *self)
{
    *(const void ***)self = boss_LaserPink_vtable;
    Entity_kill(self);
    boss_Effect_destruct(&self->hitEffect);
    boss_Effect_destruct(&self->endEffect2);
    boss_Effect_destruct(&self->startEffect);
    boss_Effect_destruct(&self->endEffect);
    destroyBase(self);
}

void boss_LaserPink_delete(boss_LaserPink *self)
{
    *(const void ***)self = boss_LaserPink_vtable;
    Entity_kill(self);
    boss_Effect_destruct(&self->hitEffect);
    boss_Effect_destruct(&self->endEffect2);
    boss_Effect_destruct(&self->startEffect);
    boss_Effect_destruct(&self->endEffect);
    boss_bossBase_destruct_base(self);
    _ZdlPv(self);
}

void boss_LaserPink_onKill(boss_LaserPink *self)
{
    boss_bossBase_releaseModels(self);
}

/* Makes the ray longer or, at the end, thinner; then moves the effects to its ends and hits everything along it. */
void boss_LaserPink_doUpdate(boss_LaserPink *self)
{
    switch (self->bossState) {
    case LASER_READY:
        break;
    case LASER_BEGIN:
        self->length = 0.0f;
        boss_bossBase_setState(self, LASER_SHOOT, true);
        break;
    case LASER_SHOOT:
        boss_LaserPink_stateShoot(self);
        break;
    case LASER_END:
        self->width -= 2.0f * self->frameTime;
        if (self->width <= 0.0f) {
            boss_bossBase_releaseModels(self);
            boss_Attachment_stop(&self->endEffect);
            boss_Attachment_stop(&self->startEffect);
            boss_Attachment_stop(&self->endEffect2);
            Entity_kill(self);
        }
        break;
    }
    boss_Effect_setPosition(&self->endEffect, (u128 &)self->end);
    boss_Effect_setPosition(&self->startEffect, (u128 &)self->start);
    boss_Effect_setPosition(&self->endEffect2, (u128 &)self->end);
#ifndef VERSION_SCPS_15096
    ((HitRows &)self->hit).row[0] = (s128 &)self->direction;
#endif
    HitRows copy = (HitRows &)self->hit;
    hitLine(&self->hits, (u128 &)self->start, (u128 &)self->end, self->boss, copy);
    (u128 &)self->scale = vector(self->width, self->width, self->length * 0.1f, 0.0f);
}

/* Carries out the hits; where the ray has met somebody, sparks fly at the player. */
void boss_LaserPink_interact(boss_LaserPink *self)
{
    boss_HitList_deliver(&self->hits);
    if (self->hits.hasHit) {
        boss_Attachment_start(&self->hitEffect);
        Vec player = (Vec)boss_getPlayerPosition();
        player = __builtin_mips5900_vadd(15, player, vecZwFirst(0.0f, 5.0f, 0.0f, 0.0f), player);
        boss_Effect_setPosition(&self->hitEffect, (u128)player);
    }
    asm("");    /* matching device: keeps the call above from becoming a jump */
}

/* LASER_SHOOT: the ray grows up to maxLength, or to the first wall. */
void boss_LaserPink_stateShoot(boss_LaserPink *self)
{
    RayHit wall;
    self->length += self->growth * self->frameTime;
    if (self->maxLength < self->length)
        self->length = self->maxLength;
    Vec start = self->start;
    Vec end = add(start, scaled(self->direction, self->length));
    self->end = end;
    castRay(&wall, start, end, self, 0, 0);
    if (wall.hit) {
        self->length *= freePart(wall.point);
        self->end = add(self->start, scaled(self->direction, self->length));
    }
}

/* An empty constructor of the two vectors in a light; the loop over them has stayed. */
void boss_StageLight_construct(boss_StageLight *)
{
    s32 left = 1;
    while (left--) {
    }
}

const char *boss_LightCtrl_getStateName(boss_LightCtrl *, s32 state)
{
    if (state < 1)
        return boss_LightCtrl_stateNames[state];
    return 0;
}

void boss_LightCtrl_destruct(boss_LightCtrl *self)
{
    *(const void ***)self = boss_LightCtrl_vtable;
    destroyBase(self);
}

void boss_LightCtrl_delete(boss_LightCtrl *self)
{
    *(const void ***)self = boss_LightCtrl_vtable;
    boss_bossBase_destruct_base(self);
    _ZdlPv(self);
}

void boss_LightCtrl_doUpdate(boss_LightCtrl *self)
{
    switch ((u32)self->bossState) {
    case LIGHTS_READY:
    case LIGHTS_DARK:
    case LIGHTS_BRIGHT:
        break;
    case LIGHTS_SWITCH_TO_DARK:
        boss_LightCtrl_stateSwitchToDark(self);
        break;
    case LIGHTS_SWITCH_TO_BRIGHT:
        boss_LightCtrl_stateSwitchToBright(self);
        break;
    case LIGHTS_FADE_TO_BRIGHT:
        boss_LightCtrl_stateFadeToBright(self);
        break;
    case LIGHTS_FADE_TO_DARK:
        boss_LightCtrl_stateFadeToDark(self);
        break;
    }
    boss_LightCtrl_apply(self);
}

/* LIGHTS_SWITCH_TO_DARK: the bright lights go off within 20 frames, then the dark ones come on. */
void boss_LightCtrl_stateSwitchToDark(boss_LightCtrl *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        self->brightness[1] = 0.0f;
        self->brightness[0] -= 0.05f;
        if (self->brightness[0] < self->brightness[1]) {
            self->brightness[0] = self->brightness[1];
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 1:
        self->brightness[0] = 0;
        self->brightness[1] += 0.05f;
        if (self->brightness[1] >= 1.0f) {
            self->brightness[1] = 1.0f;
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 2:
        boss_bossBase_advance(self, BOSS_STATE);
        break;
    }
}

/* LIGHTS_SWITCH_TO_BRIGHT: the other way round. */
void boss_LightCtrl_stateSwitchToBright(boss_LightCtrl *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        self->brightness[0] = 0.0f;
        self->brightness[1] -= 0.05f;
        if (self->brightness[1] < self->brightness[0]) {
            self->brightness[1] = self->brightness[0];
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 1:
        self->brightness[1] = 0;
        self->brightness[0] += 0.05f;
        if (self->brightness[0] >= 1.0f) {
            self->brightness[0] = 1.0f;
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 2:
        boss_bossBase_advance(self, BOSS_STATE);
        break;
    }
}

/* LIGHTS_FADE_TO_BRIGHT: from dark to bright in two seconds. */
void boss_LightCtrl_stateFadeToBright(boss_LightCtrl *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        self->brightness[0] = 0;
        self->brightness[1] = 1.0f;
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1:
        self->brightness[0] += self->frameTime * 0.5f;
        self->brightness[1] -= self->frameTime * 0.5f;
        if (self->brightness[0] >= 1.0f) {
            self->brightness[0] = 1.0f;
            self->brightness[1] = 0;
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    }
}

/* LIGHTS_FADE_TO_DARK: from bright to dark in two seconds. */
void boss_LightCtrl_stateFadeToDark(boss_LightCtrl *self)
{
    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        self->brightness[1] = 0;
        self->brightness[0] = 1.0f;
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1:
        self->brightness[1] += self->frameTime * 0.5f;
        self->brightness[0] -= self->frameTime * 0.5f;
        if (self->brightness[1] >= 1.0f) {
            self->brightness[1] = 1.0f;
            self->brightness[0] = 0;
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    }
}

/* Ends the song, but only if this object has started it. */
void boss_BGMCtrl_stop(boss_BGMCtrl *self)
{
    if (self->ownsSong) {
        music_playStream(0);
        self->track = 0;
        self->stopped = true;
        self->ownsSong = false;
    }
}

void boss_PillarPoints_delete(boss_PillarPoints *self)
{
    self->table = boss_PlaceVisitor_vtable;
    _ZdlPv(self);
}

void boss_PillarPoints_destruct(boss_PillarPoints *self)
{
    self->table = boss_PlaceVisitor_vtable;
}

/* Called for each point of the stage; keeps the places of the points hashira_... */
void boss_PillarPoints_visit(boss_PillarPoints *self, const StagePoint *point)
{
    /* matching device: beginsWith with fixed registers */
    NameWords name = (NameWords)point->name.lo;
    register NameWords prefix asm("$15") = (NameWords)boss_PillarPoints_prefix;
    NameWords zeros, used;
    register NameWords equal asm("$15");
    s64 begins;
    asm("pceqb %0,%1,$0" : "=r"(zeros) : "r"(prefix));
    asm("pceqb %0,%1,$0" : "=r"(used) : "r"(zeros));
    asm("pand %0,%1,%2" : "=r"(name) : "r"(name), "r"(used));
    asm("pceqw %0,%1,%2" : "=r"(equal) : "r"(name), "r"(prefix));
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(begins) : "r"(equal));
    if (begins) {
        self->position[self->count] = point->position;
        self->count++;
    }
}

void boss_DemoProxy_destruct(boss_DemoProxy *self)
{
    (&self->camera)->table = ModelEvent_vtable;
    *(const void ***)self = Entity_vtable;
}

void boss_DemoProxy_delete(boss_DemoProxy *self)
{
    (&self->camera)->table = ModelEvent_vtable;
    *(const void ***)self = Entity_vtable;
    _ZdlPv(self);
}

/* Waits for the end of the demo; then the camera is free again and the object removes itself. */
void boss_DemoProxy_update(boss_DemoProxy *self)
{
    if (!(self->demo->isRunning() & 0xFF)) {
        boss_DemoEvent_end(&self->camera);
        stageCommand_clearStage(1);
        boss_resetPlayCamera(0.0f);
        Entity_kill(self);
    }
}

/* Gives a slot of a model a motion and moves it on once, so that the new posture shows at once. */
void boss_playMotion(PuppetModel *model, const Octaword *motion, s32 slot, u8 fromStart, f32 blend)
{
    if (Puppet_setMotion(model, motion, 1, slot, blend) != 0) {
        if (fromStart)
            Puppet_applyMotions(model);
    }
    Puppet_getMotionLength(model, 0, slot);
}

}
