/*
 * The sources of particles: the settings that all three kinds of emitters share, the description (Emitter) and the emitter at
 * work (RunningEmitter). An emitter at work belongs to a playing effect (running_effect.cpp), which calls
 *
 *   step   in each field: moves the emitter on, makes the particles that are due, moves all particles
 *   draw   for each picture: draws the particles
 *
 * until step answers that nothing is left. emitter.h explains how the parts belong together. What single particles do is written
 * in placer.cpp and in the files of the three kinds.
 */
#include "game/effects/courses.h"

extern "C" {
s32 BaseParticle_update(Particle *particle, const Emitter *element, f32 seconds);  /* moves a particle; 2: its life is over */
void BaseParticle_draw(Particle *particle, const ParticleView *view, f32 time); /* draws a particle */
s32 ParameterText_nextWord(const char *text, char *out, const char *ends);   /* copies the first word; returns its length */

f32 fastSin(f32 angle);                 /* radians */
f32 fastCos(f32 angle);
}

/* Functions of this file that nobody else calls. */
extern "C" {
void ParticleList_makeEmpty(ParticleList *self, const ListAllocator &allocator);
void ParticleList_destruct(ParticleList *self);
void ParticleList_update(ParticleList *self, const Emitter *element, f32 seconds);
void ParticleList_clear(ParticleList *self);
void ParticleList_freeNode(ListLinks *node, u32 count);
ParticleBirth *RunningEmitter_prepareBirth(RunningEmitter *self, bool sameMoment);
extern const void *RunningEmitter_vtable[];
ParticleList::iterator ParticleList_erase(ParticleList *self, ParticleList::iterator position);
}

/* matching device: for List::insertFrom: calls the function that gets the memory of a node. */
struct CalledNodes {
    template <class T> static ListNode<T> *make(List<T> *, const T &value)
    {
        ListNode<T> *added = (ListNode<T> *)malloc_alloc_allocate(sizeof(ListNode<T>));
        constructValue(&added->value, value);
        return added;
    }
};

/* ---- The settings of an emitter ---- */

/* A setting that is a name: up to 31 letters. */
struct NameParameter : Parameter {
    simd::Octaword *value;      /* 0x38 */

    NameParameter(const simd::Octaword &text, simd::Octaword *target)
    {
        value = target;
        name = text;
    }
    virtual ~NameParameter() {}
    virtual void *as(const simd::Octaword &kind);
    virtual s32 columns() { return 1; }
    virtual s32 rows() { return 1; }
    virtual Parameter *at(s32, s32) { return this; }
    virtual s32 read(ParameterText *text);
};

/* matching device: writes to the two values through pointers. */
static inline void clear(u8 *value) { *value = 0; }

/*
 * Registers all settings with their ranges and defaults.
 * matching device, in all constructors of settings: the calls are one expression with commas, so that each name keeps a place of
 * its own on the stack until the end.
 */
EmitterSettings::EmitterSettings() : textureName(Octaword_fromText("")), texture(0)
{
    clear(&textureColumns);
    clear(&textureRows);
    f32 field = effects_secondsPerField;
    f32 standardLife;

    TransformSettings_register(&transform, this);
    standardLife = field * 10.0f;
    ParameterSet_add(this, new TimeFloatParameter(EffectName("PtLife"), &particleLife, 0.0f, field * 999.0f, field,
                                                  standardLife)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("BirthRate"), &birthRate, 0.0f, 100.0f, 0.01f, 1.0f)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("BirthItvl"), &birthInterval, field, field * 999.0f, field, field)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("Angle"), &angle, 0.0f, 1.0f, 0.001f, 0.0f)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("PtPosW"), &worldShare, 0.0f, 1.0f, 0.01f, 1.0f)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("PtDist"), &distance, -100.0f, 100.0f, 0.01f, 0.0f)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("PtDistScl"), &distanceScale, 0.0f, 10.0f, 0.01f, 1.0f)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("PtSize"), &size, 0.0f, 100.0f, 0.01f, 2.0f)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("PtSizeScl"), &sizeScale, 0.0f, 10.0f, 0.01f, 1.0f)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("PtRotZ"), &rotationZ, -10.0f, 10.0f, 0.001f, 0.0f)),
    ParameterSet_add(this, new TimeVectorParameter(EffectName("Gravity"), &gravity, -100.0f, 100.0f, 0.1f, 0.0f)),
    ParameterSet_add(this, new ByteParameter(EffectName("RotGravity"), &rotateGravity, 0, 1, 1, false)),
    ParameterSet_add(this, new TimeColorParameter(EffectName("PtColor1"), &color)),
    ParameterSet_add(this, new ByteParameter(EffectName("BlendType"), &blendType, 0, 9, 1, 1)),
    ParameterSet_add(this, new NameParameter(EffectName("TexName"), &textureName)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("UvSpeed"), &uvSpeed, 0.0f, 10.0f, 0.01f, 0.0f)),
    ParameterSet_add(this, new ByteParameter(EffectName("UvRndIdx"), &randomPicture, 0, 1, 1, false)),
    ParameterSet_add(this, new ByteParameter(EffectName("TexDivU"), &textureColumns, 1, 16, 1, 1)),
    ParameterSet_add(this, new ByteParameter(EffectName("TexDivV"), &textureRows, 1, 16, 1, 1)),
    ParameterSet_add(this, new FloatParameter(EffectName("LodInfl"), &lodInfluence, 0.0f, 3.0f, 0.01f, 0.0f));
}

EmitterSettings::~EmitterSettings()
{
    EmitterSettings_releaseTexture(this);
}

/* Called after the whole file has been read, and for copies of emitters. */
s32 EmitterSettings_loadTexture(EmitterSettings *self)
{
    simd::Octaword name = self->textureName;
    if (self->texture)
        EmitterSettings_releaseTexture(self);
    if (!sameKind(name, Octaword_fromText(""))) {
        EffectTexture *texture = effectTextures_get(&name);
        if (!texture) {
            self->textureName = Octaword_fromText("");
            return EFFECT_FAILED;
        }
        self->texture = texture;
        s32 columns = texture->columns;
        if (columns)
            self->textureColumns = columns;
        s32 rows = self->texture->rows;
        if (rows)
            self->textureRows = rows;
    }
    return 0;
}

void EmitterSettings_releaseTexture(EmitterSettings *self)
{
    if (self->texture) {
        effectTextures_release(self->texture);
        self->texture = 0;
    }
}

Emitter::Emitter(const simd::Octaword &text, const char *ofClass) : Element(text, ofClass)
{
}

Emitter::~Emitter()
{
}

/* Called by the functions clone of the three kinds. */
Emitter *Emitter_assign(Emitter *self, const Emitter *other)
{
    if (self != other) {
        self->emission = other->emission;
        self->emission.texture = 0;
        self->load();
    }
    return self;
}

/* Emitter::read stands in emitter/Emitter_read.cpp, because it needs another option of the compiler. */

s32 Emitter::load()
{
    if (!(Element::load() & EFFECT_FAILED))
        return EmitterSettings_loadTexture(&emission);
    return EFFECT_FAILED;
}

void Emitter::releaseParameters()
{
    ParameterSet_clear(&emission);
    Element::releaseParameters();
}

/* ---- An emitter at work ---- */

static inline __attribute__((always_inline)) void setRange(RangeCourse *out, const TimeFloat *setting, f32 lowChange,
                                                           f32 highChange)
{
    f32 lowStart = setting->limits[0], highStart = setting->limits[1];
    RangeCourse course;
    course.lowStart = lowStart;
    course.highStart = highStart;
    course.lowChange = lowChange;
    course.highChange = highChange;
    course.curve = &setting->curve;
    *out = course;
}

/* The course of both limits, for numbers that are drawn anew at each birth. matching device: a macro, as DRAW_COURSE. */
#define MAKE_RANGE(out, setting)                                                                                              \
    {                                                                                                                         \
        RangeCourse *target = (out);                                                                                          \
        const TimeFloat *source = &(setting);                                                                                 \
        f32 lowChange, highChange;                                                                                            \
        if ((setting).curve.offset.on) {                                                                                      \
            lowChange = (setting).limits[2];                                                                                  \
            highChange = (setting).limits[3];                                                                                 \
        } else {                                                                                                              \
            lowChange = (setting).limits[2] - (setting).limits[0];                                                            \
            highChange = (setting).limits[3] - (setting).limits[1];                                                           \
        }                                                                                                                     \
        setRange(target, source, lowChange, highChange);                                                                      \
    }

static inline __attribute__((always_inline)) void drawCourses(RunningEmitter *self, const Emitter *element)
{
    self->due = 0.0f;
    self->nextBirth = 0.0f;
    RangeCourse *birthRate = &self->birthRate;
    ElementTransform_construct(&self->transform, &element->emission.transform);

    const Emitter *emitter = (const Emitter *)self->element;
    const EmitterSettings *settings = &emitter->emission;
    MAKE_RANGE(birthRate, emitter->emission.birthRate);
    MAKE_RANGE(&self->birthInterval, settings->birthInterval);
    MAKE_RANGE(&self->angle, settings->angle);
    MAKE_RANGE(&self->particleLife, settings->particleLife);
    MAKE_RANGE(&self->uvSpeed, settings->uvSpeed);
    DRAW_COURSE(&self->distanceScale, settings->distanceScale);
    DRAW_COURSE(&self->sizeScale, settings->sizeScale);
}

/*
 * The constructor. The three kinds call it when their element starts in an effect; capacity is how many particles there can be
 * at a time (255 for sprites).
 * matching device: the compiler makes two copies of each constructor. In the first one it had put the list together in place, in
 * the second it had called the constructor of the list. From one source it does the same in both, so they are written out here.
 */
extern "C" void RunningEmitter_construct_base(RunningEmitter *self, RunningEffect *effect, Emitter *element, s32 capacity)
{
    *(const void ***)self = RunningEmitter_vtable;
    self->element = element;
    self->effect = effect;
    self->unknown_0C = 0;
    self->time = 0.0f;
    ParticleList *list = (ParticleList *)operator new(sizeof(ParticleList));
    {
        ListAllocator allocator;
        ParticleList::Node *end = (ParticleList::Node *)MallocMemory::allocate(sizeof(ParticleList::Node));
        list->node = end;
        end->next = end;
        end->previous = end;
    }
    list->capacity = capacity;
    list->count = 0;
    self->particles = list;
    drawCourses(self, element);
}

extern "C" void RunningEmitter_construct(RunningEmitter *self, RunningEffect *effect, Emitter *element, s32 capacity)
{
    *(const void ***)self = RunningEmitter_vtable;
    self->element = element;
    self->effect = effect;
    self->unknown_0C = 0;
    self->time = 0.0f;
    ParticleList *list = (ParticleList *)operator new(sizeof(ParticleList));
    {
        ListAllocator allocator;
        ParticleList_makeEmpty(list, allocator);
    }
    list->capacity = capacity;
    list->count = 0;
    self->particles = list;
    drawCourses(self, element);
}

/* Deletes all particles. */
RunningEmitter::~RunningEmitter()
{
    ParticleList *old = particles;
    if (old) {
        ParticleList_destruct(old);
        ::operator delete(old);
    }
}

/* Puts a particle in front of the others; EFFECT_FAILED if the list is full. */
static inline s32 add(ParticleList *list, Particle *particle)
{
    /* matching device: the particle gets a place of its own on the stack. */
    asm("" : "+m"(particle));
    s32 failure = EFFECT_FAILED;
    if (list->capacity > list->count) {
        list->insertFrom<CalledNodes>(list->begin(), particle);
        ++list->count;
        failure = 0;
    }
    return failure;
}

/* Makes up to count particles; fewer if the list is full. The answer is how many it has made. */
extern "C" s32 RunningEmitter_makeParticles(RunningEmitter *self, s32 count)
{
    Particle *particle;
    s32 made = 0;
    bool sameMoment = false;
    for (; count > 0; --count) {
        if (self->particles->capacity - self->particles->count <= 0)
            continue;
        ParticleBirth *birth = RunningEmitter_prepareBirth(self, sameMoment);
        sameMoment = true;
        if (!birth)
            continue;
        particle = self->makeParticle(birth);
        if (!particle)
            continue;
        if (add(self->particles, particle))
            goto full;
        ++made;
    }
    return made;
full:
    if (particle)
        delete particle;
    return made;
}

void RunningEmitter_getFrame(RunningEmitter *self, const EffectFrame *effectFrame, EffectFrame *out)
{
    out->matrix = effectFrame->matrix * matrixOf(&self->transform.placement);
    out->scale = effectFrame->scale;
}

/* Where the emitter is in its life: 0 to 1, or more. */
static inline f32 lifeShare(const RunningEmitter *self)
{
    if (self->element->settings.life == 0.0f)
        return 0.0f;
    return self->time / self->element->settings.life;
}

/* A number between the two limits of a RangeCourse as they are at this time.
 * matching device: a macro, so that the lower limit is addressed from the object that holds the range. */
static inline f32 drawBetween(const RangeCourse *range, f32 time, f32 low)
{
    f32 high = EffectCurve_evaluate(range->curve, time, range->highStart, range->highChange);
    return low + (high - low) * randomUnit();
}
#define DRAW_NUMBER(range, time) \
    drawBetween(&(range), time, evaluate((range).curve, time, (range).lowStart, (range).lowChange))

/* A direction turned by a matrix; w becomes 0. (If its w is 1, as it is for the first of the two uses, the position of the
 * matrix is added; there it is 0.) */
static inline u128 turned(const Matrix *m, u128 direction)
{
    Vec v = (Vec)direction;
    Vec r = __builtin_mips5900_vmulbc(15, (const Vec &)m->row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (const Vec &)m->row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (const Vec &)m->row[2], v, 4, r);
    v = __builtin_mips5900_vmaddbc(15, r, (const Vec &)m->row[3], v, 8, v);
    return withW((u128)v, 0.0f);
}

static inline void setRows(Matrix *m, u128 x, u128 y, u128 z, u128 position)
{
    m->row[0] = x;
    m->row[1] = y;
    m->row[2] = z;
    m->row[3] = position;
}

/*
 * Draws everything for the next particle: life, speed of the pictures, place and direction. All particles that are born at the
 * same moment share the factors for distance and size (sameMoment). 0 if the particle would have no life.
 *
 * The direction: the y axis is tilted by the setting Angle and then turned around y by any angle.
 */
ParticleBirth *RunningEmitter_prepareBirth(RunningEmitter *self, bool sameMoment)
{
    static ParticleBirth birth;
    f32 share = lifeShare(self);
    /* matching device: an empty loop; the division comes before the limit is loaded. */
    while (0) {}
    f32 one = 1.0f;
    f32 time;
    /* matching device: the first half of the clamp as one instruction, next to the load of the curve. */
    asm("max.s %0,%1,%2" : "=f"(time) : "f"(share), "f"(0.0f));
    const EffectCurve *curve = self->particleLife.curve;
    asm("" : "+f"(one), "+f"(time));
    const RangeCourse *lives = &self->particleLife;
    time <?= one;
    asm("");
    birth.life = drawBetween(lives, time,
        evaluate(curve, time, self->particleLife.lowStart, self->particleLife.lowChange, one));
    /* matching device: the return without a particle stands at the end of the function. */
    if (birth.life <= 0.0f)
        goto noLife;

    {
        birth.emitter = self;
        birth.element = (const Emitter *)self->element;
        if (!sameMoment) {
            birth.effectTime = self->effect->playback.time;
            birth.effectAge = self->effect->playback.age;
            f32 *distanceScale = &birth.distanceScale;
            *distanceScale = evaluate(self->distanceScale.curve, time, self->distanceScale.start, self->distanceScale.change);
            birth.sizeScale = evaluate(self->sizeScale.curve, time, self->sizeScale.start, self->sizeScale.change);
        }
        birth.uvSpeed = DRAW_NUMBER(self->uvSpeed, time);

        Matrix tilt, turn;
        {
            f32 angle = randomUnit();
            angle *= 3.1415927f;
            angle += angle;
            f32 s = fastSin(angle);
            f32 c = fastCos(angle);
            u128 x = makeVecHighFirst(c, 0.0f, -s, 0.0f);
            u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
            u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
            u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
            setRows(&turn, x, y, z, position);
        }
        Matrix *tiltRows = &tilt;
        {
            f32 angle = DRAW_NUMBER(self->angle, time) * 3.1415927f;
            f32 s = fastSin(angle);
            f32 c = fastCos(angle);
            u128 x = makeVecHighFirst(1.0f, 0.0f, 0.0f, 0.0f);
            u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
            u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
            u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
            setRows(tiltRows, x, y, z, position);
        }

        RunningEmitter_getFrame(self, &self->effect->world, &birth.frame);
        Matrix rotation = turn * tilt;
        u128 direction = turned(&rotation, makeVecHighFirst(0.0f, 1.0f, 0.0f, 1.0f));
        const Matrix *world = &birth.frame.matrix;
        (Vec &)birth.origin = (const Vec &)world->row[3];
        birth.localDirection = direction;
        birth.direction = turned(world, direction);
    }
    return &birth;

noLife:
    return 0;
}

/* Moves the emitter within the effect as long as its own life lasts; then only waits until the last particle is gone. The answer
 * is a RunningElementState. */
extern "C" s32 RunningEmitter_updateState(RunningEmitter *self)
{
    if (lifeShare(self) < 1.0f) {
        ElementTransform_update(&self->transform, lifeShare(self));
        return ELEMENT_WORKING;
    }
    ListLinks *end = self->particles->node;
    return end->next == end ? ELEMENT_ENDED : ELEMENT_FADING;
}

/* matching device: min.s and max.s as single instructions, which leave the place behind a branch after them empty. */
static inline f32 smaller(f32 a, f32 b)
{
    f32 result;
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}
static inline f32 clamp(f32 value, f32 low, f32 high)
{
    f32 result;
    asm("max.s %0,%1,%2" : "=f"(result) : "f"(value), "f"(low));
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(result), "f"(high));
    return result;
}

/* Without the fraction. matching device: the number stays in the floating-point unit. */
static inline f32 wholePart(f32 value)
{
    asm("cvt.w.s %0,%0" : "+f"(value));
    asm("cvt.s.w %0,%0" : "+f"(value));
    return value;
}

/* A distant effect makes fewer particles: the part that the setting LodInfl allows for its level of detail. */
static inline f32 detailFactor(const RunningEffect *effect, const Emitter *element)
{
    f32 lod = effect->lod;
    if (element->emission.lodInfluence != 0.0f && lod < 1.0f)
        return smaller(lod / element->emission.lodInfluence, 1.0f);
    return 1.0f;
}

/* matching device: the sum is written through the address that was taken before the numbers are drawn. */
static inline void increase(f32 &sum, f32 amount) { sum += amount; }

/* If the time for the next birth has come: makes as many particles as the birth rate says and draws the time of the birth after
 * it. */
extern "C" void RunningEmitter_makeDueParticles(RunningEmitter *self)
{
    f32 time = clamp(lifeShare(self), 0.0f, 1.0f);
    s32 count = 0;
    if (self->time >= self->nextBirth) {
        f32 factor = detailFactor(self->effect, (const Emitter *)self->element);
        increase(self->due, DRAW_NUMBER(self->birthRate, time) * factor);
        count = (s32)wholePart(self->due);
        self->due -= (f32)count;
        increase(self->nextBirth, DRAW_NUMBER(self->birthInterval, time));
    }
    if (count)
        effects_particleCount += RunningEmitter_makeParticles(self, count);
}

/* An effect with a time limit is about to end and gets no new particles. */
s32 RunningEmitter::step(f32 seconds)
{
    s32 state = RunningEmitter_updateState(this);
    if (state == ELEMENT_ENDED)
        return ELEMENT_ENDED;
    if (state == ELEMENT_WORKING && !hasTimeLimit(effect))
        RunningEmitter_makeDueParticles(this);
    ParticleList_update(particles, (const Emitter *)element, seconds);
    return ELEMENT_WORKING;
}

/* time: the age that the particles have in the picture (RunningEffect_quantize); it is compared with their time of birth. */
void RunningEmitter::draw(const EffectWorldFrame *effectFrame, f32 time)
{
    ParticleView view;
    view.effect = effectFrame;
    view.element = (const Emitter *)element;
    view.emitter = this;
    RunningEmitter_getFrame(this, effectFrame, &view.frame);
    u128 scale = effectFrame->scale;
    view.meanScale = (getX(scale) + getY(scale) + getZ(scale)) * 0.3333333f;
    for (ParticleList::iterator it = particles->begin(); it != particles->end(); it++) {
        if (*it)
            BaseParticle_draw(*it, &view, time);
    }
}

/* ---- Functions that the compiler may not put into their callers ---- */

f32 EffectCurve_evaluate(const EffectCurve *curve, f32 time, f32 start, f32 change)
{
    return evaluate(curve, time, start, change);
}

/* "String" */
void *NameParameter::as(const simd::Octaword &kind)
{
    static EffectName own("String");
    return sameKind(kind, own) ? this : 0;
}

Particle *RunningEmitter::makeParticle(ParticleBirth *)
{
    return 0;
}

/* Deletes the particles, then the nodes. */
void ParticleList_destruct(ParticleList *self)
{
    for (ParticleList::iterator it = self->begin(); it != self->end(); it++)
        delete *it;
    effects_particleCount -= self->count;
    ParticleList_clear(self);
    ParticleList_freeNode(self->node, 1);
}

/* Moves all particles on and deletes those whose life is over. */
void ParticleList_update(ParticleList *self, const Emitter *element, f32 seconds)
{
    for (ParticleList::iterator it = self->begin(); it != self->end(); it++) {
        if (BaseParticle_update(*it, element, seconds) == 2) {
            delete *it;
            it = ParticleList_erase(self, it);
            if (--self->count < 0)
                self->count = 0;
            --effects_particleCount;
            it--;
        }
    }
}

void ParticleList_makeEmpty(ParticleList *self, const ListAllocator &)
{
    ParticleList::Node *end = self->getNode();
    self->node = end;
    end->next = end;
    end->previous = end;
}

void ParticleList_freeNode(ListLinks *node, u32 count)
{
    if (count != 0)
        free(node);
}

ParticleList::iterator ParticleList_erase(ParticleList *self, ParticleList::iterator position)
{
    ListLinks *old = position.node;
    ListLinks *next = old->next;
    ListLinks *previous = old->previous;
    previous->next = next;
    next->previous = previous;
    ParticleList_freeNode(old, 1);
    return (ParticleList::Node *)next;
}

/* Frees the nodes, not the particles. */
void ParticleList_clear(ParticleList *self)
{
    ListLinks *current = self->node->next;
    while (current != self->node) {
        ListLinks *old = current;
        current = current->next;
        ParticleList_freeNode(old, 1);
    }
    self->node->next = self->node;
    self->node->previous = self->node;
}

s32 NameParameter::read(ParameterText *text)
{
    char word[128];
    const char *begin = text->text;
    s32 length = ParameterText_nextWord(begin, word, 0);
    simd::Octaword *target = value;
    if (length >= 32)
        length = 31;
    *target = EffectName(word);
    text->text = begin + length;
    return true;
}
