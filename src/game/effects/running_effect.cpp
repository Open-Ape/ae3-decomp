/*
 * The effects at work with their 128 slots, and the functions with which the rest of the game starts, moves and ends effects. At
 * the end stand the names and the functions of the curves, and the heap from which everything that plays takes its memory.
 * emitter.h explains how the parts belong together.
 *
 * In each field the game calls (EffectStep_update and EffectStep_draw):
 *
 *   RunningEffects_update   for each slot RunningEffect_update: counts the time, starts elements and moves them, begins the next
 *                           round or ends
 *   RunningEffects_follow   for each slot RunningEffect_follow: moves effects that are tied to something
 *   RunningEffects_draw     for each slot RunningEffect_draw: works out the frame in the world, tests whether it can be seen,
 *                           draws the elements
 */
#include "game/effects/courses.h"

extern "C" {
s32 strcmp(const char *, const char *);
extern f32 D_0063D86C;                  /* fields in a second */
extern const char *EffectCurve_names[6];

void RunningElementList_construct(RunningElementList *self, const ListAllocator &allocator);
void RunningElementList_destruct(RunningElementList *self);
void RunningElementList_deleteAll(RunningElementList *self);
void RunningElementList_update(RunningElementList *self, f32 seconds);
void RunningElementList_clear(RunningElementList *self);
RunningElement *RunningElementList_find(RunningElementList *self, const simd::Octaword *name);
RunningElementList::iterator RunningElementList_erase(RunningElementList *self, RunningElementList::iterator position);

void RunningEffect_construct(RunningEffect *self, EffObject *description, const EffectPlacement *placement);
void RunningEffect_beginRound(RunningEffect *self, u8 deleteElements);
void RunningEffect_nextRound(RunningEffect *self, s32 deleteOld);
void RunningEffect_endRound(RunningEffect *self);
void RunningEffect_end(RunningEffect *self);
void RunningEffect_stop(RunningEffect *self, s32 how);
void RunningEffect_play(RunningEffect *self);
void RunningEffect_startElements(RunningEffect *self);
void RunningEffect_updateWorld(RunningEffect *self, f32 time);
void RunningEffect_follow(RunningEffect *self);
void RunningEffect_countFollowing(RunningEffect *self);
f32 RunningEffect_duration(RunningEffect *self);
u128 RunningEffect_scaleAt(RunningEffect *self, f32 time);
f32 RunningEffect_timeStep(RunningEffect *self);
f32 RunningEffect_quantize(RunningEffect *self, f32 time);
bool RunningEffect_isOutOfView(RunningEffect *self, const EffectWorldFrame *);

f32 EffectCurve_random();
f32 EffectCurve_linear(f32 time);
f32 EffectCurve_accelerating(f32 time);
f32 EffectCurve_decelerating(f32 time);
f32 EffectCurve_parabola(f32 time);

extern struct EffectBlock *effectHeap_first;    /* the heap for everything that plays */
extern s32 effectHeap_free;                     /* bytes */
extern s8 effects_placeIsMade;                  /* these two are for effects_playAt */
extern struct MatrixWords effects_place;

/* A matrix as those instructions see it that move the words of a register. */
struct MatrixWords {
    VecPairs x, y, z;
    VecWords position;
};
union MatrixRow {
    VecWords words;
    VecPairs pairs;
};

/* The state of the main heap. */
struct HeapState {
    u8 unknown_00[0x20];
    u32 available;
    u8 unknown_24[0x30 - 0x24];
};
void mallinfo(HeapState *out);
}

/* matching device: copied as five integers. */
static inline void copyPlacement(EffectPlacement *to, const EffectPlacement *from)
{
    struct Rows { u128 row[5]; };
    *(Rows *)to = *(const Rows *)from;
}

/* matching device: for List::insertFrom: calls the function that gets the memory of a node, and counts the element. */
struct CountedNodes {
    static RunningElementList::Node *make(RunningElementList *, RunningElement *const &element)
    {
        RunningElementList::Node *added = (RunningElementList::Node *)malloc_alloc_allocate(sizeof(RunningElementList::Node));
        constructValue(&added->value, element);
        effects_elementCount++;
        return added;
    }
};

/* ---- An effect at work ---- */

/*
 * The constructor: starts an effect with this description at this place. It begins its first round at once, but
 * RunningEffect_update moves it only from the second field on.
 * matching device: written out twice, for the same reason as RunningEmitter_construct_base (emitter.cpp).
 */
extern "C" void RunningEffect_construct_base(RunningEffect *self, EffObject *description, const EffectPlacement *placement)
{
    f32 one;
    RunningElementList *elements;

    copyPlacement(&self->placement, placement);
    one = 1.0f;
    Matrix_construct(&self->world.matrix);
    self->playback.state = EFFECT_STOPPED;
    self->following.fields = -1;
    self->playback.movesInPause = false;
    self->playback.roundsLeft = 0;
    self->playback.delay = 0;
    self->playback.speed = one;
    self->playback.totalTime = one;
    self->playback.time = 0.0f;
    self->playback.age = 0.0f;
    self->following.atEnd = STOP_NOTHING;
    self->following.position = 0;
    self->following.direction = 0;
    self->following.scale = 0;
    self->following.matrix = 0;
    self->description = description;
    elements = new RunningElementList;
    self->timeLimit = -1.0f;
    /* matching device: keeps the order of the neighbouring loads and stores. */
    asm("" : "+r"(self));
    self->elements = elements;
    self->world.depthShift = one;
    self->layer = EFFECT_IN_WORLD;
    self->screenShare = 0.0f;
    self->lod = 0.0f;
    self->steps = 0;
    self->outOfView = false;
    self->alwaysInView = false;
    self->started = new u8[EffObject_elementCount(description)];
    self->playback.totalTime = description->common.totalTime;
    self->playback.roundsLeft = (s32)description->common.loops;
    RunningEffect_beginRound(self, false);
    RunningEffect_play(self);
}

extern "C" void RunningEffect_construct(RunningEffect *self, EffObject *description, const EffectPlacement *placement)
{
    f32 one;
    RunningElementList *elements;
    ListAllocator allocator;

    copyPlacement(&self->placement, placement);
    one = 1.0f;
    Matrix_construct(&self->world.matrix);
    self->playback.speed = one;
    self->following.fields = -1;
    self->playback.totalTime = one;
    self->description = description;
    self->playback.state = EFFECT_STOPPED;
    self->playback.movesInPause = false;
    self->playback.roundsLeft = 0;
    self->playback.delay = 0;
    self->playback.time = 0.0f;
    self->playback.age = 0.0f;
    self->following.atEnd = STOP_NOTHING;
    self->following.position = 0;
    self->following.direction = 0;
    self->following.scale = 0;
    self->following.matrix = 0;
    elements = (RunningElementList *)operator new(sizeof(RunningElementList));
    RunningElementList_construct(elements, allocator);
    self->elements = elements;
    self->world.depthShift = one;
    self->layer = EFFECT_IN_WORLD;
    self->timeLimit = -1.0f;
    self->screenShare = 0.0f;
    self->lod = 0.0f;
    self->steps = 0;
    self->outOfView = false;
    self->alwaysInView = false;
    self->started = new u8[EffObject_elementCount(description)];
    self->playback.totalTime = description->common.totalTime;
    self->playback.roundsLeft = (s32)description->common.loops;
    RunningEffect_beginRound(self, false);
    RunningEffect_play(self);
}

/* Deletes the elements at work and with them all particles. */
RunningEffect::~RunningEffect()
{
    if (started) {
        ::operator delete(started);
        started = 0;
    }
    RunningElementList *old = elements;
    if (old) {
        RunningElementList_deleteAll(old);
        RunningElementList_destruct(old);
        ::operator delete(old);
    }
}

/* Draws the size of the effect. Lanes with the switch "offset" take the drawn end as the change, the others go to it. */
static inline VectorCourse drawScale(const EffObject *description)
{
    const EffectCurves *curves = &description->common.scale.curves;
    u128 start = *(const u128 *)&description->common.scale.limits[0];
    Vec spread, moved, whole, offsets, kept, change;
    spread = __builtin_mips5900_vsub(15, *(const Vec *)&description->common.scale.limits[4], (Vec)start, spread);
    spread = __builtin_mips5900_vmul(15, spread, randomVector(), spread);
    u128 end = *(const u128 *)&description->common.scale.limits[8];
    moved = __builtin_mips5900_vsub(15, *(const Vec *)&description->common.scale.limits[12], (Vec)end, moved);
    start = (u128)__builtin_mips5900_vadd(15, (Vec)start, spread, spread);
    moved = __builtin_mips5900_vmul(15, moved, randomVector(), moved);
    end = (u128)__builtin_mips5900_vadd(15, (Vec)end, moved, moved);
    s32 x = description->common.scale.curves.lane[0].offset.on != 0;
    s32 y = description->common.scale.curves.lane[1].offset.on != 0;
    s32 z = description->common.scale.curves.lane[2].offset.on != 0;
    s32 w = description->common.scale.curves.lane[3].offset.on != 0;
    whole = (Vec)makeVecHighFirst(1.0f, 1.0f, 1.0f, 1.0f);
    offsets = (Vec)simd_Vector_make(x, y, z, w);
    offsets = __builtin_mips5900_vsub(15, whole, offsets, offsets);
    kept = __builtin_mips5900_vmul(15, (Vec)start, offsets, kept);
    change = __builtin_mips5900_vsub(15, (Vec)end, kept, change);
    return VectorCourse(start, (u128)change, curves);
}

/* Starts a round: sets the time to 0, draws the random numbers of the size and of the speed anew and starts the elements whose
 * birth time is 0. The elements of the round before go on unless deleteElements is set. */
void RunningEffect_beginRound(RunningEffect *self, u8 deleteElements)
{
    EffObject *description, *settings;
    s32 i;

    if (deleteElements)
        RunningElementList_deleteAll(self->elements);
    for (i = 0; i < (s32)EffObject_elementCount(self->description); i++)
        self->started[i] = false;
    description = self->description;
    FloatCourse *tracker = &self->tracker;
    self->playback.time = 0.0f;
    self->scale = drawScale(description);
    /* matching device: a second pointer to the description; with one pointer the Japanese version takes one more register. */
    settings = self->description;
    DRAW_COURSE(tracker, settings->common.tracker);
    RunningEffect_updateWorld(self, 0.0f);
    RunningEffect_startElements(self);
    RunningElementList_update(self->elements, 0.0f);
}

void RunningEffect_end(RunningEffect *self)
{
    self->playback.state = EFFECT_ENDED;
}

/* how: EffectStop */
void RunningEffect_stop(RunningEffect *self, s32 how)
{
    if (how == STOP_SOON) {
        self->playback.roundsLeft = how;
        self->timeLimit = self->playback.time + 1.0f;
    } else if (how == STOP_NEVER) {
        self->playback.roundsLeft = 0;
    } else if (how == STOP_NOW) {
        RunningEffect_end(self);
    }
}

/* The element at work that was made from the description with this name, or 0. */
extern "C" RunningElement *RunningEffect_findElement(RunningEffect *self, const simd::Octaword *name)
{
    return RunningElementList_find(self->elements, name);
}

/* Seconds of a round; at least one field. */
f32 RunningEffect_duration(RunningEffect *self)
{
    return self->playback.totalTime >? effects_secondsPerField;
}

/* The size of the whole effect at this time (EfxCommon::scale). */
u128 RunningEffect_scaleAt(RunningEffect *self, f32 time)
{
    VectorCourse *course = &self->scale;
    f32 duration = RunningEffect_duration(self);
    if (duration == 0.0f)
        return makeVecHighFirst(1.0f, 1.0f, 1.0f, 0.0f);
    f32 share = time / duration <? 1.0f;
    f32 x = evaluate(&self->scale.curves->lane[0], share, getX(self->scale.start.quad), simd_getX(self->scale.change));
    f32 change = simd_getY(course->change);
    f32 y = EffectCurve_evaluate(&course->curves->lane[1], share, laneY(course->start), change);
    change = simd_getZ(course->change);
    f32 z = EffectCurve_evaluate(&course->curves->lane[2], share, laneZ(course->start), change);
    change = Vector_getW(course->change);
    f32 w = EffectCurve_evaluate(&course->curves->lane[3], share, laneW(course->start), change);
    u128 result[1];
    result[0] = simd_Vector_make(x, y, z, w);
    return result[0];
}

/* The vector with 0 in some of its lanes. The bits are those of the vector unit's instructions in this compiler. */
enum { X_LANE = 1, Y_LANE = 2, Z_LANE = 4, W_LANE = 8 };
#define withoutLanes(v, lanes) __builtin_mips5900_vsub(lanes, v, v, v)

struct MatrixRows {
    Vec x, y, z, position;
};

static inline void setScale(Matrix &m, Vec scale)
{
    Vec z = withoutLanes(scale, X_LANE | Y_LANE | W_LANE);
    Vec x = withoutLanes(scale, Y_LANE | Z_LANE | W_LANE);
    scale = withoutLanes(scale, X_LANE | Z_LANE | W_LANE);
    (Vec &)m.row[1] = scale;
    (Vec &)m.row[0] = x;
    (Vec &)m.row[2] = z;
    (Vec &)m.row[3] = vecUnit;
}

/* The matrix that only changes the size. */
static inline MatrixRows scaling(u128 scale)
{
    Matrix m;
    MatrixRows rows;
    rows.position = vecUnit;
    setScale(m, (Vec)scale);
    rows.x = (Vec &)m.row[0];
    rows.y = (Vec &)m.row[1];
    rows.z = (Vec &)m.row[2];
    return rows;
}

static inline Matrix operator*(const Matrix &a, const MatrixRows &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, (const Matrix *)&b);
    return m;
}

/* Works out the frame in the world from the placement and the present size. An effect with ForceFront is turned with the camera
 * but keeps its position. */
void RunningEffect_updateWorld(RunningEffect *self, f32 /* time, not used */)
{
    u128 scale = RunningEffect_scaleAt(self, self->playback.time);
    Matrix m = matrixOf(&self->placement) * scaling(scale);
    u128 position = m.row[3];
    self->world.matrix = m;
    if (self->description->common.forceFront) {
        self->world.matrix = effects_graphics->cameraAxes * self->world.matrix;
        self->world.matrix.row[3] = position;
    }
    Vec size;
    size = __builtin_mips5900_vmul(15, self->placement.scale, (Vec)scale, size);
    self->world.scale = size;
    self->world.largestScale = getY(size) >? getX(size) >? getZ(size);
}

/* Called for each picture by RunningEffects_draw. */
extern "C" void RunningEffect_draw(RunningEffect *self)
{
    f32 time = RunningEffect_quantize(self, self->playback.age);
    RunningEffect_updateWorld(self, time);
    self->outOfView = RunningEffect_isOutOfView(self, &self->world);
    if (!self->outOfView) {
        RunningElementList *elements = self->elements;
        for (RunningElementList::iterator it = elements->begin(); it != elements->end(); it++)
            (*it)->draw(&self->world, time);
    }
}

extern "C" void RunningEffect_beforeDraw(RunningEffect *self)
{
    RunningEffect_follow(self);
}

/* matching device: with an argument by reference the compiler returns after the call and does not jump to the function. */
static inline void endRound(RunningEffect *const &effect) { RunningEffect_endRound(effect); }

/* Moves an effect on by one field; fields is 1 (RunningEffects_update). Nothing happens in a pause, unless the effect has the
 * permission to move, and in the first field after its start. */
extern "C" void RunningEffect_update(RunningEffect *self, f32 fields)
{
    if (!self->playback.movesInPause && effects_paused)
        return;
    u8 state = self->playback.state;
    if (state == EFFECT_STOPPED || state == EFFECT_ENDED)
        return;
    if (self->steps++ <= 0)
        return;
    if (--self->playback.delay > 0)
        return;

    RunningEffect_countFollowing(self);
    f32 seconds = RunningEffect_timeStep(self) * fields;
    self->playback.time += seconds;
    self->playback.age += seconds;
    f32 end = hasTimeLimit(self) ? self->timeLimit : RunningEffect_duration(self);
    if (self->playback.time < end)
        RunningEffect_startElements(self);
    RunningElementList_update(self->elements, seconds);
    if (self->playback.time >= end)
        endRound(self);
}

static inline bool isEmpty(RunningEffect *self)
{
    ListLinks *end = self->elements->node;
    return end->next == end;
}

/* The time of the round is over: decides with the setting LoopBehav (LoopBehavior) whether the next round begins now or the
 * elements at work are waited for, and whether they are deleted. */
extern "C" void RunningEffect_endRound(RunningEffect *self)
{
    bool goOn = false;
    bool deleteElements = false;
    u8 behavior = self->description->common.loopBehavior;
    u8 ending = hasTimeLimit(self);

    if (ending) {
        goOn = true;
        deleteElements = true;
    } else if (behavior == LOOP_CUTS) {
        goOn = true;
        deleteElements = true;
    } else if (behavior == LOOP_WAITS) {
        if (isEmpty(self)) {
            goOn = true;
            deleteElements = true;
        }
    } else if (behavior == LOOP_OVERLAPS && self->playback.roundsLeft == 1) {
        if (isEmpty(self)) {
            goOn = true;
            deleteElements = true;
        }
    } else {
        goOn = true;
        deleteElements = false;
    }
    if (goOn)
        RunningEffect_nextRound(self, deleteElements);
}

/* Begins the next round, or ends the effect after the last one. */
void RunningEffect_nextRound(RunningEffect *self, s32 deleteOld)
{
    u8 deleteElements = deleteOld;
    if (self->playback.roundsLeft != 0) {
        if (self->playback.roundsLeft >= 2) {
            if (--self->playback.roundsLeft == 0) {
                self->playback.roundsLeft = 0;
                /* matching device: keeps this call apart from the one at the end. */
                asm volatile("" : : "r"(self));
                RunningEffect_beginRound(self, deleteElements);
                return;
            }
        } else {
            RunningElementList_deleteAll(self->elements);
            RunningEffect_end(self);
            return;
        }
    }
    RunningEffect_beginRound(self, deleteElements);
}

/* How many seconds of the effect one field is: depends on its speed and the setting Tracker. */
f32 RunningEffect_timeStep(RunningEffect *self)
{
    f32 duration = RunningEffect_duration(self);
    f32 share = self->playback.time / duration <? 1.0f;
    f32 step = effects_secondsPerField * self->playback.speed;
    return step * evaluate(self->tracker.curve, share, self->tracker.start, self->tracker.change);
}

/* matching device: both conversions in one statement, which keeps the number in the floating-point unit. */
static inline f32 truncated(f32 value)
{
    f32 result;
    asm volatile("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(result) : "f"(value));
    return result;
}

/* The time for drawing: rounded down to the steps of the setting Quantize, so that the effect moves in jumps. */
f32 RunningEffect_quantize(RunningEffect *self, f32 time)
{
    f32 fields = self->description->common.quantize;
    if (fields <= 0.0f)
        return time;
    f32 step = fields * effects_secondsPerField;
    return time - (time - truncated(time / step) * step);
}

void RunningEffect_play(RunningEffect *self)
{
    self->playback.state = EFFECT_PLAYING;
}

/* Not used by the game, like the next function. */
extern "C" void RunningEffect_pause(RunningEffect *self)
{
    self->playback.state = EFFECT_STOPPED;
}

extern "C" void RunningEffect_skipToEnd(RunningEffect *self)
{
    self->playback.time = RunningEffect_duration(self);
}

static inline void add(RunningElementList *list, RunningElement *element)
{
    /* matching device: the element gets a place of its own on the stack. */
    asm("" : "+m"(element));
    list->insertFrom<CountedNodes>(list->end(), element);
}

/* Starts all elements whose birth time has come and that have not begun in this round. */
void RunningEffect_startElements(RunningEffect *self)
{
    s32 count = EffObject_elementCount(self->description);
    for (s32 i = 0; i < count; i++) {
        if (self->started[i])
            continue;
        Element *element = EffObject_getElement(self->description, i);
        if (!element)
            continue;
        if (!((self->playback.time - element->settings.birthTime) * D_0063D86C >= -5e-06f))
            continue;
        RunningElement *added = EffObject_startElement(self->description, self, i);
        if (!added)
            continue;
        add(self->elements, added);
        self->started[i] = true;
    }
}

/* Moves the effect to what it is tied to (RunningEffect::Following). Called before the picture is made. */
void RunningEffect_follow(RunningEffect *self)
{
    if (!self->following.fields)
        return;
    if (self->following.matrix) {
        EffectPlacement_setMatrix(&self->placement, self->following.matrix);
        return;
    }
    if (self->following.position)
        self->placement.matrix.row[3] = withW(withW(self->following.position->quad, 1.0f), 1.0f);
    const simd::Vector *direction = self->following.direction;
    if (direction) {
        u128 position = self->placement.matrix.row[3];
        Matrix m;
        Matrix_fromYAxis(&m, *direction, position);
        self->placement.matrix.row[0] = m.row[0];
        self->placement.matrix.row[1] = m.row[1];
        self->placement.matrix.row[2] = m.row[2];
        self->placement.matrix.row[3] = simd_withW(m.row[3], 1.0f);
    }
    if (self->following.scale)
        self->placement.scale = *self->following.scale;
}

/* Counts the fields for which the effect follows something, and then lets it end as it was told. */
void RunningEffect_countFollowing(RunningEffect *self)
{
    if (self->following.fields != 0) {
        if (self->following.fields != 0 && self->following.fields != -1)
            self->following.fields--;
        if (self->following.fields == 0 && self->following.atEnd != STOP_NOTHING)
            RunningEffect_stop(self, self->following.atEnd);
    }
}

/* A length along the y axis as a vector. matching device: as makeVecHighFirst, with the pairs as vectors of words. */
static inline Vec upBy(f32 length)
{
    VecWords xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(0.0f));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(length), "r"(0.0f));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: the rows are read as integers, so that a copy of a matrix and this use of it share one load. */
static inline Vec transformByCopy(const Matrix &m, Vec v)
{
    u128 x = m.row[0].quad, y = m.row[1].quad, z = m.row[2].quad, position = m.row[3].quad;
    Vec r, moved;
    r = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)y, v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)z, v, 4, r);
    moved = __builtin_mips5900_vmaddbc(15, r, (Vec)position, v, 8, moved);
    return moved;
}

/*
 * True if the effect need not be drawn: its bounding sphere is outside of the picture or covers less than a thousandth of it.
 * Also works out screenShare and lod. Effects of the layer EFFECT_ON_SCREEN are always drawn.
 */
bool RunningEffect_isOutOfView(RunningEffect *self, const EffectWorldFrame *)
{
    if (self->layer == EFFECT_ON_SCREEN) {
        self->screenShare = self->lod = 1.0f;
        return false;
    }
    EffObject *description = self->description;
    Vec offset = upBy(description->common.boundingHeight.value);
    offset = __builtin_mips5900_vmul(15, offset, self->world.scale, offset);
    Vec center = transformByCopy(self->placement.matrix, (Vec)withW((u128)offset, 1.0f));

    f32 radius = description->common.boundingRadius.value * self->world.largestScale;
    Matrix projection = effects_graphics->projection;
    f32 width = getX(projection.row[0].quad) * radius;
    f32 height = getY(projection.row[1].quad) * radius;

    Matrix toScreen = effects_graphics->toScreen;
    VecWords point = (VecWords)transformByCopy(toScreen, center);
    f32 w = getW((Vec)point);
    if (!self->alwaysInView) {
        if (getZ((u128)point) < -width)
            return true;
        f32 x = getX((Vec)point);
        f32 left = -w - width, right = w + width;
        if (x < left || x > right)
            return true;
        f32 y = getY((Vec)point);
        f32 bottom = -w - height, top = w + height;
        if (y < bottom || y > top)
            return true;
    }

    f32 share = width * height / (w * w);
    if (share < 0.001f)
        return true;
    f32 &lod = self->lod;
    f32 threshold = description->common.lodThreshold;
    lod = threshold > 0.0f && share < threshold ? share / threshold : 1.0f;
    self->screenShare = share;
    return false;
}

/* ---- All effects that play ---- */

/* Called once by effects_start, after the library. */
RunningEffects::RunningEffects()
{
    contents = new Slots;
    effects_dummy = new RunningEffect(EfxLibrary_getEmpty(effects_library), EffectPlacement());
    effects_elementCount = 0;
    effects_particleCount = 0;
}

RunningEffects::~RunningEffects()
{
    RunningEffect *dummy = effects_dummy;
    if (dummy) {
        delete dummy;
        effects_dummy = 0;
    }
    RunningEffects_removeGroup(this, EFFECTS_ALL);
    delete contents;
}

RunningEffect *RunningEffects_getDummy(RunningEffects *)
{
    return effects_dummy;
}

u16 RunningEffects_play(RunningEffects *self, const simd::Octaword *name, const EffectPlacement *placement)
{
    if (effects_playingCount >= EFFECT_SLOTS)
        return EFFECT_SLOTS;
    HeapState memory;
    mallinfo(&memory);
    if (memory.available < 0x4000)
        return EFFECT_SLOTS;
    EffObject *description = EfxLibrary_find(effects_library, name);
    if (!description)
        return EFFECT_SLOTS;

    s32 number = -1;
    for (s32 i = 0; i < EFFECT_SLOTS; ++i) {
        if (!self->contents->slots[i].effect) {
            number = i;
            break;
        }
    }
    if (number < 0)
        return EFFECT_SLOTS;
    RunningEffect *effect = (RunningEffect *)effectHeap_allocate(sizeof(RunningEffect));
    if (!effect)
        return EFFECT_SLOTS;
    RunningEffect_construct(effect, description, placement);
    EffectSlot &slot = self->contents->slots[number];
    slot = EffectSlot(effect, slot.serial + 1);
    ++effects_playingCount;
    return (u16)number;
}

s32 RunningEffects_isAlive(RunningEffects *self, u16 slot, u16 serial)
{
    s32 alive = false;
    if (slot < EFFECT_SLOTS) {
        EffectSlot *entry = &self->contents->slots[slot];
        if (entry->effect)
            alive = entry->serial == serial;
    }
    return alive;
}

RunningEffect *RunningEffects_get(RunningEffects *self, u16 slot)
{
    if (slot < EFFECT_SLOTS)
        return self->contents->slots[slot].effect;
    return RunningEffects_getDummy(self);
}

/* 0xFFFF for a number that is no slot. */
u16 RunningEffects_serialOf(RunningEffects *self, s32 number)
{
    u16 slot = number;
    if (slot < EFFECT_SLOTS)
        return self->contents->slots[slot].serial;
    return 0xFFFF;
}

s32 RunningEffects_remove(RunningEffects *self, u16 slot)
{
    if (slot >= EFFECT_SLOTS)
        return EFFECT_FAILED;
    EffectSlot *entry = &self->contents->slots[slot];
    RunningEffect *effect = entry->effect;
    if (!effect)
        return EFFECT_FAILED;
    delete effect;
    entry->effect = 0;
    effects_playingCount--;
    return 0;
}

s32 RunningEffects_stop(RunningEffects *self, s32 number, s32 how)
{
    u16 slot = number;
    u32 index = slot;
    if (how == STOP_NOW)
        return RunningEffects_remove(self, slot);
    s32 result = EFFECT_FAILED;
    if (index < EFFECT_SLOTS) {
        EffectSlot *entry = &self->contents->slots[slot];
        RunningEffect *effect = entry->effect;
        if (effect) {
            RunningEffect_stop(effect, how);
            result = 0;
        }
    }
    return result;
}

/* Called before a group of descriptions is deleted (effect_file.cpp). */
void RunningEffects_removeGroup(RunningEffects *self, s32 group)
{
    s32 i;
    if (group < 0) {
        for (i = 0; i < EFFECT_SLOTS; i++)
            RunningEffects_remove(self, i);
        effects_elementCount = 0;
        effects_particleCount = 0;
    } else {
        for (i = 0; i < EFFECT_SLOTS; i++) {
            if (RunningEffects_get(self, i) && RunningEffects_get(self, i)->description->group == group)
                RunningEffects_remove(self, i);
        }
    }
}

/* Called by EffectStep_draw before the two calls of RunningEffects_draw. */
void RunningEffects_follow(RunningEffects *self)
{
    for (s32 i = 0; i < EFFECT_SLOTS; i++) {
        RunningEffect *effect = self->contents->slots[i].effect;
        if (effect)
            RunningEffect_beforeDraw(effect);
    }
}

/* Draws the effects of one EffectLayer. Called by EffectStep_draw for both layers when the picture is made. */
void RunningEffects_draw(RunningEffects *self, s32 layer)
{
    if (!effects_hidden && effects_enabled) {
        s32 i;
        EffectGraphics_begin(effects_graphics, layer);
        for (i = 0; i < EFFECT_SLOTS; i++) {
            RunningEffect *effect = self->contents->slots[i].effect;
            if (effect && effect->layer == layer)
                RunningEffect_draw(effect);
        }
        effects_graphics->end();
    }
}

/* Moves all effects on by one field and removes those that have ended. Called by EffectStep_update. */
void RunningEffects_update(RunningEffects *self)
{
    if (!effects_hidden) {
        s32 i;
        for (i = 0; i < EFFECT_SLOTS; i++) {
            RunningEffect *effect = self->contents->slots[i].effect;
            if (effect)
                RunningEffect_update(effect, 1.0f);
        }
        for (i = 0; i < EFFECT_SLOTS; i++) {
            RunningEffect *effect = self->contents->slots[i].effect;
            if (effect && effect->playback.state == EFFECT_ENDED)
                RunningEffects_remove(self, i);
        }
    }
}

/* ---- The names of the curves in the files ---- */

extern "C" const char *EffectCurve_nameOf(s32 number)
{
    return EffectCurve_names[number];
}

CurveFunction EffectCurve_functionOf(u32 number)
{
    switch (number) {
    case 2: return EffectCurve_linear;
    case 0:
    default: return (CurveFunction)EffectCurve_constant;
    case 1: return (CurveFunction)EffectCurve_random;
    case 3: return EffectCurve_accelerating;
    case 4: return EffectCurve_decelerating;
    case 5: return EffectCurve_parabola;
    }
}

s32 EffectCurve_numberOf(CurveFunction function)
{
    if (function != EffectCurve_linear) {
        if (function != (CurveFunction)EffectCurve_random) {
            if (function != EffectCurve_accelerating) {
                if (function != EffectCurve_decelerating)
                    return function != EffectCurve_parabola ? 0 : 5;
                return 4;
            }
            return 3;
        }
        return 1;
    }
    return 2;
}

/* -1 for an unknown name. "hparab" is another name of number 4 "decel" (probably for one half of a parabola). */
extern "C" s32 EffectCurve_numberOfName(const char *name)
{
    s32 number = -1;
    for (s32 i = 0; i < 6; i++) {
        if (strcmp(name, EffectCurve_nameOf(i)) == 0) {
            number = i;
            break;
        }
    }
    if (number == -1 && strcmp(name, "hparab") == 0)
        number = 4;
    return number;
}

/* ---- For the rest of the game ---- */

/* matching device: with an argument by reference the compiler returns after the call and does not jump to the function. */
static inline s32 isAlive(RunningEffects *const &effects, const EffectHandle *handle)
{
    return RunningEffects_isAlive(effects, handle->slot, handle->serial);
}

s32 EffectHandle_isAlive(const EffectHandle *self)
{
    RunningEffects *effects = effects_slots;
    return isAlive(effects, self);
}

void EffectHandle_clear(EffectHandle *self)
{
    self->slot = 0xFFFF;
    self->serial = 0xFFFF;
}

void EffectHandle_remove(EffectHandle *self)
{
    if (EffectHandle_isAlive(self))
        RunningEffects_remove(effects_slots, self->slot);
    EffectHandle_clear(self);
}

void EffectHandle_stop(EffectHandle *self, s32 how)
{
    if (EffectHandle_isAlive(self))
        RunningEffects_stop(effects_slots, self->slot, how);
    EffectHandle_clear(self);
}

static inline RunningEffect *effectOf(const EffectHandle *self)
{
    RunningEffect *effect;
    if (EffectHandle_isAlive(self))
        effect = RunningEffects_get(effects_slots, self->slot);
    else
        effect = RunningEffects_getDummy(effects_slots);
    return effect;
}

EffectPlacement *EffectHandle_placement(const EffectHandle *self)
{
    return &effectOf(self)->placement;
}

RunningEffect::Playback *EffectHandle_playback(const EffectHandle *self)
{
    return &effectOf(self)->playback;
}

RunningEffect::Following *EffectHandle_following(const EffectHandle *self)
{
    return &effectOf(self)->following;
}

void EffectHandle_setLayer(const EffectHandle *self, s32 layer, f32)
{
    if (EffectHandle_isAlive(self))
        RunningEffects_get(effects_slots, self->slot)->layer = layer;
}

void EffectHandle_setAlwaysInView(const EffectHandle *self)
{
    if (EffectHandle_isAlive(self))
        RunningEffects_get(effects_slots, self->slot)->alwaysInView = true;
}

void EffectHandle_setDepthShift(const EffectHandle *self, f32 sizes)
{
    if (EffectHandle_isAlive(self))
        RunningEffects_get(effects_slots, self->slot)->world.depthShift = sizes;
}

/* Called once by game_loadStaticData, when the systems of the game start. */
s32 effects_initialize(EffectHost *host)
{
    return !(effects_start(host) & EFFECT_FAILED);
}

void effects_terminate()
{
    effects_stop();
}

EffectHandle *effects_playAlong(EffectHandle *out, const simd::Octaword *name, u128 position, u128 scale, u128 direction)
{
    RunningEffects *effects = effects_slots;
    EffectPlacement placement(position, vector(direction), scale);
    s32 slot = RunningEffects_play(effects, name, &placement);
    s32 serial = RunningEffects_serialOf(effects_slots, slot);
    out->slot = slot;
    out->serial = serial;
    return out;
}

EffectHandle *effects_playScaled(EffectHandle *out, const simd::Octaword *name, u128 position, u128 scale)
{
    static u128 up = makeVecHighFirst(0.0f, 1.0f, 0.0f, 0.0f);
    effects_playAlong(out, name, position, scale, up);
    return out;
}

/* The matrix without a turn is made at the first call; then only its position changes. */
EffectHandle *effects_playAt(EffectHandle *out, const simd::Octaword *name, u128 position)
{
    if (!effects_placeIsMade) {
        Matrix m;
        MatrixRow *local = (MatrixRow *)&m;
        VecPairs zero = (VecPairs)(s128)0;
        VecPairs w = __builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
        VecPairs y = __builtin_mips5900_pcpyud(w, zero);
        VecWords x = __builtin_mips5900_prot3w((VecWords)y);
        /* matching device: keeps the third row in t4 while both copies are stored. */
        register VecWords z asm("t4") = __builtin_mips5900_prot3w(x);
        asm("" : "+r"(z));
        local[3].words = (VecWords)w;
        local[0].pairs = (VecPairs)x;
        local[2].pairs = (VecPairs)z;
        local[1].pairs = y;
        *(volatile s8 *)&effects_placeIsMade = true;
        /* matching device: the third row stays in use until the first one is stored. */
        asm("sq %1,%0" : "=m"(effects_place.x) : "r"(local[0].pairs), "r"(local[2].pairs));
        effects_place.y = local[1].pairs;
        effects_place.z = local[2].pairs;
        effects_place.position = local[3].words;
    }
    effects_place.position = (VecWords)position;
    effects_playWithMatrix(out, name, (const Matrix *)&effects_place);
    return out;
}

EffectHandle *effects_playWithMatrix(EffectHandle *out, const simd::Octaword *name, const Matrix *matrix)
{
    RunningEffects *effects = effects_slots;
    EffectPlacement placement(*matrix);
    s32 slot = RunningEffects_play(effects, name, &placement);
    s32 serial = RunningEffects_serialOf(effects_slots, slot);
    out->slot = slot;
    out->serial = serial;
    return out;
}

void effects_removeAll()
{
    RunningEffects_removeGroup(effects_slots, EFFECTS_ALL);
}

void effects_setHidden(s32 hidden)
{
    effects_hidden = hidden;
}

void effects_setEnabled(s32 enabled)
{
    effects_enabled = enabled;
}

void effects_setPaused(s32 paused)
{
    effects_paused = paused;
}

u8 effects_arePaused()
{
    return effects_paused;
}

/* ---- The heap for effects ---- */

/*
 * One piece of memory, cut into blocks that follow one another. Each block begins with this head of 0x10 bytes; its size counts
 * the head as well. The last four bytes of the heap are the link of an end block, back to the first one.
 */
struct EffectBlock {
    EffectBlock *next;
    u32 size;
    u8 used;
    u8 pad[7];
};

EffectBlock *effectHeap_create(s32 size)
{
    if (effectHeap_first)
        return 0;
    EffectBlock *first = (EffectBlock *)effects_host->allocate(size);
    effectHeap_first = first;
    if (!first)
        return 0;
    u8 *end = (u8 *)first + size;
    *(EffectBlock **)(end - 4) = first;
    first->size = size - 4;
    first->used = false;
    first->next = (EffectBlock *)(end - 4);
    effectHeap_free = size - 0x14;
    return effectHeap_first;
}

void effectHeap_destroy()
{
    if (effectHeap_first) {
        effects_host->release(effectHeap_first);
        effectHeap_first = 0;
    }
}

s32 effectHeap_bytesLeft()
{
    return effectHeap_free;
}

/* Takes the first free block that is large enough and leaves the rest of it as a free block, joined with the one behind it. 0 if
 * no block is large enough. */
void *effectHeap_allocate(u32 size)
{
    EffectBlock *block, *next, *after, *rest;
    u32 left;

    size = (size + 15) & ~15;
    size += sizeof(EffectBlock);
    for (block = effectHeap_first;; block = (EffectBlock *)*(u32 *)block) {
        next = block->next;
        if (next == effectHeap_first)
            return 0;
        if (block->used)
            continue;
        if (block->size < size)
            continue;
        left = block->size - size;
        rest = (EffectBlock *)((u8 *)block + size);
        if (left != 0 && size < block->size) {
            if (left >= sizeof(EffectBlock)) {
                rest->used = false;
                block->next = rest;
                rest->size = left;
                *(u32 *)rest = (u32)next;
                if (next->next != effectHeap_first && !next->used) {
                    rest->next = next->next;
                    rest->size = left + next->size;
                }
            } else {
                after = next->next;
                if (after != effectHeap_first && !next->used) {
                    block->next = rest;
                    rest->used = false;
                    rest->size = left + next->size;
                    rest->next = after;
                }
            }
        }
        block->size = size;
        block->used = true;
        effectHeap_free -= size;
        return block + 1;
    }
}

/* Gives a block back and joins it with free neighbours. A pointer that is not from this heap leads into an endless loop. */
void effectHeap_release(void *memory)
{
    EffectBlock *before, *block, *next;

    if (!memory)
        return;
    before = 0;
    for (block = effectHeap_first;; before = block, block = block->next) {
        if (block + 1 == (EffectBlock *)memory) {
            block->used = false;
            effectHeap_free += block->size;
            if (before && !before->used) {
                before->size += block->size;
                before->next = block->next;
                block = before;
            }
            next = block->next;
            if (next->next == effectHeap_first)
                return;
            if (next->used)
                return;
            block->next = next->next;
            block->size += next->size;
            return;
        }
    }
}

/* Goes once through all blocks and does nothing with them: probably what is left of a check for developers. Nobody calls it. */
extern "C" void effectHeap_walk()
{
    EffectBlock *block = effectHeap_first, *next;
    do {
        next = block->next;
        block = next;
    } while (next != effectHeap_first);
}

/* ---- Functions that the compiler may not put into their callers ---- */

VectorCourse::VectorCourse(u128 first, u128 difference, const EffectCurves *ofLanes)
{
    start = first;
    change = difference;
    curves = ofLanes;
}

void RunningElementList_deleteAll(RunningElementList *self)
{
    for (RunningElementList::iterator it = self->begin(); it != self->end(); it++) {
        RunningElement *element = *it;
        if (element)
            delete element;
    }
    RunningElementList_clear(self);
    effects_elementCount = 0;
}

static inline s32 hasName(const RunningElement *running, const simd::Octaword &name)
{
    return sameHalf(running->element->name.lo, name.lo) && sameHalf(running->element->name.hi, name.hi);
}

RunningElement *RunningElementList_find(RunningElementList *self, const simd::Octaword *name)
{
    for (RunningElementList::iterator it = self->begin(); it != self->end(); it++) {
        if (hasName(*it, *name))
            return *it;
    }
    return 0;
}

/* Moves all elements on and deletes those that have nothing left to do. */
void RunningElementList_update(RunningElementList *self, f32 seconds)
{
    for (RunningElementList::iterator it = self->begin(); it != self->end(); it++) {
        RunningElement *element = *it;
        if (RunningElement_update(element, seconds) == ELEMENT_ENDED) {
            if (element)
                delete element;
            it = RunningElementList_erase(self, it);
            effects_elementCount--;
            it--;
        }
    }
}

void RunningElementList_construct(RunningElementList *self, const ListAllocator &)
{
    RunningElementList::Node *end = self->getNode();
    self->node = end;
    end->next = end;
    end->previous = end;
}

void RunningElementList_destruct(RunningElementList *self)
{
    RunningElementList_clear(self);
    free(self->node);
}

f32 Vector_getW(u128 v)
{
    return getW(v);
}

RunningEffects::Slots::Slots()
{
    slots = new EffectSlot[EFFECT_SLOTS];
}

RunningElementList::iterator RunningElementList_erase(RunningElementList *self, RunningElementList::iterator position)
{
    ListLinks *old = position.node;
    ListLinks *next = old->next;
    ListLinks *previous = old->previous;
    previous->next = next;
    next->previous = previous;
    free(old);
    return (RunningElementList::Node *)next;
}

/* Frees the nodes, not the elements. */
void RunningElementList_clear(RunningElementList *self)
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

/* The functions of the curves by number (EffectCurve_functionOf). The time and the result run from 0 to 1. */

/* 1, "rand": another place between start and end each time. */
f32 EffectCurve_random()
{
    return randomUnit();
}

/* 2, "line" */
f32 EffectCurve_linear(f32 time)
{
    return time;
}

/* 3, "acc": faster and faster */
f32 EffectCurve_accelerating(f32 time)
{
    return time * time;
}

/* 4, "decel": slower and slower */
f32 EffectCurve_decelerating(f32 time)
{
    return time + time - time * time;
}

/* 5, "parab": reaches the end at half of the time and comes back to the start */
f32 EffectCurve_parabola(f32 time)
{
    return (time - time * time) * 4.0f;
}
