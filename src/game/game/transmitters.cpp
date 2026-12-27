/*
 * The list of the things that the Monkey Radar can find, made anew in every frame, and the entry that the radar's camera follows.
 * Behind it: which gadget or costume the player gets before a new stage. include/game/game/transmitters.h explains both.
 */
#include "game/game/transmitters.h"
#include "demo_disc.h"
#include "game/game/play_status.h"
#include "game/game/watched_target.h"
#include "game/game/world_info.h"
#include "name_compare.h"

typedef simd::Octaword Name;
typedef simd::Floats Vector;

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register Vector unitW asm("vf0");

inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

/* A name with the two constructors of the original class: one that leaves it as it is and one that empties it. */
struct AreaName : Name {
    AreaName() {}
    AreaName(s32 zero)
    {
        lo = zero;
        hi = zero;
    }
};

struct Matrix {
    simd::Vector rows[4];

    Matrix();
};

/* The areas that were asked about, sorted by whether a monkey is left to catch there. The names stand one after the other; the
 * first empty one ends a list. */
struct MonkeyAreas {
    AreaName withMonkeys[16];
    AreaName withoutMonkeys[16];

    MonkeyAreas();
    bool hasMonkeys(const Name &area);
};

/* The entry that the camera of the radar follows, as the camera sees it. */
struct WatchedTransmitter : WatchedTarget {
    Matrix matrix;                  /* 0x10 */
    simd::Vector movement;          /* 0x50 */

    virtual simd::Vector getPosition();
    virtual simd::Vector getDirection();
    virtual simd::Vector getMovement();
};

extern "C" void free(void *) throw();

/* The entries of a frame: a vector of the C++ library, written out. */
struct TransmitterStorage {
    Transmitter *first, *last, *limit;

    TransmitterStorage() : first(0), last(0), limit(0) {}
    ~TransmitterStorage()
    {
        if (limit - first)
            free(first);
    }
};

struct TransmitterList : TransmitterStorage {
    inline ~TransmitterList();
    inline void push_back(const Transmitter &entry);
};

/* All that belongs to the transmitters of an area. */
struct Transmitters {
    TransmitterList list;           /* 0x000 */
    MonkeyAreas areas;              /* 0x010 */
    WatchedTransmitter watched;     /* 0x410 */
    union {                         /* 0x470: of the entry that is followed, or empty */
        Name watchedName;
        struct {
            m2c_ee_v4si lo, hi;
        } watchedWords;             /* matching device: the same for isIdle, which reads it as words */
    };

    Transmitters();
    bool isIdle() const { return emptyName((u128)watchedWords.lo) && emptyName((u128)watchedWords.hi); }
    Transmitter *findWatched(const Name &name);
    s32 accepts(s32 kind, const Name &name);
};                                  /* 0x490 */

/* A row of the table monkeyprofile.exdb. */
struct MonkeyProfile {
    u8 unknown_000[0x3B8];
    s32 number;                     /* 0x3B8: its place in PlayerStatus::captured */
};

/* A stage, the tutorial area that comes before it, and what is practised there. */
struct StageTutorial {
    const char *stage;
    const char *tutorial;
    s32 number;                     /* of the gadget or the costume; behind the last row that of "none" */
};

/* What a search in such a table finds. */
struct FoundTutorial {
    s32 number;
    Name tutorial;

    bool is(s32 other) const { return number == other; }
};

extern "C" {
extern Transmitters *transmitters_instance;
extern Transmitter *transmitters_list;

void vector_insert_Transmitter(TransmitterList *list, Transmitter *place, const Transmitter &entry);
void swap_TransmitterPointer(Transmitter **a, Transmitter **b);
void TransmitterList_destruct(TransmitterList *self);

simd::Vector multiplyMatrixVector(const simd::Vector *matrix, u128 point); /* the point transformed by the matrix */
void *configPool_findTable(const char *file, s32 type);        /* a table of the game */
s32 ExdbMonkeyProfile_getTypeName();                                    /* the number of the type MonkeyProfile */
MonkeyProfile *ExdbMonkeyProfile_findRow(void *table, Name name);   /* 0: there is no monkey with this name */
s32 area_countCaughtMonkeys(const Name *area);                    /* how many monkeys of the area are caught */
s32 area_countMonkeys(const Name *area);                    /* how many there are */

void findGadgetOfStage(FoundTutorial *out, const char *stage);
void findCostumeOfStage(FoundTutorial *out, const char *stage);

s32 strcmp(const char *, const char *);
Name Octaword_fromText(const char *text);

/* ValueTable::getName with the place for the name written out: the name is made where it stays. */
void ValueTable_getNameTo(Name *out, ValueTable *self, const Name &key) asm("Variables_getText");
}

/* A name that the program holds ready with all its 32 letters. */
union NameConstant {
    char text[32];
    Name name;
};

/* The costume of the monkey, which the player gets for the second round. */
enum { MONKEY_COSTUME = 7 };

static inline bool isSame(const Name &a, const Name &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

static inline bool isOther(const Name &a, const Name &b)
{
    return !isSame(a, b);
}

/* sameName in another spelling, for the lists of areas only. */
static inline s64 sameFirstHalf(u128 a, u128 b)
{
    s128 equal = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 mask = equal;
    u64 difference;
    /* matching device: the inversion stays one instruction. */
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(mask));
    s64 same = 0;
    if (difference == 0) {
        same = 1;
        mask = 0;       /* matching device: without use; the compiler turns the branch into a comparison only later. */
    }
    return same;
}

static inline bool isKnown(const Name &known, const Name &area)
{
    return sameFirstHalf(known.lo, area.lo) && sameName(known.hi, area.hi);
}

static inline bool isEnd(const Name &known)
{
    return sameFirstHalf(known.lo, 0) && emptyName(known.hi);
}

inline TransmitterList::~TransmitterList()
{
    for (Transmitter *entry = first; entry != last; ++entry)
        entry->~Transmitter();
}

inline void TransmitterList::push_back(const Transmitter &entry)
{
    if (last != limit) {
        new (last) Transmitter(entry);
        last++;
    } else {
        vector_insert_Transmitter(this, last, entry);
    }
}

extern "C" {

void transmitters_create()
{
    transmitters_instance = new Transmitters;
    transmitters_clear();
}

void transmitters_destroy()
{
    delete transmitters_instance;
    transmitters_instance = 0;
}

/* Before the objects are in preDraw, which is the first thing in a frame (FieldFrameBegin_update). The list also gives its memory back. */
void transmitters_clear()
{
    /* A new list that is swapped with the old one and then ends. Of the three swaps the compiler has written the first one out
     * here. matching device: therefore a list without a destructor, and its call as a function. */
    struct {
        Transmitter *first, *last, *limit;
        s32 unused[2];
    } old;
    old.first = 0;
    TransmitterList *list = &transmitters_instance->list;
    old.last = 0;
    old.limit = 0;
    old.first = list->first;
    list->first = 0;
    swap_TransmitterPointer(&old.last, &list->last);
    swap_TransmitterPointer(&old.limit, &list->limit);
    TransmitterList_destruct((TransmitterList *)&old);
    transmitters_list = 0;
    transmitters_count = 0;
}

/* Called from the preDraw of the objects. Monkeys that are caught and areas without monkeys are left out. */
void transmitters_add(s32 kind, const Name *name, const simd::Vector *matrix)
{
    Transmitters *self = transmitters_instance;
    if (self->accepts(kind, *name)) {
        Transmitter entry;
        entry.name = *name;
        entry.matrix[0] = matrix[0];
        entry.matrix[1] = matrix[1];
        entry.matrix[2] = matrix[2];
        entry.matrix[3] = matrix[3];
        entry.kind = kind;
        self->list.push_back(entry);
    }
}

}

/* Whether something belongs into the list: no monkey that is caught (or that monkeyprofile.exdb does not know), no way to an
 * area without monkeys. */
inline s32 Transmitters::accepts(s32 kind, const Name &name)
{
    if (kind == TRANSMITTER_MONKEY || kind == TRANSMITTER_HIDDEN_MONKEY) {
        MonkeyProfile *monkey = ExdbMonkeyProfile_findRow(configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName()), name);
        if (!monkey)
            return 0;
        return playerStatus.captured[monkey->number] ^ 1;
    }
    if (kind == TRANSMITTER_AREA)
        return areas.hasMonkeys(name);
    return true;
}

extern "C" {

/* From now on transmitters_getWatched is the entry with this name. The radar calls it in each frame in which it finds a monkey,
 * so its movement is 0 until the next transmitters_publish. */
void transmitters_watch(const Name *name)
{
    Transmitters *self = transmitters_instance;
    self->watchedName = *name;
    Transmitter *entry = self->findWatched(*name);
    self->watched.matrix.rows[0] = entry->matrix[0];
    self->watched.matrix.rows[1] = entry->matrix[1];
    self->watched.matrix.rows[2] = entry->matrix[2];
    self->watched.matrix.rows[3] = entry->matrix[3];
    self->watched.movement = (u128)0;
}

WatchedTarget *transmitters_getWatched()
{
    return &transmitters_instance->watched;
}

/* When all objects have been in preDraw (FieldFrameEnd_update): opens the list for the readers and lets the watched object follow its
 * entry. If the entry is gone, the watched object stays where it was and keeps its last movement. */
void transmitters_publish()
{
    Transmitters *self = transmitters_instance;
    transmitters_list = self->list.first;
    transmitters_count = self->list.last - self->list.first;
    const Name *name = &self->watchedName;
    if (self->isIdle())
        return;
    Transmitter *entry = self->findWatched(*name);
    if (entry) {
        u128 position = multiplyMatrixVector(entry->matrix, (u128)unitW);
        Vector before = (Vector)(u128)((WatchedTarget *)&self->watched)->getPosition();
        before = __builtin_mips5900_vsub(15, (Vector)position, before, before);
        self->watched.movement = before;
        self->watched.matrix.rows[0] = entry->matrix[0];
        self->watched.matrix.rows[1] = entry->matrix[1];
        self->watched.matrix.rows[2] = entry->matrix[2];
        self->watched.matrix.rows[3] = entry->matrix[3];
    }
}

Transmitter *transmitters_get(s32 index)
{
    return &transmitters_list[index];
}

/* The view through the camera of the radar asks in each frame whether its monkey is still there (MonkeyCamera_look). */
Transmitter *transmitters_find(const Name *name)
{
    for (s32 i = 0; i < transmitters_count; i++) {
        Transmitter *entry = &transmitters_list[i];
        if (isSame(entry->name, *name))
            return entry;
    }
    return 0;
}

/* matching device: the number is written through a union, before the name is read. */
union CostumeNumber {
    s32 number;
    u128 quad;
};

/*
 * What the player gets before the stage of `area`, if it is the newest one (stage_progress) and has not been entered yet; a demo
 * looks at neither. It is a gadget, a costume or nothing. The costume of the monkey comes with the second round, whatever the
 * area is, as long as the player does not have it.
 * matching device: always_inline, because both functions below have the whole of it.
 */
static inline void pickNewEquipment(NewEquipment *out, const Name *area) __attribute__((always_inline));
static inline void pickNewEquipment(NewEquipment *out, const Name *area)
{
    static const NameConstant stageProgress = { "stage_progress" };
    static const NameConstant secondRound = { "round2" };
    static const NameConstant monkeyTutorial = { "tb_saru" };
    static const NameConstant stageProgressEntered = { "stage_progress_entered" };
    Name progress, key, tutorial;
    FoundTutorial gadget, costume;
    PlayerStatus *status = &playerStatus;
    out->gadget = 0;
    out->costume = 0;
    out->tutorial.lo = 0;
    out->tutorial.hi = 0;
    ValueTable *values = getGameValues();
    ValueTable_getNameTo(&progress, values, key = stageProgress.name);
    if (isSame(progress, key = secondRound.name) && status->costumes[MONKEY_COSTUME] == POSSESS_NOT_YET) {
        const Name *name = &monkeyTutorial.name;
        ((CostumeNumber *)&out->costume)->number = MONKEY_COSTUME;
        u128 lo = monkeyTutorial.name.lo;
        u128 hi = name->hi;
        /* matching device: the second half is read first, and both before they are stored. */
        asm("" : "+r"(lo), "+r"(hi));
        tutorial.lo = lo;
        tutorial.hi = hi;
        out->tutorial = tutorial;
        return;
    }
    const Name *stage = &findArea(area)->stage->name;
    if (!isDemo()) {
        if (isOther(*stage, progress))
            return;
        ValueTable_getNameTo(&tutorial, values, key = stageProgressEntered.name);
        if (isSame(tutorial, progress))
            return;
    }
    findGadgetOfStage(&gadget, (const char *)stage);
    if (!gadget.is(GADGET_COUNT)) {
        out->gadget = gadget.number;
        out->tutorial = gadget.tutorial;
        return;
    }
    findCostumeOfStage(&costume, (const char *)stage);
    if (!costume.is(COSTUME_COUNT)) {
        out->costume = costume.number;
        out->tutorial = costume.tutorial;
    }
}

/* Nobody calls this one. */
void findNewEquipment_unused(NewEquipment *out, const Name *area)
{
    pickNewEquipment(out, area);
}

/* Called by the menu of the travel station when a stage is chosen (warpGate_choose). The menu then calls
 * giveNewEquipment and starts the tutorial area in place of the stage. */
void findNewEquipment(NewEquipment *out, const Name *area)
{
    pickNewEquipment(out, area);
}

/* Marks the gadget or the costume as owned. */
void giveNewEquipment(const NewEquipment *equipment)
{
    PlayerStatus *status = &playerStatus;
    if (equipment->gadget) {
        /* matching device: the address of the list first, then the number. */
        s32 *state = status->gadgets;
        state += equipment->gadget;
        *state = POSSESS_OWNED;
    } else if (equipment->costume) {
        s32 *state = status->costumes;
        state += equipment->costume;
        *state = POSSESS_OWNED;
    }
}

}

inline Transmitters::Transmitters()
{
    AreaName none(0);
    /* matching device: the original has 16 more bytes on its stack, whatever they were for. */
    u128 unused[1];
    watchedName = none;
}

/* The entry of this frame that is followed, or 0. The original gets a name too, but always looks for watchedName; both callers
 * pass the same. */
inline Transmitter *Transmitters::findWatched(const Name &)
{
    Transmitter *found, *entry = list.first;
    for (;;) {
        Transmitter *end = list.last;
        if (entry == end) {
            found = 0;
            /* matching device: the result is set to 0 before the way out that both cases share. */
            asm("" : "+r"(found));
            break;
        }
        s32 same = sameName(entry->name.lo, watchedName.lo) && sameName(entry->name.hi, watchedName.hi);
        found = entry++;
        if ((u8)same)
            break;
        /* matching device: keeps the jump back to the start apart from the way out. */
        asm("");
    }
    return found;
}

extern "C" {

void TransmitterList_destruct(TransmitterList *self)
{
    self->~TransmitterList();
}

void swap_TransmitterPointer(Transmitter **a, Transmitter **b)
{
    Transmitter *kept = *a;
    *a = *b;
    *b = kept;
}

}

inline MonkeyAreas::MonkeyAreas()
{
    for (s32 i = 0; i < 16; i++) {
        withoutMonkeys[i] = AreaName(0);
        withMonkeys[i] = AreaName(0);
    }
}

/* Whether there is a monkey to catch in this area. The monkeys are counted only the first time; the answer holds as long as the
 * player stays in the present area. There is no check for more than 16 areas. */
inline bool MonkeyAreas::hasMonkeys(const Name &area)
{
    s32 i, j;
    for (i = 0; i < 16; ++i) {
        const Name &known = withMonkeys[i];
        if (isKnown(known, area))
            return true;
        if (isEnd(known))
            break;
    }
    for (j = 0; j < 16; ++j) {
        const Name &known = withoutMonkeys[j];
        if (isKnown(known, area))
            return false;
        if (isEnd(known))
            break;
    }
    if (area_countCaughtMonkeys(&area) < area_countMonkeys(&area)) {
        (Name &)withMonkeys[i] = area;
        return true;
    }
    (Name &)withoutMonkeys[j] = area;
    return false;
}

inline simd::Vector WatchedTransmitter::getPosition()
{
    return multiplyMatrixVector(matrix.rows, (u128)unitW);
}

/* The z axis. */
inline simd::Vector WatchedTransmitter::getDirection()
{
    Vector axis;
    axis = __builtin_mips5900_vsub(11, unitW, unitW, axis);
    axis = __builtin_mips5900_vaddbc(4, unitW, unitW, 8, axis);
    return multiplyMatrixVector(matrix.rows, (u128)axis);
}

inline simd::Vector WatchedTransmitter::getMovement()
{
    return movement;
}

/* The gadget that comes before a stage. */
StageTutorial gadgetsOfStages[] = {
    { "woods", "tg_rad", 3 },           /* Monkey Radar */
    { "ciscocity", "tg_dsh", 4 },       /* hoop */
    { "studio", "tg_pac", 5 },          /* slingshot */
    { "halloween", "tg_oyo", 11 },      /* what the player holds while swimming */
    { "onsen", "tg_yon", 6 },           /* R.C. Car */
    { "heaven", "tg_ton", 7 },          /* Sky Flyer */
    { 0, 0, GADGET_COUNT }
};

/* The costume that comes before a stage. That of the monkey is not among them. */
StageTutorial costumesOfStages[] = {
    { "castle", "tb_kni", 1 },          /* knight */
    { "western", "tb_cow", 2 },         /* cowboy */
    { "edotown", "tb_nin", 3 },         /* ninja */
    { "arabian", "tb_ara", 4 },         /* magician */
    { "hong", "tb_kun", 5 },            /* kung-fu fighter */
    { "tomo", "tb_hro", 6 },            /* hero */
    { 0, 0, COSTUME_COUNT }
};

/* The row of a stage; only the number `none` is set if there is no such row. */
static inline void findTutorial(FoundTutorial *out, const StageTutorial *row, const char *stage, s32 none)
{
    for (; row->stage; ++row) {
        if (strcmp(stage, row->stage) == 0) {
            out->number = row->number;
            out->tutorial = Octaword_fromText(row->tutorial);
            return;
        }
    }
    out->number = none;
}

extern "C" {

/* GADGET_COUNT if no gadget comes before this stage. */
void findGadgetOfStage(FoundTutorial *out, const char *stage)
{
    findTutorial(out, gadgetsOfStages, stage, GADGET_COUNT);
}

/* COSTUME_COUNT if no costume comes before this stage. */
void findCostumeOfStage(FoundTutorial *out, const char *stage)
{
    findTutorial(out, costumesOfStages, stage, COSTUME_COUNT);
}

}
