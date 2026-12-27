/*
 * What a blow does to a monkey (stun.h): it steps back, falls down, is dizzy, or falls out of the air. And a plush monkey that
 * stands around in some stages (dummy_monkey.h).
 *
 * Seven functions of the original file stand apart. In stun/: KnockProcess::update, which matches only with -fno-gcse, and the
 * hits on a dizzy monkey, for the reason that is given there. Still in small sources of their own in src/m2c and src/cpp, because they
 * do not match yet when they are written with the classes of this file: monkeyProcess_createStun, the constructors of FallProcess and
 * DummyMonkeyEntity, and DizzyProcess::update (which needs -fforce-addr).
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/entity/parts.h"
#include "game/monkeys/dummy_monkey.h"
#include "game/monkeys/stun.h"
#include "game/monkeys/senses.h"
#include "game/player/settings.h"

using namespace simd;

/* What the kinds of hits do, from a table of the game. */
struct HitRow {
    u8 pad00[0x18];
    f32 unknown_18;             /* how long a monkey lies on the ground for a power of 10, in seconds */
};

extern "C" {
const HitRow *findHitKind(u128 kind);
s32 SHandle_isAlive(s32 sound);               /* the sound still plays; only the low byte counts */
void sound_stop(s32 sound, s32 a);       /* ends it */
void effects_playAt(void *effect, const Octaword *name, u128 position);  /* starts an effect */
void *getMotionTable();                      /* the list of all motions */
const Octaword *MotionTable_getName(void *motions, s32 number);               /* the name of a motion */
}

/* Makes an object in memory that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

/* A hit as five times 16 bytes, for a copy that reads and writes in turns. */
struct HitWords {
    u128 words[5];
};

namespace monkey {

/* A name in a list that is filled when the function runs for the first time. */
struct ListedName {
    u128 halves[2];

    ListedName(const NameText &text)
    {
        const ListedName &other = (const ListedName &)text;
        halves[0] = other.halves[0];
        halves[1] = other.halves[1];
    }
};

/* A name as a value of its own. A union, because then the compiler reads the model only after the name is written. */
union CopiedName {
    s128 halves[2];
    char text[32];

    CopiedName(const NameText &name)
    {
        const s128 *from = (const s128 *)&name;
        halves[0] = from[0];
        halves[1] = from[1];
    }
    operator const Octaword &() const { return *(const Octaword *)this; }
};

static inline bool isSame(const Octaword &a, const Octaword &b) { return EQ128(a.lo, b.lo) && EQ128(a.hi, b.hi); }
static inline bool isOther(const Octaword &a, const Octaword &b) { return !isSame(a, b); }

static inline bool isCostume(s32 costume) { return playerStatus.costume == costume; }

static inline s32 playSound(const Octaword &sound, u128 position)
{
    return sound_playAt(&sound, position, 64, 64, 0, 0, 0, 1.0f);
}

static inline void playMotion(Model *model, const Octaword &motion)
{
    if (Puppet_setMotion(model, &motion, 0, 0, 0.0f))
        Puppet_applyMotions(model);
}

inline KnockProcess::KnockProcess(Body *body, u128 direction, s32 strength, f32 lying)
{
    this->body = body;
    this->direction = direction;
    bool own = false;
    this->strength = strength;
    bool *flag = &byCostume;
    if (!strength && (isCostume(COSTUME_COWBOY) || isCostume(COSTUME_KUNGFU)))
        own = true;
    *flag = own;
    this->lying = lying;
    motion.model = 0;
    step = 0;
    triangle = 0;
}

inline DizzyProcess::DizzyProcess(Body *body, f32 seconds)
{
    motion.model = 0;
    begin(&DizzyProcess::stagger);
    sound = 0;
    remaining = seconds;
    this->body = body;
}

extern "C" {

Process *monkeyProcess_createFlinch(Body *body, u128 direction)
{
    return new KnockProcess(body, direction, KNOCK_LIGHT, 0.0f);
}

Process *monkeyProcess_createKnockDown(Body *body, u128 direction)
{
    return new KnockProcess(body, direction, KNOCK_DOWN, 0.0f);
}

Process *monkeyProcess_createDizzy(Body *body, f32 seconds)
{
    return new DizzyProcess(body, seconds);
}

Process *monkeyProcess_createFall(Body *body, u8 stuns)
{
    return new FallProcess(body, stuns);
}

}

DizzyProcess::~DizzyProcess()
{
    if ((u8)SHandle_isAlive(sound))
        sound_stop(sound, 1);
}

s32 DizzyProcess::stagger(StopWish stop)
{
    MotionPlayer *motion = &this->motion;
    Model *model = body->model;
    if (!motion->model) {
        *motion = MonkeyMotion_construct(model, NAME("ape_nrm_dmgpiyo_b"), 1.0f);
        monkey_playHurtSounds(*(u128 *)&model->position);
    } else if (MonkeyMotion_isOver(motion)) {
        motion->model = 0;
        change(&DizzyProcess::seeStars);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 DizzyProcess::seeStars(StopWish stop)
{
    static const NameText MOTION = {"ape_nrm_piyo1_b"}, SOUND = {"COM2_Saru_PiyoPiyo"}, STARS = {"fx_ape_emotion_piyo"};
    MotionPlayer *motion = &this->motion;
    Body *body = this->body;
    Model *model = body->model;
    if (!this->motion.model) {
        *motion = MonkeyMotion_construct(body->model, CopiedName(MOTION), 1.0f);
        u128 position = *(u128 *)&model->position;
        sound = playSound(CopiedName(SOUND), position);
    }
    remaining -= game_pictureTime;
    if (remaining <= 0.0f) {
        this->motion.model = 0;
        sound_stop(sound, 1);
        change(&DizzyProcess::wakeUp);
        return monkeyProcess_update(this, stop);
    }
    /* New stars each time the motion begins. */
    if (MonkeyMotion_getTime(motion) < game_pictureTime)
        monkeyBody_showEmotion(body, CopiedName(STARS));
    return PROCESS_RUNS;
}

s32 DizzyProcess::wakeUp(StopWish)
{
    MotionPlayer *motion = &this->motion;
    s32 result;
    if (!motion->model) {
        static const NameText name = {"ape_nrm_piyo9_b"};
        *motion = MonkeyMotion_construct(body->model, CopiedName(name), 1.0f);
        result = PROCESS_RUNS;
    } else {
        result = MonkeyMotion_isOver(motion) ? PROCESS_DONE : PROCESS_RUNS;
    }
    return result;
}

/* The process in memory that is there already: then its values are read in the order in which they stand. */
static inline void construct(KnockProcess *memory, Body *body, u128 direction, s32 strength, f32 lying)
{
    new (memory) KnockProcess(body, direction, strength, lying);
}

static inline bool isDazedAtOnce()
{
    return stage_isSnakeGame() ? true : playerStatus.costume != COSTUME_NORMAL;
}

/*
 * With stamina left it only steps back. Without, it falls and lies on the ground for a time that grows with the power of the hit,
 * unless it is mad. If the player wears a costume, and in the stages of Mesal Gear, it is dizzy instead, 1.5 to 8 seconds, and
 * no longer mad. Until all that is over it notices nothing.
 */
s32 StunProcess::update(StopWish stop)
{
    Task *task = &this->task;
    Body *body = this->body;
    Senses *senses = body->senses;
    if (!task->process) {
        f32 zero = 0.0f;
        senses_switchOff(senses);
        monkeyBody_setMood(body, MOOD_AFRAID);
        if (body->stamina <= zero) {
            if (isDazedAtOnce()) {
                Body *current = this->body;
                monkeyBody_resetMentality(current);
                monkeyBody_endMadness(current);
                loseGadget();
                f32 weight = power * 0.19999999f;
                f32 seconds = weight * weight + 1.5f;
                monkeyTask_start(task, monkeyProcess_createDizzy(current, seconds <? 8.0f));
                goto started;
            }
            /* matching device: the original loads the number again here. */
            zero = 0.0f;
            asm("" : "+f"(zero));
            if (!(zero < body->madness)) {
                f32 lying = findHitKind(kind)->unknown_18 * power * 0.099999994f;
                loseGadget();
                KnockProcess *next = (KnockProcess *)_Znwj(sizeof(KnockProcess));
                construct(next, this->body, direction, KNOCK_DOWN, lying);
                this->task.start(next);
                goto started;
            }
        }
        static const KeyText low = {"low"};
        KnockProcess *next = (KnockProcess *)_Znwj(sizeof(KnockProcess));
        construct(next, this->body, direction, nameDifference(kind, low) ? KNOCK_LIGHT : KNOCK_LOW, zero);
        this->task.start(next);
    }
started:
    s32 result = monkeyProcess_update(this->task.process, stop);
    if (result)
        senses_switchOn(senses);
    return result;
}

s32 FallProcess::fall(StopWish stop)
{
    Body *body = this->body;
    Model *model = body->model;
    Senses *senses = body->senses;
    struct {
        Ground ground;
        u8 pad20[0x20];
    } below;
    Octaword name;
    if (!task.process) {
        const char *jump;
        monkeyBody_setMood(body, MOOD_AFRAID);
        monkey_playHurtSounds(*(u128 *)&model->position);
        u128 point = MonkeyGround_findFarBelow(&below.ground, *(u128 *)&model->position);
        if (stuns) {
            jump = "blowup_stun";
        } else if (monkey_isWater(point)) {
            point = withY(point, monkey_getWaterHeight(point));
            body->place = PLACE_WATER;
            jump = "fall_water";
        } else {
            jump = "fall";
            /* It wants to know what has thrown it down: it will look 50 behind it. */
            if (!senses_getAlarm(senses) && !senses_isSuspicious(senses))
                senses_suspect(senses, bits(sub(model->position, scale(model->direction, 50.0f))));
        }
        new (&name) Octaword(Octaword_fromText(jump));
        task.start(monkeyProcess_createJump(body, (Vector)point, monkeyJump_find(name)));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        if (body->place == PLACE_WATER) {
            static const NameText splash = {"fx_com_intowater"}, noise = {"COM2_Jump_Water"};
            struct {
                s32 number;
            } __attribute__((aligned(16))) effect;
            struct EffectName {
                u64 words[4];
            } __attribute__((aligned(16))) copy;
            copy = *(const EffectName *)&splash;
            name = splash;
            effects_playAt(&effect, (const Octaword *)&copy, *(u128 *)&model->position);
            u128 position = *(u128 *)&model->position;
            name = noise;
            sound_playAt(&name, position, 64, 64, 0, 0, 0, 1.0f);
        }
        if (stuns) {
            change(&FallProcess::seeStars);
            return monkeyProcess_update(this, stop);
        }
        return PROCESS_DONE;
    }
    return PROCESS_RUNS;
}

/* Lies there and sees stars until it is hit. */
s32 FallProcess::seeStars(StopWish stop)
{
    Body *body = this->body;
    Model *model = body->model;
    if (wasHit) {
        sound_stop(sound, 1);
        change(&FallProcess::flyAway);
        return monkeyProcess_update(this, stop);
    }
    playMotion(model, NAME("ape_nrm_piyo1_b"));
    Puppet_getMotionLength(model, 0, 0);
    if (!(u8)SHandle_isAlive(sound)) {
        u128 position = *(u128 *)&model->position;
        sound = playSound(NAME("COM2_Saru_PiyoPiyo"), position);
    }
    if (model->time < game_pictureTime)
        monkeyBody_showEmotion(body, NAME("fx_ape_emotion_piyo"));
    return PROCESS_RUNS;
}

s32 FallProcess::flyAway(StopWish stop)
{
    Body *body = this->body;
    if (!task.process) {
        monkeyBody_noticeHit(body, &hit);
        task.start(new KnockProcess(body, *(u128 *)&hit.direction, KNOCK_DOWN, 0.0f));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        monkeyBody_findTriangle(body, 0);
        return PROCESS_DONE;
    }
    return PROCESS_RUNS;
}

static inline Vector normalizeWay(Vector way)
{
    /* matching device: the register of the original. */
    register Vector v asm("vf2") = way;
    Vector d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* By reference, so that the call does not end the calling function with a jump. */
static inline void throwGadget(Body *body, const Vector &way) { monkeyBody_throwGadgetTo(body, bits(way)); }

/* The net or the club that it carries flies away, in the direction of the blow. */
void StunProcess::loseGadget()
{
    Body *body = this->body;
    u128 way;
    if (!monkeyBody_canThrowGadget(body))
        return;
    way = direction;
    if (sameNameAsm3(way, 0))
        way = *(u128 *)&body->model->direction;
    MonkeyGadget_showDrop(body->gadget);
    throwGadget(body, normalizeWay((Vector)way));
}

FallProcess::~FallProcess()
{
    if ((u8)SHandle_isAlive(sound))
        sound_stop(sound, 1);
}

s32 FallProcess::update(StopWish stop)
{
    return updateStep<FallProcess>(step, this, task, stop);
}

/* One of three motions for blows of the cowboy or of the kung-fu fighter, never the same one twice in a row. */
const Octaword *KnockProcess::chooseMotion()
{
    static const NameText SHOT1 = {"ape_cow_shot1_b"}, SHOT2 = {"ape_cow_shot2_b"}, SHOT3 = {"ape_cow_shot3_b"};
    static const NameText BLOW1 = {"ape_kfu_dmg1_b"}, BLOW2 = {"ape_kfu_dmg2_b"}, BLOW3 = {"ape_kfu_dmg3_b"};
    static const ListedName cowboy[3] = {SHOT1, SHOT2, SHOT3};
    static const ListedName kungFu[3] = {BLOW1, BLOW2, BLOW3};
    const Octaword *motions = (const Octaword *)(isCostume(COSTUME_COWBOY) ? cowboy : kungFu);
    s32 number = body->model->motion;
    const Octaword *current = MotionTable_getName(getMotionTable(), number);
    const Octaword *next;
    do {
        next = &motions[Random_int(gameRandom, 0, 3)];
    } while (!isOther(*next, *current));
    return next;
}

}

/* The plush monkey. */

extern "C" {
void Puppet_destruct(monkey::Model *self);                /* its destructor */
void Puppet_show(monkey::Model *self, s32 shown);
void Puppet_preDraw(monkey::Model *self);                /* puts the model where it is now, for this frame */
Matrix *Puppet_getMatrix(monkey::Model *self);             /* its matrix */
void Puppet_setMatrix(monkey::Model *self, const Matrix *place);
void Puppet_update(monkey::Model *self);                /* plays its motion on by one frame */
void transmitters_add(s32 kind, const Octaword *name, const Matrix *place);    /* a place for the hit test of the player's aim */
Entity *entities_find(const Octaword *name);
Entity *EntityHandle_get(const EntityHandle *handle);      /* the object of a handle */
Entity *getGenie();                                /* the genie */

}

inline OwnModel::~OwnModel() { Puppet_destruct(this); }

extern "C" {
DummyMonkeyEntity *DummyMonkeyEntity_create(const Octaword &name, u128 position, u128 direction, const Octaword *carrier)
{
    return new DummyMonkeyEntity(name, position, direction, carrier);
}
}

DummyMonkeyEntity::~DummyMonkeyEntity() throw()
{
}

void DummyMonkeyTrigger::set(s32 on)
{
    this->on = on;
}

void DummyMonkeyPart::setHold(u128 name, const Matrix *matrix)
{
    place = *matrix;
    moved = true;
}

void DummyMonkeyPart::capture(s32 way, const Matrix *matrix)
{
    place = *matrix;
    moved = true;
}

void *DummyMonkeyEntity::query(u128 part)
{
    static const KeyText monkey = {"monkey"}, trigger = {"Trigger"};
    if (sameNameAsm3(part, monkey))
        return &this->part;
    if (nameDifference(part, trigger) == 0)
        return &this->trigger;
    return 0;
}

/* "target0": where shots aim at, 5 above its feet. */
bool DummyMonkeyEntity::getMatrix(u128 point, Matrix *out)
{
    static const KeyText target = {"target0"};
    if (EQ128(point, target)) {
        Vector height = scale(up(), 5.0f);
        monkey::matrix_fromPositionAndDirection(bits(add(model.position, height)), *(u128 *)&model.direction, out);
        return true;
    }
    return false;
}

/* A new blow counts once; 2 while it still shows the last one. */
s32 DummyMonkeyEntity::onHit(Entity *source, s32 shape, const Hit *hit)
{
    monkey::Hits *list = &hits;
    s32 isNew = monkey::boss_HitHistory_isNew(list, hit);
    s32 answer = 0;
    if (isNew) {
        s32 next = hits.next;
        s32 slot = list->next;
        hits.next = next == 7 ? 0 : next + 1;
        *(HitWords *)&list->entry[slot] = *(const HitWords *)hit;
        answer = 2;
        if (!hurt) {
            hurt = true;
            answer = 1;
        }
    }
    return answer;
}

/* A matrix as a value, for calculations with several of them. */
struct MatrixValue : Matrix {
    MatrixValue() { Matrix_construct(this); }
    MatrixValue(const MatrixValue &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
    MatrixValue &operator=(const MatrixValue &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
        return *this;
    }
};

/* A matrix that only moves; made in the registers for 128-bit numbers. */
static inline MatrixValue translation(Vector to)
{
    MatrixValue m;
    Vector position;
    position = __builtin_mips5900_vmove(7, to, position);
    position = __builtin_mips5900_vmove(8, vf0, position);
    u128 last = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)vf0));
    u128 y = m2c_ee_pcpyud(last, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    m.row[1] = y;
    m.row[3] = (u128)position;
    m.row[0] = x;
    m.row[2] = z;
    return MatrixValue(m);
}

/* The player aims at a point 6 above its feet. */
void DummyMonkeyEntity::preDraw()
{
    Matrix place;
    monkey::Model *model = &this->model;
    Puppet_preDraw(model);
    const Matrix *own = Puppet_getMatrix(model);
    MatrixValue middle = translation((Vector)makeVector(0.0f, 6.0f, 0.0f, 1.0f));
    Matrix_construct(&place);
    Matrix_multiply(&place, own, &middle);
    transmitters_add(1, &name, &place);
}

/* Starts a motion if it does not play yet; the result is how long it takes. */
static inline f32 play(monkey::Model *model, const Octaword *motion, s32 again)
{
    if (monkey::Puppet_setMotion(model, motion, again, 0, 0.0f))
        monkey::Puppet_applyMotions(model);
    return monkey::Puppet_getMotionLength(model, 0, 0);
}

/* The point (0, 0, 0) of the place where the net holds it. */
static inline Vector getOrigin(const DummyMonkeyEntity *self)
{
    /* matching device: the registers of the rows in the original. */
    register Vector row0 asm("vf2") = (const Vector &)self->part.place.row[0];
    register Vector row1 asm("vf3") = (const Vector &)self->part.place.row[1];
    register Vector row2 asm("vf5") = (const Vector &)self->part.place.row[2];
    register Vector row3 asm("vf4") = (const Vector &)self->part.place.row[3];
    Vector t = __builtin_mips5900_vmulbc(15, row0, vf0, 1, row0);
    t = __builtin_mips5900_vmaddbc(15, t, row1, vf0, 2, row1);
    t = __builtin_mips5900_vmaddbc(15, t, row2, vf0, 4, row2);
    return __builtin_mips5900_vmaddbc(15, t, row3, vf0, 8, row3);
}

/*
 * After the net has caught it, it goes like a real monkey (CapturedProcess in caught.cpp), a little faster:
 *
 *   0.0 to 0.3 s  it shakes
 *   0.3 to 0.9 s  it stands still
 *   0.9 to 1.3 s  it turns, becomes thin and four times as high
 *   1.3 s         it is gone
 */
void DummyMonkeyEntity::update()
{
    static const NameText STILL = {"itm_sarunui_wat_b"};
    static const KeyText PLAYER = {"player"};
    static const NameText HURT = {"itm_sarunui_dmg_b"}, DANCES = {"itm_sarunui_dnc_b"}, WAITS = {"itm_sarunui_wat_b"};
    f32 passed = game_pictureTime;
    Octaword name;
    if (part.caught) {
        if (time == 0.0f) {
            name = STILL;
            play(&model, &name, 0);
            monkey::Puppet_setContext(&model, 13);
            model.unknown_A1 = true;
        }
        f32 now = time + game_pictureTime;
        time = now;
        if (now < 0.3f) {
            f32 swing = fastSin(now * 5.23598719f) * 6.2831855f;
            f32 width = 1.25f - fastCos(swing) * 0.25f;
            f32 height = fastCos(swing) * 0.25f + 0.75f;
            *(u128 *)&model.scale = makeVector(width, height, width, 1.0f);
        } else if (now < 0.9f) {
            *(u128 *)&model.scale = makeVector(1.0f, 1.0f, 1.0f, 1.0f);
        } else if (now < 1.3f) {
            f32 end = (now - 0.9f) * 3.92699051f;       /* 0 to a quarter of a circle in 0.4 seconds */
            /* matching device: the register of the original. */
            register f32 c asm("$f0") = fastCos(end);
            c *= c;
            f32 width = c * 0.5f;
            c = fastCos(end);
            c *= c;
            f32 height = 4.0f - c * 3.0f;
            *(u128 *)&model.scale = makeVector(width, height, width, 1.0f);
            f32 angle = monkey::Puppet_getAngle(&model);
            angle += fastSin(end) * 25.132742f;
            monkey::Puppet_setAngle(&model, angle);
        } else {
            Puppet_show(&model, 0);
            Entity_kill(this);
        }
    } else {
        /* The Super Monkey does what calms monkeys near it (player_calmsMonkeys in senses.h).
         * matching device: the register of the original. */
        register bool isCalmed asm("t6");
        if (hurt || ({
            Entity *player = getPlayer();
            PlayerPart *part = (PlayerPart *)player->query(PLAYER);
            if (part->action() == 3 || part->action() == 4) {
                Vector distance = sub(player->position, position);
                isCalmed = Vector_dot(distance, distance) < 10000.0f;
            } else {
                isCalmed = false;
            }
            bool answer = isCalmed;
            asm("" : : "r"(isCalmed));
            answer; })) {
            name = HURT;
            f32 length = play(&model, &name, 1);
            hurt = false;
            remaining = length - passed;
        } else if (passed < remaining) {
            remaining -= passed;
        } else {
            remaining = 0.0f;
            if (seesGenie()) {
                name = DANCES;
                play(&model, &name, 0);
                TriggerBase *dancing = &trigger;
                dancing->set(true);
            } else {
                name = WAITS;
                play(&model, &name, 0);
            }
        }
        if (!followCarrier())
            floatOnWater();
    }
    if (part.moved) {
        part.moved = false;
        Vector origin = getOrigin(this);
        (u128 &)position = (u128)origin;
        Vector place = origin;
        monkey::Puppet_setPosition(&model, &place);
    }
    (u128 &)position = (u128 &)model.position;
    Puppet_update(&model);
}

/* The genie of the dancer is near enough. */
s32 DummyMonkeyEntity::seesGenie()
{
    static const KeyText name = {"genie"};
    Entity *genie = getGenie();
    if (!genie)
        return 0;
    GeniePart *part = (GeniePart *)genie->query(name);
    s32 near = 0;
    if (part && !(part->radius <= 0.0f))
        near = part->contains(*(u128 *)&position) & 0xFF;
    return near;
}

/* Sits on the point "snap" of its carrier. 0 if it has none. */
s32 DummyMonkeyEntity::followCarrier()
{
    static const KeyText snap = {"snap"};
    struct {
        Matrix matrix;
        Vector place;
    } work;
    /* matching device: the registers of the original. */
    register s32 follows asm("t6");
    s32 empty = 0;
    EntityHandle *slot = &carrierHandle;
    register DummyMonkeyEntity *self asm("s1") = this;
    const Octaword *name;
    asm("addiu %0,%1,224" : "=r"(name) : "r"(self));    /* &carrier */
    s32 first = EQ128_ZERO(carrier.lo);
    register EntityHandle *handle asm("a0") = slot;
    if (first)
        empty = EQ128_ZERO(self->carrier.hi) != 0;
    follows = 0;
    if (!(empty & 0xFF)) {
        /* matching device: the handle stays in its register. */
        asm("" : "+r"(handle));
        if (!EntityHandle_isValid(handle)) {
            EntityHandle_assign(slot, entities_find(name));
            if (!EntityHandle_isValid(slot))
                return 0;
        }
        Matrix_construct(&work.matrix);
        Entity *object = EntityHandle_get(slot);
        s32 found = object->getMatrix(snap, &work.matrix);
        register Vector *place asm("a1") = &work.place;
        follows = 0;
        if (found & 0xFF) {
            monkey::Model *model = &self->model;
            work.place = transform(work.matrix, vf0);
            monkey::Puppet_setPosition(model, place);
            /* matching device: the object keeps its register behind the call. */
            asm("" : : "r"(self));
            Vector forward;
            /* matching device: takes a register for the vector. */
            asm("" : "=j"(forward));
            forward = __builtin_mips5900_vsub(11, vf0, vf0, forward);
            forward = __builtin_mips5900_vaddbc(4, vf0, vf0, 8, forward);
            monkey::Puppet_setDirection(model, transform(work.matrix, forward));
            follows = 1;
        }
    }
    return follows;
}

static inline MatrixValue operator*(const MatrixValue &a, const MatrixValue &b)
{
    MatrixValue m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

/* makeVector with its two halves in the other order. */
static inline u128 makeRow(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((Words)zw, xy);
}

static inline MatrixValue turnAboutX(f32 angle)
{
    MatrixValue m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeRow(1.0f, 0.0f, 0.0f, 0.0f), y = simd_Vector_make(0.0f, c, s, 0.0f), z = simd_Vector_make(0.0f, -s, c, 0.0f),
         place = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = place;
    return MatrixValue(m);
}

static inline MatrixValue turnAboutZ(f32 angle)
{
    MatrixValue m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeRow(c, s, 0.0f, 0.0f), y = simd_Vector_make(-s, c, 0.0f, 0.0f), z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f),
         place = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = place;
    return MatrixValue(m);
}

static inline Vector cross(Vector a, Vector b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* matching device: only the low byte of the answer is tested. */
static inline bool isDry(u128 place) { return !((bool (*)(u128))monkey::monkey_isWater)(place); }
static inline void moveTo(monkey::Model *model, const u128 &place) { monkey::Puppet_setPosition(model, (const Vector *)&place); }

/* On water it goes up and down and sways, 1.4 to 4 deep. */
void DummyMonkeyEntity::floatOnWater()
{
    monkey::Model *model = &this->model;
    u128 place = *(u128 *)&this->model.position;
    if (isDry(place))
        return;
    floating += game_pictureTime;
    f32 surface = monkey::monkey_getWaterHeight(place);
    place = withY(place, surface - (fastSin(floating * 3.1f) + 2.1f) * 1.3f);
    MatrixValue pose;
    Vector above = up();
    u128 front = *(u128 *)&this->model.direction;
    pose.row[2] = front;
    pose.row[3] = place;
    pose.row[1] = (u128)above;
    Vector side = normalize(cross(above, (Vector)front));
    pose.row[0] = (u128)side;
    pose = pose * turnAboutX(fastSin(floating * 2.9f) * 0.2f);
    pose = pose * turnAboutZ(fastSin(floating * 2.1f) * 0.2f);
    moveTo(model, place);
    this->model.unknown_A1 = false;
    Puppet_setMatrix(model, &pose);
}
