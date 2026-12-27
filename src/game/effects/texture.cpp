/*
 * The textures of the effects, each loaded once and shared by all emitters that name it, and a few functions of the device that
 * draws the effects (EffectGraphics). Emitters get their texture here when their description is loaded and give it back when the
 * description is deleted.
 *
 * Three functions stand in the folder texture: shiftDepth, readDivision and loadFile.
 */
#include "game/effects/emitter.h"
#include "name_compare.h"

typedef List<EffectTexture *> EffectTextureList;

/* Functions of the list that the compiler had kept as functions of their own; they stand at the end of this file. */
extern "C" {
void EffectTextureList_clear(EffectTextureList *self);
void EffectTextureList_freeNode(EffectTextureList::Node *node, u32 count) throw();
void *malloc_alloc_allocate(u32 size);  /* MallocMemory::allocate */
void effectTextures_walk();
}

struct EffectTextureNodes : EffectTextureList::Nodes {
    static void release(EffectTextureList *, EffectTextureList::Node *old) { EffectTextureList_freeNode(old, 1); }
};

/* The names of the blend types, in their order (BlendType). */
extern "C" const char *const blendType_names[];

/* The matrices are set when drawing begins. */
EffectGraphics::EffectGraphics() : drawn(0)
{
}

EffectGraphics::~EffectGraphics()
{
}

/* Called by effects_start. */
extern "C" s32 EffectGraphics_start(EffectGraphics *self)
{
    s32 result;
    if (effectTextures_clear() & EFFECT_FAILED)
        result = EFFECT_FAILED;
    else
        result = self->start();
    return result;
}

/* Called by effects_stop. */
extern "C" s32 EffectGraphics_stop(EffectGraphics *self)
{
    s32 result;
    if (effectTextures_deleteAll() & EFFECT_FAILED)
        result = EFFECT_FAILED;
    else
        result = self->stop();
    return result;
}

/* Called before the effects of a layer are drawn (RunningEffects_draw). */
extern "C" void EffectGraphics_begin(EffectGraphics *self, s32 layer)
{
    self->drawn = 0;
    self->begin(layer);
}

/* Nothing calls it. */
extern "C" const char *blendType_name(s32 type)
{
    return blendType_names[type];
}

/* Forgets the textures without deleting them. */
extern "C" s32 effectTextures_clear()
{
    EffectTextureList_clear(&effectTextures);
    return 0;
}

/* Deletes all textures, no matter who still uses them. */
extern "C" s32 effectTextures_deleteAll()
{
    effectTextures_walk();
    for (EffectTextureList::iterator it = effectTextures.begin(); it != effectTextures.end(); it++)
        delete *it;
    EffectTextureList_clear(&effectTextures);
    return 0;
}

extern "C" s32 effectTextures_add(EffectTexture *texture)
{
    effectTextures.insertFrom<EffectTextureList::Nodes>(effectTextures.end(), texture);
    return 0;
}

static inline s32 hasName(const EffectTexture *texture, const simd::Octaword &name)
{
    return sameName(texture->name.lo, name.lo) && sameName(texture->name.hi, name.hi);
}

/* Called for each emitter that is loaded or copied. */
extern "C" EffectTexture *effectTextures_get(const simd::Octaword *name)
{
    EffectTexture *result = 0;
    for (EffectTextureList::iterator it = effectTextures.begin(); it != effectTextures.end(); it++) {
        EffectTexture *texture = *it;
        if (hasName(texture, *name)) {
            result = texture;
            break;
        }
    }
    if (!result) {
        result = effects_graphics->makeTexture(name);
        if (result) {
            if (EffectTexture_loadFile(result, (const char *)name) & EFFECT_FAILED) {
                delete result;
                result = 0;
            } else {
                effectTextures_add(result);
            }
        }
    }
    if (result)
        ++result->users;
    return result;
}

/* Called for each emitter that is deleted. */
extern "C" s32 effectTextures_release(EffectTexture *texture)
{
    for (EffectTextureList::iterator it = effectTextures.begin(); it != effectTextures.end(); it++) {
        EffectTexture *found = *it;
        if (found == texture) {
            if (--found->users <= 0) {
                delete found;
                effectTextures.eraseWith<EffectTextureNodes>(it);
            }
            return 0;
        }
    }
    return EFFECT_FAILED;
}

/* Nothing calls it. */
extern "C" EffectTexture *effectTextures_find(const simd::Octaword *name)
{
    for (EffectTextureList::iterator it = effectTextures.begin(); it != effectTextures.end(); it++) {
        EffectTexture *texture = *it;
        if (hasName(texture, *name))
            return texture;
    }
    return 0;
}

/* Goes through the list and does nothing: probably it once told the developers which textures were still in use. */
extern "C" void effectTextures_walk()
{
    for (EffectTextureList::iterator it = effectTextures.begin(); it != effectTextures.end(); it++) {
    }
}

/* matching device: the node is an argument by reference, which keeps the last call from becoming a jump. */
static inline void freeNode(EffectTextureList::Node *const &node) { EffectTextureList_freeNode(node, 1); }

/* Makes the empty list when the program starts, and frees it at its end. */
extern "C" void effectTextures_initStatics(s32 construct, s32 priority)
{
    /* matching device: both conditions in one test, as the compiler makes them for its own functions of this kind. */
    /* matching device: the first test is calculated before the argument moves to another register. */
    register s32 incoming asm("a0") = construct;
    s32 notConstruct = incoming ^ 1;
    asm("" : "+r"(incoming) : "r"(notConstruct));
    construct = incoming;
    s32 otherPriority = priority ^ 0xFFFF;
    ListAllocator allocator;
    if ((otherPriority | notConstruct) == 0) {
        EffectTextureList::Node *node = (EffectTextureList::Node *)malloc_alloc_allocate(sizeof(EffectTextureList::Node));
        effectTextures.node = node;
        node->next = node;
        effectTextures.node->previous = effectTextures.node;
    }
    if ((otherPriority | construct) == 0) {
        EffectTextureList_clear(&effectTextures);
        freeNode(effectTextures.node);
    }
}

extern "C" void effectTextures_constructStatics()
{
    effectTextures_initStatics(1, 0xFFFF);
}

extern "C" void effectTextures_destructStatics()
{
    effectTextures_initStatics(0, 0xFFFF);
}

/* ---- Functions of the list ---- */

/* Frees all nodes; the textures stay. */
extern "C" void EffectTextureList_clear(EffectTextureList *self)
{
    ListLinks *current = self->node->next;
    while (current != self->node) {
        ListLinks *old = current;
        current = current->next;
        free(old);
    }
    self->node->next = self->node;
    self->node->previous = self->node;
}

extern "C" void EffectTextureList_freeNode(EffectTextureList::Node *node, u32 count) throw()
{
    if (count != 0)
        free(node);
}
