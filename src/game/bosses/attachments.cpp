/*
 * Effects, sounds and shakes of the camera that the bosses and their weapons start: they begin after a delay and stay at a
 * point of their owner. The header explains the classes.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/attachments.h"
#include "game/bosses/unit_matrix.h"
#include "game/bosses/puppet.h"
#include "mmi.h"

extern "C" {
extern f32 game_pictureTime;                  /* seconds per frame */
extern const void *boss_Attachment_vtable[], *boss_Effect_vtable[], *boss_Sound_vtable[], *boss_CameraShake_vtable[];
extern u8 boss_attachmentsClosing;      /* the list is being deleted: effects and sounds end with their attachments */
extern s32 boss_Sound_shared;           /* number of the sound that has the shared place */
extern const char D_006B9F98[];         /* "", the name of an effect or sound without one */
extern void (*malloc_alloc_oomHandler)(void);

void *malloc(u32 size);
void free(void *);             /* free */
void *memset(void *, s32, u32);
char *strcpy(char *, const char *);
void *_Znwj(u32);
void _ZdlPv(void *);
void std_throw_bad_alloc(void);               /* throws std::bad_alloc */
simd::Octaword Octaword_fromText(const char *text) throw();

/* the running effects: whether a handle is valid, its data, ending it, starting one */
s32 EffectHandle_isAlive(EffectHandle *handle);
struct RunningEffect *EffectHandle_following(EffectHandle *handle) throw();
void EffectHandle_remove(EffectHandle *handle);
void EffectHandle_stop(EffectHandle *handle, s32 mode);
void *effects_playAlong(EffectHandle *out, const simd::Octaword &name, u128 position, u128 scale, u128 direction);

/* the running sounds: whether one plays, stopping, starting (with and without a position), moving */
s32 SHandle_isAlive(s32 id);
/* matching device: the second argument is s32; the definition uses u8. */
void sound_stop(s32 id, s32 mode);
s32 sound_playAt(const simd::Octaword *name, u128 position, s32, s32, s32, s32, s32, f32 volume);
s32 sound_play(const simd::Octaword *name);
void sound_setPosition(s32 id, u128 position, s32, s32, f32 volume);

void cameras_shake(f32 height, f32 swings, f32 seconds, f32); /* shakes the picture */

s32 Animator_lookUpNode(void *animator, const simd::Octaword &node, s32); /* number of a node of the skeleton */
WorldMatrix *Animator_getModelMtxArray(void *animator);                 /* the matrices of all nodes, relative to the model */
WorldMatrix boss_getBoneMatrixByName(SceneryModel *model, const char *node);
WorldMatrix boss_getPointMatrix(SceneryModel *model, const char *node);
u128 boss_getTranslation(WorldMatrix matrix);                     /* its position */

void *malloc_alloc_oom_malloc(u32 size);
void boss_AttachmentList_construct(boss_AttachmentList *self, void *allocator);
boss_AttachmentNode *boss_AttachmentList_createNode(boss_AttachmentList *self, boss_Attachment *const &value);
void boss_AttachmentList_destruct(boss_AttachmentList *self);
void boss_AttachmentList_clear(boss_AttachmentList *self);

/* matching device: second names of boss_Effect_onStop and boss_Sound_onStop, declared as functions that throw nothing. */
void stopEffect(boss_Effect *self) throw() asm("boss_Effect_onStop");
void stopSound(boss_Sound *self) throw() asm("boss_Sound_onStop");

void boss_Attachment_update(boss_Attachment *self);
void boss_Attachment_preDraw(boss_Attachment *self);
void boss_Sound_staticInit(s32 construct, s32 priority);

/* ---- the list ---- */

void boss_Attachments_construct_base(boss_Attachments *)
{
    char allocator[16];
    boss_attachmentsClosing = 0;
    boss_AttachmentList *list = (boss_AttachmentList *)_Znwj(sizeof(boss_AttachmentList));
    boss_AttachmentNode *head = (boss_AttachmentNode *)malloc(sizeof(boss_AttachmentNode));
    if (head == 0)
        head = (boss_AttachmentNode *)malloc_alloc_oom_malloc(sizeof(boss_AttachmentNode));
    list->head = head;
    boss_attachments = list;
    head->next = head;
    head->previous = head;
}

void boss_Attachments_construct(boss_Attachments *)
{
    char allocator[16];
    boss_attachmentsClosing = 0;
    boss_AttachmentList *list = (boss_AttachmentList *)_Znwj(sizeof(boss_AttachmentList));
    boss_AttachmentList_construct(list, allocator);
    boss_attachments = list;
}

static inline void deleteList()
{
    boss_AttachmentList *list = boss_attachments;
    boss_attachmentsClosing = 1;
    if (list) {
        boss_AttachmentList_destruct(list);
        _ZdlPv(list);
    }
    boss_attachments = 0;
}

void boss_Attachments_destruct_base(boss_Attachments *)
{
    deleteList();
}

void boss_Attachments_destruct(boss_Attachments *)
{
    deleteList();
}

void boss_Attachments_update(boss_Attachments *)
{
    for (boss_AttachmentIterator it = boss_attachments->begin(); it != boss_attachments->end(); it++)
        boss_Attachment_update(*it);
}

void boss_Attachments_preDraw(boss_Attachments *)
{
    for (boss_AttachmentIterator it = boss_attachments->begin(); it != boss_attachments->end(); it++)
        boss_Attachment_preDraw(*it);
}

/* ---- boss_Attachment ---- */

void boss_Attachment_construct_base(boss_Attachment *self)
{
    *(const void ***)self = boss_Attachment_vtable;
    self->delay = 0.0f;
    self->place = PLACE_WORLD;
    self->usesOffset = false;
    self->offset = 0;
    self->owner = 0;
    self->runsWithoutOwner = false;
    self->stopsWithIt = false;
    memset(self->node, 0, sizeof(self->node));
    self->ownerState = -1;
    boss_attachments->insert(boss_attachments->end(), self);
}

static inline boss_AttachmentIterator append(boss_AttachmentList *list, boss_AttachmentIterator place,
                                             boss_Attachment *const &value)
{
    boss_AttachmentNode *node = boss_AttachmentList_createNode(list, value);
    node->next = place.link;
    node->previous = place.link->previous;
    place.link->previous->next = node;
    place.link->previous = node;
    return node;
}

void boss_Attachment_construct(boss_Attachment *self)
{
    self->delay = 0.0f;
    *(const void ***)self = boss_Attachment_vtable;
    self->place = PLACE_WORLD;
    self->usesOffset = false;
    self->offset = 0;
    self->owner = 0;
    self->runsWithoutOwner = false;
    self->stopsWithIt = false;
    memset(self->node, 0, sizeof(self->node));
    self->ownerState = -1;
    boss_Attachment *value = self;
    append(boss_attachments, boss_attachments->end(), value);
}

static inline void destroyAttachment(boss_Attachment *self)
{
    *(const void ***)self = boss_Attachment_vtable;
    _ZdlPv((void *)self->offset);
    self->offset = 0;
    if (boss_attachments) {
        boss_Attachment *value = self;
        boss_attachments->remove(value);
    }
}

void boss_Attachment_destruct_base(boss_Attachment *self)
{
    destroyAttachment(self);
}

void boss_Attachment_destruct(boss_Attachment *self)
{
    destroyAttachment(self);
}

void boss_Attachment_delete(boss_Attachment *self)
{
    destroyAttachment(self);
    _ZdlPv(self);
}

void boss_Attachment_setPlace(boss_Attachment *self, s32 place)
{
    self->place = place;
}

void boss_Attachment_update(boss_Attachment *self)
{
    if (self->owner || self->runsWithoutOwner)
        boss_Attachment_countDown(self, self->owner);
}

void boss_Attachment_preDraw(boss_Attachment *self)
{
    if (self->owner || self->runsWithoutOwner)
        boss_Attachment_callPreDraw(self, self->owner);
}
}

/* The animator, which holds the skeleton, stands at 0xFC of every model with a skeleton. */
static inline void *animatorOf(SceneryModel *model) { return *(void **)((u8 *)model + 0xFC); }

/* matching device: always_inline spares a second copy of the matrix. */
static inline __attribute__((always_inline)) WorldMatrix identityMatrix()
{
    WorldMatrix m;
    Matrix_construct(&m);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    /* matching device: the rows are held as quadwords, which orders the row stores as in the game. */
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud((VuDoublewords)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VuWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VuWords)x);
    m.row[3].q = w;
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    return WorldMatrix(m);
}

/* The matrix of an object that stands at position without a turn. */
static inline WorldMatrix positionMatrix(VuFloats position)
{
    WorldMatrix m;
    Matrix_construct(&m);
    VuFloats w;
    w = __builtin_mips5900_vmove(7, position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    u128 one = (u128)__builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud((VuDoublewords)one, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VuWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VuWords)x);
    m.row[3].q = (u128)w;
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    return WorldMatrix(m);
}

extern "C" {

/* Where the attachment is. A node that the model does not have, or a missing model, leaves the matrix unset. */
WorldMatrix boss_Attachment_getMatrix(boss_Attachment *self)
{
    WorldMatrix matrix;
    Matrix_construct(&matrix);
    switch (self->place) {
    case PLACE_WORLD:
        matrix = identityMatrix();
        break;
    case PLACE_POSITION:
        matrix = positionMatrix(self->owner->position);
        break;
    case PLACE_OWNER:
    case PLACE_OWNER_3:
    case PLACE_OWNER_4:
        matrix = self->owner->getWorldMatrix();
        break;
    case PLACE_SCENERY_JOINT: {
        matrix = self->owner->getWorldMatrix();
        void *animator = animatorOf(self->owner->scenery);
        simd::Octaword node = Octaword_fromText(self->node);
        s32 index = Animator_lookUpNode(animator, node, 0);
        matrix = multiplyMatrices(matrix, Animator_getModelMtxArray(animator)[index]);
        break;
    }
    case PLACE_MODEL_MARK:
        if (self->owner->model)
            matrix = boss_getBoneMatrixByName(boss_Puppet_getModel(puppetOf(self->owner)), self->node);
        break;
    case PLACE_SCENERY_NODE:
        matrix = boss_getPointMatrix(self->owner->scenery, self->node);
        break;
    case PLACE_MODEL_NODE:
        if (self->owner->model)
            matrix = boss_getPointMatrix(boss_Puppet_getModel(puppetOf(self->owner)), self->node);
        break;
    }
    return matrix;
}

static inline bool isPaused(const boss_bossBase *object) { return 0.0f < object->pause; }

/* Counts the delay down. At its end, and in every frame without a delay, the update of the class follows. */
void boss_Attachment_countDown(boss_Attachment *self, boss_bossBase *owner)
{
    if (0.0f < self->delay) {
        if (owner) {
            if (self->ownerState == -1) {
                self->ownerState = owner->bossState;
            } else if (self->ownerState != owner->bossState) {
                self->delay = 0.0f;
                return;
            }
            if (isPaused(owner))
                return;
        }
        self->delay -= game_pictureTime;
        if (!(self->delay <= 0.0f))
            return;
        self->onStart();
        self->delay = 0.0f;
    }
    self->onUpdate(owner);
}

void boss_Attachment_callPreDraw(boss_Attachment *self, boss_bossBase *owner)
{
    self->onPreDraw(owner);
}

void boss_Attachment_start(boss_Attachment *self)
{
    self->delay = 0.0f;
    self->onStart();
}

void boss_Attachment_startAfterFrames(boss_Attachment *self, s32 frames)
{
    boss_Attachment_startAfter(self, game_pictureTime * (f32)frames);
}

void boss_Attachment_startAfter(boss_Attachment *self, f32 seconds)
{
    if (seconds == 0.0f) {
        boss_Attachment_start(self);
        return;
    }
    self->delay = seconds;
    self->ownerState = -1;
}

void boss_Attachment_stop(boss_Attachment *self)
{
    self->delay = 0.0f;
    self->onStop();
}

/* ---- boss_Effect ---- */

/* The data of a running effect. */
struct RunningEffect {
    s32 state;              /* 0x00: 0 when nobody moves it any more, 2 while its owner does */
    s32 unknown_04;         /* 0x04: 1 while its owner moves it */
    u128 *position;         /* 0x08: read in every frame, if they are not 0 */
    u128 *direction;        /* 0x0C */
    u128 *scale;            /* 0x10 */
    WorldMatrix *matrix;    /* 0x14 */
};

}

/* The running effect ends too if stopsWithIt is set or the whole fight is over; else it goes on alone. */
inline boss_Effect::~boss_Effect()
{
    if (stopsWithIt || boss_attachmentsClosing)
        stopEffect(this);
    else
        EffectHandle_following(&handle)->state = 0;
}

extern "C" {

void boss_Effect_destruct_base(boss_Effect *self)
{
    self->boss_Effect::~boss_Effect();
}

void boss_Effect_destruct(boss_Effect *self)
{
    self->boss_Effect::~boss_Effect();
}

void boss_Effect_delete(boss_Effect *self)
{
    self->boss_Effect::~boss_Effect();
    _ZdlPv(self);
}

void boss_Attachment_setStopsWithIt(boss_Attachment *self, s32 stopsWithIt)
{
    (u8 &)self->stopsWithIt = stopsWithIt;
}

/* Starts the effect and links the values that the flags name. An effect that still runs from the last start goes on alone. */
void boss_Effect_onStart(boss_Effect *self)
{
    EffectHandle handle;
    u128 *position = &self->position;
    u128 *direction = &self->direction;
    RunningEffect *before = EffectHandle_following(&self->handle);
    simd::Octaword name = self->name;
    u128 start;
    /* matching device: loads the position before the name is stored, and lets go of the last effect after that. */
    asm("lq %0,%1" : "=r"(start) : "m"(*position));
    asm("" : "+r"(before) : "m"(name));
    before->state = 0;
    effects_playAlong(&handle, name, start, self->scale, *direction);
    self->handle = handle;
    RunningEffect *effect = EffectHandle_following(&self->handle);
    if ((self->flags & EFFECT_DIRECTION) || (self->flags & EFFECT_OWN_DIRECTION))
        effect->direction = direction;
    if ((self->flags & EFFECT_POSITION) || (self->flags & EFFECT_OWN_POSITION))
        effect->position = position;
    if ((self->flags & EFFECT_SCALE) || (self->flags & EFFECT_OWN_SCALE))
        effect->scale = &self->scale;
    if ((self->flags & EFFECT_MATRIX) || (self->flags & EFFECT_OWN_MATRIX))
        effect->matrix = &self->matrix;
}

/* Lets the running effect come to its end (mode 1 of RunningEffect_stop: probably within one more second). */
void boss_Effect_onStop(boss_Effect *self)
{
    EffectHandle *handle = &self->handle;
    if (EffectHandle_isAlive(handle))
        EffectHandle_stop(handle, 1);
}

/* Removes the running effect at once, with all that is visible of it (RunningEffects_remove frees it). For objects that vanish. */
void boss_Effect_kill(boss_Effect *self)
{
    EffectHandle *handle = &self->handle;
    if (EffectHandle_isAlive(handle))
        EffectHandle_remove(handle);
}

void boss_Effect_setPosition(boss_Effect *self, u128 position)
{
    self->position = position;
}

u128 boss_Effect_getPosition(boss_Effect *self)
{
    return self->position;
}

void boss_Effect_setScale(boss_Effect *self, u128 scale)
{
    self->scale = scale;
}

void boss_Effect_setUniformScale(boss_Effect *self, f32 scale)
{
    self->scale = vector3(scale, scale, scale);
}

u128 boss_Effect_getScale(boss_Effect *self)
{
    return self->scale;
}

void boss_Effect_setDirection(boss_Effect *self, u128 direction)
{
    self->direction = direction;
}

u128 boss_Effect_getDirection(boss_Effect *self)
{
    return self->direction;
}

void boss_Effect_setMatrix(boss_Effect *self, WorldMatrix matrix)
{
    self->matrix = matrix;
}

void boss_Effect_setName(boss_Effect *self, const char *name)
{
    self->name = Octaword_fromText(name);
}

void boss_Effect_init(boss_Effect *self, boss_bossBase *owner, const char *name, s32 place, s32 flags)
{
    self->owner = owner;
    self->name = Octaword_fromText(name);
    boss_Attachment_setPlace(self, place);
    boss_Effect_setFlags(self, flags);
}

void boss_Attachment_setNode(boss_Attachment *self, const char *node)
{
    strcpy(self->node, node);
}

void boss_Effect_onUpdate(boss_Effect *, boss_bossBase *)
{
}

/* Moves the values that follow the point of the owner; the running effect reads them. */
void boss_Effect_onPreDraw(boss_Effect *self, boss_bossBase *)
{
    WorldMatrix matrix = boss_Attachment_getMatrix(self);
    if (self->usesOffset && self->offset)
        matrix = multiplyMatrices(matrix, *self->offset);
    if (self->flags & EFFECT_POSITION)
        self->position = boss_getTranslation(matrix);
    if (self->flags & EFFECT_DIRECTION) {
        VuFloats forward = (VuFloats)vector(0.0f, 1.0f, 0.0f, 0.0f);
        VuFloats sum = __builtin_mips5900_vmulbc(15, (VuFloats)matrix.row[0].q, forward, 1, forward);
        sum = __builtin_mips5900_vmaddbc(15, sum, (VuFloats)matrix.row[1].q, forward, 2, forward);
        sum = __builtin_mips5900_vmaddbc(15, sum, (VuFloats)matrix.row[2].q, forward, 4, forward);
        self->direction = (u128)__builtin_mips5900_vmaddbc(15, sum, (VuFloats)matrix.row[3].q, forward, 8, forward);
    }
    if (self->flags & EFFECT_MATRIX)
        self->matrix = matrix;
    EffectHandle *handle = &self->handle;
    if (EffectHandle_isAlive(handle)) {
        RunningEffect *effect = EffectHandle_following(handle);
        effect->state = 2;
        effect->unknown_04 = 1;
    }
}

static inline void constructEffect(boss_Effect *self)
{
    boss_Attachment_construct_base(self);
    f32 one = 1.0f;
    f32 zero = 0.0f;
    /* matching device: keeps the address of the table in t6 while the three vectors are packed. */
    register const void **table asm("t6") = boss_Effect_vtable;
    *(const void ***)self = table;
    self->direction = vector(zero, one, zero, one);
    self->scale = vector(one, one, one, one);
    self->position = vector(zero, zero, zero, one);
    Matrix_construct(&self->matrix);
    self->handle.number = -1;
    self->handle.generation = -1;
    self->name = Octaword_fromText(D_006B9F98);
    UnitMatrix unit = unitMatrix();
    self->matrix.row[0].q = (u128)unit.x;
    self->matrix.row[1].q = (u128)unit.y;
    self->matrix.row[2].q = (u128)unit.z;
    self->matrix.row[3].q = (u128)unit.w;
    self->flags = 0;
}

void boss_Effect_construct_base(boss_Effect *self)
{
    constructEffect(self);
}

void boss_Effect_construct(boss_Effect *self)
{
    constructEffect(self);
}

void boss_Effect_setFlags(boss_Effect *self, s32 flags)
{
    self->flags = flags;
}
}

/* ---- boss_Sound ---- */

boss_Sound::boss_Sound()
{
    id = 0;
    name = Octaword_fromText(D_006B9F98);
    position = 0;
    unknown_74 = 1.0f;
    started = false;
    atOwner = true;
    shared = false;
    replaces = false;
    loops = false;
}

inline boss_Sound::~boss_Sound()
{
    if (stopsWithIt || boss_attachmentsClosing)
        stopSound(this);
}

extern "C" {

void boss_Sound_destruct_base(boss_Sound *self)
{
    self->boss_Sound::~boss_Sound();
}

void boss_Sound_destruct(boss_Sound *self)
{
    self->boss_Sound::~boss_Sound();
}

void boss_Sound_delete(boss_Sound *self)
{
    self->boss_Sound::~boss_Sound();
    _ZdlPv(self);
}

void boss_Sound_stopShared(void)
{
    sound_stop(boss_Sound_shared, 1);
}

void boss_Sound_init(boss_Sound *self, boss_bossBase *owner, const char *name, bool shared)
{
    self->owner = owner;
    simd::Octaword text = Octaword_fromText(name);
    self->shared = shared;
    self->name = text;
    self->replaces = false;
}

void boss_Sound_setPosition(boss_Sound *self, u128 position)
{
    self->position = position;
}

u128 boss_Sound_getPosition(boss_Sound *self)
{
    return self->position;
}

/* Two functions for a number that nothing reads, probably meant as the volume. Nothing calls them. */
void boss_Sound_setUnusedNumber(boss_Sound *self, f32 value)
{
    self->unknown_74 = value;
}

/* Gives back the number that is 1.0 from the start, probably meant as the volume; nothing calls it, and playing the
 * sound ignores it. */
f32 boss_Sound_getUnusedNumber(boss_Sound *self)
{
    return self->unknown_74;
}

static inline bool hasName(const boss_Sound *self, const simd::Octaword &name)
{
    u128 low = self->name.lo;
    /* matching device: loads this half before the one of the other name. */
    asm("" : "+r"(low));
    return EQ128(low, name.lo) && EQ128(self->name.hi, name.hi);
}

/* Plays the sound, unless it has no name, was started in this frame, still loops, or another one has the shared place. */
void boss_Sound_onStart(boss_Sound *self)
{
    simd::Octaword none = Octaword_fromText(D_006B9F98);
    if (hasName(self, none))
        return;
    if (self->started == true)
        return;
    if (self->stopsWithIt && !self->loops)
        self->onStop();
    if (self->loops && (u8)SHandle_isAlive(self->id))
        return;
    if (self->shared && (u8)SHandle_isAlive(boss_Sound_shared) != 0) {
        if (!self->replaces)
            return;
        sound_stop(boss_Sound_shared, 1);
    }
    if (self->atOwner)
        self->id = sound_playAt(&self->name, *(u128 *)&self->owner->position, 0x40, 0x40, 0, 0, 0, 1.0f);
    else
        self->id = sound_play(&self->name);
    self->started = true;
    if (self->shared)
        boss_Sound_shared = self->id;
}

void boss_Sound_onStop(boss_Sound *self)
{
    if (self->started != 1 && (SHandle_isAlive(self->id) & 0xFF))
        sound_stop(self->id, 1);
}

void boss_Sound_onUpdate(boss_Sound *self, boss_bossBase *)
{
    self->started = false;
}

void boss_Sound_onPreDraw(boss_Sound *self, boss_bossBase *)
{
    if (!(SHandle_isAlive(self->id) & 0xFF))
        return;
    boss_bossBase *owner = self->owner;
    if (owner == 0)
        return;
    if (!self->loops)
        return;
    sound_setPosition(self->id, *(u128 *)&owner->position, 0x40, 0x40, 1.0f);
}

/* ---- boss_CameraShake ---- */

void boss_CameraShake_onStart(boss_CameraShake *self)
{
    cameras_shake(self->height, self->swings, self->seconds, self->unknown_48);
}

/* The start of the program: no sound has the shared place. The compiler makes such a pair for each file with objects. */
void boss_Sound_staticInit(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0)
        boss_Sound_shared = 0;
}

void boss_Sound_globalInit(void)
{
    boss_Sound_staticInit(1, 0xFFFF);
}

/* ---- inline functions: the memory of the C++ library (GCC 3.2), the list, empty virtual functions ---- */

/* Memory is used up: calls the handler until there is some, or throws std::bad_alloc without one. */
void *malloc_alloc_oom_malloc(u32 size)
{
    void *memory;
    do {
        void (*handler)(void) = malloc_alloc_oomHandler;
        if (handler == 0)
            std_throw_bad_alloc();
        handler();
        memory = malloc(size);
    } while (!memory);
    return memory;
}
}

void boss_AttachmentList::remove(boss_Attachment *const &value)
{
    boss_AttachmentIterator it = begin();
    boss_AttachmentIterator last = end();
    while (it != last) {
        boss_AttachmentIterator next = it;
        ++next;
        if (*it == value)
            erase(it);
        it = next;
    }
}

extern "C" {

void boss_CameraShake_destruct(boss_CameraShake *self)
{
    self->boss_CameraShake::~boss_CameraShake();
}

void boss_CameraShake_delete(boss_CameraShake *self)
{
    self->boss_CameraShake::~boss_CameraShake();
    _ZdlPv(self);
}

void boss_Attachment_onStop(boss_Attachment *)
{
}

void boss_CameraShake_onStop(boss_CameraShake *)
{
}

void boss_CameraShake_onUpdate(boss_CameraShake *, boss_bossBase *)
{
}

void boss_CameraShake_onPreDraw(boss_CameraShake *, boss_bossBase *)
{
}

void boss_AttachmentList_construct(boss_AttachmentList *self, void *)
{
    boss_AttachmentNode *head = (boss_AttachmentNode *)malloc(sizeof(boss_AttachmentNode));
    if (head == 0)
        head = (boss_AttachmentNode *)malloc_alloc_oom_malloc(sizeof(boss_AttachmentNode));
    self->head = head;
    head->next = head;
    head->previous = head;
}

void *malloc_alloc_allocate(u32 size)
{
    void *memory = malloc(size);
    if (0 == memory)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}

void boss_AttachmentList_destruct(boss_AttachmentList *self)
{
    boss_AttachmentList_clear(self);
    free(self->head);
}

void boss_AttachmentList_freeNode(boss_AttachmentLink *node, s32 count)
{
    if (count)
        free(node);
}

boss_AttachmentNode *boss_AttachmentList_createNode(boss_AttachmentList *, boss_Attachment *const &value)
{
    boss_AttachmentNode *node = (boss_AttachmentNode *)malloc(sizeof(boss_AttachmentNode));
    if (node == 0)
        node = (boss_AttachmentNode *)malloc_alloc_oom_malloc(sizeof(boss_AttachmentNode));
    new (&node->value) boss_AttachmentPointer(value);
    return node;
}

void boss_AttachmentList_clear(boss_AttachmentList *self)
{
    boss_AttachmentLink *link = self->head->next;
    while (link != self->head) {
        boss_AttachmentLink *node = link;
        link = link->next;
        boss_AttachmentList_freeNode(node, 1);
    }
    boss_AttachmentLink *head = self->head;
    head->next = head;
    head->previous = head;
}

}
