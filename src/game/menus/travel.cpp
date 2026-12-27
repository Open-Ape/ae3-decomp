/*
 * What the game asks about its progress and what changes it; the travel station and the menus are the main users. In front of it
 * stand two other subjects: the place to aim at on an object, and what an enemy can see. The header explains where the progress is
 * kept.
 */
#include "game/menus/travel.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/game/world_info.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pairs __attribute__((vector_size(16)));

/* matching device: the constant vector register (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct MatrixRows {
    u128 row[4];                    /* the fourth is the position */
};

struct Matrix : MatrixRows {
    Matrix();
    Matrix(u128 x, u128 y, u128 z, u128 position);
};

/* What Entity (game/entity.h) looks like for this file: its own vector type does not go together with simd::Vector here. */
struct Entity {
    struct Table {
        void *functions[3];
        s32 (*getMatrix)(Entity *, u128 point, MatrixRows *out);
    } *table;
    simd::Octaword name;            /* 0x10 */
    Vec position;                   /* 0x30 */
};

/* What LineHit_construct found on a line. */
struct LineHit {
    u128 point, normal;
    u8 pad20[0xC];
    u8 isHit;                       /* 0x2C */
};

/* The debug drawing. One object for the program, made on first use. */
struct DebugDraw;
extern "C" void DbgDraw_construct(DebugDraw *) throw();

struct DebugDraw {
    u8 data[0x10];
    DebugDraw() { DbgDraw_construct(this); }
};

inline DebugDraw &debugDraw()
{
    static DebugDraw draw;
    return draw;
}

struct NamedValues;                 /* parts.h */

/* A name that is known when the game is compiled. */
union Name32 {
    char text[32];
    simd::Octaword name;
};

/* The monkeys of a stage; StageMonkeyList_construct makes the list. */
struct StageMonkey {
    s32 number;                     /* in PlayerStatus::caught */
    s32 unknown_04;
};

struct StageMonkeys {
    StageMonkey *monkeys;
    s32 count;

    StageMonkeys(const simd::Octaword &stage);
    ~StageMonkeys() { delete[] monkeys; }
};

/* The number of the monkeys of the whole game: how many there are and how many are caught, for each kind. */
struct MonkeyCounts {
    enum Kind { NORMAL = 1, SECRET = 2, BOSSES = 4 };

    s32 counts[7];
    s32 pad1C;
};

extern "C" {
extern PlayerStatus playerStatus;
extern f32 game_pictureTime;
extern StageInfo *worldInfo_stages;           /* the list of the stages */
extern s8 targetPoints_areMade;
extern u128 targetPoints[6];
extern s8 sightCone_outsideColorIsMade, sightCone_hiddenColorIsMade, sightCone_seenColorIsMade;
extern u128 sightCone_outsideColor, sightCone_hiddenColor, sightCone_seenColor;
extern s8 sightCylinder_outsideColorIsMade, sightCylinder_hiddenColorIsMade, sightCylinder_seenColorIsMade;
extern u128 sightCylinder_outsideColor, sightCylinder_hiddenColor, sightCylinder_seenColor;

f32 fastCos(f32);
f32 Vector_dot(Vec, Vec);                            /* scalar product */
void Matrix_construct(MatrixRows *);                       /* the matrix that changes nothing */
Matrix *Matrix_multiply(Matrix *result, const void *, const Matrix *);  /* product */
void Matrix_setRows(Matrix *, u128 x, u128 y, u128 z, u128 position);
/* Follows a line through the stage; kinds: 1 or 3 for a SightCone, 0 for a SightCylinder; probably what can stop it. */
void LineHit_construct(LineHit *, u128 from, u128 to, s32, s32 kinds, s32);

/* the debug drawing */
void DbgDraw_setDepthWrite(DebugDraw *, s32) throw();
void DbgDraw_setDepthTest(DebugDraw *, s32) throw();
void DbgDraw_addCylinder(DebugDraw *, const Matrix *, u128 color, s32);           /* a cylinder */
void DbgDraw_addWireSector(DebugDraw *, const Matrix *, u128 color, f32 angle);     /* a piece of one */

/* stages and monkeys */
simd::Octaword *stage_getAreaName() throw();                /* the name of the present area ("travel_a") */
AreaInfo *findArea(const simd::Octaword *area) throw();
StageInfo *findStage(const simd::Octaword *stage);
s32 findStageNumber(const simd::Octaword *stage) throw(); /* its number in the list */
/* How many monkeys of a stage are caught, and how many there are; withoutSecret leaves out those of the passwords. */
s32 stage_countCaughtMonkeys(const StageInfo *stage, u8 withoutSecret);
s32 stage_countMonkeys(const StageInfo *stage, u8 withoutSecret);
void StageMonkeyList_construct(StageMonkeys *result, const simd::Octaword *stage) throw();
void MonkeyCounts_construct(MonkeyCounts *);                     /* counts all */
s32 MonkeyCounts_getRemaining(MonkeyCounts *, s32 kinds);           /* how many are not caught */

/* named values */
NamedValues *getGameValues() throw();
NamedValues *getGlobalValues() throw();
NamedValues *getStageValues() throw();
NamedValues *getAreaValues() throw();                   /* the names that last as long as the present stage */
s32 Variables_getNumber(NamedValues *, const simd::Octaword &);
void Variables_setNumber(NamedValues *, const simd::Octaword &, s32);
simd::Octaword Variables_getText(NamedValues *, const simd::Octaword &) throw();
void Variables_setText(NamedValues *, const simd::Octaword &, const simd::Octaword &) throw();
simd::Octaword Octaword_fromText(const char *) throw();

void PlayerStatus_setChips(PlayerStatus *, s32 chips);        /* sets the number of chips */
}

inline StageMonkeys::StageMonkeys(const simd::Octaword &stage) { StageMonkeyList_construct(this, &stage); }

static inline bool same(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

static inline bool isOther(const simd::Octaword &a, const simd::Octaword &b) { return !same(a, b); }
static inline bool isEmpty(const simd::Octaword &name) { return emptyName(name.lo) && emptyName(name.hi); }

/* ---- Vectors --------------------------------------------------------------------------------------------------------- */

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: read the low word of a vector as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v) { return getX((Vec)__builtin_mips5900_prot3w((Words)v)); }

static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline u128 withY(u128 v, f32 y)
{
    s128 xy;
    /* matching device: put y above x. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline u128 withW(u128 v, f32 w)
{
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(zw, v);
}

static inline Vec withoutHeight(Vec v)
{
    Pairs high = __builtin_mips5900_pcpyud((Pairs)v, (Pairs)v);
    Pairs low;
    /* matching device: put zero above x. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(0.0f), "r"(v));
    return (Vec)__builtin_mips5900_pcpyld(high, low);
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return getX(d);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec normalize(Vec v)
{
    Vec length = __builtin_mips5900_vmul(15, v, v, v);
    length = __builtin_mips5900_vaddbc(11, length, length, 2, length);
    length = __builtin_mips5900_vaddbc(15, length, length, 4, length);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, length, 1));
    length = __builtin_mips5900_vmulf(15, v, inverse, v);
    return length;
}

static inline bool less(f32 a, f32 b) { return a < b; }

inline Matrix::Matrix(u128 x, u128 y, u128 z, u128 position)
{
    Matrix_setRows(this, x, y, z, position);
}

/* A matrix that is copied as three integer registers and one vector register. */
struct TranslationMatrix {
    Words x, y, z;
    Vec position;

    TranslationMatrix() {}
    TranslationMatrix(const TranslationMatrix &m) { x = m.x; y = m.y; z = m.z; position = m.position; }
};

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    Matrix_multiply(&result, &a, &b);
    return result;
}

static inline Matrix operator*(const TranslationMatrix &a, const Matrix &b)
{
    Matrix result;
    Matrix_multiply(&result, &a, &b);
    return result;
}

static inline Matrix scaling(u128 scale)
{
    Matrix m;
    Vec s = (Vec)scale;
    m.row[0] = (u128)__builtin_mips5900_vsub(14, s, s, s);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, s, s, s);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, s, s, s);
    m.row[3] = (u128)unit;
    return Matrix(m);
}

static inline TranslationMatrix translation(u128 to)
{
    TranslationMatrix m;
    Matrix_construct((MatrixRows *)&m);
    /* The two masked moves write all four lanes. */
    Vec position;
    position = __builtin_mips5900_vmove(7, (Vec)to, position);
    position = __builtin_mips5900_vmove(8, unit, position);
    m2c_ee_v2di zero = (m2c_ee_v2di)(__int128_t)0;
    m2c_ee_v2di w = __builtin_mips5900_pcpyud(zero, (m2c_ee_v2di)__builtin_mips5900_prot3w((Words)unit));
    m2c_ee_v2di y = __builtin_mips5900_pcpyud(w, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.position = position;
    m.x = x;
    m.y = (Words)y;
    m.z = z;
    return TranslationMatrix(m);
}

extern "C" {

/* ---- Where to aim ---------------------------------------------------------------------------------------------------- */

/*
 * Used for everything that flies at an object or looks at it, mostly the player. The object is asked for the matrices of the
 * points in turn; the first one that it does not have ends the search.
 */
u128 entity_getNearestTargetPoint(Entity *self, u128 from)
{
    if (!targetPoints_areMade) {
        targetPoints[0] = *(const u128 *)"target0\0\0\0\0\0\0\0\0";
        targetPoints[1] = *(const u128 *)"target1\0\0\0\0\0\0\0\0";
        targetPoints[2] = *(const u128 *)"target2\0\0\0\0\0\0\0\0";
        targetPoints[3] = *(const u128 *)"target3\0\0\0\0\0\0\0\0";
        targetPoints[4] = *(const u128 *)"target4\0\0\0\0\0\0\0\0";
        targetPoints[5] = *(const u128 *)"target5\0\0\0\0\0\0\0\0";
        /* matching device: the guard is stored after the whole table. */
        *(volatile s8 *)&targetPoints_areMade = 1;
    }
    Vec up;                         /* (0, 10, 0), made part by part */
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    up = __builtin_mips5900_vmulf(15, up, 10.0f, up);
    u128 best = (u128)__builtin_mips5900_vadd(15, self->position, up, up);
    f32 nearest = 3.40282347e+38f;
    for (u32 i = 0; i < 6; i++) {
        MatrixRows matrix;
        Matrix_construct(&matrix);
        if (!(u8)self->table->getMatrix(self, targetPoints[i], &matrix))
            break;
        u128 position = matrix.row[3];
        Vec delta = __builtin_mips5900_vsub(15, (Vec)from, (Vec)position, delta);
        f32 distance = __builtin_sqrtf(Vector_dot(delta, delta));
        if (distance < nearest) {
            nearest = distance;
            best = position;
        }
    }
    return best;
}

/* ---- What an enemy sees ---------------------------------------------------------------------------------------------- */

static inline void construct(SightCone *self, s32 moreBlocks, f32 angle, f32 radius, f32 height, f32 middle)
{
    self->moreBlocks = moreBlocks;
    self->radius = radius;
    self->height = height;
    self->middle = middle;
    self->needsClearLine = true;
    self->angle = angle;
    if (angle >= 6.2831855f)
        self->cosine = -1.0f;
    else
        self->cosine = fastCos(angle * 0.5f);
}

void SightCone_construct_base(SightCone *self, s32 moreBlocks, f32 angle, f32 radius, f32 height, f32 middle)
{
    construct(self, moreBlocks, angle, radius, height, middle);
}

void SightCone_construct(SightCone *self, s32 moreBlocks, f32 angle, f32 radius, f32 height, f32 middle)
{
    construct(self, moreBlocks, angle, radius, height, middle);
}

/*
 * Is the target inside the cone, with nothing in between? `view` is the direction of the eye, of length 1. `isInside` tells the
 * first half of the answer: true also if something stands between the eye and the target.
 */
bool SightCone_canSee(const SightCone *self, u128 eye, u128 view, u128 target, bool *isInside)
{
    *isInside = false;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, (Vec)eye, delta);
    bool isTooHighOrLow = less(self->height, __builtin_fabsf(getY(delta) - self->middle));
    if (isTooHighOrLow)
        return false;
    Vec flat = withoutHeight(delta);
    f32 distance = __builtin_sqrtf(dot(flat, flat));
    if (distance > self->radius)
        return false;
    Vec direction = __builtin_mips5900_vmulf(15, flat, 1.0f / distance, flat);
    if (self->cosine > -1.0f) {
        bool isBesideIt = less(dot(direction, (Vec)view), self->cosine);
        if (isBesideIt)
            return false;
    }
    *isInside = true;
    if (self->needsClearLine) {
        LineHit line;
        LineHit_construct(&line, target, eye, 0, self->moreBlocks ? 3 : 1, 0);
        if (line.isHit)
            return false;
    }
    return true;
}

/*
 * SightCone_canSee that also draws the cone, if `draw` is set: green while the target is outside, yellow if it is inside but
 * hidden, red if it is seen. drawMode goes to the debug drawing (DbgDraw_setDepthWrite, DbgDraw_setDepthTest).
 */
s32 SightCone_canSeeAndDraw(const SightCone *self, u128 eye, u128 view, u128 target, u8 draw, u8 drawMode)
{
    bool isInside;
    s32 isSeen = SightCone_canSee(self, eye, view, target, &isInside);
    if (draw) {
        DebugDraw &debug = debugDraw();
        DbgDraw_setDepthWrite(&debug, drawMode);
        DbgDraw_setDepthTest(&debug, drawMode);

        Vec forward = normalize((Vec)withY(view, 0.0f));
        u128 up = withY(0, 1.0f);
        Vec offset = __builtin_mips5900_vmulf(15, (Vec)up, self->middle, (Vec)up);
        Vec center = __builtin_mips5900_vadd(15, (Vec)eye, offset, offset);
        Vec right = cross((Vec)up, forward);
        Matrix rotation(withW((u128)right, 0.0f), up, withW((u128)forward, 0.0f), (u128)unit);
        Matrix scale = scaling(makeVector(self->radius, self->height, self->radius, 1.0f));

        if (!sightCone_outsideColorIsMade) {
            sightCone_outsideColor = makeVector(0.0f, 1.0f, 0.0f, 0.4f);
            sightCone_outsideColorIsMade = 1;
        }
        if (!sightCone_hiddenColorIsMade) {
            sightCone_hiddenColor = makeVector(1.0f, 1.0f, 0.0f, 0.4f);
            sightCone_hiddenColorIsMade = 1;
        }
        if (!sightCone_seenColorIsMade) {
            sightCone_seenColor = makeVector(1.0f, 0.0f, 0.0f, 0.4f);
            sightCone_seenColorIsMade = 1;
        }
        u128 color = *(isSeen ? &sightCone_seenColor : (isInside ? &sightCone_hiddenColor : &sightCone_outsideColor));
        Matrix transform = translation((u128)center) * rotation * scale;
        DbgDraw_addWireSector(&debug, &transform, color, self->angle);
    }
    return isSeen;
}

void SightCylinder_construct_base(SightCylinder *self, f32 radius, f32 height)
{
    self->radius = radius;
    self->needsClearLine = true;
    self->height = height;
}

void SightCylinder_construct(SightCylinder *self, f32 radius, f32 height)
{
    self->radius = radius;
    self->needsClearLine = true;
    self->height = height;
}

/* As SightCone_canSee; the direction of the eye does not matter, and the line is followed with the kinds 0. */
bool SightCylinder_canSee(const SightCylinder *self, u128 eye, u128, u128 target, bool *isInside)
{
    *isInside = false;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, (Vec)eye, delta);
    f32 y = getY(delta);
    /* matching device: the height is taken from the vector before anything else is done with it. */
    asm("" : "+f"(y));
    bool isTooHighOrLow = less(self->height, __builtin_fabsf(y));
    if (isTooHighOrLow)
        return false;
    Vec flat = withoutHeight(delta);
    f32 distance = __builtin_sqrtf(dot(flat, flat));
    if (distance > self->radius)
        return false;
    *isInside = true;
    if (self->needsClearLine) {
        LineHit line;
        LineHit_construct(&line, target, eye, 0, 0, 0);
        if (line.isHit)
            return false;
    }
    return true;
}

/* As SightCone_canSeeAndDraw, with the same colors. */
s32 SightCylinder_canSeeAndDraw(const SightCylinder *self, u128 eye, u128 view, u128 target, u8 draw, u8 drawMode)
{
    bool isInside;
    s32 isSeen = SightCylinder_canSee(self, eye, view, target, &isInside);
    if (draw) {
        DebugDraw &debug = debugDraw();
        DbgDraw_setDepthWrite(&debug, drawMode);
        DbgDraw_setDepthTest(&debug, drawMode);

        Vec forward = normalize((Vec)withY(view, 0.0f));
        u128 up = withY(0, 1.0f);
        Vec right = cross((Vec)up, forward);
        Matrix rotation(withW((u128)right, 0.0f), up, withW((u128)forward, 0.0f), (u128)unit);
        Matrix scale = scaling(makeVector(self->radius, self->height * 2.0f, self->radius, 1.0f));

        if (!sightCylinder_outsideColorIsMade) {
            sightCylinder_outsideColor = makeVector(0.0f, 1.0f, 0.0f, 0.4f);
            sightCylinder_outsideColorIsMade = 1;
        }
        if (!sightCylinder_hiddenColorIsMade) {
            sightCylinder_hiddenColor = makeVector(1.0f, 1.0f, 0.0f, 0.4f);
            sightCylinder_hiddenColorIsMade = 1;
        }
        if (!sightCylinder_seenColorIsMade) {
            sightCylinder_seenColor = makeVector(1.0f, 0.0f, 0.0f, 0.4f);
            sightCylinder_seenColorIsMade = 1;
        }
        u128 color = *(isSeen ? &sightCylinder_seenColor
                              : (isInside ? &sightCylinder_hiddenColor : &sightCylinder_outsideColor));
        Matrix transform = translation(eye) * rotation * scale;
        DbgDraw_addCylinder(&debug, &transform, color, 0);
    }
    return isSeen;
}

/* ---- Monkeys that are left ------------------------------------------------------------------------------------------- */

/* A number, but not less than 0. */
static inline s32 atLeastZero(s32 value)
{
    u128 result;
    /* matching device: the maximum of packed words, of which the lowest is used. */
    asm("pmaxw %0,%1,%2" : "=r"(result) : "r"(value), "r"(0));
    /* matching device: take the lowest word. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(result));
    return value;
}

extern const Name32 NORMA_PROGRESS = {"stage_progress"};

/*
 * While the story is at this stage, only its norma has to be caught: a part of its monkeys. In every other stage all of them
 * count, also the secret ones that a password has let appear.
 */
s32 stage_countMonkeysToCatch(const StageInfo *stage)
{
    s32 caught = stage_countCaughtMonkeys(stage, 0);
    simd::Octaword progress = Variables_getText(getGameValues(), simd::Octaword(NORMA_PROGRESS.name));
    if (same((const simd::Octaword &)stage->name, progress))
        return atLeastZero(stage->norma - caught);
    return stage_countMonkeys(stage, 0) - caught;
}

s32 stage_countMonkeysToCatchByName(const simd::Octaword *stage)
{
    return stage_countMonkeysToCatch(findStage(stage));
}

/* The same for the stage where the player is. The time attack has a number of its own. */
s32 presentStage_countMonkeysToCatch()
{
    const StageInfo *stage = findArea(stage_getAreaName())->stage;
    if (!gameMode_isTimeAttack())
        return stage_countMonkeysToCatch(stage);
    s32 caught = stage_countCaughtMonkeys(stage, 0);
    return atLeastZero(stage->trialNorma - caught);
}

static inline s32 getStageNumber(const char *stage)
{
    simd::Octaword name = Octaword_fromText(stage);
    return findStageNumber(&name);
}

/* Is there a stage of the story in which every monkey is caught? The stages of the bosses do not count. */
s32 gameProgress_hasEmptyStage()
{
    const s32 first = getStageNumber("seaside");
    const s32 last = getStageNumber("space");
    for (s32 i = first; i <= last; ++i) {
        const StageInfo *stage = &worldInfo_stages[i];
        if (isBossStage(stage))
            continue;
        s32 all = stage_countMonkeys(stage, 0);
        if (all == stage_countCaughtMonkeys(stage, 0))
            return true;
    }
    return false;
}

/* ---- The mode of the present stage ----------------------------------------------------------------------------------- */

/* Each function has its own copy of the names it needs. */
extern const Name32 GAME_MODE = {"game_mode"};

s32 gameMode_get()
{
    NamedValues *values = getStageValues();
    simd::Octaword key = GAME_MODE.name;
    return Variables_getNumber(values, key);
}

extern const Name32 TRAVEL_STATION = {"travel"};

/* The station where the player chooses the next stage. */
bool presentStage_isTravelStation()
{
    const StageInfo *stage = findArea(stage_getAreaName())->stage;
    simd::Octaword travel = TRAVEL_STATION.name;
    return same((const simd::Octaword &)stage->name, travel);
}

extern const Name32 GAME_MODE_TUTORIAL = {"game_mode"};

/* A tutorial for a gadget or a costume. There are no monkeys to count there. */
s32 gameMode_isTutorial()
{
    NamedValues *values = getStageValues();
    simd::Octaword key = GAME_MODE_TUTORIAL.name;
    s32 mode = Variables_getNumber(values, key);
    return mode == GAME_TUTORIAL_BEFORE_STAGE || mode == GAME_TUTORIAL;
}

extern const Name32 GAME_MODE_BEFORE_STAGE = {"game_mode"};

/* The tutorial after which the chosen stage begins. The picture then fades in another way (StageClearing_fadeOut). */
s32 gameMode_isTutorialBeforeStage()
{
    NamedValues *values = getStageValues();
    simd::Octaword key = GAME_MODE_BEFORE_STAGE.name;
    return Variables_getNumber(values, key) == GAME_TUTORIAL_BEFORE_STAGE;
}

extern const Name32 KNIGHT_TUTORIAL = {"tb_kni"};
extern const Name32 SPAWN_TAG = {"player_spawn_tag"};

/*
 * The tutorial of the knight before the player has touched a place where he would appear again. The display of the energy, which
 * is hidden in tutorials, is shown there, and the quick change of the costume does not work.
 */
bool gameMode_isKnightTutorialStart()
{
    if (!gameMode_isTutorial())
        return false;
    const simd::Octaword *area = stage_getAreaName();
    if (isOther(*area, simd::Octaword(KNIGHT_TUTORIAL.name)))
        return false;
    NamedValues *names = getAreaValues();
    simd::Octaword spawn = Variables_getText(names, simd::Octaword(SPAWN_TAG.name));
    return isEmpty(spawn);
}

extern const Name32 GAME_MODE_TIME_ATTACK = {"game_mode"};

s32 gameMode_isTimeAttack()
{
    NamedValues *values = getStageValues();
    simd::Octaword key = GAME_MODE_TIME_ATTACK.name;
    return Variables_getNumber(values, key) == GAME_TIME_ATTACK;
}

extern const Name32 GAME_MODE_FREE_PLAY = {"game_mode"};

s32 gameMode_isFreePlay()
{
    NamedValues *values = getStageValues();
    simd::Octaword key = GAME_MODE_FREE_PLAY.name;
    return Variables_getNumber(values, key) == GAME_FREE_PLAY;
}

/* ---- How far the game is --------------------------------------------------------------------------------------------- */

/* The story is finished; all stages can be played again. */
s32 gameProgress_isSecondRound()
{
    return gameProgress_isAt("round2");
}

/* A game of survival mode. The scripts of the stages ask this with is_survival_mode. */
bool gameProgress_isSurvival()
{
    return gameProgress_isAt("survival");
}

extern const Name32 GAME_MODE_OF_GIRL = {"game_mode"};

/* The girl in an ordinary stage, not in survival mode. monkeyProfile_getMentality multiplies a value of the player by 1.25
 * then; senses_construct_base and senses_construct take a factor of 0.875. */
s32 player_isGirlInStory()
{
    if (playerStatus.character == PLAYER_GIRL) {
        NamedValues *values = getStageValues();
        simd::Octaword key = GAME_MODE_OF_GIRL.name;
        if (Variables_getNumber(values, key) == GAME_STORY)
            return !gameProgress_isSurvival();
    }
    return false;
}

/* Can the player transform at all? */
s32 player_hasAnyCostume()
{
    PlayerStatus *player = &playerStatus;
    for (s32 i = 1; i < COSTUME_PLACES; ++i) {
        if (player->items.costumes[i] == ITEM_OWNED)
            return true;
    }
    return false;
}

extern const Name32 PRESENT_PROGRESS = {"stage_progress"};
extern const Name32 TOMO = {"tomo"};
extern const Name32 SPACE = {"space"};

/*
 * The player is in the stage "tomo" or "space", and the story is there too. These two do not end with the last monkey: something
 * else follows in the stage (probably a boss), so nothing celebrates it.
 */
bool presentStage_isTomoOrSpaceInStory()
{
    const simd::Octaword *stage = (const simd::Octaword *)&findArea(stage_getAreaName())->stage->name;
    simd::Octaword progress = Variables_getText(getGameValues(), simd::Octaword(PRESENT_PROGRESS.name));
    if (isOther(*stage, progress))
        return false;
    simd::Octaword tomo, space;
    return same(progress, tomo = TOMO.name) || same(progress, space = SPACE.name);
}

/* Enough monkeys are caught, and the stage ends with that. */
s32 presentStage_isCleared()
{
    s32 isCleared = false;
    if (!presentStage_isTomoOrSpaceInStory())
        isCleared = presentStage_countMonkeysToCatch() == 0;
    return isCleared;
}

/* ---- Changes of the progress ----------------------------------------------------------------------------------------- */

/* A name as an argument: each one is a copy of its own, which lasts until the end of the statement. */
struct NameArgument : simd::Octaword {
    NameArgument(const simd::Octaword &name) : simd::Octaword(name) {}
    NameArgument(const NameArgument &name) : simd::Octaword(name) {}
};

static inline bool isSet(NamedValues *values, NameArgument key) { return (u8)Variables_getNumber(values, key); }

static inline bool isOff(NamedValues *values, const simd::Octaword &key)
{
    /* matching device: turned round by calculation; with ! the compiler would merge it with the branch behind it. */
    return (u8)Variables_getNumber(values, key) ^ 1;
}

static inline void switchOn(NamedValues *values, NameArgument key)
{
    /* matching device: set the number before the table. */
    register s32 on asm("a2") = 1;
    Variables_setNumber(values, key, on);
}

/* The names of the passwords, and what they switch on in the saved game. */
extern const Name32 PASSWORD_APE_0 = {"passwd_ape0"};
extern const Name32 SECRET_MONKEY_0 = {"secret_monkey_0"};
extern const Name32 PASSWORD_APE_1 = {"passwd_ape1"};
extern const Name32 SECRET_MONKEY_1 = {"secret_monkey_1"};
extern const Name32 PASSWORD_APE_2 = {"passwd_ape2"};
extern const Name32 SECRET_MONKEY_2 = {"secret_monkey_2"};
extern const Name32 PASSWORD_APE_3 = {"passwd_ape3"};
extern const Name32 SECRET_MONKEY_3 = {"secret_monkey_3"};
extern const Name32 PASSWORD_APE_4 = {"passwd_ape4"};
extern const Name32 SECRET_MONKEY_4 = {"secret_monkey_4"};
extern const Name32 PASSWORD_APE_5 = {"passwd_ape5"};
extern const Name32 SECRET_MONKEY_5 = {"secret_monkey_5"};
extern const Name32 PASSWORD_APE_6 = {"passwd_ape6"};
extern const Name32 SECRET_MONKEY_6 = {"secret_monkey_6"};
extern const Name32 PASSWORD_APE_7 = {"passwd_ape7"};
extern const Name32 SECRET_MONKEY_7 = {"secret_monkey_7"};
extern const Name32 PASSWORD_APETHROW = {"passwd_apethrow"};
extern const Name32 PASSWORD_APEFIST = {"passwd_apefist"};
extern const Name32 PASSWORD_MGS = {"passwd_mgs"};
extern const Name32 PASSWORD_MGS_THEATER = {"passwd_mgs_theater"};
extern const Name32 SNAKE_FILM = {"conte_snake"};
extern const Name32 THEATER = {"theater_flag"};
extern const Name32 PASSWORD_RATCHET = {"passwd_ratchet"};
extern const Name32 PASSWORD_MILLIMON = {"passwd_millimon"};
#ifndef VERSION_SCPS_15096
extern const Name32 PASSWORD_PROGRESS = {"stage_progress"};
extern const Name32 PASSWORD_SURVIVAL = {"survival"};
#endif
extern const Name32 PASSWORD_CHIPS = {"passwd_chip_full"};
extern const Name32 PASSWORD_GADGETS = {"passwd_mecha_full"};
extern const Name32 PASSWORD_COSTUMES = {"passwd_costume_full"};

static inline simd::Octaword getName(NamedValues *values, NameArgument key) { return Variables_getText(values, key); }
static inline bool isNot(const simd::Octaword &a, NameArgument b) { return !same(a, b); }

/*
 * Gives a new game what the entered passwords stand for. The title menu keeps them until the console is switched off, so that
 * every game that is begun gets them; a game that is loaded gets them too.
 */
void passwords_applyToGame()
{
    enum { MOST_CHIPS = 9999 };
    NamedValues *passwords = getGlobalValues();
    NamedValues *values = getGameValues();
    PlayerStatus *player = &playerStatus;
    if (isSet(passwords, PASSWORD_APE_0.name))
        switchOn(values, SECRET_MONKEY_0.name);
    if (isSet(passwords, PASSWORD_APE_1.name))
        switchOn(values, SECRET_MONKEY_1.name);
    if (isSet(passwords, PASSWORD_APE_2.name))
        switchOn(values, SECRET_MONKEY_2.name);
    if (isSet(passwords, PASSWORD_APE_3.name))
        switchOn(values, SECRET_MONKEY_3.name);
    if (isSet(passwords, PASSWORD_APE_4.name))
        switchOn(values, SECRET_MONKEY_4.name);
    if (isSet(passwords, PASSWORD_APE_5.name))
        switchOn(values, SECRET_MONKEY_5.name);
    if (isSet(passwords, PASSWORD_APE_6.name))
        switchOn(values, SECRET_MONKEY_6.name);
    if (isSet(passwords, PASSWORD_APE_7.name))
        switchOn(values, SECRET_MONKEY_7.name);
    if (isSet(passwords, PASSWORD_APETHROW.name))
        player->collected[ITEM_APETHROW] = true;
    if (isSet(passwords, PASSWORD_APEFIST.name))
        player->collected[ITEM_APEFIST] = true;
    if (isSet(passwords, PASSWORD_MGS.name))
        player->collected[ITEM_MGS] = true;
    if (isSet(passwords, PASSWORD_MGS_THEATER.name)) {
        player->collected[ITEM_MGS_THEATER] = true;
        switchOn(values, SNAKE_FILM.name);
        switchOn(values, THEATER.name);
        player->caught[MGS_MONKEY_1] = true;
        player->caught[MGS_MONKEY_2] = true;
    }
    if (isSet(passwords, PASSWORD_RATCHET.name))
        player->collected[ITEM_RATCHET] = true;
    if (isSet(passwords, PASSWORD_MILLIMON.name))
        player->collected[ITEM_MILLIMON] = true;
#ifdef VERSION_SCPS_15096
    if (isSet(passwords, PASSWORD_CHIPS.name)) {
        if (player->chips < MOST_CHIPS)
            PlayerStatus_setChips(player, MOST_CHIPS);
    }
#else
    if (isNot(getName(values, PASSWORD_PROGRESS.name), PASSWORD_SURVIVAL.name)) {
        if (isSet(passwords, PASSWORD_CHIPS.name)) {
            if (player->chips < MOST_CHIPS)
                PlayerStatus_setChips(player, MOST_CHIPS);
        }
    }
#endif
    if (isSet(passwords, PASSWORD_GADGETS.name)) {
        for (s32 i = 0; i < GADGET_PLACES; ++i)
            player->items.gadgets[i] = ITEM_OWNED;
    }
    if (isSet(passwords, PASSWORD_COSTUMES.name)) {
        for (s32 i = 0; i < COSTUME_PLACES; ++i)
            player->items.costumes[i] = ITEM_OWNED;
    }
}

/* The club, if the player does not have it: on TRIANGLE, or on CROSS if there is something already. Called after the film
 * "scene02", before the first visit of the travel station. */
void player_giveClub()
{
    PlayerStatus *player = &playerStatus;
    if (player->items.gadgets[GADGET_CLUB] != ITEM_OWNED) {
        player->items.gadgets[GADGET_CLUB] = ITEM_OWNED;
        if (player->items.buttons[BUTTON_TRIANGLE] == GADGET_NONE)
            player->items.buttons[BUTTON_TRIANGLE] = GADGET_CLUB;
        else
            player->items.buttons[BUTTON_CROSS] = GADGET_CLUB;
    }
}

extern const Name32 ROUND_PROGRESS = {"stage_progress"};
extern const Name32 ROUND_PROGRESS_VALUE = {"round2"};
extern const Name32 ROUND_ENTERED = {"stage_progress_entered"};
extern const Name32 ROUND_ENTERED_VALUE = {"round2"};
extern const Name32 ROUND_NEXT_STAGE = {"next_stage_choice"};
extern const Name32 ROUND_NEXT_STAGE_VALUE = {"seaside"};

/* The copies take turns with two places on the stack from one call to the next. */
static inline void setName(NamedValues *values, const simd::Octaword &name, const simd::Octaword &text)
{
    simd::Octaword key = name;
    simd::Octaword value = text;
    Variables_setText(values, key, value);
}

/* After the film "scene08" at the end of the story: the stages can be played again, and the bosses fought once more. */
void gameProgress_beginSecondRound()
{
    PlayerStatus *player = &playerStatus;
    NamedValues *values = getGameValues();

    setName(values, ROUND_PROGRESS.name, ROUND_PROGRESS_VALUE.name);
    setName(values, ROUND_ENTERED.name, ROUND_ENTERED_VALUE.name);
    setName(values, ROUND_NEXT_STAGE.name, ROUND_NEXT_STAGE_VALUE.name);

    const char *bosses[] = {"boss1", "boss2", "boss3", "boss4", "boss5", "specter2", 0};
    for (s32 n = 0; bosses[n]; n++) {
        /* matching device: a name that is not used takes the upper place on the stack. */
        simd::Octaword spare;
        StageMonkeys list = StageMonkeys(Octaword_fromText(bosses[n]));
        for (s32 i = 0; i < list.count; i++)
            player->caught[list.monkeys[i].number] = false;
    }
}

extern const Name32 SURVIVAL_PROGRESS = {"stage_progress"};
extern const Name32 SURVIVAL_PROGRESS_VALUE = {"survival"};
extern const Name32 SURVIVAL_ENTERED = {"stage_progress_entered"};
extern const Name32 SURVIVAL_ENTERED_VALUE = {"survival"};
extern const Name32 SURVIVAL_STAGE = {"survival_progress"};
extern const Name32 SURVIVAL_STAGE_VALUE = {"zero"};

/* A new game of survival mode: it begins at the stage "zero" with all costumes and gadgets and no lives in
 * reserve. All versions but the Japanese one also take away the chips. */
void gameProgress_beginSurvival()
{
    PlayerStatus *player = &playerStatus;
    NamedValues *values = getGameValues();

    setName(values, SURVIVAL_PROGRESS.name, SURVIVAL_PROGRESS_VALUE.name);
    setName(values, SURVIVAL_ENTERED.name, SURVIVAL_ENTERED_VALUE.name);
    setName(values, SURVIVAL_STAGE.name, SURVIVAL_STAGE_VALUE.name);

    for (s32 i = 0; i < GADGET_PLACES; i++)
        player->items.gadgets[i] = ITEM_OWNED;
    for (s32 i = 0; i < COSTUME_PLACES; i++)
        player->items.costumes.state[i] = ITEM_OWNED;
    player->items.buttons[BUTTON_CROSS] = GADGET_NET;
    player->items.buttons[BUTTON_TRIANGLE] = GADGET_CLUB;
    player->items.buttons[BUTTON_SQUARE] = GADGET_HOOP;
    player->items.buttons[BUTTON_CIRCLE] = GADGET_FLYER;
    player->lives = 0;
#ifndef VERSION_SCPS_15096
    PlayerStatus_setChips(player, 0);
#endif
}

extern const Name32 PROGRESS = {"stage_progress"};

/* Is the story at this stage? Two values of "stage_progress" are no stages: "round2" and "survival". */
bool gameProgress_isAt(const char *stage)
{
    simd::Octaword progress = Variables_getText(getGameValues(), simd::Octaword(PROGRESS.name));
    return same(progress, Octaword_fromText(stage));
}

/* All monkeys and all bosses, but for the monkeys of the passwords and Specter in the stages "specter1" and "specter2". */
s32 gameProgress_hasCaughtAllMonkeys()
{
    MonkeyCounts monkeys;
    MonkeyCounts_construct(&monkeys);
    return MonkeyCounts_getRemaining(&monkeys, MonkeyCounts::NORMAL | MonkeyCounts::BOSSES) == 0;
}

extern const Name32 SHOP_VARIETY = {"shopin_variety"};
extern const Name32 SHOP_MUSIC = {"shopin_music"};
extern const Name32 SHOP_HOBBY = {"shopin_hobby"};
extern const Name32 SHOP_BOOK = {"shopin_book"};

/* The player has been in all four parts of the shop. Until then the station speaks about the shop more often (probably). */
s32 shop_hasVisitedAllParts()
{
    simd::Octaword key;
    NamedValues *values = getGameValues();
    key = SHOP_VARIETY.name;
    if (isOff(values, key))
        return false;
    key = SHOP_MUSIC.name;
    if (isOff(values, key))
        return false;
    key = SHOP_HOBBY.name;
    if (isOff(values, key))
        return false;
    key = SHOP_BOOK.name;
    return !isOff(values, key);
}

/* All costumes and gadgets, with club, net, hoop and flyer on the buttons. For the start at the last stage
 * (status_prepareForLastStage), a recorded demo (PlayDemo_start) and one other start of a stage (FieldScene_restart). */
void player_giveAllGear()
{
    PlayerStatus *player = &playerStatus;
    for (s32 i = 0; i < GADGET_PLACES; i++)
        player->items.gadgets[i] = ITEM_OWNED;
    for (s32 i = 0; i < COSTUME_PLACES; i++)
        player->items.costumes.state[i] = ITEM_OWNED;
    player->items.buttons[BUTTON_TRIANGLE] = GADGET_CLUB;
    player->items.buttons[BUTTON_CROSS] = GADGET_NET;
    player->items.buttons[BUTTON_SQUARE] = GADGET_HOOP;
    player->items.buttons[BUTTON_CIRCLE] = GADGET_FLYER;
}

/* For tests: only cinemaTitle_checkUnlockAllButtons calls it, while certain buttons are held. */
void gameProgress_catchAllMonkeys()
{
    for (s32 i = 0; i < MONKEYS; ++i)
        playerStatus.caught[i] = true;
}

static inline void setFlag(NamedValues *values, const simd::Octaword &key)
{
    /* matching device: set the number before the table. */
    register s32 on asm("a2") = 1;
    Variables_setNumber(values, key, on);
}

extern const Name32 OPENED_MONKEY_0 = {"secret_monkey_0"};
extern const Name32 OPENED_MONKEY_1 = {"secret_monkey_1"};
extern const Name32 OPENED_MONKEY_2 = {"secret_monkey_2"};
extern const Name32 OPENED_MONKEY_3 = {"secret_monkey_3"};
extern const Name32 OPENED_MONKEY_4 = {"secret_monkey_4"};
extern const Name32 OPENED_MONKEY_5 = {"secret_monkey_5"};
extern const Name32 OPENED_MONKEY_6 = {"secret_monkey_6"};
extern const Name32 OPENED_MONKEY_7 = {"secret_monkey_7"};

/* Lets the monkeys appear that otherwise need a password. Nobody calls it. */
void gameProgress_unlockSecretMonkeys()
{
    simd::Octaword key;
    NamedValues *values = getGameValues();
    key = OPENED_MONKEY_0.name;
    setFlag(values, key);
    key = OPENED_MONKEY_1.name;
    setFlag(values, key);
    key = OPENED_MONKEY_2.name;
    setFlag(values, key);
    key = OPENED_MONKEY_3.name;
    setFlag(values, key);
    key = OPENED_MONKEY_4.name;
    setFlag(values, key);
    key = OPENED_MONKEY_5.name;
    setFlag(values, key);
    key = OPENED_MONKEY_6.name;
    setFlag(values, key);
    key = OPENED_MONKEY_7.name;
    setFlag(values, key);
}

}
