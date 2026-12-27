/*
 * The demos that are played with the models of the game: their Lua script, their actors, cameras, lights, effects and planes,
 * and the records from which all of it is made. mot_stream.h tells how a demo runs, demo_script.h what its script can do.
 *
 * Order of the file: the script object; tracks (keys with times, and what holds between two of them); the actors with what is
 * special for some of them; the MotStream; the functions motStream_... that the player of the demos and the reader of the
 * records call for the running demo; vectors and lists of keys; the script functions; the smaller classes; functions that
 * need more help to match; destructors. Five functions that need other options of the compiler are in mot_stream/.
 */
#include "game/scripts/mot_stream.h"

using simd::Octaword;

typedef f32 Floats __attribute__((vector_size(16)));
typedef s32 Words __attribute__((vector_size(16)));
typedef long long Pairs __attribute__((vector_size(16)));

/* matching device: the constant register of the vector unit, (0, 0, 0, 1) */
register Floats vecUnit asm("vf0");

struct Scene;

extern "C" {
/* C library */
s32 sscanf(const char *text, const char *format, ...);
s32 sprintf(char *out, const char *format, ...);
s32 strcmp(const char *a, const char *b);
s32 strncmp(const char *a, const char *b, u32 count);
u32 strlen(const char *text);
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);

/* names and memory */
Octaword Octaword_fromText(const char *text) throw();
void *_Znwj(u32 size) throw();
void _ZdlPv(void *memory) throw();
void *MemoryManager_allocate(u32 size, const char *what, const char *function);  /* memory of the game's own allocator */
void MemoryManager_free(void *memory);                                       /* gives it back */

/* scripts */
void LuaScript_construct(DemoScript *script);                                 /* opens a Lua state */
void LuaScript_destruct(DemoScript *script);                                 /* closes it */
void LuaScript_call(DemoScript *script, const char *function);           /* calls a function of the script */
const char *LuaScript_doBuffer(DemoScript *script, const char *text, s32 size, const char *name);    /* runs a text */

/* the scene and its models */
void *getSceneManager();                                                  /* all scenes */
Scene *SceneManager_getFirst(void *scenes);                                     /* the present one */
SceneModel *Scene_createModel(Scene *scene, const Octaword &name, const Matrix &place, s32 isBackground);
SceneModel *Scene_findModel(Scene *scene, const Octaword &name);          /* finds a model */
void Scene_deleteModel(Scene *scene, SceneModel *model);                    /* removes it */
s32 Scene_deleteModelByName(Scene *scene, const Octaword &name);
void Model_setMatrix(SceneModel *model, const Matrix &world);             /* sets its place */

/* matrices */
void Matrix_construct(void *matrix);                                       /* constructor of a matrix, does nothing */
Matrix *Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);
Matrix *Matrix_fromQuaternion(Matrix *out, u128 quaternion);
u128 I3dQuaternion_slerpByValue(u128 a, u128 b, f32 weight);                         /* between two quaternions */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);                         /* four floats as a vector */
}

static inline Scene *presentScene() { return SceneManager_getFirst(getSceneManager()); }

static inline Floats add(Floats a, Floats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Floats scale(Floats v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

/* Two floats in the even words of a register, and four as a vector. */
static inline Words packPair(f32 low, f32 high)
{
    Words pair;
    /* matching device: packs the words of two floats without memory in between. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}
static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy = packPair(x, y);
    Words zw = packPair(z, w);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* The vector with another w. */
static inline u128 withW(Floats v, f32 w)
{
    Words high;
    /* matching device: the new w is packed beside z. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (u128)__builtin_mips5900_pcpyld((Pairs)high, (Pairs)v);
}

/* The vector with another y. */
static inline u128 withY(u128 v, f32 y)
{
    Words low;
    /* matching device: the new y is packed beside x. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pairs)v, (Pairs)v), (Pairs)low);
}

static inline s32 sameHalf(u128 a, u128 b)
{
    Words equal = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    /* matching device: makes one number of the four comparisons. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

/* Whether two names are the same. */
static inline bool operator==(const Octaword &a, const Octaword &b)
{
    return sameHalf(a.lo, b.lo) && sameHalf(a.hi, b.hi);
}
static inline bool operator!=(const Octaword &a, const Octaword &b) { return !(a == b); }

/* The matrix that changes nothing. */
static inline Matrix identity()
{
    MatrixRows m;
    Matrix_construct(&m);
    u128 zero = 0;
    u128 unit = (u128)__builtin_mips5900_prot3w((Words)vecUnit);
    u128 w = (u128)__builtin_mips5900_pcpyud((Pairs)zero, (Pairs)unit);
    u128 y = (u128)__builtin_mips5900_pcpyud((Pairs)w, (Pairs)zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.position = w;
    m.y = y;
    m.x = x;
    m.z = z;
    return (Matrix &)m;
}

/* A matrix that only moves. */
static inline Matrix translation(u128 offset)
{
    /* matching device: the register that the two masked moves fill. */
    register Floats initial asm("vf1");
    asm("" : "=j"(initial));
    Matrix m;
    Floats w = __builtin_mips5900_vmove(7, (Floats)offset, initial);
    w = __builtin_mips5900_vmove(8, vecUnit, w);
    Pairs zero = (Pairs)(__int128_t)0;
    Pairs y = __builtin_mips5900_pcpyud(__builtin_mips5900_pcpyud(zero, (Pairs)__builtin_mips5900_prot3w((Words)vecUnit)), zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.position = (u128)w;
    m.x = (u128)x;
    m.y = (u128)y;
    m.z = (u128)z;
    return Matrix(m);
}

/* A matrix that only makes larger. */
static inline Matrix scaling(f32 factor)
{
    Matrix m;
    Floats v = (Floats)simd_Vector_make(factor, factor, factor, 0.0f);
    m.x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.position = (u128)vecUnit;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

extern "C" {

/* ---- The script ---- */

/* A vector from a text of three numbers. */
u128 demoScript_readVector(const char *text)
{
    f32 v[3];
    sscanf(text, "%f %f %f", &v[0], &v[1], &v[2]);
    return makeVector(v[0], v[1], v[2], 0.0f);
}

s32 script_demo_print(lua_State *state);
s32 script_push_all_lights(lua_State *state);
s32 script_pop_all_lights(lua_State *state);
s32 script_create_object(lua_State *state);
s32 script_create_bg(lua_State *state);
s32 script_delete_object(lua_State *state);
s32 script_object_display(lua_State *state);
s32 script_set_player_weapon(lua_State *state);
s32 script_set_black_in_time(lua_State *state);
s32 script_set_white_out_time(lua_State *state);
s32 script_set_bgm_start_time(lua_State *state);
s32 script_is_gallery(lua_State *state);

}

/* Makes a function known to the script under a name. */
static inline void addFunction(lua_State *state, const char *name, lua_CFunction function)
{
    lua_pushstring(state, name);
    lua_pushcclosure(state, function, 0);
    lua_settable(state, LUA_GLOBALSINDEX);
}

static inline void constructScript(DemoScript *self)
{
    /* matching device: an unused local keeps the 16 spare bytes of stack (the allocator of the vector). */
    s32 allocator;
    asm("" : "=m"(allocator));
    LuaScript_construct(self);
    lua_State *state = self->state;
    demoScript = self;
    self->lights.last = 0;
    self->lights.limit = 0;
    self->initCalled = false;
    self->endCalled = false;
    self->lights.first = 0;
    addFunction(state, "print", script_demo_print);
    addFunction(state, "push_all_lights", script_push_all_lights);
    addFunction(state, "pop_all_lights", script_pop_all_lights);
    addFunction(state, "create_object", script_create_object);
    addFunction(state, "create_bg", script_create_bg);
    addFunction(state, "delete_object", script_delete_object);
    addFunction(state, "object_display", script_object_display);
    addFunction(state, "set_player_weapon", script_set_player_weapon);
    addFunction(state, "set_black_in_time", script_set_black_in_time);
    addFunction(state, "set_white_out_time", script_set_white_out_time);
    addFunction(state, "set_bgm_start_time", script_set_bgm_start_time);
    addFunction(state, "is_gallery", script_is_gallery);
    /* matching device: keeps the last call from becoming a jump. */
    asm volatile("");
}

extern "C" {

/* Opens the Lua state of a demo and gives it the functions of the demos. */
void DemoScript_construct_base(DemoScript *self)
{
    constructScript(self);
}

void DemoScript_construct(DemoScript *self)
{
    constructScript(self);
}

/* ---- Tracks ---- */

/* The camera at a time between two keys: everything in a straight line. */
void CamKey_interpolate(CamKey *out, const CamKey *before, const CamKey *after, f32 time)
{
    f32 start = before->time;
    f32 total = after->time - start;
    Floats eyeBefore = (Floats &)before->eye;
    Floats eyeAfter = (Floats &)after->eye;
    f32 viewBefore = before->fieldOfView;
    f32 viewAfter = after->fieldOfView;
    f32 elapsed = time - start;
    f32 weight, rest;
    Floats second, first;

    out->time = time;
    weight = elapsed / total;
    second = scale(eyeAfter, weight);
    rest = 1.0f - weight;
    out->fieldOfView = viewBefore * rest + viewAfter * weight;
    first = scale(eyeBefore, rest);
    (Floats &)out->eye = __builtin_mips5900_vadd(15, first, second, first);
    (Floats &)out->direction = add(scale((Floats &)before->direction, rest), scale((Floats &)after->direction, weight));
    (Floats &)out->down = add(scale((Floats &)before->down, rest), scale((Floats &)after->down, weight));
}

void Float4Key_interpolate(Float4Key *out, const Float4Key *before, const Float4Key *after, f32 time)
{
    f32 start = before->time;
    f32 end = after->time;
    Floats first = (Floats &)before->value;
    Floats second = (Floats &)after->value;

    out->time = time;
    f32 weight = (time - start) / (end - start);
    (Floats &)out->value = add(scale(first, 1.0f - weight), scale(second, weight));
}

}

/* The references keep the store of one vector in front of the loads of the next. */
static inline void blend(Floats &out, const Floats &a, const Floats &b, f32 weightA, f32 weightB, f32 factor)
{
    out = scale(add(scale(a, weightA), scale(b, weightB)), factor);
}

extern "C" {

/* The place at a time between two keys: position and scale in a straight line, the rotation along the shortest arc. */
void PoseKey_interpolate(Pose *out, const PoseKey *before, const PoseKey *after, f32 time)
{
    f32 rest = after->time - time;
    f32 elapsed = time - before->time;
    f32 total = elapsed + rest;
    blend((Floats &)out->position, (Floats &)before->position, (Floats &)after->position, rest, elapsed, 1.0f / total);
    blend((Floats &)out->scale, (Floats &)before->scale, (Floats &)after->scale, rest, elapsed, 1.0f / total);
    /* matching device: the second rotation is loaded before the first. */
    u128 end = after->rotation;
    out->rotation = I3dQuaternion_slerpByValue(before->rotation, end, rest / total);
}

/* Erases the keys that are over: all whose successor is earlier than the time. */
void PoseTrack_dropOldKeys(PoseTrack *track, f32 time)
{
    if (track->keys.empty())
        return;
    Iterator<PoseKey> key = track->keys.begin();
    while (key != track->keys.end()) {
        Iterator<PoseKey> next = key;
        ++next;
        if (next == track->keys.end())
            return;
        if (!(next->time < time))
            return;
        key = track->keys.erase(key);
    }
}

/*
 * The place at a time. Before the first key it is the first one, behind the last key the last one. jumped may be 0; it tells
 * whether the present key holds until the next one: colors must not be mixed either then. False without a key.
 */
s32 PoseTrack_getPose(PoseTrack *track, Pose *out, bool *jumped, f32 time)
{
    if (track->keys.first == track->keys.last)
        return 0;
    if (jumped)
        *jumped = false;
    if (time <= track->keys.first->time) {
        *out = *track->keys.first;
        return 1;
    }
    PoseKey *last = track->keys.last - 1;
    if (last->time <= time) {
        *out = *last;
        return 1;
    }
    Iterator<PoseKey> key = track->keys.begin();
    Iterator<PoseKey> previous = key;
    while (++key != track->keys.end()) {
        if (time <= key->time) {
            if (key->jumps) {
                *out = *previous;
                if (jumped)
                    *jumped = true;
                return 1;
            }
            PoseKey_interpolate(out, &*previous, &*key, time);
            return 1;
        }
        previous = key;
    }
    return 0;
}

/* The same as a matrix. */
s32 PoseTrack_getMatrix(PoseTrack *track, Matrix *out, bool *jumped, f32 time)
{
    Pose pose;
    if (PoseTrack_getPose(track, &pose, jumped, time)) {
        Matrix_fromQuaternion(out, pose.rotation);
        Floats x = (Floats &)out->x;
        Floats y = (Floats &)out->y;
        Floats z = (Floats &)out->z;
        /* matching device: the scale in the register of the vector unit that retail uses. */
        register Floats size asm("vf2") = (Floats &)pose.scale;
        (Floats &)out->x = __builtin_mips5900_vmulbc(7, x, size, 1, x);
        (Floats &)out->y = __builtin_mips5900_vmulbc(7, y, size, 2, y);
        (Floats &)out->z = __builtin_mips5900_vmulbc(7, z, size, 4, z);
        out->position = withW((Floats)pose.position, 1.0f);
        return 1;
    }
    return 0;
}

void IntTrack_dropOldKeys(IntTrack *track, f32 time)
{
    track->dropOld(time);
}

static inline ListIterator<IntKey> insertNumber(ListIterator<IntKey> place, const IntKey *key)
{
    ListNode<IntKey> *node = (ListNode<IntKey> *)allocateBytes(sizeof(ListNode<IntKey>));
    IntKey *copy = &node->key;
    if (copy != 0) {
        node->key.value = key->value;
        node->key.time = key->time;
    }
    node->next = place.link;
    node->previous = place.link->previous;
    place.link->previous->next = node;
    place.link->previous = node;
    return ListIterator<IntKey>(node);
}

/* Adds a key at the end. */
s32 IntTrack_append(IntTrack *track, const IntKey *key)
{
    insertNumber(track->end(), key);
    return 1;
}

/* The number at a time: that of the last key that has begun. False without a key. */
s32 IntTrack_getValue(IntTrack *track, s32 *value, f32 time)
{
    ListNode<IntKey> *root = track->root;
    if (root->next == root)
        return 0;
    if (time <= track->first()->key.time) {
        *value = track->first()->key.value;
        return 1;
    }
    if (((ListNode<IntKey> *)root->previous)->key.time <= time) {
        *value = ((ListNode<IntKey> *)root->previous)->key.value;
        return 1;
    }
    ListCursor<IntKey> key = track->firstKey();
    *value = key->value;
    for (++key; key != track->endKey(); ++key) {
        if (time < key->time)
            return 1;
        *value = key->value;
    }
    return 0;
}

void ColorTrack_dropOldKeys(ColorTrack *track, f32 time)
{
    track->dropOld(time);
}

void ColorKey_copy(ColorKey *to, const ColorKey *from);

static inline ListIterator<ColorKey> insertColor(const ListIterator<ColorKey> &place, const ColorKey *key)
{
    ListNode<ColorKey> *node = (ListNode<ColorKey> *)malloc_alloc_allocate(sizeof(ListNode<ColorKey>));
    ColorKey *copy = &node->key;
    if (copy != 0)
        ColorKey_copy(copy, key);
    node->next = place.link;
    node->previous = place.link->previous;
    place.link->previous->next = node;
    place.link->previous = node;
    return ListIterator<ColorKey>(node);
}

s32 ColorTrack_append(ColorTrack *track, const ColorKey *key)
{
    insertColor(ListIterator<ColorKey>(track->root), key);
    return 1;
}

/* The color at a time. After a jump of the place (jumped) it is that of the next key, otherwise a mixture. */
s32 ColorTrack_getColor(ColorTrack *track, ColorKey *out, bool jumped, f32 time)
{
    ListNode<ColorKey> *root = track->root;
    if (root->next == root)
        return 0;
    if (time <= track->first()->key.time) {
        *out = track->first()->key;
        return 1;
    }
    if (((ListNode<ColorKey> *)root->previous)->key.time <= time) {
        *out = ((ListNode<ColorKey> *)root->previous)->key;
        return 1;
    }
    ListCursor<ColorKey> next = track->firstKey();
    ListCursor<ColorKey> previous = next;
    while (++next != track->endKey()) {
        if (time <= next.entry()->key.time) {
            if (jumped) {
                *out = next.entry()->key;
            } else {
                f32 weight = (time - previous.entry()->key.time) / (next.entry()->key.time - previous.entry()->key.time);
                f32 rest = 1.0f - weight;
                for (s32 i = 0; i < 4; i++)
                    out->channel[i] = (s32)(previous.entry()->key.channel[i] * rest +
                                            next.entry()->key.channel[i] * weight + 0.5f);
            }
            return 1;
        }
        previous = next;
    }
    return 0;
}

/* Erases the keys that are over: all whose successor has begun at the time. */
void Float4Track_dropOldKeys(Float4Track *track, f32 time)
{
    Iterator<Float4Key> key = track->begin();
    while (key != track->end()) {
        Iterator<Float4Key> next = key;
        ++next;
        if (next == track->end())
            return;
        if (!(next->time <= time))
            return;
        key = track->erase(key);
    }
}

void Float4Keys_insert(Float4Track *track, Iterator<Float4Key> place, const Float4Key &key);

s32 Float4Track_append(Float4Track *track, const Float4Key *key)
{
    if (track->last != track->limit) {
        construct(track->last, *key);
        /* matching device: read through a union, the end is read again behind the copy. */
        union AnyKey { Float4Key *key; u32 bits; };
        ++((AnyKey &)track->last).key;
    } else {
        Float4Keys_insert(track, track->end(), *key);
    }
    return 1;
}

s32 Float4Track_getValue(Float4Track *track, Float4Key *out, f32 time)
{
    if (track->first == track->last)
        return 0;
    if (time <= track->first->time) {
        *out = *track->first;
        return 1;
    }
    Float4Key *last = track->last - 1;
    if (last->time <= time) {
        *out = *last;
        return 1;
    }
    Iterator<Float4Key> key = track->begin();
    Iterator<Float4Key> previous = key;
    while (++key != track->end()) {
        if (time <= key->time) {
            Float4Key_interpolate(out, &*previous, &*key, time);
            return 1;
        }
        previous = key;
    }
    return 0;
}

/* ---- Actors ---- */

/* An actor without a model and without nodes. placeName names the node that is the actor itself. */
void DemoActor_construct_base(DemoActor *self, const Octaword *name, const Octaword *modelName, const Octaword *placeName,
                              s32 number)
{
    /* matching device: an unused local keeps the 16 spare bytes of stack (the allocator of the list). */
    u8 allocator[16];

    self->name = *name;
    self->modelName = *modelName;
    self->weapon = 0;
    self->hat = 0;
    self->length = 0;
    self->number = number;
    self->nodes.first = 0;
    self->nodes.last = 0;
    self->nodes.limit = 0;
    self->place.name = *placeName;
    self->place.keys.first = 0;
    self->place.keys.last = 0;
    self->place.keys.limit = 0;

    ListNode<IntKey> *root = (ListNode<IntKey> *)malloc_alloc_allocate(sizeof(ListNode<IntKey>));
    self->visibility.root = root;
    root->next = root;
    root->previous = root;

    self->hasLamp = false;
    self->hasEnergyLine = false;
    self->lampIsOn = false;
    self->effect.index = -1;
    self->effect.serial = -1;
    self->isPink = false;
    self->isBlue = false;
    self->isYellow = false;
    self->isRed = false;
    self->isSpecter = false;
    self->isPlayer = false;
    self->isNpc = false;
    self->isSoldier = false;
    self->shadowHeight = 0;
}

/* Half of a name. As a function on pointers, so that the compiler keeps the order of the copies. */
static inline void copyQuad(u128 *to, const u128 *from) { *to = *from; }

void PoseKeys_construct(PoseKeys *keys, const u8 *allocator);
void IntTrack_constructMalloc(IntTrack *track, const u8 *allocator);

}

extern "C" {
/* the table of the motions of the actors */
void *getMotionTable();
s32 MotionTable_addStream(void *table, DemoActor *actor, s32 number);
void MotionTable_removeNumber(void *table, s32 motion);

/* models */
s32 Model_attach(SceneModel *model, const Octaword &part);            /* puts another model on it */
void Model_showShape(SceneModel *model, const Octaword &shape, s32 visible);
void Model_replaceTexture(SceneModel *model, const Octaword &replaced, const Octaword &texture);
void Model_createSimulations(SceneModel *model);
void *Model_getMarks(SceneModel *model);
s32 LocatorSet_getMatrixByName(void *model, const Octaword &node, Matrix *out);      /* place of a node of a model */
void *getShapeFiles();
void ShapeFiles_applyTo(void *table, const Octaword &animation, SceneModel *model);  /* moves its textures */
void Scene_setEffect(Scene *scene, s32 kind);
void Scene_setEffectParameter(Scene *scene, u128 name, u128 value);
u128 quadword_fromText(const char *text);
void *getGameValues();
s32 Variables_getNumber(void *flags, const Octaword &name);

/* bones */
void Animator_setMotion(Animator *animator, s32 motion);
void Animator_setFirstTime(Animator *animator, f32 time);
void Animator_updateSimulations(Animator *animator);
s32 Animator_findNode(Animator *animator, const Octaword &bone);            /* number of a bone, or -1 */
s32 Animator_lookUpNode(Animator *animator, const Octaword &bone, s32 instead);
Matrix *Animator_getModelMtxArray(Animator *animator);                              /* places of the bones in the model */
Matrix *Animator_getLodMtxArray(Animator *animator, s32 unknown);

/* effects */
s32 EffectHandle_isAlive(EffectSlot *slot);                                    /* does it run? */
void *EffectHandle_placement(EffectSlot *slot);
void EffectPlacement_setMatrix(void *effect, const Matrix *place);
void effects_playWithMatrix(EffectSlot *out, const Octaword &name, const Matrix *place);
void EffectHandle_stop(EffectSlot *slot, s32 how);
void EffectHandle_setDepthShift(EffectSlot *slot, f32 value);

void boss_Matrix_construct(MatrixRows *out, u128 x, u128 y, u128 z, u128 position);
void shadow_addAt(const Matrix *place, f32 unknown, f32 strength);     /* a shadow on the ground */
}

/* What the player has selected in the game. */
struct Gadgets {
    u8 unknown_00[0x6C];
    s32 selected[4];
    s32 slot;                       /* 0x7C */

    /* matching device: the address as the first operand of the sum. */
    s32 current() const { return *(const s32 *)((s32)this + (slot << 2) + 0x6C); }
};
enum { GADGET_CLUB = 1, GADGET_NET = 2 };

extern "C" Gadgets playerStatus;

static inline s32 weaponOfPlayer() __attribute__((always_inline));      /* matching device */
static inline s32 weaponOfPlayer()
{
    s32 gadget;
    Gadgets *gadgets = &playerStatus;
    switch (motStream_getPlayerWeapon()) {
    case WEAPON_EMPTY:
        gadget = 0;
        break;
    case WEAPON_NET:
        gadget = GADGET_NET;
        break;
    case WEAPON_CLUB:
        gadget = GADGET_CLUB;
        break;
    default:
        gadget = gadgets->current();
        if (gadget != GADGET_CLUB && gadget != GADGET_NET)
            gadget = GADGET_CLUB;
        break;
    }
    return gadget;
}

/* matching device: a name copied as two vectors, whose stores can hit any field, keeps the load of the model behind them. */
struct NameAsVectors {
    Words half[2];
};

/* The comparison of the name of the demo. */
static inline s32 sameHalfOfDemo(u128 a, u128 b)
{
    Words equal = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    /* matching device: as in sameHalf; v0 is named so that the result of the whole does not go there. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal) : "v0");
    return result;
}
static inline bool isNamed(const Octaword &a, const Octaword &b)
{
    return sameHalfOfDemo(a.lo, b.lo) && sameHalf(a.hi, b.hi);
}

/* Names of moving textures (colors..., lampColors) and of textures of a monkey, ready as constants. */
extern "C" const Octaword motStream_colorsPink;
extern "C" const Octaword motStream_colorsYellow;
extern "C" const Octaword motStream_colorsBlue;
extern "C" const Octaword motStream_colorsRed;
extern "C" const Octaword motStream_soldierTexture;
extern "C" const Octaword motStream_monkeyTexture;
extern "C" const Octaword motStream_lampColors;

static inline bool hasModel(const DemoActor *self, const Octaword &name)
{
    return sameHalf(self->modelName.lo, name.lo) && sameHalf(self->modelName.hi, name.hi);
}


extern "C" {

/*
 * Makes the model of an actor. The name decides what else it gets: parts, moving textures, and what is to be done in each step.
 * Some names in the files are older than the models and are replaced first. "pl_b", "pl_g": the player as boy or girl; "bos_":
 * the bosses (pink, yellow, blue, red, Specter); "ape_mg1": the soldiers of "Mesal Gear".
 */
void DemoActor_createModel(DemoActor *self)
{
    const Octaword &name = self->modelName;
    self->shadowHeight = motStream_getShadowHeight();
    if (hasModel(self, Octaword_fromText("yellow_body")))
        self->modelName = Octaword_fromText("bos_yel_body_m");
    if (hasModel(self, Octaword_fromText("bos_spt_b")))
        self->modelName = Octaword_fromText("bos_sp2_body");
    if (hasModel(self, Octaword_fromText("pl_b_s012")))
        self->modelName = Octaword_fromText("pl_b_demo");
    if (hasModel(self, Octaword_fromText("pl_g_s012")))
        self->modelName = Octaword_fromText("pl_g_demo");

    self->motion = MotionTable_addStream(getMotionTable(), self, self->number);
    Scene *scene = presentScene();
    SceneModel *model = Scene_createModel(scene, name, identity(), 0);
    self->model = model;
    model->unknown_118 = 2;

    if (strncmp((const char *)&name, "pl_", 3) == 0) {
        s32 weapon = weaponOfPlayer();
        if (hasModel(self, Octaword_fromText("pl_b_nrm"))) {
            switch (weapon) {
            case GADGET_NET:
                self->weapon = Scene_createModel(scene, Octaword_fromText("gm_b_net"), identity(), 0);
                break;
            case GADGET_CLUB:
                self->weapon = Scene_createModel(scene, Octaword_fromText("gm_b_clb"), identity(), 0);
                break;
            }
            self->isPlayer = true;
        } else if (hasModel(self, Octaword_fromText("pl_g_nrm"))) {
            switch (weapon) {
            case GADGET_NET:
                self->weapon = Scene_createModel(scene, Octaword_fromText("gm_g_net"), identity(), 0);
                break;
            case GADGET_CLUB:
                self->weapon = Scene_createModel(scene, Octaword_fromText("gm_g_clb"), identity(), 0);
                break;
            }
            Model_attach(self->model, Octaword_fromText("pl_g_nrm_skirt"));
            self->isPlayer = true;
        }
        if (!isNamed(motStream_getName(), Octaword_fromText("s014a_c")))
            self->hasEnergyLine = true;
    }

    if (hasModel(self, Octaword_fromText("bos_pnk_body_m"))) {
        Octaword colors = motStream_colorsPink;
        ShapeFiles_applyTo(getShapeFiles(), colors, self->model);
        self->hasLamp = true;
        self->isPink = true;
    } else if (hasModel(self, Octaword_fromText("bos_yel_body_m"))) {
        self->hasLamp = true;
        self->isYellow = true;
        Octaword colors = motStream_colorsYellow;
        ShapeFiles_applyTo(getShapeFiles(), colors, self->model);
    } else if (hasModel(self, Octaword_fromText("bos_blu_body_m"))) {
        self->model->unknown_32 = false;
        Model_attach(self->model, Octaword_fromText("bos_blu_bike_m"));
        Model_attach(self->model, Octaword_fromText("bos_blu_gun_m"));
        Octaword colors = motStream_colorsBlue;
        ShapeFiles_applyTo(getShapeFiles(), colors, self->model);
        self->hasLamp = true;
        self->isBlue = true;
        if (motStream_isGallery()) {
            Scene_setEffect(scene, 2);
            Scene_setEffectParameter(scene, quadword_fromText("POS"), makeVector(0.0f, 925.0f, 8150.0f, 0.0f));
        }
    } else if (hasModel(self, Octaword_fromText("bos_sp2_body"))) {
        Model_attach(self->model, Octaword_fromText("bos_sp2_chair"));
        self->isSpecter = true;
    } else if (hasModel(self, Octaword_fromText("bos_red_body_m"))) {
        Model_showShape(self->model, Octaword_fromText("clubRShape"), false);
        Model_showShape(self->model, Octaword_fromText("clubLShape"), false);
        Model_showShape(self->model, Octaword_fromText("thornLShape"), false);
        Model_showShape(self->model, Octaword_fromText("thornRShape"), false);
        Octaword colors = motStream_colorsRed;
        ShapeFiles_applyTo(getShapeFiles(), colors, self->model);
        self->hasLamp = true;
        self->isRed = true;
    } else if (hasModel(self, Octaword_fromText("bos_drg_body_d_m"))) {
        Scene_deleteModel(scene, self->model);
        self->model = Scene_createModel(scene, Octaword_fromText("bos_drg_ufobody_m"), identity(), 0);
        Model_attach(self->model, name);
        Model_showShape(self->model, Octaword_fromText("bos_wht_lowpolyShape"), false);
    } else if (hasModel(self, Octaword_fromText("ape_mg1_body_b"))) {
        void *flags = getGameValues();
        s32 played = Variables_getNumber(flags, Octaword_fromText("mgs_play_flag"));
        if (played & 2) {
            Model_attach(self->model, Octaword_fromText("ape_mg9_heru_b"));
        } else {
            Model_attach(self->model, Octaword_fromText("ape_mg1_heru_b"));
            Model_attach(self->model, Octaword_fromText("ape_prg_mg1_h_band_b"));
            Model_createSimulations(self->model);
        }
        Model_attach(self->model, Octaword_fromText("ape_nrmy_eye_b"));
        Model_attach(self->model, Octaword_fromText("ape_mg1_head_b"));
        {
            Octaword texture, replaced;
            (NameAsVectors &)texture = (const NameAsVectors &)motStream_soldierTexture;
            (NameAsVectors &)replaced = (const NameAsVectors &)motStream_monkeyTexture;
            Model_replaceTexture(self->model, replaced, texture);
        }
        Octaword colors = motStream_lampColors;
        ShapeFiles_applyTo(getShapeFiles(), colors, self->model);
        self->model->unknown_32 = false;
        self->hasLamp = true;
        self->lampIsOn = true;
        self->isSoldier = true;
    } else if (hasModel(self, Octaword_fromText("dem_npc_body"))) {
        self->isNpc = true;
    }
    Animator_setMotion(self->model->animator, self->motion);
}

}

static inline Matrix turnedAroundY(f32 angle)
{
    Matrix m;
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    u128 x = makeVector(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.position = position;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

extern "C" {

/* Puts the actor and its weapon where they are at a time, shows or hides it and does what belongs to this actor. */
void DemoActor_update(DemoActor *self, f32 time)
{
    Animator_setFirstTime(self->model->animator, time);
    Matrix place;
    if (PoseTrack_getMatrix(&self->place, &place, 0, time)) {
        Model_setMatrix(self->model, place);
        if (self->weapon != 0) {
            Matrix *bones = Animator_getModelMtxArray(self->model->animator);
            Animator *animator = self->model->animator;
            const Matrix &hand = bones[Animator_lookUpNode(animator, Octaword_fromText("loc_handR"), 0)];
            place = place * hand;
            if (isNamed(motStream_getName(), Octaword_fromText("s001a_b"))) {
                /* The boy holds the net a little lower here: by 25 degrees. */
                if (hasModel(self, Octaword_fromText("pl_b_nrm")))
                    place = place * turnedAroundY(-0.43633217f);
            }
            Model_setMatrix(self->weapon, place);
        } else if (self->hat != 0) {
            Matrix *bones = Animator_getModelMtxArray(self->model->animator);
            Animator *animator = self->model->animator;
            const Matrix &head = bones[Animator_lookUpNode(animator, Octaword_fromText("jnt_head"), 0)];
            place = place * head;
            Model_setMatrix(self->hat, place);
            Animator *hatAnimator = self->hat->animator;
            if (hatAnimator->unknown_140 != 0)
                Animator_updateSimulations(hatAnimator);
        }
    }
    s32 visible;
    if (IntTrack_getValue(&self->visibility, &visible, time))
        self->model->visible = visible != 0;
    if (self->isPink)
        DemoActor_updatePink(self, time);
    if (self->isBlue)
        DemoActor_updateBlue(self, time);
    if (self->isRed)
        DemoActor_updateRed(self, time);
    if (self->isYellow)
        DemoActor_updateYellow(self, time);
    if (self->isSpecter)
        DemoActor_updateSpecter(self, time);
    if (self->isPlayer)
        DemoActor_drawPlayerShadow(self, time);
    if (self->isNpc)
        DemoActor_drawNpcShadow(self, time);
    if (self->isSoldier)
        DemoActor_drawSoldierShadow(self, time);
    Animator *animator = self->model->animator;
    if (animator->unknown_140 != 0)
        Animator_updateSimulations(animator);
    if (self->hasLamp)
        DemoActor_updateLamp(self);
    if (self->hasEnergyLine)
        DemoActor_updateEnergyLine(self);
}

/* The light of the lamp on the head of a monkey. */
void DemoActor_updateLamp(DemoActor *self)
{
    Matrix lamp;
    if (self->lampIsOn) {
        void *model = Model_getMarks(self->model);
        if (LocatorSet_getMatrixByName(model, Octaword_fromText("mark_lamp"), &lamp)) {
            EffectSlot *slot = &self->effect;
            Matrix place = translation(lamp.position);
            if (EffectHandle_isAlive(slot)) {
                EffectPlacement_setMatrix(EffectHandle_placement(slot), &place);
            } else {
                EffectSlot effect;
                Octaword copy;
                Octaword name = Octaword_fromText("fx_ape_LampBlue");
                copy = name;
                effects_playWithMatrix(&effect, copy, &place);
                self->effect = effect;
            }
        }
    } else if (EffectHandle_isAlive(&self->effect)) {
        EffectHandle_stop(&self->effect, 3);
    }
}

/* The line of energy at the left hand of the player. */
void DemoActor_updateEnergyLine(DemoActor *self)
{
    Matrix place = self->model->world;
    Animator *animator = self->model->animator;
    s32 hand = Animator_findNode(animator, Octaword_fromText("jnt_handL"));
    if (hand < 0)
        return;
    Matrix *bones = Animator_getModelMtxArray(animator);
    place = place * bones[hand] * translation(makeVector(0.838f, 0.4789f, 0.04000002f, 0.0f));
    EffectSlot *slot = &self->effect;
    if (EffectHandle_isAlive(slot)) {
        EffectPlacement_setMatrix(EffectHandle_placement(slot), &place);
    } else {
        EffectSlot effect;
        Octaword name = Octaword_fromText("fx_pl_com_EnegyLine");
        Octaword copy = name;
        effects_playWithMatrix(&effect, copy, &place);
        *slot = effect;
        EffectHandle_setDepthShift(slot, 0.25f);
    }
}

}

static inline Floats subtract(Floats a, Floats b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Floats cross(Floats a, Floats b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
static inline f32 getX(Floats v)
{
    f32 x;
    /* matching device: takes the first word of the register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 distance(Floats a, Floats b)
{
    Floats d = subtract(a, b);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(getX(d));
}
static inline Floats normalized(Floats v)
{
    Floats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

extern "C" {

/*
 * The place of a shadow that reaches from one point to another: in the middle, its x axis along the line and 1.2 times as long
 * (at least width), its z axis across, width long.
 */
void demoShadow_makeMatrix(Floats from, Floats to, Matrix *out, f32 width)
{
    u128 middle = withW(scale(add(from, to), 0.5f), 1.0f);
    f32 length = distance(from, to) >? width;
    Floats along = scale(normalized(subtract(from, to)), length);
    u128 up = makeVector(0.0f, 1.4f, 0.0f, 0.0f);
    u128 axis = withW(scale(along, 1.2f), 0.0f);
    u128 side = withW(scale(normalized(cross((Floats)axis, (Floats)up)), width), 0.0f);
    MatrixRows matrix;
    boss_Matrix_construct(&matrix, axis, up, side, middle);
    *(MatrixRows *)out = matrix;
}

}

/* Where a bone stands, on the height of the shadow. */
static inline Floats shadowPoint(DemoActor *self, const Matrix &world, const Matrix &bone)
{
    Matrix place;
    Matrix_multiply(&place, &world, &bone);
    return (Floats)withY(place.position, self->shadowHeight);
}

static inline Floats sum(Floats a, Floats b)
{
    Floats result;
    return __builtin_mips5900_vadd(15, a, b, result);
}

extern "C" {

/* The blue boss: 2.5 times as large as his model, and shadows below the wheel and the feet. */
void DemoActor_updateBlue(DemoActor *self, f32 time)
{
    self->lampIsOn = true;
    Matrix place = self->model->world;
    Model_setMatrix(self->model, place * scaling(2.5f));
    Animator *animator = self->model->animator;
    s32 wheel = Animator_findNode(animator, Octaword_fromText("jnt_spin1"));
    s32 left = Animator_findNode(animator, Octaword_fromText("jnt_footL"));
    s32 right = Animator_findNode(animator, Octaword_fromText("jnt_footR"));
    if (wheel < 0)
        return;
    Matrix *bones = Animator_getLodMtxArray(animator, 0);
    Matrix world = self->model->world;
    Floats wheelPoint = shadowPoint(self, world, bones[wheel]);
    Floats leftPoint = shadowPoint(self, world, bones[left]);
    Floats rightPoint = shadowPoint(self, world, bones[right]);
    Matrix shadow;
    Floats offset = (Floats)makeVector(0.0f, 0.0f, -20.0f, 0.0f);
    demoShadow_makeMatrix(wheelPoint, sum(wheelPoint, offset), &shadow, 5.0f);
    shadow_addAt(&shadow, 1.0f, 0.3f);
    demoShadow_makeMatrix(leftPoint, sum(leftPoint, offset), &shadow, 5.0f);
    shadow_addAt(&shadow, 1.0f, 0.2f);
    demoShadow_makeMatrix(rightPoint, sum(rightPoint, offset), &shadow, 5.0f);
    shadow_addAt(&shadow, 1.0f, 0.2f);
}

/* The yellow boss: shadows between the body and the feet. */
void DemoActor_updateYellow(DemoActor *self, f32 time)
{
    self->lampIsOn = true;
    Animator *animator = self->model->animator;
    s32 body = Animator_findNode(animator, Octaword_fromText("jnt_spin1"));
    s32 left = Animator_findNode(animator, Octaword_fromText("jnt_footL1"));
    s32 right = Animator_findNode(animator, Octaword_fromText("jnt_footR1"));
    if (body < 0)
        return;
    Matrix *bones = Animator_getLodMtxArray(animator, 0);
    Matrix world = self->model->world;
    Floats bodyPoint = shadowPoint(self, world, bones[body]);
    Floats leftPoint = shadowPoint(self, world, bones[left]);
    Floats rightPoint = shadowPoint(self, world, bones[right]);
    Matrix shadow;
    demoShadow_makeMatrix(bodyPoint, leftPoint, &shadow, 8.0f);
    shadow_addAt(&shadow, 1.0f, 0.2f);
    demoShadow_makeMatrix(bodyPoint, rightPoint, &shadow, 8.0f);
    shadow_addAt(&shadow, 1.0f, 0.2f);
    demoShadow_makeMatrix(leftPoint, rightPoint, &shadow, 8.0f);
    shadow_addAt(&shadow, 1.0f, 0.3f);
}

void DemoActor_updateRed(DemoActor *self, f32 time)
{
    self->lampIsOn = true;
}

/* Which shapes of the pink boss belong to which of his faces: bit 0 for face 1 and so on. */
struct FaceShape {
    const char *shape;
    u32 faces;
};
extern FaceShape pinkShapes[8];

/* The pink boss: the shapes of the face with the number that the demo has under the name "pink_face_type". */
void DemoActor_updatePink(DemoActor *self, f32 time)
{
    s32 value;
    /* matching device: the address of the value stays in a register. */
    s32 *address = &value;
    asm("" : "+r"(address));
    value = 0;
    motStream_getValue(Octaword_fromText("pink_face_type"), address, time);
    if (!value)
        motStream_getValue(Octaword_fromText("Pink_face_type"), address, time);
    if (!value)
        value = 1;
    for (u32 i = 0; i < 8; ++i) {
        FaceShape &entry = pinkShapes[i];
        Octaword shape = Octaword_fromText(entry.shape);
        u32 face = 1u << (value - 1);
        Model_showShape(self->model, shape, (entry.faces & face) != 0);
    }
    IntTrack_getValue(&self->visibility, address, time);
    self->lampIsOn = value != 0;
}

static inline void show(Scene *scene, const Octaword &name, bool visible)
{
    SceneModel *model = Scene_findModel(scene, name);
    if (model)
        model->visible = visible;
}

}

/* matching device: the matrix that changes nothing, copied from the last row to the first. */
struct Unchanged {
    u128 x;
    Words y, z, position;

    Unchanged(s32)
    {
        Unchanged m;
        Matrix_construct(&m);
        Pairs zero = (Pairs)(u128)0;
        Pairs w = __builtin_mips5900_pcpyud(zero, (Pairs)__builtin_mips5900_prot3w((Words)vecUnit));
        Pairs second = __builtin_mips5900_pcpyud(w, zero);
        m.position = (Words)w;
        m.y = (Words)second;
        Words first = __builtin_mips5900_prot3w((Words)second);
        m.x = (u128)first;
        m.z = __builtin_mips5900_prot3w(first);
        position = m.position;
        z = m.z;
        y = m.y;
        x = m.x;
    }

private:
    Unchanged() {}
};

extern "C" {

/* Specter: two models of his trick ("gomen" sorry, "uso" a lie). The value "gomen_uso" tells which of them is seen, if any. */
void DemoActor_updateSpecter(DemoActor *self, f32 time)
{
    s32 which = 0;
    Octaword sorry = Octaword_fromText("a_sp2_a_gomen");
    Octaword lie = Octaword_fromText("a_sp2_a_uso");
    if (motStream_getValue(Octaword_fromText("gomen_uso"), &which, time)) {
        Scene *scene = presentScene();
        if (!Scene_findModel(scene, sorry))
            Scene_createModel(scene, sorry, (const Matrix &)Unchanged(0), 0);
        if (!Scene_findModel(scene, lie))
            Scene_createModel(scene, lie, (const Matrix &)Unchanged(0), 0);
        switch (which) {
        case 0:
            show(scene, sorry, false);
            show(scene, lie, false);
            break;
        case 1:
            show(scene, sorry, true);
            show(scene, lie, false);
            break;
        case 2:
            show(scene, sorry, false);
            show(scene, lie, true);
            break;
        }
    }
}

/* The shadow of the player: between root and feet, in the demos "s003..." only below the feet. */
void DemoActor_drawPlayerShadow(DemoActor *self, f32 time)
{
    Animator *animator = self->model->animator;
    s32 root = Animator_findNode(animator, Octaword_fromText("jnt_root"));
    s32 left = Animator_findNode(animator, Octaword_fromText("jnt_footL1"));
    s32 right = Animator_findNode(animator, Octaword_fromText("jnt_footR1"));
    if (root < 0)
        return;
    Matrix *bones = Animator_getLodMtxArray(animator, 0);
    Matrix world = self->model->world;
    Floats rootPoint = shadowPoint(self, world, bones[root]);
    Floats leftPoint = shadowPoint(self, world, bones[left]);
    Floats rightPoint = shadowPoint(self, world, bones[right]);
    Matrix shadow;
    if (strncmp((const char *)&motStream_getName(), "s003", 4) == 0) {
        Floats offset = (Floats)makeVector(0.0f, 0.0f, -10.0f, 0.0f);
        demoShadow_makeMatrix(leftPoint, sum(leftPoint, offset), &shadow, 3.0f);
        shadow_addAt(&shadow, 1.0f, 0.4f);
        demoShadow_makeMatrix(rightPoint, sum(rightPoint, offset), &shadow, 3.0f);
        shadow_addAt(&shadow, 1.0f, 0.4f);
    } else {
        demoShadow_makeMatrix(rootPoint, leftPoint, &shadow, 4.0f);
        shadow_addAt(&shadow, 1.0f, 0.2f);
        demoShadow_makeMatrix(rootPoint, rightPoint, &shadow, 4.0f);
        shadow_addAt(&shadow, 1.0f, 0.2f);
        demoShadow_makeMatrix(leftPoint, rightPoint, &shadow, 4.0f);
        shadow_addAt(&shadow, 1.0f, 0.3f);
    }
}

void DemoActor_drawNpcShadow(DemoActor *self, f32 time)
{
    Animator *animator = self->model->animator;
    s32 root = Animator_findNode(animator, Octaword_fromText("jnt_root"));
    s32 left = Animator_findNode(animator, Octaword_fromText("jnt_legL2"));
    s32 right = Animator_findNode(animator, Octaword_fromText("jnt_legR2"));
    if (root < 0)
        return;
    Matrix *bones = Animator_getLodMtxArray(animator, 0);
    Matrix world = self->model->world;
    Floats rootPoint = shadowPoint(self, world, bones[root]);
    Floats leftPoint = shadowPoint(self, world, bones[left]);
    Floats rightPoint = shadowPoint(self, world, bones[right]);
    Matrix shadow;
    Floats offset = (Floats)makeVector(15.0f, 0.0f, -30.0f, 0.0f);
    demoShadow_makeMatrix(rootPoint, sum(rootPoint, offset), &shadow, 6.0f);
    shadow_addAt(&shadow, 1.0f, 0.3f);
    demoShadow_makeMatrix(leftPoint, sum(leftPoint, offset), &shadow, 6.0f);
    shadow_addAt(&shadow, 1.0f, 0.2f);
    demoShadow_makeMatrix(rightPoint, sum(rightPoint, offset), &shadow, 6.0f);
    shadow_addAt(&shadow, 1.0f, 0.2f);
}

void DemoActor_drawSoldierShadow(DemoActor *self, f32 time)
{
    Animator *animator = self->model->animator;
    s32 root = Animator_findNode(animator, Octaword_fromText("jnt_root"));
    s32 left = Animator_findNode(animator, Octaword_fromText("jnt_legL2"));
    s32 right = Animator_findNode(animator, Octaword_fromText("jnt_legR2"));
    if (root < 0)
        return;
    Matrix *bones = Animator_getLodMtxArray(animator, 0);
    Matrix world = self->model->world;
    Floats rootPoint = shadowPoint(self, world, bones[root]);
    Floats leftPoint = shadowPoint(self, world, bones[left]);
    Floats rightPoint = shadowPoint(self, world, bones[right]);
    Matrix shadow;
    Floats offset = (Floats)makeVector(10.0f, 0.0f, -20.0f, 0.0f);
    demoShadow_makeMatrix(rootPoint, sum(rootPoint, offset), &shadow, 3.0f);
    shadow_addAt(&shadow, 1.0f, 0.3f);
    demoShadow_makeMatrix(leftPoint, sum(leftPoint, offset), &shadow, 3.0f);
    shadow_addAt(&shadow, 1.0f, 0.2f);
    demoShadow_makeMatrix(rightPoint, sum(rightPoint, offset), &shadow, 3.0f);
    shadow_addAt(&shadow, 1.0f, 0.2f);
}

/* The node with a number; NODE_ACTOR is the actor itself. */
PoseTrack *DemoActor_getNode(DemoActor *self, s32 node)
{
    return node == NODE_ACTOR ? &self->place : self->nodes.first + node;
}

void DemoActor_dropOldKeys(DemoActor *self, f32 time)
{
    PoseTrack_dropOldKeys(&self->place, time);
    IntTrack_dropOldKeys(&self->visibility, time);
    for (Iterator<PoseTrack> node = self->nodes.begin(); node != self->nodes.end(); ++node)
        PoseTrack_dropOldKeys(&*node, time);
}

PoseTrack *DemoActor_getNodeToChange(DemoActor *self, s32 node)
{
    return node == NODE_ACTOR ? &self->place : self->nodes.first + node;
}

void PoseKey_copy(PoseKey *to, const PoseKey *from);
void PoseKeys_insert(PoseKeys *keys, Iterator<PoseKey> place, const PoseKey &key);

/* Adds a key to a node; its time becomes the length of the actor. */
s32 DemoActor_addKey(DemoActor *self, s32 node, const PoseKey *key)
{
    PoseTrack *track = DemoActor_getNodeToChange(self, node);
    PoseKey *last = track->keys.last;
    self->length = key->time;
    PoseKeys *keys = &track->keys;
    if (last != track->keys.limit) {
        if (last != 0)
            PoseKey_copy(last, key);
        ++track->keys.last;
    } else {
        PoseKeys_insert(keys, Iterator<PoseKey>(last), *key);
    }
    return 1;
}

/* False when there is no such node. */
s32 DemoActor_addKeyByName(DemoActor *self, const Octaword *node, const PoseKey *key)
{
    s32 number = DemoActor_findNode(self, node);
    s32 found;
    if (number >= 0)
        found = DemoActor_addKey(self, number, key);
    else
        found = 0;
    return found;
}

/* False when the node has no key. */
s32 DemoActor_getLastKey(DemoActor *self, s32 node, PoseKey *out)
{
    PoseTrack *track = DemoActor_getNodeToChange(self, node);
    PoseKey *last = track->keys.last - 1;
    if (track->keys.first == track->keys.last)
        return 0;
    *out = *last;
    return 1;
}

/* out has the size of a node for each of them, 0x30 bytes. */
void DemoActor_getPoses(DemoActor *self, Pose *out, f32 time)
{
    u32 i = 0;
    /* matching device: the jumps put the body behind the end of the function. */
    goto test;
next:
    PoseTrack_getPose(&self->nodes.first[i], &out[i], 0, time);
    i++;
test:
    if (i < u32(self->nodes.last - self->nodes.first))
        goto next;
}

/* Always gives back 0 and nothing calls it; it lies among the functions of the demo player, its purpose is not known. */
/* Nothing calls it. */
s32 motStream_returnZero()
{
    return 0;
}

}

/* matching device: keeps the call before it from becoming a jump. */
static inline void keepCall() { asm volatile(""); }

/* ---- The whole demo ---- */

extern "C" {
void DemoChunkHandler_construct_base(MotStreamChunkHandler *handler);     /* constructor and destructor of the base of the handlers */
void DemoChunkHandler_destruct_base(MotStreamChunkHandler *handler);
extern const void *const MotStreamChunkHandler_vtable[];
/* matching device: Octaword_fromText with the place of the result as a plain argument */
void setName(Octaword *out, const char *text) asm("Octaword_fromText");

void CamSwitchTrack_construct(CamSwitchTrack *track, const u8 *allocator);
s32 DemoActors_deleteAll(DemoActor **first, DemoActor **last, s32 unused);
s32 CamTracks_deleteAll(CamTrack **first, CamTrack **last, s32 unused);
s32 EffectTracks_deleteAll(EffectTrack **first, EffectTrack **last, s32 unused);
s32 FaceTracks_deleteAll(FaceTrack **first, FaceTrack **last, s32 unused);
s32 LightTracks_deleteAll(LightTrack **first, LightTrack **last, s32 unused);
s32 ValueTracks_deleteAll(ValueTrack **first, ValueTrack **last, s32 unused);
s32 PlaneTracks_deleteAll(PlaneTrack **first, PlaneTrack **last, s32 unused);
}

/* matching device: these two are macros, so that the offsets of the fields go into the loads and stores. */
#define MAKE_EMPTY(vector) \
    ((vector).first = 0, (vector).last = 0, (vector).limit = 0)

/* matching device: the end is read before the begin. */
#define DELETE_ALL(deleteAll, vector) \
    do { \
        __typeof__((vector).last) last = (vector).last; \
        deleteAll((vector).first, last, 0); \
    } while (0)

/* Takes all pointers out of a vector. */
#define FORGET(Type, vector) \
    do { \
        Type *first = (vector).first; \
        Type *last = (vector).last; \
        memmove(first, last, 0);    /* nothing lies behind them */ \
        s32 count = last - first; \
        (vector).last -= count; \
    } while (0)

/* The pointer with a number. */
template <class T>
static inline T at(const Vector<T> *const vector, s32 number)
{
    T *place = vector->first;
    place += number;
    return *place;
}

extern "C" {

/* Deletes everything that moves and calls demo_end of the script once. */
void MotStream_clear(MotStream *self)
{
    DELETE_ALL(DemoActors_deleteAll, self->actors);
    DELETE_ALL(CamTracks_deleteAll, self->cameras);
    DELETE_ALL(EffectTracks_deleteAll, self->effects);
    DELETE_ALL(FaceTracks_deleteAll, self->faces);
    DELETE_ALL(LightTracks_deleteAll, self->lights);
    DELETE_ALL(ValueTracks_deleteAll, self->values);
    DELETE_ALL(PlaneTracks_deleteAll, self->planes);
    FORGET(DemoActor *, self->actors);
    FORGET(CamTrack *, self->cameras);
    FORGET(EffectTrack *, self->effects);
    FORGET(FaceTrack *, self->faces);
    FORGET(LightTrack *, self->lights);
    FORGET(ValueTrack *, self->values);
    FORGET(PlaneTrack *, self->planes);
    DemoScript *script = &self->script;
    if (!self->script.endCalled) {
        LuaScript_call(script, "demo_end");
        self->script.endCalled = true;
    }
}

extern const s32 planeDrawOrder[4];

/* Puts everything where it is at a time. */
void MotStream_update(MotStream *self, f32 time)
{
    self->time = time;
    for (Iterator<DemoActor *> actor = self->actors.begin(); actor != self->actors.end(); ++actor)
        DemoActor_update(*actor, time);
    for (Iterator<EffectTrack *> effect = self->effects.begin(); effect != self->effects.end(); ++effect)
        EffectTrack_update(*effect, time);
    for (Iterator<FaceTrack *> face = self->faces.begin(); face != self->faces.end(); ++face)
        FaceTrack_update(*face, time);
    for (Iterator<LightTrack *> light = self->lights.begin(); light != self->lights.end(); ++light)
        LightTrack_update(*light, time);
    for (s32 i = 0; i < 4; i++) {
        for (Iterator<PlaneTrack *> plane = self->planes.begin(); plane != self->planes.end(); ++plane) {
            if (planeDrawOrder[i] == (*plane)->kind)
                PlaneTrack_draw(*plane, time);
        }
    }
    if (self->fog != 0)
        FogTrack_apply(self->fog, time);
}

/* ---- Faces ---- */

void Model_replaceTextureIn(SceneModel *model, const Octaword &replaced, const Octaword &texture, const Octaword &material, s32 unknown);

}

static inline void clearName(Octaword &name)
{
    name.lo = 0;
    name.hi = 0;
}

/* matching device: the empty allocator of the list has a place of its own on the stack. */
struct EmptyAllocator {
    u8 nothing;
    EmptyAllocator() {}
} __attribute__((aligned(16)));

/* The comparison of names once more, for the constructors of the faces. */
typedef short Shorts __attribute__((vector_size(16)));
static inline s32 isTextureHalf(u128 a, u128 b)
{
    Words equal = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Shorts halves = __builtin_mips5900_ppach((Shorts)(__int128_t)0, (Shorts)equal);
    __int128_t whole = (__int128_t)halves;
    u64 packed = whole;
    s32 result;
    /* matching device: makes one number of the four comparisons. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}
static inline bool isTexture(const Octaword &a, const Octaword &b)
{
    return isTextureHalf(a.lo, b.lo) && isTextureHalf(a.hi, b.hi);
}

extern "C" {

/*
 * name: of the texture in the file. The number of the actor is looked for at once: it is the actor whose name begins as the
 * texture does. Then the names in the file are translated to those of the models of the demos.
 */
void FaceTrack_construct_base(FaceTrack *self, const Octaword *name, const Octaword *texture)
{
    const char *actor;

    self->name = *name;
    self->texture = *texture;
    clearName(self->replaced);
    clearName(self->material);
    IntTrack_constructMalloc(&self->numbers, &EmptyAllocator().nothing);
    self->actor = -1;
    self->unknown_88 = 0;
    if (strncmp((const char *)texture, actor = "pl_b", 4) == 0 || strncmp((const char *)texture, actor = "pl_g", 4) == 0) {
        self->actor = MotStream_findActor(motStream, actor);
    } else if (strncmp((const char *)texture, "bos_spt", 7) == 0) {
        self->actor = MotStream_findActor(motStream, "bos_sp2");
    }
    if (isTexture(*texture, Octaword_fromText("pl_b_nrm_face_base"))) {
        self->replaced = Octaword_fromText("pl_b_nrm_face_exp00");
        self->texture = Octaword_fromText("pl_b_nrm_face_demo");
        self->material = Octaword_fromText("sortOff__pl_b_mouth");
    } else if (isTexture(*texture, Octaword_fromText("pl_g_nrm_face_base"))) {
        self->replaced = Octaword_fromText("pl_g_nrm_face_exp00");
        self->texture = Octaword_fromText("pl_g_nrm_face_demo");
        self->material = Octaword_fromText("sortOff__pl_g_mouth");
    } else if (isTexture(*texture, Octaword_fromText("pl_b_nrm_face_eye"))) {
        self->replaced = Octaword_fromText("pl_b_nrm_face_exp00");
        self->texture = Octaword_fromText("pl_b_nrm_face_demo");
        self->material = Octaword_fromText("sortOff__pl_b_face1");
    } else if (isTexture(*texture, Octaword_fromText("pl_g_nrm_face_eye"))) {
        self->replaced = Octaword_fromText("pl_g_nrm_face_exp00");
        self->texture = Octaword_fromText("pl_g_nrm_face_demo");
        self->material = Octaword_fromText("sortOff__pl_g_face1");
    } else if (isTexture(*texture, Octaword_fromText("bos_spt_eye"))) {
        self->replaced = Octaword_fromText("bos_spt_face00");
        self->material = Octaword_fromText("sortOff__spt_eye");
    } else if (isTexture(*texture, Octaword_fromText("bos_spt_mouth"))) {
        self->replaced = Octaword_fromText("bos_spt_face00");
        self->material = Octaword_fromText("sortOff__spt_mouse");
    } else if (isTexture(*texture, Octaword_fromText("npc_tom_face_mouth"))) {
        self->replaced = Octaword_fromText("npc_tom_face_mouth.00");
        self->material = Octaword_fromText("sortOff__mouth");
    } else if (isTexture(*texture, Octaword_fromText("npc_tom_face_eye"))) {
        self->replaced = Octaword_fromText("npc_tom_face_eye.00");
        self->material = Octaword_fromText("sortOff__face");
    } else if (isTexture(*texture, Octaword_fromText("npc_aki_face_eye"))) {
        self->replaced = Octaword_fromText("npc_aki_face.00");
        self->texture = Octaword_fromText("npc_aki_face");
        self->material = Octaword_fromText("sortOff__matEye");
    } else if (isTexture(*texture, Octaword_fromText("npc_aki_face_mouth"))) {
        self->replaced = Octaword_fromText("npc_aki_face.00");
        self->texture = Octaword_fromText("npc_aki_face");
        self->material = Octaword_fromText("sortOff__matMouth");
    }
}

/* The same function again: a constructor exists twice. */
void FaceTrack_construct(FaceTrack *self, const Octaword *name, const Octaword *texture)
{
    const char *actor;

    self->name = *name;
    self->texture = *texture;
    clearName(self->replaced);
    clearName(self->material);
    IntTrack_constructMalloc(&self->numbers, &EmptyAllocator().nothing);
    self->actor = -1;
    self->unknown_88 = 0;
    if (strncmp((const char *)texture, actor = "pl_b", 4) == 0 || strncmp((const char *)texture, actor = "pl_g", 4) == 0) {
        self->actor = MotStream_findActor(motStream, actor);
    } else if (strncmp((const char *)texture, "bos_spt", 7) == 0) {
        self->actor = MotStream_findActor(motStream, "bos_sp2");
    }
    if (isTexture(*texture, Octaword_fromText("pl_b_nrm_face_base"))) {
        self->replaced = Octaword_fromText("pl_b_nrm_face_exp00");
        self->texture = Octaword_fromText("pl_b_nrm_face_demo");
        self->material = Octaword_fromText("sortOff__pl_b_mouth");
    } else if (isTexture(*texture, Octaword_fromText("pl_g_nrm_face_base"))) {
        self->replaced = Octaword_fromText("pl_g_nrm_face_exp00");
        self->texture = Octaword_fromText("pl_g_nrm_face_demo");
        self->material = Octaword_fromText("sortOff__pl_g_mouth");
    } else if (isTexture(*texture, Octaword_fromText("pl_b_nrm_face_eye"))) {
        self->replaced = Octaword_fromText("pl_b_nrm_face_exp00");
        self->texture = Octaword_fromText("pl_b_nrm_face_demo");
        self->material = Octaword_fromText("sortOff__pl_b_face1");
    } else if (isTexture(*texture, Octaword_fromText("pl_g_nrm_face_eye"))) {
        self->replaced = Octaword_fromText("pl_g_nrm_face_exp00");
        self->texture = Octaword_fromText("pl_g_nrm_face_demo");
        self->material = Octaword_fromText("sortOff__pl_g_face1");
    } else if (isTexture(*texture, Octaword_fromText("bos_spt_eye"))) {
        self->replaced = Octaword_fromText("bos_spt_face00");
        self->material = Octaword_fromText("sortOff__spt_eye");
    } else if (isTexture(*texture, Octaword_fromText("bos_spt_mouth"))) {
        self->replaced = Octaword_fromText("bos_spt_face00");
        self->material = Octaword_fromText("sortOff__spt_mouse");
    } else if (isTexture(*texture, Octaword_fromText("npc_tom_face_mouth"))) {
        self->replaced = Octaword_fromText("npc_tom_face_mouth.00");
        self->material = Octaword_fromText("sortOff__mouth");
    } else if (isTexture(*texture, Octaword_fromText("npc_tom_face_eye"))) {
        self->replaced = Octaword_fromText("npc_tom_face_eye.00");
        self->material = Octaword_fromText("sortOff__face");
    } else if (isTexture(*texture, Octaword_fromText("npc_aki_face_eye"))) {
        self->replaced = Octaword_fromText("npc_aki_face.00");
        self->texture = Octaword_fromText("npc_aki_face");
        self->material = Octaword_fromText("sortOff__matEye");
    } else if (isTexture(*texture, Octaword_fromText("npc_aki_face_mouth"))) {
        self->replaced = Octaword_fromText("npc_aki_face.00");
        self->texture = Octaword_fromText("npc_aki_face");
        self->material = Octaword_fromText("sortOff__matMouth");
    }
}

/* ---- Planes and fog ---- */

/* The renderer; the planes are drawn with the object at 0x2C. */
struct Renderer {
    u8 unknown_00[0x2C];
    void *planes;
};
extern Renderer *renderContexts;

void overlay_drawPicture(void *planes, const Matrix *place, u64 color);
void overlay_blurFar(void *planes, const Matrix *place, u64 color);       /* blurs what is far away */
void overlay_blurNear(void *planes, const Matrix *place, u64 color);       /* blurs what is near */
void overlay_drawColor(void *planes, const Matrix *place, u64 color);       /* colors the picture */

/* Draws a plane if it is visible; one without a key for the visibility never is. */
void PlaneTrack_draw(PlaneTrack *self, f32 time)
{
    s32 visible;
    if (!IntTrack_getValue(&self->visibility, &visible, time) || !visible)
        return;
    bool jumped;
    Matrix place;
    PoseTrack_getMatrix(&self->place, &place, &jumped, time);
    ColorKey key;
    ColorTrack_getColor(&self->colors, &key, jumped, time);
    void *planes = renderContexts->planes;
    u32 color = (u32 &)key.channel[0];
    u32 alpha = color >> 24;
    if (alpha == 0xFF)
        return;
    switch (self->kind) {
    case PLANE_OTHER:
        overlay_drawPicture(planes, &place, (color & 0xFF000000) | 0x808080);
        break;
    case PLANE_FAR_FOCUS:
        overlay_blurFar(planes, &place, color);
        break;
    case PLANE_NEAR_FOCUS:
        overlay_blurNear(planes, &place, color);
        break;
    case PLANE_COLOR_ADJUST:
        if (alpha)
            overlay_drawColor(planes, &place, color);
        break;
    }
}

void Scene_setFog(Scene *scene, const FogSettings *settings);          /* gives the scene a fog */

}

/* One number of a vector. */
struct VectorElement {
    const u128 *const vector;
    const s32 index;

    VectorElement(const u128 *vector, s32 index) : vector(vector), index(index) {}
    operator f32() const
    {
        u128 shifted;
        f32 value;
        /* matching device: shifts the register by whole bytes, then takes the first word. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(*vector));
        asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
        return value;
    }
};

struct NewFogSettings : FogSettings {
    NewFogSettings(Floats fogColor, f32 a, f32 b, f32 c, f32 d)
    {
        color = (u128)fogColor;
        values[0] = a;
        values[1] = b;
        values[2] = c;
        values[3] = d;
    }
};

extern "C" {

/* Gives the scene the fog of a time; the colors become numbers from 0 to 1. */
void FogTrack_apply(FogTrack *self, f32 time)
{
    ColorKey key;
    Float4Key parameters;
    u128 *value = &parameters.value;
    ColorTrack_getColor(&self->colors, &key, false, time);
    Float4Track_getValue(&self->parameters, &parameters, time);
    NewFogSettings settings(
        __builtin_mips5900_vmulf(15, (Floats)makeVector(key.channel[0], key.channel[1], key.channel[2], 0.0f), 0.0039215684f,
                                 vecUnit),
        VectorElement(value, 0), VectorElement(value, 2), VectorElement(value, 1), VectorElement(value, 3));
    Scene_setFog(presentScene(), &settings);
}

}

static inline bool replacesMaterial(const FaceTrack *self, const Octaword &material)
{
    return sameHalf(self->material.lo, material.lo) && sameHalf(self->material.hi, material.hi);
}

static inline void replaceTexture(DemoActor *actor, const Octaword &replaced, const Octaword &texture, const Octaword &material)
{
    if (actor->model)
        Model_replaceTextureIn(actor->model, replaced, texture, material, 0);
}

extern "C" {

/* Gives the model the texture of the time. If the actor was not there at the start, it is looked for here. */
void FaceTrack_update(FaceTrack *self, f32 time)
{
    if (self->actor < 0) {
        const char *texture = (const char *)&self->texture;
        const char *actor;
        if (strncmp(texture, actor = "pl_b", 4) == 0 || strncmp(texture, actor = "pl_g", 4) == 0) {
            self->actor = MotStream_findActor(motStream, actor);
        } else {
            const char *specter = "bos_spt";
            if (strncmp(texture, specter, 7) == 0) {
                self->actor = MotStream_findActor(motStream, "bos_sp2");
                if (self->actor < 0) {
                    self->actor = MotStream_findActor(motStream, specter);
                    if (replacesMaterial(self, Octaword_fromText("sortOff__spt_eye")))
                        self->replaced = Octaword_fromText("bos_spt_eye.00");
                    else
                        self->replaced = Octaword_fromText("bos_spt_mouth.00");
                }
            } else {
                const char *tom = "npc_tom";
                if (strncmp(texture, tom, 7) == 0) {
                    self->actor = MotStream_findActor(motStream, tom);
                } else {
                    const char *aki = "npc_aki";
                    if (strncmp(texture, aki, 7) == 0)
                        self->actor = MotStream_findActor(motStream, aki);
                }
            }
        }
    }
    if (self->actor >= 0) {
        s32 number;
        if (IntTrack_getValue(&self->numbers, &number, time)) {
            char texture[64];
            sprintf(texture, "%s.%02d", &self->texture, number);
            replaceTexture(at(&motStream->actors, self->actor), self->replaced, Octaword_fromText(texture), self->material);
        }
    } else if (self->unknown_88 <= 0) {
        self->unknown_88++;
    }
}

/* ---- The running demo ---- */

void motStream_showTime(f32 time)
{
    if (motStream)
        MotStream_update(motStream, time);
}

void DemoActors_insert(Vector<DemoActor *> *vector, Iterator<DemoActor *> place, DemoActor *const &actor);
void EffectTracks_insert(Vector<EffectTrack *> *vector, Iterator<EffectTrack *> place, EffectTrack *const &effect);
void FaceTracks_insert(Vector<FaceTrack *> *vector, Iterator<FaceTrack *> place, FaceTrack *const &face);
void LightTracks_insert(Vector<LightTrack *> *vector, Iterator<LightTrack *> place, LightTrack *const &light);
void ValueTracks_insert(Vector<ValueTrack *> *vector, Iterator<ValueTrack *> place, ValueTrack *const &value);
void PlaneTracks_insert(Vector<PlaneTrack *> *vector, Iterator<PlaneTrack *> place, PlaneTrack *const &plane);
void CamTracks_insert(Vector<CamTrack *> *vector, Iterator<CamTrack *> place, CamTrack *const &camera);

}

/* One name for the seven functions that insert a pointer. */
#define INSERT_INTO(TYPE)                                                                                   \
    static inline void insertInto(Vector<TYPE *> *vector, Iterator<TYPE *> place, TYPE *const &pointer)      \
    {                                                                                                       \
        TYPE##s_insert(vector, place, pointer);                                                             \
    }
INSERT_INTO(DemoActor)
INSERT_INTO(EffectTrack)
INSERT_INTO(FaceTrack)
INSERT_INTO(LightTrack)
INSERT_INTO(ValueTrack)
INSERT_INTO(PlaneTrack)
INSERT_INTO(CamTrack)
#undef INSERT_INTO

/*
 * Adds a pointer at the end of one of the vectors of the demo.
 * matching device: the vector comes twice, so that its fields are read by way of the demo and its address is passed on.
 */
template <class T, Vector<T> MotStream::*member>
static inline void addPointer(MotStream *stream, Vector<T> *vector, T const &pointer)
{
    T *end = (stream->*member).last;
    if (end != (stream->*member).limit) {
        if (end)
            *end = pointer;
        (stream->*member).last = end + 1;
    } else {
        insertInto(vector, Iterator<T>(end), pointer);
    }
}

/* The same for effects and lights. */
template <class T, Vector<T> MotStream::*member>
static inline void addPointerAndReload(MotStream *stream, Vector<T> *vector, T const &pointer)
{
    T *end = (stream->*member).last;
    if (end != (stream->*member).limit) {
        if (end)
            *end = pointer;
        /* matching device: the end is read again behind the store. */
        asm("" : "+m"((stream->*member).last));
        ++(stream->*member).last;
    } else {
        insertInto(vector, Iterator<T>(end), pointer);
    }
}

extern "C" {

/* These functions return the number of what they made, or -1 without a demo. */
s32 motStream_addActor(const Octaword *name, const Octaword *modelName, const Octaword *placeName)
{
    MotStream *stream = motStream;
    if (stream) {
        s32 number = stream->actors.last - stream->actors.first;
        DemoActor *actor = (DemoActor *)_Znwj(sizeof(DemoActor));
        DemoActor_construct(actor, name, modelName, placeName, number);
        stream = motStream;
        addPointer<DemoActor *, &MotStream::actors>(stream, &stream->actors, (DemoActor *)actor);
        return number;
    }
    return -1;
}

s32 motStream_addActorNode(s32 actor, const Octaword *name)
{
    s32 node;
    if (motStream)
        node = DemoActor_addNode(at(&motStream->actors, actor), name);
    else
        node = -1;
    return node;
}

s32 motStream_addActorKey(s32 actor, s32 node, const PoseKey *key)
{
    s32 result;
    if (motStream)
        result = DemoActor_addKey(at(&motStream->actors, actor), node, key);
    else
        result = -1;
    return result;
}

void CamTrack_construct(CamTrack *track);
void CamKey_copy(CamKey *to, const CamKey *from);
void CamKeys_insert(CamTrack *track, Iterator<CamKey> place, const CamKey &key);

/* matching device: the sum as a number, so that the begin is its first operand. */
static inline CamTrack *cameraAt(CamTrack **first, u32 camera)
{
    u32 offset = sizeof(CamTrack *) * camera;
    return *(CamTrack **)((u32)first + offset);
}

/* Adds a key to a camera. The cameras are made when a key for them comes. */
void motStream_addCamKey(const CamKey *key, u32 camera)
{
    MotStream *stream = motStream;
    if (stream) {
        while (true) {
            Vector<CamTrack *> *cameras = &stream->cameras;
            CamTrack **last = stream->cameras.last;
            CamTrack **first = stream->cameras.first;
            if (camera < u32(last - first)) {
                CamTrack *track = cameraAt(first, camera);
                if (track->last != track->limit) {
                    if (track->last)
                        CamKey_copy(track->last, key);
                    ++track->last;
                } else {
                    CamKeys_insert(track, track->end(), *key);
                }
                return;
            }
            CamTrack *made = (CamTrack *)_Znwj(sizeof(CamTrack));
            CamTrack_construct(made);
            addPointer<CamTrack *, &MotStream::cameras>(stream, cameras, (CamTrack *)made);
        }
    }
}

s32 motStream_getLastActorKey(s32 actor, s32 node, PoseKey *out)
{
    s32 found;
    if (motStream)
        found = DemoActor_getLastKey(at(&motStream->actors, actor), node, out);
    else
        found = 0;
    return found;
}

s32 motStream_addEffect(const Octaword *name, const Octaword *effectName, s32 repeats)
{
    MotStream *stream = motStream;
    Vector<EffectTrack *> *effects = &stream->effects;
    if (stream) {
        EffectTrack *effect = (EffectTrack *)_Znwj(sizeof(EffectTrack));
        EffectTrack_construct(effect, name, effectName, repeats);
        addPointerAndReload<EffectTrack *, &MotStream::effects>(stream, effects, (EffectTrack *)effect);
        return (stream->effects.last - stream->effects.first) - 1;
    }
    return -1;
}

void motStream_addEffectKey(s32 effect, const PoseKey *key)
{
    MotStream *stream = motStream;
    if (stream) {
        if (effect < stream->effects.last - stream->effects.first) {
            PoseKeys_append(&at(&stream->effects, effect)->place.keys, key);
            keepCall();
        }
    }
}

void motStream_addEffectState(s32 effect, const IntKey *key)
{
    MotStream *stream = motStream;
    if (stream) {
        if (effect < stream->effects.last - stream->effects.first) {
            IntTrack_append(&at(&stream->effects, effect)->states, key);
            keepCall();
        }
    }
}

void motStream_addFaceKey(s32 face, const IntKey *key)
{
    MotStream *stream = motStream;
    if (stream) {
        if (face < stream->faces.last - stream->faces.first) {
            IntTrack_append(&at(&stream->faces, face)->numbers, key);
            keepCall();
        }
    }
}

void motStream_addLight(const Octaword *name, s32 kind, s32 mask)
{
    MotStream *stream = motStream;
    Vector<LightTrack *> *lights = &stream->lights;
    if (stream) {
        LightTrack *light = (LightTrack *)_Znwj(sizeof(LightTrack));
        LightTrack_construct(light, name, kind, mask);
        addPointerAndReload<LightTrack *, &MotStream::lights>(stream, lights, (LightTrack *)light);
    }
}

extern const void *const ActorMotion_vtable[];

/* The source of motion for the animator of an actor; the table of the motions asks for it. */
ActorMotion *motStream_createActorMotion(s32 actor)
{
    ActorMotion *motion = (ActorMotion *)_Znwj(sizeof(ActorMotion));
    motion->vtable = ActorMotion_vtable;
    motion->actor = at(&motStream->actors, actor);
    asm volatile("" : : : "memory");    /* matching device: the stores stay in front of the end. */
    return motion;
}

s32 motStream_countActorNodes(s32 actor)
{
    if (motStream) {
        DemoActor *found = at(&motStream->actors, actor);
        return found->nodes.last - found->nodes.first;
    }
    return 0;
}

PoseTrack *motStream_getActorNode(s32 actor, s32 node)
{
    PoseTrack *found = DemoActor_getNode(at(&motStream->actors, actor), node);
    keepCall();
    return found;
}

/* The camera of a time. False when the demo has none. */
u8 motStream_getCamera(CamKey *out, f32 time)
{
    MotStream *stream = motStream;
    if (stream) {
        register s32 found asm("t5");                   /* matching device: two values in one register, one after the other */
        if (stream->cameras.first == stream->cameras.last) {
            found = 0;
        } else {
            u32 camera = CamSwitchTrack_getCamera(&stream->cuts, time);
            stream->camera = camera;
            register CamTrack **first asm("t5") = stream->cameras.first;
            u32 count = stream->cameras.last - first;
            CamTrack **place = (CamTrack **)((u32)first + sizeof(CamTrack *) * camera);
            if (camera < count)
                found = CamTrack_getKey(*place, out, time);
            else
                found = 0;
        }
        return found;
    }
    return 0;
}

s32 motStream_getCameraNumber(f32 time)
{
    if (motStream)
        return CamSwitchTrack_getCamera(&motStream->cuts, time);
    return 0;
}

/* Begins a demo. The first records and demo_init of the script make everything; then the actors get their models. */
void motStream_start(const char *name, u8 *setup, bool isGallery)
{
    motStream_stop();
    MotStream *stream = (MotStream *)_Znwj(sizeof(MotStream));
    MotStream_construct(stream, name);
    stream->isGallery = isGallery;
    /* matching device: the argument is ready before the store, which stays in front of the call. */
    register u8 *records asm("a0") = setup;
    motStream = stream;
    asm("" : : "r"(records) : "memory");
    motStream_readRecords(records, true, true);
    MotStream *running = motStream;
    running->setup = setup;
    DemoScript *script = &running->script;
    if (!running->script.initCalled) {
        LuaScript_call(script, "demo_init");
        running->script.initCalled = true;
    }
    for (Iterator<DemoActor *> actor = running->actors.begin(); actor != running->actors.end(); ++actor)
        DemoActor_createModel(*actor);
}

void motStream_dropOldKeys(f32 time)
{
    MotStream_dropOldKeys(motStream, time);
}

void motStream_setCameraNumber(s32 camera)
{
    motStream->camera = camera;
}

void motStream_addFace(const Octaword *name, const Octaword *texture)
{
    MotStream *stream = motStream;
    FaceTrack *face = (FaceTrack *)_Znwj(sizeof(FaceTrack));
    FaceTrack_construct(face, name, texture);
    /* matching device: the address of the vector is made behind the call. */
    register Vector<FaceTrack *> *faces asm("s0") = &stream->faces;
    asm volatile("" : "+r"(faces));
    /* matching device: the address of the copy of the pointer is made last. */
    FaceTrack *copy;
    Vector<FaceTrack *> *vector = faces;
    register FaceTrack **place asm("a2") = &copy;
    copy = face;
    addPointer<FaceTrack *, &MotStream::faces>(stream, vector, *place);
}

void motStream_addLightState(s32 light, const IntKey *key)
{
    MotStream *stream = motStream;
    if (light < stream->lights.last - stream->lights.first) {
        IntTrack_append(&at(&stream->lights, light)->states, key);
        keepCall();
    }
}

void motStream_addLightColor(s32 light, const ColorKey *key)
{
    MotStream *stream = motStream;
    if (light < stream->lights.last - stream->lights.first) {
        ColorTrack_append(&at(&stream->lights, light)->colors, key);
        keepCall();
    }
}

void motStream_addLightKey(s32 light, const PoseKey *key)
{
    MotStream *stream = motStream;
    if (light < stream->lights.last - stream->lights.first) {
        PoseKeys_append(&at(&stream->lights, light)->place.keys, key);
        keepCall();
    }
}

void motStream_addLightParameters(s32 light, const Float4Key *key)
{
    MotStream *stream = motStream;
    if (light < stream->lights.last - stream->lights.first) {
        Float4Track_append(&at(&stream->lights, light)->parameters, key);
        keepCall();
    }
}

/* Runs a text as Lua; the functions in it are known from then on. */
void motStream_runScript(const char *text, s32 size, const char *name)
{
    LuaScript_doBuffer(&motStream->script, text, size, name);
}

void motStream_addActorVisibility(s32 actor, const IntKey *key)
{
    MotStream *stream = motStream;
    if (actor < stream->actors.last - stream->actors.first) {
        IntTrack_append(&at(&stream->actors, actor)->visibility, key);
        keepCall();
    }
}

void IntTrack_construct(IntTrack *track, const u8 *allocator);
void IntAllocator_destruct(u8 *allocator);
extern const ValueTrackMethods IntValueTrack_vtable;

void motStream_addValue(const Octaword *name)
{
    MotStream *stream = motStream;
    Vector<ValueTrack *> *values = &stream->values;
    IntValueTrack *value = (IntValueTrack *)_Znwj(sizeof(IntValueTrack));
    value->name = *name;
    value->vtable = &IntValueTrack_vtable;
    u8 allocator[16] __attribute__((aligned(16)));
    IntTrack_construct(&value->values, allocator);
    IntAllocator_destruct(allocator);
    addPointer<ValueTrack *, &MotStream::values>(stream, values, (ValueTrack *)value);
}

void motStream_addValueKey(s32 value, const IntKey *key)
{
    MotStream *stream = motStream;
    if (value < stream->values.last - stream->values.first) {
        ValueTrack *track = at(&stream->values, value);
        track->vtable->append(track, key);
        keepCall();
    }
}

void motStream_addPlane(const Octaword *name)
{
    Octaword copy;
    copy.lo = name->lo;
    copy.hi = name->hi;
    MotStream *stream = motStream;
    PlaneTrack *plane = (PlaneTrack *)_Znwj(sizeof(PlaneTrack));
    Vector<PlaneTrack *> *planes = &stream->planes;
    PlaneTrack_construct(plane, &copy);
    addPointer<PlaneTrack *, &MotStream::planes>(stream, planes, (PlaneTrack *)plane);
}

void motStream_addPlaneKey(s32 plane, const PoseKey *key)
{
    MotStream *stream = motStream;
    if (plane < stream->planes.last - stream->planes.first) {
        PoseKeys_append(&at(&stream->planes, plane)->place.keys, key);
        keepCall();
    }
}

void motStream_addPlaneColor(s32 plane, const ColorKey *key)
{
    MotStream *stream = motStream;
    if (plane < stream->planes.last - stream->planes.first) {
        ColorTrack_append(&at(&stream->planes, plane)->colors, key);
        keepCall();
    }
}

void motStream_addPlaneVisibility(s32 plane, const IntKey *key)
{
    MotStream *stream = motStream;
    if (plane < stream->planes.last - stream->planes.first) {
        IntTrack_append(&at(&stream->planes, plane)->visibility, key);
        keepCall();
    }
}

/* A demo has one fog; a second one takes the place of the first. */
void motStream_addFog()
{
    MotStream *stream = motStream;
    FogTrack *fog = stream->fog;
    if (fog) {
        FogTrack_destruct(fog);
        _ZdlPv(fog);
    }
    fog = (FogTrack *)_Znwj(sizeof(FogTrack));
    FogTrack_construct(fog);
    stream->fog = fog;
}

void motStream_addFogColor(const ColorKey *key)
{
    FogTrack *fog = motStream->fog;
    if (fog)
        ColorTrack_append(&fog->colors, key);
}

void motStream_addFogParameters(const Float4Key *key)
{
    FogTrack *fog = motStream->fog;
    if (fog)
        Float4Track_append(&fog->parameters, key);
}

void motStream_setPlayerWeapon(s32 weapon)
{
    motStream->playerWeapon = weapon;
}

s32 motStream_getPlayerWeapon()
{
    return motStream->playerWeapon;
}

/* How many fields a picture of the demo lasts ("Frame_step"), at least 1. */
s32 motStream_getFrameStep(f32 time)
{
    Octaword unused;            /* matching device: spare stack */
    Octaword name;
    s32 step = 1;
    setName(&name, "Frame_step");
    motStream_getValue(name, &step, time);
    return step == 0 ? 1 : step;
}

void motStream_setFrame(s32 frame)
{
    motStream->frame = frame;
}

s32 motStream_getFrame()
{
    return motStream->frame;
}

/* How strongly the two motors of the controller turn. Only the Japanese version asks for it. */
void motStream_getVibration(s32 *heavy, s32 *lite, f32 time)
{
    *heavy = 0;
    *lite = 0;
    Octaword unused1;           /* matching device: spare stack */
    Octaword heavyName = Octaword_fromText("Vibration_heavy");
    motStream_getValue(heavyName, heavy, time);
    Octaword unused2;
    Octaword liteName = Octaword_fromText("Vibration_lite");
    motStream_getValue(liteName, lite, time);
}

void motStream_setBlackInTime(f32 time)
{
    motStream->blackInTime = time;
}

f32 motStream_getBlackInTime()
{
    return motStream->blackInTime;
}

void motStream_setWhiteOutTime(f32 time)
{
    motStream->whiteOutTime = time;
}

f32 motStream_getWhiteOutTime()
{
    return motStream->whiteOutTime;
}

void motStream_setBgmStartTime(f32 time)
{
    motStream->bgmStartTime = time;
}

f32 motStream_getBgmStartTime()
{
    return motStream->bgmStartTime;
}

void motStream_clear()
{
    if (motStream)
        MotStream_clear(motStream);
}

const Octaword &motStream_getName()
{
    return motStream->name;
}

/* The height of the ground for the shadows. It differs in four of the demos. */
f32 motStream_getShadowHeight()
{
    const char *name = (const char *)motStream;
    f32 height;
    s32 different;

    different = strncmp(name, "s007", 4);
    height = -13.0f;
    if (!different)
        return height;
    different = strncmp(name, "s010", 4);
    height = -26.0f;
    if (!different)
        return height;
    different = strncmp(name, "s016", 4);
    height = -0.2f;
    if (!different)
        return height;
    different = strncmp(name, "s003", 4);
    height = -0.1f;
    if (!different)
        return height;
    return 0.0f;
}

void motStream_setGallery(u8 isGallery)
{
    if (motStream)
        motStream->isGallery = isGallery;
}

u8 motStream_isGallery()
{
    u8 isGallery = false;
    if (motStream)
        isGallery = motStream->isGallery;
    return isGallery;
}

/* Whether the picture fades to white at the end. "s016..." fades to black. */
s32 motStream_endsWhite()
{
    s32 white;
    if (motStream && strncmp((const char *)motStream, "s016", 4) == 0)
        white = 0;
    else
        white = 1;
    return white;
}

/* Ends the demo; the records are read again to give back what they brought (models and textures). */
void motStream_stop()
{
    if (motStream) {
        motStream_readRecords(motStream->setup, false, false);
        MotStream_clear(motStream);
        MotStream *stream = motStream;
        if (stream) {
            MotStream_destruct(stream);
            _ZdlPv(stream);
        }
        motStream = 0;
    }
}

}

/* ---- Vectors of pointers ---- */

extern "C" {
void DemoNode_destruct(PoseTrack *node);
void DemoNodes_destroy(PoseTrack *first, PoseTrack *last);
void PoseKeys_destruct_base(PoseKeys *keys);
void PoseKeys_destruct(PoseKeys *keys);
void PoseKeys_destroy(PoseKey *first, PoseKey *last, s32 unused);
void PoseKeys_free(PoseKeys *keys, PoseKey *memory, s32 count);
void PoseKey_copy(PoseKey *to, const PoseKey *from);
void IntTrack_clear(IntTrack *track);
void IntTrack_freeNode(ListLink *node, s32 count);
void IntTrack_destruct_base(IntTrack *track);
void IntTrack_destruct(IntTrack *track);
void IntTrack_destruct_whole(IntTrack *track);
void ColorTrack_clear(ColorTrack *track);
void ColorTrack_freeNode(ListLink *node, s32 count);
void ColorTrack_construct(ColorTrack *track, const u8 *allocator);
void ColorTrack_destruct(ColorTrack *track);
void Float4Track_construct(Float4Track *track, const u8 *allocator);
void Float4Track_destruct_base(Float4Track *track);
void Float4Keys_destroy(Float4Key *first, Float4Key *last, s32 unused);
}

static inline void destroy(DemoActor *actor) { DemoActor_destruct(actor); }
static inline void destroy(CamTrack *camera)
{
    for (CamKey *key = camera->first; key != camera->last; ++key) {}
    if (camera->first)
        MemoryManager_free(camera->first);
}
static inline void destroy(EffectTrack *effect)
{
    EffectSlot *slot = &effect->effect;
    if (EffectHandle_isAlive(slot))
        EffectHandle_stop(slot, 3);
    IntTrack_destruct(&effect->states);
    PoseKeys_destruct(&effect->place.keys);
}
static inline void destroy(FaceTrack *face) { IntTrack_destruct_whole(&face->numbers); }
static inline void destroy(LightTrack *light) { LightTrack_destruct(light); }
static inline void destroy(PlaneTrack *plane)
{
    IntTrack_destruct(&plane->visibility);
    ColorTrack_destruct(&plane->colors);
    PoseKeys_destruct(&plane->place.keys);
}

struct DeletePointer {
    template <class T>
    void operator()(T *pointer) const
    {
        if (pointer) {
            destroy(pointer);
            _ZdlPv(pointer);
        }
    }
    void operator()(ValueTrack *value) const
    {
        if (value)
            value->vtable->destroy(value);
    }
};

template <class T>
static inline void deleteAll(Iterator<T> first, Iterator<T> last, DeletePointer function)
{
    for (; first != last; ++first)
        function(*first);
}

extern "C" {

s32 DemoActors_deleteAll(DemoActor **first, DemoActor **last, s32 unused)
{
    deleteAll(Iterator<DemoActor *>(first), Iterator<DemoActor *>(last), DeletePointer());
    return unused;
}

s32 FaceTracks_deleteAll(FaceTrack **first, FaceTrack **last, s32 unused)
{
    deleteAll(Iterator<FaceTrack *>(first), Iterator<FaceTrack *>(last), DeletePointer());
    return unused;
}

s32 LightTracks_deleteAll(LightTrack **first, LightTrack **last, s32 unused)
{
    deleteAll(Iterator<LightTrack *>(first), Iterator<LightTrack *>(last), DeletePointer());
    return unused;
}

s32 ValueTracks_deleteAll(ValueTrack **first, ValueTrack **last, s32 unused)
{
    deleteAll(Iterator<ValueTrack *>(first), Iterator<ValueTrack *>(last), DeletePointer());
    return unused;
}

s32 PlaneTracks_deleteAll(PlaneTrack **first, PlaneTrack **last, s32 unused)
{
    deleteAll(Iterator<PlaneTrack *>(first), Iterator<PlaneTrack *>(last), DeletePointer());
    return unused;
}

DEFINE_INSERT(DemoActors_insert, DemoActor *)
DEFINE_INSERT(CamTracks_insert, CamTrack *)
DEFINE_INSERT(EffectTracks_insert, EffectTrack *)
DEFINE_INSERT(FaceTracks_insert, FaceTrack *)
DEFINE_INSERT(LightTracks_insert, LightTrack *)
DEFINE_INSERT(ValueTracks_insert, ValueTrack *)
DEFINE_INSERT(PlaneTracks_insert, PlaneTrack *)
void DemoActors_free(DemoActor **memory, s32 count)
{
    if (count)
        free(memory);
}

void CamTracks_free(CamTrack **memory, s32 count)
{
    if (count)
        free(memory);
}

void EffectTracks_free(EffectTrack **memory, s32 count)
{
    if (count)
        free(memory);
}

void FaceTracks_free(FaceTrack **memory, s32 count)
{
    if (count)
        free(memory);
}

void LightTracks_free(LightTrack **memory, s32 count)
{
    if (count)
        free(memory);
}

void ValueTracks_free(ValueTrack **memory, s32 count)
{
    if (count)
        free(memory);
}

void PlaneTracks_free(PlaneTrack **memory, s32 count)
{
    if (count)
        free(memory);
}

/* ---- Keys ---- */

/* The orders of the loads and stores are those of retail. */
void ColorKey_copy(ColorKey *to, const ColorKey *from)
{
    u8 red = from->channel[0];
    f32 time = from->time;
    to->channel[0] = red;
    to->time = time;
    to->channel[1] = from->channel[1];
    to->channel[2] = from->channel[2];
    to->channel[3] = from->channel[3];
}

void CamKey_copy(CamKey *to, const CamKey *from)
{
    copyQuad(&to->eye, &from->eye);
    f32 time = from->time;
    f32 fieldOfView = from->fieldOfView;
    copyQuad(&to->direction, &from->direction);
    to->time = time;
    to->fieldOfView = fieldOfView;
    copyQuad(&to->down, &from->down);
}

/* ---- Vectors and lists of keys ---- */

/* The text of the allocator for a key: it is the name of its function. */
#define KEY_ALLOCATOR "static T* MotstreamAlloc<T>::allocate(unsigned int) [with T = MotStream::Key]"

void IntTrack_freeNode(ListLink *node, s32 count)
{
    if (count)
        free(node);
}

void ColorTrack_freeNode(ListLink *node, s32 count)
{
    if (count)
        free(node);
}

void IntTrack_destruct(IntTrack *track)
{
    IntTrack_clear(track);
    IntTrack_freeNode(track->root, 1);
    keepCall();
}

void ColorTrack_destruct(ColorTrack *track)
{
    ColorTrack_clear(track);
    ColorTrack_freeNode(track->root, 1);
    keepCall();
}

void DemoNodes_free(GameVector<PoseTrack> *nodes, PoseTrack *memory)
{
    if (memory)
        MemoryManager_free(memory);
}

void DemoNodes_destroy(PoseTrack *first, PoseTrack *last)
{
    for (; first != last; ++first)
        DemoNode_destruct(first);
}

void PoseKeys_construct(PoseKeys *keys, const u8 *allocator)
{
    keys->first = 0;
    keys->last = 0;
    keys->limit = 0;
}

void PoseKeys_destruct_base(PoseKeys *keys)
{
    if (keys->first)
        MemoryManager_free(keys->first);
}

void PoseKeys_free(PoseKeys *keys, PoseKey *memory, s32 count)
{
    if (memory)
        MemoryManager_free(memory);
}

void PoseKeys_destruct(PoseKeys *keys)
{
    PoseKey *last = keys->last;
    for (PoseKey *key = keys->first; key != last; key++) {}
    PoseKeys_destruct_base(keys);
    keepCall();
}

void PoseKeys_destroy(PoseKey *first, PoseKey *last, s32 unused)
{
    while (first != last)
        ++first;
}

void IntTrack_construct(IntTrack *track, const u8 *allocator)
{
    ListNode<IntKey> *root = (ListNode<IntKey> *)malloc_alloc_allocate(sizeof(ListNode<IntKey>));
    track->root = root;
    root->next = root;
    root->previous = root;
}

void IntAllocator_destruct(u8 *allocator)
{
}

void IntTrack_constructMalloc(IntTrack *track, const u8 *allocator)
{
    ListNode<IntKey> *root = (ListNode<IntKey> *)allocateBytes(sizeof(ListNode<IntKey>));
    track->root = root;
    root->next = root;
    root->previous = root;
}

void IntTrack_destruct_base(IntTrack *track)
{
    IntTrack_clear(track);
    IntTrack_freeNode(track->root, 1);
}

void IntTrack_destruct_whole(IntTrack *track)
{
    IntTrack_destruct_base(track);
    keepCall();
}

PoseKey *PoseKeys_copyNew(const PoseKey *first, const PoseKey *last, PoseKey *to, s32 unused);
PoseKey *PoseKeys_allocateAndCopy(PoseKeys *keys, u32 count, const PoseKey *first, const PoseKey *last);

/* Memory for at least so many keys. */
void PoseKeys_reserve(PoseKeys *keys, u32 count)
{
    PoseKey *first = keys->first;
    if (u32(keys->limit - first) < count) {
        s32 used = keys->last - first;
        PoseKey *memory = PoseKeys_allocateAndCopy(keys, count, first, keys->last);
        PoseKeys_destroy(keys->first, keys->last, 0);
        PoseKeys_free(keys, keys->first, keys->limit - keys->first);
        keys->last = memory + used;
        keys->first = memory;
        keys->limit = memory + count;
    }
}

PoseKey *PoseKeys_allocateAndCopy(PoseKeys *keys, u32 count, const PoseKey *first, const PoseKey *last)
{
    PoseKey *memory = (PoseKey *)MemoryManager_allocate(count * sizeof(PoseKey), "MotStream", KEY_ALLOCATOR);
    PoseKeys_copyNew(first, last, memory, 0);
    return memory;
}

PoseKey *PoseKeys_allocate(s32 count)
{
    return (PoseKey *)MemoryManager_allocate(count * sizeof(PoseKey), "MotStream", KEY_ALLOCATOR);
}

void PoseKeys_append(PoseKeys *keys, const PoseKey *key)
{
    if (keys->last != keys->limit) {
        PoseKey *place = keys->last;
        if (place)
            PoseKey_copy(place, key);
        ++keys->last;
    } else {
        PoseKeys_insert(keys, keys->end(), *key);
    }
}

void PoseKeys_constructReserved(PoseKeys *keys, s32 count, const u8 *allocator)
{
    PoseKeys_construct(keys, allocator);
    s32 size = count * sizeof(PoseKey);
    PoseKey *memory = (PoseKey *)MemoryManager_allocate(size, "MotStream", KEY_ALLOCATOR);
    keys->limit = (PoseKey *)((u32)memory + (u32)size);
    keys->last = memory;
    keys->first = memory;
}

void CamTrack_construct(CamTrack *track)
{
    track->first = 0;
    track->last = 0;
    track->limit = 0;
}

void CamSwitchTrack_construct(CamSwitchTrack *track, const u8 *allocator)
{
    track->first = 0;
    track->last = 0;
    track->limit = 0;
}

void CamSwitchTrack_destruct_base(CamSwitchTrack *track)
{
    if (track->first)
        MemoryManager_free(track->first);
}

void CamSwitchKeys_destroy(CamSwitchKey *first, CamSwitchKey *last, s32 unused)
{
    while (first != last)
        ++first;
}

/* Frees all entries of a list. */
void IntTrack_clear(IntTrack *track)
{
    ListLink *link = track->root->next;
    while (link != track->root) {
        ListLink *present = link;
        link = link->next;
        IntTrack_freeNode(present, 1);
    }
    ListNode<IntKey> *root = track->root;
    root->next = root;
    root->previous = root;
}

void ColorTrack_construct(ColorTrack *track, const u8 *allocator)
{
    ListNode<ColorKey> *root = (ListNode<ColorKey> *)allocateBytes(sizeof(ListNode<ColorKey>));
    track->root = root;
    root->next = root;
    root->previous = root;
}

void Float4Track_destruct_base(Float4Track *track)
{
    if (track->first)
        MemoryManager_free(track->first);
}

void ColorTrack_clear(ColorTrack *track)
{
    ListLink *link = track->root->next;
    while (link != track->root) {
        ListLink *present = link;
        link = link->next;
        ColorTrack_freeNode(present, 1);
    }
    ListNode<ColorKey> *root = track->root;
    root->next = root;
    root->previous = root;
}

void Float4Track_construct(Float4Track *track, const u8 *allocator)
{
    track->first = 0;
    track->last = 0;
    track->limit = 0;
}

void Float4Keys_destroy(Float4Key *first, Float4Key *last, s32 unused)
{
    while (first != last)
        ++first;
}

/* ---- The lights that the script has switched off ---- */

void SavedLights_free(Vector<SavedLight> *lights)
{
    SavedLight *first = lights->first;
    if (lights->limit - first)
        free(first);
}

void SavedLights_destroy(SavedLight *first, SavedLight *last, s32 unused)
{
    while (first != last)
        ++first;
}

void SavedLights_destroyRange(Iterator<SavedLight> first, Iterator<SavedLight> last)
{
    for (; first != last; ++first) {}
}

SavedLight *SavedLights_copyNew(const SavedLight *first, const SavedLight *last, SavedLight *to)
{
    while (first != last) {
        if (to)
            *to = *first;
        ++first;
        ++to;
    }
    return to;
}

static inline SavedLight *fillNew(SavedLight *to, u32 count, const SavedLight *value)
{
    for (; count != 0; --count, ++to) {
        if (to)
            *to = *value;
    }
    return to;
}

SavedLight *SavedLights_fillNew(SavedLight *to, u32 count, const SavedLight *value, s32 unused)
{
    return fillNew(to, count, value);
}

SavedLight *SavedLights_fillNewRange(SavedLight *to, u32 count, const SavedLight *value, s32 unused)
{
    return fillNew(to, count, value);
}

/* ---- The script functions ---- */

s32 script_demo_print(lua_State *state)
{
    return 0;
}

s32 script_is_gallery(lua_State *state)
{
    lua_pushboolean(state, motStream_isGallery());
    return 1;
}

/* A light of the scene, as far as the script needs it. */
struct SceneLight {
    u8 unknown_00[0x40];
    bool isOff;
};
SceneLight *Scene_findLight(Scene *scene, const Octaword *name);          /* finds a light */
s32 Scene_getLightCount(Scene *scene);                                        /* how many lights there are */
void Scene_getLightIds(Scene *scene, s32 *numbers);                         /* their numbers */
const Octaword *Scene_getLightName(Scene *scene, s32 light);                 /* the name of a light */
u8 Scene_isLightOff(Scene *scene, s32 light);                              /* is it off? */
void Scene_setLightOff(Scene *scene, s32 light, s32 off);
void SavedLights_resize(Vector<SavedLight> *lights, u32 count, const SavedLight *value);

/* push_all_lights(): switches all lights of the scene off. */
s32 script_push_all_lights(lua_State *state)
{
    SavedLight empty;
    Scene *scene = presentScene();
    s32 count = Scene_getLightCount(scene);
    s32 numbers[count];
    Scene_getLightIds(scene, numbers);
    SavedLights_resize(&demoScript->lights, count, &empty);
    for (s32 i = 0; i < count; i++) {
        s32 offset = i * sizeof(SavedLight);
        ((SavedLight *)((u32)demoScript->lights.first + offset))->name = *Scene_getLightName(scene, numbers[i]);
        SavedLight *saved = (SavedLight *)((u32)demoScript->lights.first + offset);
        u8 wasOff = Scene_isLightOff(scene, numbers[i]);
        s32 light = numbers[i];
        /* matching device: the number is read before the store. */
        asm("" : "+r"(light) : "r"(saved));
        saved->wasOff = wasOff;
        Scene_setLightOff(scene, light, true);
    }
    return 0;
}

/* pop_all_lights(): gives the lights the states back that they had before push_all_lights. */
s32 script_pop_all_lights(lua_State *state)
{
    u32 i = 0;
    Scene *scene = presentScene();
    Vector<SavedLight> *lights = &demoScript->lights;
    SavedLight *first;
    asm("" : "+r"(lights));     /* matching device: the address of the vector stays in a register */
    goto test;
next:
    {
        s32 offset = i * sizeof(SavedLight);
        i++;
        SceneLight *light = Scene_findLight(scene, (const Octaword *)((u8 *)first + offset));
        if (light)
            (u8 &)light->isOff = ((SavedLight *)((u8 *)lights->first + offset))->wasOff;
    }
test:
    first = lights->first;
    if (i < u32(lights->last - first))
        goto next;
    return 0;
}

/* create_bg(name): a model that is background. */
s32 script_create_bg(lua_State *state)
{
    Scene *scene = presentScene();
    Octaword name = Octaword_fromText(lua_tostring(state, 1));
    Scene_createModel(scene, name, identity(), true);
    return 0;
}

/* delete_object(name) */
s32 script_delete_object(lua_State *state)
{
    Scene *scene = presentScene();
    Scene_deleteModelByName(scene, Octaword_fromText(lua_tostring(state, 1)));
    return 0;
}

/* object_display(name, on) */
s32 script_object_display(lua_State *state)
{
    Scene *scene = presentScene();
    Octaword name = Octaword_fromText(lua_tostring(state, 1));
    s32 on = (s32)lua_tonumber(state, 2);
    Scene_findModel(scene, name)->visible = on != 0;
    return 0;
}

s32 script_set_white_out_time(lua_State *state)
{
    motStream_setWhiteOutTime(lua_tonumber(state, 1));
    return 0;
}

s32 script_set_black_in_time(lua_State *state)
{
    motStream_setBlackInTime(lua_tonumber(state, 1));
    return 0;
}

s32 script_set_player_weapon(lua_State *state)
{
    const char *weapon = lua_tostring(state, 1);
    if (strcmp(weapon, "empty") == 0)
        motStream_setPlayerWeapon(WEAPON_EMPTY);
    else if (strcmp(weapon, "net") == 0)
        motStream_setPlayerWeapon(WEAPON_NET);
    else if (strcmp(weapon, "club") == 0)
        motStream_setPlayerWeapon(WEAPON_CLUB);
    else
        motStream_setPlayerWeapon(WEAPON_PRESENT);
    return 0;
}

s32 script_set_bgm_start_time(lua_State *state)
{
    motStream_setBgmStartTime(lua_tonumber(state, 1));
    return 0;
}

}

/* ---- The actor as a source of motion ---- */

extern "C" {
extern const u8 I3dMotion_vtable[];           /* the virtual functions of the base of ActorMotion */
extern const ValueTrackMethods IntValueTrack_vtable, ValueTrack_vtable;
void DemoChunkHandler_destruct_base(MotStreamChunkHandler *handler);     /* takes a handler out of the list of the stream */

void ActorMotion_destruct(ActorMotion *self)
{
    self->vtable = I3dMotion_vtable;
}

void ActorMotion_delete(ActorMotion *self)
{
    self->vtable = I3dMotion_vtable;
    _ZdlPv(self);
}

s32 ActorMotion_virtual_08(ActorMotion *self)
{
    return 0;
}

s32 ActorMotion_countNodes(ActorMotion *self)
{
    return self->actor->nodes.last - self->actor->nodes.first;
}

s32 ActorMotion_findNode(ActorMotion *self, const Octaword *name)
{
    return DemoActor_findNode(self->actor, name);
}

PoseTrack *ActorMotion_getNode(ActorMotion *self, s32 node)
{
    return DemoActor_getNode(self->actor, node);
}

f32 ActorMotion_getLength(ActorMotion *self)
{
    return self->actor->length;
}

void ActorMotion_getPoses(ActorMotion *self, Pose *out, f32 time)
{
    DemoActor_getPoses(self->actor, out, time);
}

void ActorMotion_virtual_20(ActorMotion *self)
{
}

/* ---- The handler of the stream ---- */

void MotStreamChunkHandler_delete(MotStreamChunkHandler *self)
{
    self->vtable = MotStreamChunkHandler_vtable;
    DemoChunkHandler_destruct_base(self);
    _ZdlPv(self);
}

/* The name of the blocks that this handler takes. */
u128 MotStreamChunkHandler_key()
{
    return *(const u128 *)"motstream\0\0\0\0\0\0";
}

/* ---- Cameras ---- */

/* matching device: the iterator here is a plain structure that is passed by value. */
struct KeyPlace {
    CamKey *key;
    bool operator==(KeyPlace other) const { return key == other.key; }
    bool operator!=(KeyPlace other) const { return !(*this == other); }
};

/* The camera at a time. False without a key. */
s32 CamTrack_getKey(CamTrack *self, CamKey *out, f32 time)
{
    /* matching device: the registers of the track, of both ends and of the present key. */
    register CamTrack *track asm("t4") = self;
    asm("" : "+r"(track));
    register CamKey *first asm("t6") = self->first;
    register CamKey *end asm("t3") = track->last;
    KeyPlace place = { first };
    KeyPlace stop = { end };
    if (place == stop)
        return false;
    asm("" : : "r"(first), "r"(first == end) : "t2");
    register CamKey *key asm("a1") = place.key;
    if (time <= key->time) {
        *out = *key;
        return true;
    }
    while (place != stop) {
        KeyPlace next = { key };
        ++next.key;
        if (next == stop) {
            *out = *key;
            return true;
        }
        if (time <= next.key->time) {
            CamKey_interpolate(out, key, next.key, time);
            return true;
        }
        place = next;
        key = next.key;
    }
    *out = *(track->last - 1);
    return true;
}

/* The number of the camera at a time: that of the last cut before it. */
s32 CamSwitchTrack_getCamera(CamSwitchTrack *track, f32 time)
{
    CamSwitchKey *key = track->first;
    s32 camera = key->camera;
    if (!(time < key->time)) {
        CamSwitchKey *last = track->last;
        if (key != last) {
            do {
                if (time <= key->time)
                    break;
                last = track->last;
                camera = key->camera;
                ++key;
            } while (key != last);
        }
    }
    return camera;
}

/* Erases the keys from the front while the next one is over, too. */
void CamTrack_dropOldKeys(CamTrack *track, f32 time)
{
    CamKey *last = track->last;
    CamKey *key = track->first;
next:
    if (key != last) {
        if (key + 1 != last) {
            if (key[1].time < time) {
                key = CamTrack_erase(track, key);
                last = track->last;
                goto next;
            }
        }
    }
}

CamKey *CamKeys_copyAssign(const CamKey *first, const CamKey *last, CamKey *to, s32 unused);

CamKey *CamTrack_erase(CamTrack *track, CamKey *place)
{
    if (place + 1 != track->last)
        CamKeys_copyAssign(place + 1, track->last, place, 0);
    --track->last;
    return place;
}

/* ---- Effects ---- */

void EffectTrack_construct(EffectTrack *self, const Octaword *name, const Octaword *effectName, s32 repeats)
{
    u8 listAllocator[16];
    u8 allocator = 0;
    self->repeats = repeats;
    self->name = *name;
    self->effectName = *effectName;
    self->place.name = *name;
    PoseKeys_construct(&self->place.keys, &allocator);
    IntTrack_construct(&self->states, listAllocator);
    self->effect.index = -1;
    self->state = 0;
    self->effect.serial = -1;
    self->started = false;
}

void *EffectHandle_placement(EffectSlot *slot);                      /* the effect of a slot */
void EffectHandle_setAlwaysInView(EffectSlot *slot);                       /* starts an effect */
void EffectPlacement_setMatrix(void *effect, const Matrix *place);      /* moves an effect */

/* Starts, moves and ends the effect as its keys say. */
void EffectTrack_update(EffectTrack *self, f32 time)
{
    MatrixRows place;
    EffectSlot started;
    Octaword effectName;
    s32 state;
    if (IntTrack_getValue(&self->states, &state, time)) {
        s32 present = state;
        if (present == EFFECT_ON) {
            Matrix_construct(&place);
            if (PoseTrack_getMatrix(&self->place, (Matrix *)&place, 0, time)) {
                EffectSlot *slot = &self->effect;
                if (EffectHandle_isAlive(slot)) {
                    EffectPlacement_setMatrix(EffectHandle_placement(slot), (Matrix *)&place);
                } else if (self->repeats || !self->started) {
                    effectName = self->effectName;
                    effects_playWithMatrix(&started, effectName, (Matrix *)&place);
                    *slot = started;
                    self->started = present;
                    EffectHandle_setAlwaysInView(slot);
                }
            }
        } else {
            if (EffectHandle_isAlive(&self->effect)) {
                if (state == EFFECT_FINISH)
                    EffectHandle_stop(&self->effect, 1);
                else
                    EffectHandle_stop(&self->effect, 3);
            }
            self->started = false;
        }
    }
    /* Without keys the state has no value here. */
    __builtin_memcpy(&self->state, &state, sizeof(state));
}

/* ---- Lights ---- */

char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);

/* The light of the scene gets another name, so that it does not meet one of the level. */
void LightTrack_construct(LightTrack *self, const Octaword *name, s32 kind, s32 mask)
{
    u8 colorAllocator[16], stateAllocator[16];
    char text[64];
    Octaword lightName;
    u8 keyAllocator, parameterAllocator;

    self->kind = kind;
    self->mask = mask;
    keyAllocator = 0;
    self->name = *name;
    self->place.name = *name;
    PoseKeys_construct(&self->place.keys, &keyAllocator);
    ColorTrack_construct(&self->colors, colorAllocator);
    IntTrack_construct(&self->states, stateAllocator);
    parameterAllocator = 0;
    Float4Track_construct(&self->parameters, &parameterAllocator);
    strcpy(text, "demo_");
    strcat(text, (const char *)name);
    setName(&lightName, text);
    self->name = lightName;
}

/* ---- Named values ---- */

void IntValueTrack_destruct(IntValueTrack *self)
{
    self->vtable = &IntValueTrack_vtable;
    IntTrack_destruct(&self->values);
    self->vtable = &ValueTrack_vtable;
}

void IntValueTrack_delete(IntValueTrack *self)
{
    self->vtable = &IntValueTrack_vtable;
    IntTrack_destruct(&self->values);
    self->vtable = &ValueTrack_vtable;
    _ZdlPv(self);
}

void IntValueTrack_dropOldKeys(IntValueTrack *self, f32 time)
{
    IntTrack_dropOldKeys(&self->values, time);
}

s32 IntValueTrack_getValue(IntValueTrack *self, s32 *value, f32 time)
{
    s32 found = IntTrack_getValue(&self->values, value, time);
    keepCall();
    return found;
}

void IntValueTrack_append(IntValueTrack *self, const IntKey *key)
{
    IntTrack_append(&self->values, key);
}

void ValueTrack_destruct(ValueTrack *self)
{
    self->vtable = &ValueTrack_vtable;
}

void ValueTrack_delete(ValueTrack *self)
{
    self->vtable = &ValueTrack_vtable;
    _ZdlPv(self);
}

/* ---- Planes and fog ---- */

int strncmp(const char *a, const char *b, u32 count);

/* The name says what the plane does. */
void PlaneTrack_construct(PlaneTrack *self, const Octaword *name)
{
    u8 colorAllocator[16], visibilityAllocator[16];
    u8 keyAllocator = 0;
    self->name = *name;
    self->place.name = *name;
    PoseKeys_construct(&self->place.keys, &keyAllocator);
    ColorTrack_construct(&self->colors, colorAllocator);
    IntTrack_construct(&self->visibility, visibilityAllocator);
    self->kind = PLANE_OTHER;
    const char *text = (const char *)name;
    if (strncmp(text, "doff", 4) == 0 || strcmp(text, "FarFocus") == 0)
        self->kind = PLANE_FAR_FOCUS;
    else if (strncmp(text, "dofn", 4) == 0 || strcmp(text, "NearFocus") == 0)
        self->kind = PLANE_NEAR_FOCUS;
    else if (strcmp(text, "ColorAdjust") == 0)
        self->kind = PLANE_COLOR_ADJUST;
}

void Scene_getFog(Scene *scene, FogSettings *out);             /* reads the fog */
void Scene_setFog(Scene *scene, const FogSettings *fog);       /* sets the fog */
void Scene_removeFog(Scene *scene);                               /* no fog */

void FogTrack_construct(FogTrack *self)
{
    u8 colorAllocator[16];
    u8 allocator;
    ColorTrack_construct(&self->colors, colorAllocator);
    FogSettings *before = &self->before;
    allocator = 0;
    Float4Track_construct(&self->parameters, &allocator);
    self->hadFog = false;
    Scene *scene = presentScene();
    self->scene = scene;
    if (*(s32 *)((u8 *)scene + 0x4C) != 0) {
        Scene_getFog(scene, before);
        self->hadFog = true;
    }
}

/* Gives the scene its fog back. */
void FogTrack_destruct(FogTrack *self)
{
    if (self->hadFog)
        Scene_setFog(self->scene, &self->before);
    else
        Scene_removeFog(self->scene);
    Float4Track *parameters = &self->parameters;
    Float4Keys_destroy(self->parameters.first, self->parameters.last, 0);
    Float4Track_destruct_base(parameters);
    ColorTrack_destruct(&self->colors);
    keepCall();
}

}

/* ---- The demo ---- */

template <class T>
static inline T elementAt(T *first, u32 number)
{
    u32 offset = number * sizeof(T);
    return *(T *)((u8 *)first + offset);
}

extern "C" {

/*
 * One loop over a vector of the demo. A function that is called may change the vector.
 * matching device: the loop begins with a jump to its test.
 */
#define FOR_EACH(vector, item, body)                                                \
    do {                                                                            \
        u32 i = 0;                                                                  \
        goto test_##vector;                                                         \
    next_##vector: {                                                                \
            item = elementAt(self->vector.first, i);                                \
            body                                                                    \
            ++i;                                                                    \
        }                                                                           \
    test_##vector:                                                                  \
        if (i < self->vector.size())                                                \
            goto next_##vector;                                                     \
    } while (0)

/* Frees the keys that are over in all tracks. */
void MotStream_dropOldKeys(MotStream *self, f32 time)
{
    for (Iterator<DemoActor *> actor = self->actors.begin(); actor != self->actors.end(); ++actor)
        DemoActor_dropOldKeys(*actor, time);
    FOR_EACH(cameras, CamTrack *camera, {
        CamTrack_dropOldKeys(camera, time);
    });
    FOR_EACH(effects, EffectTrack *effect, {
        IntTrack_dropOldKeys(&effect->states, time);
        PoseTrack_dropOldKeys(&effect->place, time);
    });
    FOR_EACH(faces, FaceTrack *face, {
        IntTrack_dropOldKeys(&face->numbers, time);
    });
    FOR_EACH(lights, LightTrack *light, {
        PoseTrack_dropOldKeys(&light->place, time);
        ColorTrack_dropOldKeys(&light->colors, time);
        IntTrack_dropOldKeys(&light->states, time);
        Float4Track_dropOldKeys(&light->parameters, time);
    });
    FOR_EACH(values, ValueTrack *value, {
        value->vtable->dropOldKeys(value, time);
    });
    FOR_EACH(planes, PlaneTrack *plane, {
        PoseTrack_dropOldKeys(&plane->place, time);
        ColorTrack_dropOldKeys(&plane->colors, time);
        IntTrack_dropOldKeys(&plane->visibility, time);
    });
    FogTrack *fog = self->fog;
    if (fog) {
        ColorTrack_dropOldKeys(&fog->colors, time);
        Float4Track_dropOldKeys(&fog->parameters, time);
    }
}

/* Finds a named value and reads it. False when there is none or it has no key. */
s32 MotStream_getValue(MotStream *self, const Octaword *name, s32 *value, f32 time)
{
    for (Iterator<ValueTrack *> i = self->values.begin(); i != self->values.end(); ++i) {
        ValueTrack *track = *i;
        s32 same = false;
        if (sameHalf(track->name.lo, name->lo))
            same = sameHalf(track->name.hi, name->hi) != 0;
        if ((u8)same)
            return track->vtable->getValue(track, value, time);
    }
    return false;
}

/* Finds an actor by the beginning of the name of its model. */
s32 MotStream_findActor(MotStream *self, const char *modelName)
{
    u32 length = strlen(modelName);
    u32 i = 0;
    /* matching device: the loop begins with a jump to its test. */
    goto test;
next:
    if (strncmp((const char *)&elementAt(self->actors.first, i)->modelName, modelName, length) == 0)
        return i;
    i++;
test:
    if (i < u32(self->actors.last - self->actors.first))
        goto next;
    return -1;
}

/* ---- Keys and saved lights once more ---- */

struct CamKeyVectors { u128 vectors[3]; };
static inline void constructCamKey(CamKey *to, const CamKey &from)
{
    if (to) {
        to->time = from.time;
        to->fieldOfView = from.fieldOfView;
        (CamKeyVectors &)to->eye = (const CamKeyVectors &)from.eye;
    }
}

Float4Key *Float4Keys_copyNew(Iterator<Float4Key> first, Iterator<Float4Key> last, Float4Key *to)
{
    for (; first != last; ++first, ++to)
        construct(to, *first);
    return to;
}

CamSwitchKey *CamSwitchKeys_copyNew(Iterator<CamSwitchKey> first, Iterator<CamSwitchKey> last, CamSwitchKey *to)
{
    for (; first != last; ++first, ++to)
        construct(to, *first);
    return to;
}

CamKey *CamKeys_copyNew(Iterator<CamKey> first, Iterator<CamKey> last, CamKey *to)
{
    for (; first != last; ++first, ++to)
        constructCamKey(to, *first);
    return to;
}

SavedLight *SavedLights_copyAssign(const SavedLight *first, const SavedLight *last, SavedLight *to, s32 unused);
void SavedLights_insertMany(Vector<SavedLight> *lights, SavedLight *place, u32 count, const SavedLight *value);

/* SavedLights_destroyRange with plain pointers */
void destroySavedLights(SavedLight *first, SavedLight *last, s32 unused) asm("SavedLights_destroyRange");

void SavedLights_resize(Vector<SavedLight> *lights, u32 count, const SavedLight *value)
{
    SavedLight *last = lights->last;
    SavedLight *first = lights->first;
    u32 present = last - first;
    if (count < present) {
        SavedLight *place = first + count;
        SavedLight *end = SavedLights_copyAssign(last, last, place, 0);
        s32 fewer = last - place;
        destroySavedLights(end, lights->last, 0);
        lights->last -= fewer;
    } else {
        SavedLights_insertMany(lights, last, count - present, value);
        keepCall();
    }
}

void SavedLights_fill(Iterator<SavedLight> first, Iterator<SavedLight> last, const SavedLight &value)
{
    for (; first != last; ++first)
        *first = value;
}

SavedLight *SavedLights_copyNewToPointer(Iterator<SavedLight> first, Iterator<SavedLight> last, SavedLight *to, s32 unused)
{
    for (; first != last; ++first, ++to)
        construct(to, *first);
    return to;
}

SavedLight *SavedLights_copyNewRange(Iterator<SavedLight> first, Iterator<SavedLight> last, SavedLight *to, s32 unused)
{
    for (; first != last; ++first, ++to)
        construct(to, *first);
    return to;
}

}

/* ---- Functions that need more help to come out as in retail ---- */

extern "C" {

/* matching device: the empty statements keep the order of loads and stores that retail has. */
#define HOLD asm volatile("" ::: "memory")

void PoseKey_copy(PoseKey *to, const PoseKey *from)
{
    u128 position = (u128)from->position;
    HOLD;
    bool jumps = from->jumps;
    HOLD;
    to->position = position;
    HOLD;
    f32 time = from->time;
    HOLD;
    u128 rotation = from->rotation;
    HOLD;
    u128 scale = from->scale;
    HOLD;
    to->jumps = jumps;
    HOLD;
    to->rotation = rotation;
    HOLD;
    to->scale = scale;
    HOLD;
    to->time = time;
}

PoseKey *PoseKeys_copyNew(const PoseKey *first, const PoseKey *last, PoseKey *to, s32 unused)
{
    while (first != last) {
        if (to) {
            u128 position = first->position;
            HOLD;
            u128 rotation = first->rotation;
            HOLD;
            to->position = position;
            HOLD;
            f32 time = first->time;
            HOLD;
            u128 scale = first->scale;
            HOLD;
            bool jumps = first->jumps;
            HOLD;
            to->rotation = rotation;
            HOLD;
            to->scale = scale;
            HOLD;
            to->time = time;
            HOLD;
            to->jumps = jumps;
        }
        ++first;
        ++to;
    }
    return to;
}

s32 CamTracks_deleteAll(CamTrack **first, CamTrack **last, s32 unused)
{
    /* matching device: the registers of the two places in the vector. */
    register CamTrack **next asm("a0") = first;
    register CamTrack **place asm("s1") = next;
    asm("" : "+r"(place));
    while (next != last) {
        CamTrack *camera = *next;
        if (camera) {
            CamKey *firstKey = camera->first;
            CamKey *lastKey = camera->last;
            for (CamKey *key = firstKey; key != lastKey; ++key) {}
            if (firstKey)
                MemoryManager_free(firstKey);
            _ZdlPv(camera);
        }
        next = place + 1;
        asm("" : "+r"(next));
        place = next;
    }
    return unused;
}

s32 EffectTracks_deleteAll(EffectTrack **first, EffectTrack **last, s32 unused)
{
    /* matching device: the registers of the two places in the vector. */
    register EffectTrack **place asm("s3");
    register EffectTrack **next asm("t7");
    next = first;
    if (first != last) {
        place = first;
        asm("" : "+r"(place));
        do {
            EffectTrack *effect = *next;
            EffectSlot *slot = &effect->effect;
            if (effect) {
                asm volatile("" ::: "memory");
                if (EffectHandle_isAlive(slot))
                    EffectHandle_stop(slot, 3);
                IntTrack_destruct(&effect->states);
                PoseKeys_destruct(&effect->place.keys);
                _ZdlPv(effect);
            }
            next = place + 1;
            asm("" : "+r"(next));
            place = next;
        } while (next != last);
    }
    return unused;
}

void DemoNodes_freeMemory(GameVector<PoseTrack> *nodes, PoseTrack *memory, u32 count) asm("DemoNodes_free");
void DemoNodes_destroyAll(PoseTrack *first, PoseTrack *last, s32 unused) asm("DemoNodes_destroy");

/*
 * Deletes the models, the motion and the effect of the actor, then its keys.
 * matching device: the constrained registers.
 */
#define DESTRUCT_ACTOR                                                              \
    DemoActor *self = actor;                                                        \
    asm("" : "+r"(self));                                                           \
    PoseKeys *placeKeys = &actor->place.keys;                                       \
    EffectSlot *slot = &self->effect;                                               \
    register void *game asm("v0") = getSceneManager();                                \
    register GameVector<PoseTrack> *nodes asm("s4") = &self->nodes;                 \
    asm("" : "+r"(nodes));                                                          \
    asm("" : "+r"(game) : "r"(nodes), "r"(slot));                                   \
    Scene *scene = SceneManager_getFirst(game);                                             \
    Scene_deleteModel(scene, self->model);                                              \
    SceneModel *model = self->weapon;                                               \
    if (model)                                                                      \
        Scene_deleteModel(scene, model);                                                \
    model = self->hat;                                                              \
    if (model)                                                                      \
        Scene_deleteModel(scene, model);                                                \
    if (self->motion >= 0)                                                          \
        MotionTable_removeNumber(getMotionTable(), self->motion);                               \
    if (EffectHandle_isAlive(slot))                                                        \
        EffectHandle_stop(slot, 3);                                                     \
    IntTrack_destruct_base(&self->visibility);                                      \
    PoseKeys_destroy(self->place.keys.first, self->place.keys.last, 0);             \
    PoseKeys_destruct_base(placeKeys);                                              \
    DemoNodes_destroyAll(self->nodes.first, self->nodes.last, 0);                   \
    register PoseTrack *memory asm("t6") = self->nodes.first;                       \
    DemoNodes_freeMemory(nodes, memory, self->nodes.limit - memory);                \
    keepCall();

void DemoActor_destruct_base(DemoActor *actor)
{
    DESTRUCT_ACTOR
}

void DemoActor_destruct(DemoActor *actor)
{
    DESTRUCT_ACTOR
}

PoseKey *PoseKeys_copyNewConst(const PoseKey *first, const PoseKey *last, PoseKey *to, s32 unused);

/* A copy of a node with its keys. */
void DemoNode_copy(PoseTrack *to, const PoseTrack *from)
{
    /* matching device: registers and order of the loads are given by hand. */
    register PoseKeys *keys asm("s3") = &to->keys;
    register const PoseTrack *original asm("a1") = from;
    register const PoseTrack *source asm("s1") = from;
    u32 given;
    u8 allocator;
    u128 low = original->name.lo;
    asm("lbu %0,32(%1)" : "=r"(given) : "r"(source), "m"(source->keys), "r"(low));
    asm("" : "+r"(source), "+r"(keys));
    to->name.lo = low;
    PoseKey *first, *last;
    asm("lw %0,%1" : "=r"(first) : "m"(source->keys.first));
    u128 high;
    asm("lq %0,%1" : "=r"(high) : "m"(source->name.hi), "r"(first));
    PoseKeys *argument;
    asm("move %0,%1" : "=r"(argument) : "r"(keys), "r"(high));
    asm("" : "+r"(original) : "r"(argument));
    last = original->keys.last;
    asm("sq %1,%0" : "=m"(to->name.hi) : "r"(high), "r"(last));
    s32 count = last - first;
    asm("" : "+r"(given) : "m"(to->name.hi));
    allocator = given;
    PoseKeys_construct(argument, &allocator);
    PoseKey *memory = PoseKeys_allocate(count);
    to->keys.first = memory;
    to->keys.last = memory;
    to->keys.limit = memory + count;
    to->keys.last = PoseKeys_copyNewConst(source->keys.first, source->keys.last, memory, 0);
    PoseKeys_reserve(keys, source->keys.limit - source->keys.first);
    keepCall();
}

void DemoNodes_insert(GameVector<PoseTrack> *nodes, PoseTrack *place, const PoseTrack *node);

}

extern "C" {

/* matching device: a field as a plain variable; the compiler orders loads and stores of those differently. */
#define PLAIN(type, field) (*(type *)(u8 *)&(field))

/* The constructor for a complete object; DemoActor_construct_base is the other one. */
void DemoActor_construct(DemoActor *self, const Octaword *name, const Octaword *modelName, const Octaword *placeName,
                         s32 number)
{
    u8 listAllocator[16] __attribute__((aligned(16)));
    s8 vectorAllocator;

    vectorAllocator = 0;
    PLAIN(s32, self->number) = number;
    PLAIN(u128, self->name.lo) = PLAIN(const u128, name->lo);
    PLAIN(s32, self->weapon) = 0;
    PLAIN(s32, self->hat) = 0;
    PLAIN(u128, self->name.hi) = PLAIN(const u128, name->hi);
    PLAIN(s32, self->length) = 0;
    PLAIN(s32, self->nodes.first) = 0;
    PLAIN(u128, self->modelName.lo) = PLAIN(const u128, modelName->lo);
    PLAIN(s32, self->nodes.last) = 0;
    PLAIN(s32, self->nodes.limit) = 0;
    PLAIN(u128, self->modelName.hi) = PLAIN(const u128, modelName->hi);
    PLAIN(u128, self->place.name.lo) = PLAIN(const u128, placeName->lo);
    PLAIN(u128, self->place.name.hi) = PLAIN(const u128, placeName->hi);
    PoseKeys_construct(&self->place.keys, (u8 *)&vectorAllocator);
    IntTrack_constructMalloc(&self->visibility, listAllocator);
    self->hasLamp = false;
    self->hasEnergyLine = false;
    self->lampIsOn = false;
    self->effect.index = -1;
    self->effect.serial = -1;
    self->isPink = false;
    self->isBlue = false;
    self->isYellow = false;
    self->isRed = false;
    self->isSpecter = false;
    self->isPlayer = false;
    self->isNpc = false;
    self->isSoldier = false;
    self->shadowHeight = 0;
}

/* Adds a node with this name and memory for four keys. Returns its number. */
s32 DemoActor_addNode(DemoActor *self, const Octaword *name)
{
    struct { PoseTrack node; u8 allocator; } local;
    /* matching device: the registers of the values, and two values each in s0 and s1. */
    register PoseKeys *keys asm("s1") = &local.node.keys;
    DemoActor *actor = self;
    register GameVector<PoseTrack> *nodes asm("s0") = &actor->nodes;
    local.allocator = 0;
    asm("" : "+r"(name));
    u128 low = PLAIN(const u128, name->lo);
    u128 high = PLAIN(const u128, name->hi);
    PLAIN(u128, local.node.name.hi) = high;
    PLAIN(u128, local.node.name.lo) = low;
    PoseKeys_construct(keys, &local.allocator);
    PoseTrack *end = actor->nodes.last;
    if (end != actor->nodes.limit) {
        if (end)
            DemoNode_copy(end, &local.node);
        ++actor->nodes.last;
    } else {
        DemoNodes_insert(nodes, end, &local.node);
    }
    PoseKeys_destroy(local.node.keys.first, local.node.keys.last, 0);
    PoseKeys_destruct_base(keys);
    register PoseTrack *next asm("t7") = actor->nodes.last;
    PoseTrack *node = next - 1;
    PoseKeys *nodeKeys = &next[-1].keys;
    PoseKey *first = node->keys.first;
    if (u32(node->keys.limit - first) < 4) {
        register PoseKey *last asm("s1") = node->keys.last;
        PoseKey *memory = (PoseKey *)MemoryManager_allocate(4 * sizeof(PoseKey), "MotStream", KEY_ALLOCATOR);
        register s32 used asm("s0") = last - first;
        PoseKeys_copyNew(first, last, memory, 0);
        PoseKey *newLast = memory + used;
        PoseKeys_destroy(node->keys.first, node->keys.last, 0);
        PoseKey *old = node->keys.first;
        PoseKeys_free(nodeKeys, old, node->keys.limit - old);
        node->keys.last = newLast;
        node->keys.limit = memory + 4;
        asm("" ::: "memory");
        node->keys.first = memory;
    }
    return actor->nodes.last - actor->nodes.first - 1;
}

}

/* ---- Destructors, and the reader of the stream ---- */

extern "C" {

void MotStreamChunkHandler_destruct(MotStreamChunkHandler *self)
{
    self->vtable = MotStreamChunkHandler_vtable;
    DemoChunkHandler_destruct_base(self);
    keepCall();
}

extern s32 motStream_blockCount;                        /* blocks of the stream that were read */
s32 abs(s32 number);
void gzinf_unpack(s32 *packed, s32 packedSize, u8 *out, s32 size);     /* expands data */

/*
 * MotStreamChunkHandler::onVisit: takes one block of the stream. Its number is the field to show; its records add the keys that
 * come next. A block that begins with "COMP" and a size is packed.
 */
void MotStreamChunkHandler_onVisit(MotStreamChunkHandler *self, s32 previous, s32 field, void *data, s32 size)
{
    abs(previous - field);
    if (field < 2)
        motStream_blockCount = field;
    else
        motStream_blockCount++;
    motStream_setFrame(field);
    if (strncmp((const char *)data, "COMP", 4) == 0) {
        s32 *packed = (s32 *)data + 1;
        s32 length = *packed;
        u8 *records = (u8 *)MemoryManager_allocate(length, "command Inflate",
                                          "virtual void MotStreamChunkHandler::onVisit(int, int, void*, int)");
        gzinf_unpack(packed, size - 4, records, length);
        motStream_readRecords(records, true, true);
        MemoryManager_free(records);
    } else {
        motStream_readRecords((u8 *)data, true, true);
    }
}

/*
 * Ends the demo and frees everything.
 * matching device: the constrained registers.
 */
#define DESTRUCT_DEMO                                                               \
    register MotStream *self asm("a0") = stream;                                    \
    Vector<SavedLight> *lights = &self->script.lights;                              \
    DemoScript *script = &self->script;                                             \
    CamSwitchTrack *cuts = &self->cuts;                                             \
    MotStream_clear(self);                                                          \
    register FogTrack *fog asm("s0") = stream->fog;                                 \
    asm("" : "+r"(fog));                                                            \
    if (fog) {                                                                      \
        FogTrack_destruct(fog);                                                     \
        _ZdlPv(fog);                                                                \
    }                                                                               \
    demoScript = 0;                                                                 \
    SavedLights_destroy(stream->script.lights.first, stream->script.lights.last, 0);\
    SavedLights_free(lights);                                                       \
    LuaScript_destruct(script);                                                          \
    PlaneTracks_free(stream->planes.first, stream->planes.limit - stream->planes.first);        \
    ValueTracks_free(stream->values.first, stream->values.limit - stream->values.first);        \
    LightTracks_free(stream->lights.first, stream->lights.limit - stream->lights.first);        \
    FaceTracks_free(stream->faces.first, stream->faces.limit - stream->faces.first);            \
    EffectTracks_free(stream->effects.first, stream->effects.limit - stream->effects.first);    \
    CamSwitchKeys_destroy(stream->cuts.first, stream->cuts.last, 0);                \
    CamSwitchTrack_destruct_base(cuts);                                             \
    CamTracks_free(stream->cameras.first, stream->cameras.limit - stream->cameras.first);       \
    stream->handler.vtable = MotStreamChunkHandler_vtable;                          \
    DemoChunkHandler_destruct_base(&stream->handler);                                                \
    register DemoActor **actors asm("a0") = stream->actors.first;                   \
    asm("" : "+m"(stream->actors.limit) : "r"(actors));                             \
    DemoActors_free(actors, stream->actors.limit - actors);                         \
    keepCall();

void MotStream_destruct_base(MotStream *stream)
{
    DESTRUCT_DEMO
}

void MotStream_destruct(MotStream *stream)
{
    DESTRUCT_DEMO
}

void CamSwitchKeys_insert(CamSwitchTrack *track, Iterator<CamSwitchKey> place, const CamSwitchKey &key);

/* Adds a cut to another camera. */
void motStream_addCamSwitchKey(const CamSwitchKey *key)
{
    MotStream *stream = motStream;
    CamSwitchTrack *cuts = &stream->cuts;
    CamSwitchKey *end = stream->cuts.last;
    if (end != stream->cuts.limit) {
        construct(end, *key);
        stream->cuts.last = end + 1;
    } else {
        CamSwitchKeys_insert(cuts, Iterator<CamSwitchKey>(end), *key);
    }
}

}

/* ---- Lights in the scene ---- */

extern "C" {

/* Switches the light off; the scene keeps it. */
void LightTrack_destruct(LightTrack *self)
{
    /* matching device: self a second time, so that the address of the parameters is made from the argument. */
    LightTrack *track = self;
    asm("" : "+r"(track));
    Float4Track *parameters = &self->parameters;
    SceneLight *light = Scene_findLight(presentScene(), &track->name);
    if (light)
        light->isOff = true;
    Float4Keys_destroy(track->parameters.first, track->parameters.last, 0);
    Float4Track_destruct_base(parameters);
    IntTrack_destruct(&track->states);
    ColorTrack_destruct(&track->colors);
    DemoNode_destruct(&track->place);
    keepCall();
}

}


/* matching device: 64-bit words let the zero stores move past the name copy. */
struct LightName { u64 w[4]; } __attribute__((aligned(16)));

extern "C" {
/* the virtual functions of the light classes and of their base */
extern u8 Scene_Ambient_vtable[], Scene_DirLight_vtable[], Scene_PointLight_vtable[], Scene_SpotLight_vtable[], Scene_Light_vtable[];
u128 simd_Vector_with(u128 vector, s32 index, f32 value) throw();         /* replaces one number of a vector */
}

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(u128 v) { return getX((u128)__builtin_mips5900_prot3w((Words)v)); }
static inline f32 getZ(u128 v) { return getX((u128)__builtin_mips5900_pcpyud((Pairs)v, (Pairs)(u128)0)); }

static inline u128 setX(u128 v, f32 x)
{
    Words lo;
    /* matching device: interleave the new word with the original low half. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(x), "r"(v));
    Pairs hi = __builtin_mips5900_pcpyud((Pairs)v, (Pairs)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pairs)__builtin_mips5900_prot3w(lo));
}

static inline u128 pair(f32 x, f32 y)
{
    u128 v;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    return v;
}

/* matching device: build the zero with a packed OR so it stays in a register. */
static inline u128 zeroBits() { return (u128)__builtin_mips5900_por((Pairs)(u128)0, (Pairs)(u128)0); }

static inline f32 zeroFloat()
{
    f32 f;
    /* matching device: an empty statement schedules the zero after the vector argument. */
    asm("" : "=f"(f) : "0"(0.0f));
    return f;
}

/* A vector whose numbers can be set one by one. */
struct VectorNumbers;
struct NumberOfVector {
    VectorNumbers *const p;
    const s32 i;
    NumberOfVector(VectorNumbers *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 v) const;
};
struct VectorNumbers {
    u128 q;
    NumberOfVector operator[](s32 i) { return NumberOfVector(this, i); }
};
inline void NumberOfVector::operator=(f32 v) const { p->q = simd_Vector_with(p->q, i, v); }

/* The lights as the scene copies them into its lists, one list for each kind. */
struct Light {
    void *vtable;
    LightName name;
    u128 color;
    bool isOff;
    s32 mask;
    Light() {}
    Light(const LightName &n) : name(n), color(0), isOff(false), mask(15) {}
    ~Light() { vtable = Scene_Light_vtable; }
};
struct AmbientLight : Light {
    AmbientLight(const LightName &n) : Light(n) { vtable = Scene_Ambient_vtable; }
};
struct DirectionalLight : Light {
    u128 direction;
    DirectionalLight(const LightName &n) : Light(n), direction(0) { vtable = Scene_DirLight_vtable; }
};
struct PointLight : Light {
    u128 position;
    PointLight(const LightName &n) : Light(n), position(0) { vtable = Scene_PointLight_vtable; }
};
struct SpotLight : Light {
    u128 position, direction;
    f32 inner, outer;
    /* matching device: the caller supplies the zero vector and the color is cleared last. */
    SpotLight(const LightName &n, u128 zero)
    {
        name = n;
        isOff = false;
        position = zero;
        outer = inner = 0;
        direction = zero;
        color = zero;
        mask = 15;
        vtable = Scene_SpotLight_vtable;
    }
};

/* A light in the scene and its virtual functions, as far as they are used here. */
struct SceneEntry;
struct SceneEntryMethods {
    void *unknown_00[4];
    void (*setDirection)(SceneEntry *self, u128 value);
    void *unknown_14;
    void (*setPosition)(SceneEntry *self, u128 value);
    void *unknown_1C;
    void (*setParameter)(SceneEntry *self, const char *name, u128 value);
};
struct SceneEntry {
    SceneEntryMethods *vtable;
    u8 unknown_04[0x2C];
    u128 color;
    bool isOff;
    s32 mask;
};

extern "C" {
SceneEntry *Scene_getLight(Scene *scene, s32 light) throw();             /* the light with a number */
SceneEntry *findSceneLight(Scene *scene, const LightTrack *track) throw() asm("Scene_findLight");
s32 Scene_addAmbient(Scene *scene, const Light &light) throw();            /* these four add a light */
s32 Scene_addDirLight(Scene *scene, const Light &light) throw();
s32 Scene_addPointLight(Scene *scene, const Light &light) throw();
s32 Scene_addSpotLight(Scene *scene, const Light &light) throw();
void Scene_buildLightTree(Scene *scene) throw();
s32 readMatrix(PoseTrack *track, MatrixRows *out, bool *jumped, f32 time) throw() asm("PoseTrack_getMatrix");
}

/* Each of these returns the number of the new light. */
static inline s32 addAmbient(Scene *scene, const LightName &n) { return Scene_addAmbient(scene, AmbientLight(n)); }
static inline s32 addDirectional(Scene *scene, const LightName &n) { return Scene_addDirLight(scene, DirectionalLight(n)); }
static inline s32 addPoint(Scene *scene, const LightName &n) { return Scene_addPointLight(scene, PointLight(n)); }
static inline s32 addSpot(Scene *scene, const LightName &n, u128 zero)
{
    return Scene_addSpotLight(scene, SpotLight(n, zero));
}

static inline const LightName &lightName(const LightTrack *track) { return (const LightName &)track->name; }

/* Makes the light of the scene in the first step; then gives it place, color and the other values of the time. */
extern "C" void LightTrack_update(LightTrack *self, f32 time)
{
    /* matching device: one variable for two values keeps the zero out of the block-local registers. */
    u128 work;
    Scene *scene = presentScene();
    if (!findSceneLight(scene, self)) {
        s32 number;
        switch (self->kind) {
        case LIGHT_AMBIENT:
            number = addAmbient(scene, lightName(self));
            Scene_getLight(scene, number)->mask = self->mask;
            break;
        case LIGHT_DIRECTIONAL:
            number = addDirectional(scene, lightName(self));
            Scene_getLight(scene, number)->mask = self->mask;
            break;
        case LIGHT_POINT:
            number = addPoint(scene, lightName(self));
            Scene_getLight(scene, number)->mask = self->mask;
            break;
        case LIGHT_SPOT:
            work = zeroBits();
            number = addSpot(scene, lightName(self), work);
            Scene_getLight(scene, number)->mask = self->mask;
            break;
        }
        Scene_buildLightTree(scene);
    }
    SceneEntry *light = findSceneLight(scene, self);
    if (!light)
        return;

    MatrixRows m;
    bool moved;
    Matrix_construct(&m);
    if (readMatrix(&self->place, &m, &moved, time)) {
        light->vtable->setPosition(light, m.position);
        light->vtable->setDirection(light, m.z);
    }
    ColorKey bytes;
    ColorTrack_getColor(&self->colors, &bytes, moved, time);
    VectorNumbers color;
    work = pair(bytes.channel[0], bytes.channel[1]);
    color.q = (u128)__builtin_mips5900_vmulf(
        15, (Floats)__builtin_mips5900_ppacw((Words)pair(bytes.channel[2], bytes.channel[3]), (Words)work),
        1.0f / 255.0f, vecUnit);
    if (self->kind)
        color[3] = zeroFloat();
    s32 state;
    if (IntTrack_getValue(&self->states, &state, time))
        light->isOff = state == 0;
    switch (self->kind) {
    case LIGHT_POINT: {
        Float4Key key;
        if (Float4Track_getValue(&self->parameters, &key, time)) {
            f32 intensity = getX(key.value);
            color.q = (u128)__builtin_mips5900_vmulf(15, (Floats)color.q, intensity * intensity, vecUnit);
            light->color = color.q;
        }
        break;
    }
    case LIGHT_SPOT: {
        Float4Key key;
        if (Float4Track_getValue(&self->parameters, &key, time)) {
            f32 intensity = getX(key.value);
            f32 outerAngle = getY(key.value);
            f32 difference = getZ(key.value);
            color.q = (u128)__builtin_mips5900_vmulf(15, (Floats)color.q, intensity * intensity, vecUnit);
            light->color = color.q;
            Floats zero = __builtin_mips5900_vsub(15, vecUnit, vecUnit, vecUnit);
            light->vtable->setDirection(light, (u128)__builtin_mips5900_vsub(15, zero, (Floats)m.z, zero));
            light->vtable->setParameter(light, "innerAngle", setX(0, outerAngle - difference));
            light->vtable->setParameter(light, "outerAngle", setX(0, outerAngle));
        }
        break;
    }
    default:
        light->color = color.q;
        break;
    }
}

/* ---- Copies onto keys and lights that exist ---- */

template <class T>
static inline T *copyElements(const T *first, const T *last, T *to)
{
    s32 count = last - first;
    while (count > 0) {
        *to = *first;
        ++first;
        ++to;
        --count;
    }
    return to;
}

extern "C" {

PoseKey *PoseKeys_copyAssign(const PoseKey *first, const PoseKey *last, PoseKey *to)
{
    return copyElements(first, last, to);
}

SavedLight *SavedLights_copyAssign(const SavedLight *first, const SavedLight *last, SavedLight *to, s32 unused)
{
    /* matching device: written out, the count is computed in another order than in copyElements. */
    s32 count = last - first;
    while (count > 0) {
        *to = *first;
        ++first;
        ++to;
        --count;
    }
    return to;
}

CamKey *CamKeys_copyAssign(const CamKey *first, const CamKey *last, CamKey *to, s32 unused)
{
    return copyElements(first, last, to);
}

/* The same from the last one to the first, for ranges that overlap. */
SavedLight *SavedLights_copyBackward(const SavedLight *first, const SavedLight *last, SavedLight *toEnd)
{
    s32 count = last - first;
    while (count > 0) {
        --last;
        --toEnd;
        *toEnd = *last;
        --count;
    }
    return toEnd;
}

}

/* ---- create_object ---- */

static inline u128 quad(Floats a) { return (u128)a; }
static inline u128 quad(Words a) { return (u128)a; }
static inline Floats floats(u128 a) { return (Floats)a; }

static inline u128 makeRow(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    u128 zw;
    /* matching device: pack the scalar pairs without float conversion. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: keep the high pair in an integer quadword. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return quad(__builtin_mips5900_ppacw((Words)zw, (Words)xy));
}

struct Row { u128 q; };
struct Placement {
    Row r[4];
    Placement() { Matrix_construct(this); }
};

extern "C" {
Floats *multiplyPlacements(Placement *, const Placement *, const Placement *) asm("Matrix_multiply");
Placement *placementOf(Placement *, u128) asm("Matrix_fromQuaternion");
s128 rowOf(f32, f32, f32, f32) asm("simd_Vector_make");
f32 xOf(u128) asm("simd_getX");
f32 yOf(u128) asm("simd_getY");
f32 zOf(u128) asm("simd_getZ");
s128 withScalar(s128, f32) asm("simd_withW");
Floats multiplyTurns(Floats, Floats) asm("simd_multiplyQuaternions");
}

static inline u128 aboutAxis(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    Floats v = __builtin_mips5900_vmulf(15, floats(axis), s, __builtin_mips5900_vpromotef(s));
    return withScalar(quad(v), fastCos(half));
}

static inline u128 fromAngles(u128 a)
{
    u128 qx = aboutAxis(rowOf(1.0f, 0.0f, 0.0f, 0.0f), xOf(a) * 0.5f);
    u128 qy = aboutAxis(rowOf(0.0f, 1.0f, 0.0f, 0.0f), yOf(a) * 0.5f);
    u128 qz = aboutAxis(rowOf(0.0f, 0.0f, 1.0f, 0.0f), zOf(a) * 0.5f);
    return quad(multiplyTurns(multiplyTurns(floats(qz), floats(qy)), floats(qx)));
}

static inline Placement fromQuaternion(u128 q)
{
    Placement tmp;
    return *placementOf(&tmp, q);
}

static inline Placement operator*(const Placement &a, const Placement &b)
{
    Placement r;
    multiplyPlacements(&r, &a, &b);
    return r;
}

struct ObjectName {
    u128 a, b;
    ObjectName() {}
    ObjectName(const ObjectName &n) : a(n.a), b(n.b) {}
};

/* The model again (SceneModel), with a name that is copied the way this function needs it. */
struct PlacedModel { ObjectName name; u8 unknown_20[0xDC]; void *animator; };
extern "C" {
ObjectName objectName(const char *) asm("Octaword_fromText");
u128 readVector(const char *) asm("demoScript_readVector");
PlacedModel *createModel(Scene *, const ObjectName &, Placement *, s32) asm("Scene_createModel");
void Scene_addTextureScroll(Scene *, const ObjectName &, const ObjectName &, const ObjectName &, s32, u128, u128);
ObjectName *demoName() asm("motStream_getName");
Placement *jointPlaces(void *) asm("Animator_getLocalMtxArray");
s32 findJoint(void *, const ObjectName &, s32) asm("Animator_lookUpNode");
void jointsChanged(void *) asm("Animator_onLocalMtxChanged");
}

static inline bool sameHalfOfObject(u128 x, u128 y)
{
    Words compare = __builtin_mips5900_pceqw((Words)x, (Words)y);
    s32 result;
    /* matching device: test all four packed lane comparisons. The v0 clobber keeps the result out of v0. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(compare) : "v0");
    return result;
}
static inline bool operator==(const ObjectName &x, const ObjectName &y)
{
    return sameHalfOfObject(x.a, y.a) && sameHalfOfObject(x.b, y.b);
}

/* matching device: reading the pointer through an accessor gives the retail load order. */
static inline void *animatorOf(PlacedModel *model) { return model->animator; }
static inline Placement yaw(f32 angle)
{
    Placement tmp;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeRow(c, 0, -s, 0);
    u128 y = rowOf(0, 1, 0, 0);
    u128 z = rowOf(s, 0, c, 0);
    tmp.r[3].q = rowOf(0, 0, 0, 1);
    tmp.r[0].q = x;
    tmp.r[1].q = y;
    tmp.r[2].q = z;
    return Placement(tmp);
}

static inline u128 setW(u128 v, f32 w)
{
    Words pair;
    /* matching device: insert the homogeneous coordinate into the upper half. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((Pairs)__builtin_mips5900_prot3w(pair), (Pairs)v);
}

/*
 * create_object(name, { POS = "x y z", SCL = "x y z", ROT = "x y z", NAME = "other name" }): puts a model into the scene. All
 * four are optional. The model demo_c_base02 also gets five moving textures (sea and ground of an earth), and its earth is
 * turned to another side in three of the demos.
 */
extern "C" s32 script_create_object(lua_State *state)
{
    Scene *scene = SceneManager_getFirst(getSceneManager());
    ObjectName key = objectName(lua_tostring(state, 1));
    ObjectName name = key;
    u128 scale = makeRow(1,1,1,0);
    u128 angles = 0, pos = 0;
    s32 top = lua_gettop(state);
    if (top >= 2) {
        lua_pushnil(state);
        while (lua_next(state, top)) {
            const char *field = lua_tostring(state, -2);
            if (!strcmp(field, "POS"))
                pos = readVector(lua_tostring(state, -1));
            else if (!strcmp(field, "SCL"))
                scale = readVector(lua_tostring(state, -1));
            else if (!strcmp(field, "ROT"))
                angles = readVector(lua_tostring(state, -1));
            else if (!strcmp(field, "NAME"))
                name = objectName(lua_tostring(state, -1));
            lua_settop(state, -2);
        }
    }
    Placement m = fromQuaternion(fromAngles(angles));
    Floats x = floats(m.r[0].q), y = floats(m.r[1].q), z = floats(m.r[2].q);
    m.r[0].q = quad(__builtin_mips5900_vmulbc(7, x, floats(scale), 1, x));
    m.r[1].q = quad(__builtin_mips5900_vmulbc(7, y, floats(scale), 2, y));
    m.r[2].q = quad(__builtin_mips5900_vmulbc(7, z, floats(scale), 4, z));
    m.r[3].q = setW(pos, 1.0f);
    PlacedModel *model = createModel(scene, key, &m, 0);
    model->name = name;
    if (key == objectName("demo_c_base02")) {
        f32 angle = 0;
        ObjectName first = objectName("sortOff__earth_sea__sk2000");
        ObjectName second = objectName("sortOff__earth_ground_sk2002");
        Scene_addTextureScroll(scene, key, key, first, 0, 0, makeRow(0.0006f,-0.00035f,0,0));
        Scene_addTextureScroll(scene, key, key, first, 1, 0, makeRow(-0.0004f,-0.00035f,0,0));
        Scene_addTextureScroll(scene, key, key, second, 0, 0, makeRow(-0.001f,-0.00015f,0,0));
        Scene_addTextureScroll(scene, key, key, second, 1, 0, makeRow(0.00082f,0.0001f,0,0));
        Scene_addTextureScroll(scene, key, key, second, 2, 0, makeRow(-0.00082f,0.0001f,0,0));
        ObjectName *demo = demoName();
        if (*demo == objectName("s006a_c"))
            angle = 0.6981315f;      /* 40 degrees */
        else if (*demo == objectName("s009a_c"))
            angle = 1.5707959f;      /* 90 degrees */
        else if (*demo == objectName("s0011a_c"))
            angle = 5.7595844f;      /* 330 degrees */
        void *animator = animatorOf(model);
        Placement *joints = jointPlaces(animator);
        s32 index = findJoint(animatorOf(model), objectName("earth"), 0);
        Placement &joint = *(Placement *)(index * sizeof(Placement) + (u32)joints);
        joint = joint * yaw(angle);
        jointsChanged(model->animator);
    }
    return 0;
}
