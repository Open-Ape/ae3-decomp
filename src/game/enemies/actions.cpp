/*
 * The nine actions that all enemies use: Timer, Move, Jump, Anim, Flash, Vibration, Spin, LookAt and Knockback. What an action is
 * and how it runs stands in the header.
 */
#include "game/enemies/action.h"
#include "game/enemies/matrix_functions.h"
#include "name_compare.h"

using simd::Octaword;
using simd::Vector;

/* Draws lines and balls for the developers. */
struct DebugDraw;

extern "C" {
extern f32 game_pictureTime;                  /* seconds since the last frame */
extern bool preference_enemy_debug;                 /* the developers' picture of the actions is switched on */
extern bool preference_hideAll;                 /* true: but not at the moment */
extern const Octaword D_006CF1B0;       /* "ONESHOT" */
extern const Octaword D_006CF1D0;       /* "SE" */

void Octaword_fromText(Octaword *out, const char *text);
f32 atoff(const char *text);
/* The name of the mark in the middle of a model, "mark_center". */
const Octaword *enemy_getCenterMarkName() throw();

/* The puppet: position, direction (level, of length 1), up vector, angle of the direction around the y axis. */
void Puppet_setPosition(Puppet *puppet, const Vector *position) throw();
void Puppet_setDirection(Puppet *puppet, Floats direction) throw();
void Puppet_setUp(Puppet *puppet, Floats up) throw();
f32 Puppet_getAngle(Puppet *puppet);
void Puppet_setAngle(Puppet *puppet, f32 angle);
/* Its model: the matrix in the world, a mark by its name, a color over the finished picture. */
EnemyMatrix *Puppet_getMatrix(Puppet *puppet) throw();
void Puppet_setMatrix(Puppet *puppet, const EnemyMatrix *matrix);
EnemyMatrix Puppet_markMatrixByName(Puppet *puppet, const Octaword *mark) throw();
void Puppet_setFog(Puppet *puppet, s128 color, f32 density);
void Puppet_clearFog(Puppet *puppet);
/* Plays a sequence of PuppetClip or of AnimClip; the second pair begins it anew if it plays already. */
void Puppet_playClip(Puppet *puppet, const PuppetClip *clip, u32 layer, u8 now);
void Puppet_play(Puppet *puppet, const AnimClip *clip, u32 layer, u8 now);
void Puppet_replayClip(Puppet *puppet, const PuppetClip *clip, u32 layer, u8 now);
void Puppet_replay(Puppet *puppet, const AnimClip *clip, u32 layer, u8 now);

/* Turns a direction towards another one by at most this angle. */
Floats approachDirection(const Floats &from, const Floats &to, f32 angle) throw();
Floats randomDirectionInSpace();                 /* a random direction, of length 1 */
Floats randomHorizontalDirection();                 /* a random vector */
u128 simd_withW(u128 xyz, f32 w);    /* a vector with another w */
EnemyMatrix *Matrix_fromQuaternion(EnemyMatrix *out, u128 quaternion);

/* Plays a sound at a place. */
s32 sound_playAt(const Octaword *name, s128 position, s32, s32, u8, s32, u8, f32 volume);

void DbgDraw_construct(DebugDraw *self) throw();
void DbgDraw_setDepthWrite(DebugDraw *self, s32) throw();
void DbgDraw_setDepthTest(DebugDraw *self, s32) throw();
void DbgDraw_addMarker(DebugDraw *self, s128 position, s128 color, f32 size) throw(); /* a ball */
}

struct DebugDraw {
    u8 data[0x10];
    DebugDraw() { DbgDraw_construct(this); }
};

inline DebugDraw &getDebugDraw()
{
    static DebugDraw draw;
    return draw;
}

/* approachDirection and Puppet_setUp for vectors in the general registers. */
static inline s128 turnTowards(const s128 *from, const Vector *to, f32 angle)
{
    return ((s128 (*)(const s128 *, const Vector *, f32))approachDirection)(from, to, angle);
}

static inline void setUp(Puppet *puppet, s128 up)
{
    ((void (*)(Puppet *, s128))Puppet_setUp)(puppet, up);
}

static inline bool isDebugDrawing()
{
    return preference_enemy_debug && !preference_hideAll;
}

static inline bool isSame(const Octaword &a, const Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

namespace enemy {

/* ---- Timer ---------------------------------------------------------------------------------------------------------------- */

Timer::Timer() : duration(0.0f), timeLeft(0.0f), repeats(0)
{
    listener = getDefaultListener<Timer>();
}

s32 Timer::updateIdle(ActionMachine *machine)
{
    if (repeats)
        enemy_ActionMachine_dispatch(machine, ACTION_REQUEST);
    return 0;
}

s32 Timer::updateBusy(ActionMachine *machine)
{
    timeLeft -= game_pictureTime;
    if (timeLeft <= 0.0f) {
        timeLeft = duration;
        repeats--;
        enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
    }
    return 0;
}

/* ---- Move ----------------------------------------------------------------------------------------------------------------- */

inline MoveGuide *getDefaultGuide()
{
    static MoveGuide nobody;
    return &nobody;
}

Move::Move()
    : puppet(0), speed(0.0f), acceleration(0.0f), deceleration(0.0f), unknown_54(0.0f), unknown_58(10.0f), plane(PLANE_NONE),
      nearDistance(100.0f), timeLeft(0.0f), endless(false), turnsPuppet(true), paused(false), backwards(false), closest(0.0f)
{
    listener = getDefaultListener<Move>();
    guide = getDefaultGuide();
}

s32 Move::onAttached(ActionMachine *)
{
    return 0;
}

s32 Move::tryStart(ActionMachine *machine)
{
    listener->onStart(machine);
    start = puppet->position;
    return 1;
}

s32 Move::tryComplete(ActionMachine *)
{
    return endless ? 0 : 1;
}

s32 Move::onCompleted(ActionMachine *machine)
{
    listener->onComplete(machine);
    return 0;
}

s32 Move::tryCancel(ActionMachine *machine)
{
    listener->onCancel(machine);
    speed = 0.0f;
    return 1;
}

/* Before each step. offset: from the puppet to the target; direction: the way it moves. Takes the coordinate that the plane leaves
 * out away from both and gives direction the length 1. Without turnsPuppet offset stays as it is, and direction becomes the
 * straight way to the target, or away from it if it goes backwards. */
void Move::limitToPlane(Vector *offset, Vector *direction)
{
    if (turnsPuppet) {
        Floats flat;
        switch (plane) {
        case PLANE_YZ:
            offset->quad = withX(offset->quad, 0.0f);
            flat = (Floats)withX(direction->quad, 0.0f);
        setDirection:
            *direction = normalize(flat);
            return;
        case PLANE_NONE:
            *direction = normalize(floats(*direction));
            return;
        case PLANE_XY:
            offset->quad = withZ(offset->quad, 0.0f);
            flat = (Floats)withZ(direction->quad, 0.0f);
            goto setDirection;
        case PLANE_XZ:
            offset->quad = withY(offset->quad, 0.0f);
            *direction = normalize((Floats)withY(direction->quad, 0.0f));
            return;
        }
    } else {
        /* matching device: load the offset into vf1, so that the result gets another register. */
        register Floats way asm("vf1") = floats(*offset);
        asm("" : : "j"(way));
        u128 straight = normalizeQuad(way);
        *direction = straight;
        if (backwards)
            *direction = negate((Floats)straight);
    }
}

/* After the end the puppet slows down until its speed is used up. */
s32 Move::updateIdle(ActionMachine *)
{
    if (paused)
        return 0;
    if (deceleration == 0.0f)
        return 0;
    if (puppet == 0)
        return 0;
    Floats direction;
    if (backwards)
        direction = negate(floats(puppet->direction));
    else
        direction = floats(puppet->direction);
    speed -= deceleration * game_pictureTime;
    if (speed < 0.0f)
        speed = 0.0f;
    if (speed > maxSpeed)
        speed = maxSpeed;
    Floats step = scale(scale(direction, speed), game_pictureTime);
    Vector position;
    position = add(floats(puppet->position), step);
    Puppet_setPosition(puppet, &position);
    return 0;
}

s32 Move::updateBusy(ActionMachine *machine)
{
    if (paused)
        return 0;
    Floats offset = subtract(floats(target), floats(puppet->position));
    Floats direction = backwards ? negate(floats(puppet->direction)) : floats(puppet->direction);
    Vector *between = (Vector *)&offset;
    Floats *way = &direction;
    /* matching device: keep the address in a register for the second call. */
    asm("" : "+r"(way));
    limitToPlane(between, (Vector *)way);

    if (turnsPuppet) {
        if (turnSpeed == 0.0f) {
            /* Not in the last 10 units: there a small step would turn it around. */
            if (lengthSquared(offset) > 100.0f) {
                direction = normalize(offset);
                Puppet_setDirection(puppet, backwards ? negate(direction) : direction);
                if (backwards)
                    direction = negate(direction);
            }
        } else {
            f32 angle = turnSpeed * game_pictureTime;
            Floats turned = approachDirection(*way, normalize(offset), angle);
            Puppet_setDirection(puppet, backwards ? negate(turned) : turned);
        }
    }

    if (acceleration == 0.0f)
        speed = maxSpeed;
    if (speed < maxSpeed)
        speed += acceleration * game_pictureTime;
    if (speed < 0.0f)
        speed = 0.0f;
    if (speed > maxSpeed)
        speed = maxSpeed;
    Vector position;
    position = add(floats(puppet->position), scale(scale(direction, speed), game_pictureTime));
    Puppet_setPosition(puppet, &position);

    bool timeIsUp = false;
    if (timeLeft != 0.0f) {
        timeLeft -= game_pictureTime;
        if (timeLeft <= 0.0f)
            timeIsUp = true;
    }

    /* It has arrived when it was near and does not come closer any more. */
    f32 distance = lengthSquared(offset);
    if (closest == 0.0f) {
        if (distance < nearDistance)
            closest = distance;
    } else if (distance < closest) {
        closest = distance;
    } else {
        enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
        return 0;
    }
    if (timeIsUp)
        enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
    return 0;
}

/* Asks the guide for the target first. The developers can see the target as a red ball and the start as a green one. */
s32 Move::update(ActionMachine *machine)
{
    guide->update(this);
    target = guide->getTarget(this);
    if (isDebugDrawing()) {
        DebugDraw &draw = getDebugDraw();
        f32 one = 1.0f;
        DbgDraw_setDepthWrite(&draw, 1);
        DbgDraw_setDepthTest(&draw, 1);
        DbgDraw_addMarker(&draw, target.quad, makeColor(one, 0.0f, 0.0f, 0.5f), one);
        DbgDraw_addMarker(&draw, start.quad, makeColor(0.0f, one, 0.0f, 0.5f), one);
    }
    if (guide->isOver(this))
        enemy_ActionMachine_dispatch(machine, ACTION_CANCEL);
    return updateState(machine);
}

void Move::begin(f32 newMaxSpeed, f32 newAcceleration, f32 newTurnSpeed)
{
    speed = 0.0f;
    deceleration = 0.0f;
    maxSpeed = newMaxSpeed;
    acceleration = newAcceleration;
    turnSpeed = newTurnSpeed;
    f32 square = 0.0f;
    if (newTurnSpeed != square) {
        f32 radius = newMaxSpeed / newTurnSpeed;
        square = radius * radius;
    }
    nearDistance = square;
    closest = 0.0f;
}

/* ---- Jump ----------------------------------------------------------------------------------------------------------------- */

Jump::Jump() : puppet(0), end(END_AT_LANDING)
{
    listener = getDefaultListener<Jump>();
}

s32 Jump::updateBusy(ActionMachine *machine)
{
    time += game_pictureTime;
    f32 t = time / duration;
    Vector position;
    position = (u128)withY(puppet->position.quad, start + (quadratic * t * t + linear * t));
    Puppet_setPosition(puppet, &position);
    if (!endless && (end == END_AT_TOP ? -linear / (2.0f * quadratic) <= t : time >= duration))
        enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
    return 0;
}

void Jump::begin(s32 newEndless, f32 newStart, f32 target, f32 height, f32 gravity)
{
    end = END_AT_LANDING;
    start = newStart;
    /* Take any parabola with the right rise, see how far its middle is above the straight line, and make it higher or lower. */
    f32 squareFactor = -0.1f;
    endless = newEndless;
    f32 rise = target - newStart;
    f32 slope = rise - squareFactor;
    time = 0.0f;
    f32 middle = (rise - slope) / -0.2f;
    f32 factor = height / (middle * squareFactor * middle + slope * middle - rise * middle);
    /* matching device: the factor stays where the height was, and the product takes the register of the first factor. */
    asm volatile("" : : "f"(factor));
    asm("mul.s %0,%1,%0" : "+f"(squareFactor) : "f"(factor));
    quadratic = squareFactor;
    f32 linearFactor = rise - squareFactor;
    linear = linearFactor;
    f32 topTime = -linearFactor / (2.0f * squareFactor);
    f32 top = squareFactor * topTime * topTime + linearFactor * topTime;
    f32 fall = top - rise;
    /* The time up to the top and the time down from there. */
    f32 upwards = (top + top) / gravity;
    f32 downwards = (fall + fall) / gravity;
    /* matching device: both quotients before the first root. */
    asm("" : "+f"(upwards), "+f"(downwards));
    duration = __builtin_sqrtf(upwards) + __builtin_sqrtf(downwards);
}

/* ---- Anim ----------------------------------------------------------------------------------------------------------------- */

inline SignalHandler *getDefaultSignalHandler()
{
    static SignalHandler nobody;
    return &nobody;
}

Anim::Anim() : puppet(0)
{
    signals.machine = 0;
    now = false;
    restarts = false;
    signals.anim = this;
    listener = getDefaultListener<Anim>();
    signalHandler = getDefaultSignalHandler();
}

/* ONESHOT ends the action. "SE name volume" plays a sound at the puppet, with volume 1 if it is left out. Other signals go to the
 * signal handler. */
void Anim::Signals::onSignal(Puppet *puppet, s32 count, const char **words)
{
    Octaword word, known;
    Octaword_fromText(&word, words[0]);
    known = D_006CF1B0;
    if (isSame(word, known)) {
        enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
        return;
    }
    known = D_006CF1D0;
    if (isSame(word, known)) {
        f32 volume = count >= 3 ? atoff(words[2]) : 1.0f;
        s128 position = Puppet_getMatrix(puppet)->row[3].quad;
        Octaword sound;
        Octaword_fromText(&sound, words[1]);
        sound_playAt(&sound, position, 64, 64, 0, 0, 0, volume);
    } else {
        anim->signalHandler->onSignal(anim, count, words);
    }
}

/* Goes through the layers and does nothing with them. */
void Anim::Signals::onMotionSet(Puppet *, s32 layers)
{
    while (layers != 0)
        layers >>= 1;
}

s32 Anim::onAttached(ActionMachine *)
{
    return 0;
}

s32 Anim::tryStart(ActionMachine *machine)
{
    puppet->listener = &signals;
    listener->onStart(machine);
    signals.machine = machine;
    if (restarts) {
        if (usesRefs)
            Puppet_replay(puppet, clipRef, layer, now);
        else
            Puppet_replayClip(puppet, clip, layer, now);
    } else {
        if (usesRefs)
            Puppet_play(puppet, clipRef, layer, now);
        else
            Puppet_playClip(puppet, clip, layer, now);
    }
    return 1;
}

s32 Anim::onRequestedAgain(ActionMachine *machine)
{
    return tryStart(machine);
}

s32 Anim::tryComplete(ActionMachine *)
{
    return 1;
}

s32 Anim::onCompleted(ActionMachine *machine)
{
    listener->onComplete(machine);
    return 0;
}

s32 Anim::tryCancel(ActionMachine *machine)
{
    listener->onCancel(machine);
    return 1;
}

s32 Anim::updateBusy(ActionMachine *)
{
    return 0;
}

s32 Anim::update(ActionMachine *machine)
{
    return updateState(machine);
}

/* ---- Flash ---------------------------------------------------------------------------------------------------------------- */

struct FlashColor {
    s128 rgba;

    FlashColor(f32 red, f32 green, f32 blue, f32 alpha) { rgba = makeVector(red, green, blue, alpha); }
};

struct FlashStep {
    FlashColor color;
    s32 frames;
};

Flash::Flash() : puppet(0), step(0), framesLeft(0)
{
    listener = getDefaultListener<Flash>();
}

void Flash::begin(f32 newDensity)
{
    step = 0;
    framesLeft = 0;
    density = newDensity;
}

s32 Flash::updateBusy(ActionMachine *machine)
{
    static FlashStep steps[7] = {
        { FlashColor(0.5f, 0.25f, 0.25f, 0.8f), 1 },
        { FlashColor(0.75f, 0.75f, 0.75f, 0.8f), 1 },
        { FlashColor(1.0f, 0.0f, 0.0f, 0.7f), 2 },
        { FlashColor(0.5f, 0.1f, 0.1f, 0.8f), 1 },
        { FlashColor(0.75f, 0.75f, 0.75f, 0.8f), 2 },
        { FlashColor(0.5f, 0.35f, 0.35f, 0.7f), 3 },
        { FlashColor(1.0f, 1.0f, 1.0f, 0.0f), 1 },
    };
    if (framesLeft) {
        framesLeft--;
        return 0;
    }
    const FlashStep &now = steps[step];
    framesLeft = now.frames - 1;
    Puppet_setFog(puppet, now.color.rgba, density);
    if (++step == 7) {
        Puppet_clearFog(puppet);
        enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
    }
    return 0;
}

/* ---- Vibration ------------------------------------------------------------------------------------------------------------ */

Vibration::Vibration() : puppet(0), timeLeft(0.0f)
{
    listener = getDefaultListener<Vibration>();
}

void Vibration::begin(s32 newKind, f32 duration)
{
    kind = newKind;
    switch (newKind) {
    case KIND_POSITION:
        rest = puppet->position;
        break;
    case KIND_UP:
        rest = puppet->up;
        break;
    }
    timeLeft = duration;
}

s32 Vibration::updateBusy(ActionMachine *machine)
{
    switch (kind) {
    case KIND_POSITION: {
        Floats before = floats(rest);
        Floats shift = scale(randomDirectionInSpace(), 0.5f);
        shift = __builtin_mips5900_vadd(15, before, shift, shift);
        /* matching device: keep the old position, so that the sum takes the register of the shift. */
        asm("" : "+j"(shift) : "j"(before));
        Vector position;
        position = shift;
        Puppet_setPosition(puppet, &position);
        break;
    }
    case KIND_UP:
        Puppet_setUp(puppet, normalize(add(scale(randomHorizontalDirection(), 0.2f), upVector())));
        break;
    }
    timeLeft -= game_pictureTime;
    if (timeLeft <= 0.0f) {
        switch (kind) {
        case KIND_POSITION:
            Puppet_setPosition(puppet, &rest);
            break;
        case KIND_UP:
            Puppet_setUp(puppet, floats(rest));
            break;
        }
        enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
    }
    return 0;
}

/* ---- Spin ----------------------------------------------------------------------------------------------------------------- */

Spin::Spin() : puppet(0), axisKind(AXIS_VERTICAL), unknown_84(false)
{
    listener = getDefaultListener<Spin>();
}

void Spin::begin(s32 newAxisKind, u8 aroundMiddle, f32 newAngle, f32 newSpeed)
{
    /* matching device: the address of the angle and the sum of the angles get registers of their own. */
    register f32 *place asm("s1") = &angle;
    asm("" : "+r"(place));
    f32 first = newAngle;
    asm("" : "+f"(first));
    axisKind = newAxisKind;
    if (newAxisKind == AXIS_VERTICAL)
        first = Puppet_getAngle(puppet) + newAngle;
    asm("" : "+f"(first));
    *place = first;
    speed = newSpeed;
    /* matching device: store the speed before the call. */
    asm("" : : : "memory");
    base = *Puppet_getMatrix(puppet);
    if (aroundMiddle) {
        EnemyMatrix middle = Puppet_markMatrixByName(puppet, enemy_getCenterMarkName());
        Floats above = subtract(floats(middle.row[3]), floats(base.row[3]));
        offset.quad = withY(unitW, getY(above));
    }
    base.row[3] = unitW;
}

s32 Spin::updateIdle(ActionMachine *)
{
    return 0;
}


/* The quaternion of a rotation around an axis by twice this angle. */
static inline u128 makeQuaternion(u128 axis, f32 half)
{
    u128 xyz = scaleQuad(axis, fastSin(half));
    return simd_withW(xyz, fastCos(half));
}

static inline EnemyMatrix quaternionMatrix(u128 quaternion)
{
    EnemyMatrix m;
    return EnemyMatrix(*Matrix_fromQuaternion(&m, quaternion));
}

static inline EnemyMatrix rotationMatrix(u128 axis, f32 angle)
{
    EnemyMatrix m;
    m = quaternionMatrix(makeQuaternion(axis, angle * 0.5f));
    return EnemyMatrix(m);
}

s32 Spin::updateBusy(ActionMachine *)
{
    angle += speed * game_pictureTime;
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    switch (axisKind) {
    case AXIS_VERTICAL:
        Puppet_setAngle(puppet, angle);
        break;
    case AXIS_FREE: {
        EnemyMatrix matrix = rotationMatrix(axis.quad, angle) * base;
        matrix.row[3].quad = withW(addQuads(puppet->position.quad, offset.quad), 1.0f);
        Puppet_setMatrix(puppet, &matrix);
        /* Now the feet are where the middle of the model has to be: move it by the difference. */
        s128 center = matrix.row[3].quad;
        EnemyMatrix middle = Puppet_markMatrixByName(puppet, enemy_getCenterMarkName());
        matrix.row[3].quad = withW(addQuads(matrix.row[3].quad, subtractQuads(center, middle.row[3].quad)), 1.0f);
        Puppet_setMatrix(puppet, &matrix);
        break;
    }
    }
    return 0;
}

/* ---- LookAt --------------------------------------------------------------------------------------------------------------- */

LookAt::LookAt() : puppet(0)
{
    listener = getDefaultListener<LookAt>();
}

/* towards need not have the length 1. A direction at a right angle to the present one (cosine 0) counts as reached at once. */
void LookAt::begin(const Vector *towards, f32 newTurnSpeed)
{
    turnSpeed = newTurnSpeed;
    direction = normalizeCopy((Floats)withY(towards->quad, 0.0f));
    f32 x = getX(towards->quad);
    f32 z = getZ(towards->quad);
    f32 level = __builtin_sqrtf(x * x + z * z);
    /* The same direction for a puppet that looks along z. The up vector stands at right angles on it. */
    Floats rise = (Floats)m2c_ee_vec4_bits(0.0f, getY(towards->quad), level, 1.0f);
    up = normalizeCopy(cross(rise, (Floats)withX((s128)0, 1.0f)));
    Floats directionCosine = dotLanes(floats(puppet->direction), floats(direction));
    Floats upCosine = dotLanes(floats(puppet->up), floats(up));
    upLeft = firstLane(upCosine);
    directionLeft = firstLane(directionCosine);
}

s32 LookAt::updateBusy(ActionMachine *machine)
{
    if (turnSpeed == 0.0f) {
        Puppet_setDirection(puppet, floats(direction));
        Puppet_setUp(puppet, floats(up));
        enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
        return 0;
    }
    f32 step = turnSpeed * game_pictureTime;
    Vector nowDirection = puppet->direction;
    Vector nowUp = puppet->up;
    if (directionLeft != 0.0f) {
        nowDirection = approachDirection(floats(nowDirection), floats(direction), step);
        Puppet_setDirection(puppet, floats(nowDirection));
        if (sameName(nowDirection.quad, direction.quad))
            directionLeft = 0.0f;
    }
    if (upLeft != 0.0f) {
        nowUp = approachDirection(floats(nowUp), floats(up), step);
        Puppet_setUp(puppet, floats(nowUp));
        if (sameName(nowUp.quad, up.quad))
            upLeft = 0.0f;
    }
    if (directionLeft == 0.0f && upLeft == 0.0f)
        enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
    return 0;
}

/* ---- Knockback ------------------------------------------------------------------------------------------------------------ */

Knockback::Knockback() : puppet(0)
{
    listener = getDefaultListener<Knockback>();
}

void Knockback::begin(const Vector *newDirection, const Vector *newTilt, f32 newSpeed, f32 newDeceleration, f32 newDelay,
                      f32 newTurnSpeed, f32 newRiseSpeed, f32 newRiseAcceleration)
{
    speed = newSpeed;
    direction = *newDirection;
    deceleration = newDeceleration;
    delay = newDelay;
    tilt = *newTilt;
    turnSpeed = newTurnSpeed;
    riseSpeed = newRiseSpeed;
    riseAcceleration = newRiseAcceleration;
}

/* Whether all words of a comparison are equal. matching device: the second operand only fixes the order of the comparisons. */
template <class Any>
static inline s32 allEqual(m2c_ee_v4si comparison, Any after)
{
    s32 equal;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(comparison), "r"(after));
    return equal;
}

/* The vector again, after its z and a new w were packed together. */
static inline m2c_ee_v4si joinHalves(s128 high, s128 v)
{
    return (m2c_ee_v4si)m2c_ee_pcpyld(m2c_ee_prot3w(high), v);
}

s32 Knockback::updateBusy(ActionMachine *machine)
{
    bool isOver = false;
    s128 up;
    Vector position = puppet->position;
    up = puppet->up.quad;

    /* matching device: the rest of the speed stays in $f1. */
    register f32 slower asm("$f1") = speed;
    slower -= deceleration * game_pictureTime;
    speed = slower;
    if (slower < 0.0f) {
        speed = 0.0f;
        delay -= game_pictureTime;
        if (delay < 0.0f)
            isOver = true;
    }

    up = turnTowards(&up, &tilt, turnSpeed * game_pictureTime);

    /* Compare it with the tilt and with straight up, without w. */
    s128 upHigh = m2c_ee_ppacw_bits(0.0f, up);
    /* matching device: the registers of the tilt and of its upper half, which is packed after the one of the up vector. */
    register s128 goal asm("t2") = tilt.quad;
    register s128 goalHigh asm("t4");
    asm("ppacw %0,%1,%2" : "=r"(goalHigh) : "r"(0.0f), "r"(goal), "r"(upHigh));
    m2c_ee_v4si goalWords = joinHalves(goalHigh, goal);
    m2c_ee_v4si upWords = joinHalves(upHigh, up);
    s128 straight = upQuad();
    m2c_ee_v4si straightWords = joinHalves(m2c_ee_ppacw_bits(0.0f, straight), straight);
    m2c_ee_v4si asGoal = __builtin_mips5900_pceqw(upWords, goalWords);
    m2c_ee_v4si asStraight = __builtin_mips5900_pceqw(upWords, straightWords);
    s32 isStraight = allEqual(asStraight, asGoal);
    s32 isTilted = allEqual(asGoal, isStraight);
    /* matching device: turn the first answer into a bool after the second one is there. */
    asm("" : "+r"(isStraight) : "r"(isTilted));
    bool isUpright = isStraight;
    if (isTilted)
        tilt = upQuad();
    if (isOver) {
        if (isUpright)
            enemy_ActionMachine_dispatch(machine, ACTION_COMPLETE);
    }

    Floats next = add(floats(position), scale(scale(floats(direction), speed), game_pictureTime));
    riseSpeed += riseAcceleration * game_pictureTime;
    position = add(next, scale(scale(upVector(), riseSpeed), game_pictureTime));
    Puppet_setPosition(puppet, &position);
    setUp(puppet, up);
    return 0;
}

}
