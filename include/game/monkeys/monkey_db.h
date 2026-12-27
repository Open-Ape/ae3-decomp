#ifndef GAME_MONKEYS_MONKEY_DB_H
#define GAME_MONKEYS_MONKEY_DB_H

#include "game/entity.h"

/* The colours of the trousers, in the file as Japanese words. */
enum Trousers {
    TROUSERS_BLACK = 0,
    TROUSERS_BLUE = 1,
    TROUSERS_LIGHT_BLUE = 2,
    TROUSERS_GREEN = 3,
    TROUSERS_RED = 4,
    TROUSERS_WHITE = 5,
    TROUSERS_YELLOW = 6,
    TROUSERS_OTHER = 7          /* none, or another word */
};

/* What the player can read about a monkey. The names of the fields are the attributes of an element "m" in the file. */
struct MonkeyDescription {
    simd::Octaword animation;   /* 0x00: anim_f or anim_b: the motion in which the monkey is shown */
    simd::Octaword ability;     /* 0x20: abil: its weapon, a Japanese word (getAbilityNumber) */
    s32 index;                  /* 0x40: idx: as in monkeyprofile.exdb */
    s32 alert;                  /* 0x44: the four values that the player sees as bars: attention, */
    s32 speed;                  /* 0x48: spd: speed, */
    s32 aggression;             /* 0x4C: aggr: will to fight, */
    s32 madness;                /* 0x50: mad: how fast it loses its temper */
    s32 trousers;               /* 0x54: col: Trousers */
    s32 birthMonth, birthDay;   /* 0x58: birth: "4-12" */
    bool charm;                 /* 0x60: "true": it falls for the girl among the two players */

    /* The number of its weapon: 0 a scratch, ... 16 the spin attack; -1 for a word that is not in the list. */
    s32 getAbilityNumber() const;
};                              /* 0x70 */

/*
 * The list while the file is read: a std::deque. Only the files in src/game/monkeys/monkey_db/ are compiled with the headers of
 * the C++ library, for all others it is a block of bytes with the one function that they call.
 */
#ifdef MONKEY_LIST_IS_DEQUE
typedef std::deque<MonkeyDescription> MonkeyList;
#else
struct MonkeyList;
extern "C" void monkeyList_push_back(MonkeyList *self, const MonkeyDescription &monkey);
struct MonkeyList {
    s32 words[10];

    void push_back(const MonkeyDescription &monkey) { monkeyList_push_back(this, monkey); }
};
#endif

/* Reads an XML file and calls a method for each element. */
struct XmlReader {
    void *expat;                /* 0x04 */

    XmlReader();
    virtual ~XmlReader();
    virtual void startElement(const char *name, const char **attributes);
    virtual void endElement(const char *name);

    void read(const void *data, u32 size, s32 last);
};

struct MonkeyReader : XmlReader {
    bool front;                 /* 0x08: take anim_f, not anim_b */
    MonkeyList list;            /* 0x0C */

    MonkeyReader(bool front) : front(front) {}
    /* Built in where the list is a deque; otherwise in monkey_db/MonkeyReader_destruct.cpp. */
#ifdef MONKEY_READER_IS_BUILT_IN
    virtual ~MonkeyReader() {}
#else
    virtual ~MonkeyReader();
#endif
    virtual void startElement(const char *name, const char **attributes);
    virtual void endElement(const char *name) {}

    s32 getTrousers(const char *colour);
};

/* The list itself. The name is the original one, from a text in the game, and so are those of its parameters' types. */
class MonkeyDB {
public:
    enum ModeID { MODE_0, MODE_1, TEXTS_FRONT };

    MonkeyDB(const void *data, unsigned int size, ModeID mode);
    ~MonkeyDB();

    const MonkeyDescription *find(s32 index) const;
    /* The first monkey with this birthday, or the next one behind position. 0 for no more. */
    const MonkeyDescription *findByBirthday(s32 month, s32 day) const;
    const MonkeyDescription *findByBirthday(s32 month, s32 day, s32 *position) const;

    s32 count;
    MonkeyDescription *monkeys;
};

#endif
