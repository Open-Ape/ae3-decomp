/*
 * The list of all monkeys, read from an XML file on the disc: what the player can look up about each one (in the travel station,
 * in the calendar of the fortune teller, in the phone). What a monkey really does is in monkeyprofile.exdb (profile.h).
 */
#include "game/monkeys/monkey_db.h"
#include "game/monkeys/names.h"

using namespace simd;

extern "C" {
int strcmp(const char *a, const char *b);
int atoi(const char *text);
long strtol(const char *text, char **end, int base);
void Octaword_fromText(Octaword *self, const char *text) throw();     /* makes a name from a text */
void MemoryManager_free(void *memory);
}

/* A name that is made from a text, or an empty one. */
struct Word : Octaword {
    Word()
    {
        lo = 0;
        hi = 0;
    }
    Word(const char *text) { Octaword_fromText(this, text); }
};

/* 1 if the first halves of two names are the same. matching device: the store at the end, which nobody reads, keeps the compiler
 * from turning the branch into a calculation. */
static inline s64 sameFirstHalf(s128 a, s128 b)
{
    u64 same = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 different;
    asm("nor %0,$0,%1" : "=r"(different) : "r"(same));
    s64 result = 0;
    if (different == 0) {
        result = 1;
        same = 0;
    }
    return result;
}

static inline bool isUnnamed(const MonkeyDescription *monkey)
{
    return sameNameAsm2(monkey->ability.lo, 0) && sameNameAsm2(monkey->ability.hi, 0);
}

static inline bool isLast(const Octaword &word) { return sameFirstHalf(word.lo, 0) && sameNameAsm2(word.hi, 0); }

static inline bool hasAbility(const MonkeyDescription *monkey, const Octaword &word)
{
    return sameFirstHalf(monkey->ability.lo, word.lo) && sameNameAsm2(monkey->ability.hi, word.hi);
}

s32 MonkeyDescription::getAbilityNumber() const
{
    /* Filled when it is needed for the first time. */
    static Word words[] = {
        "ひっかき",    /*  0: scratch */
        "いし",        /*  1: stone */
        "バナナのかわ", /*  2: banana peel */
        "パンチ",      /*  3: punch */
        "キック",      /*  4: kick */
        "やり",        /*  5: spear */
        "しゅりけん",  /*  6: throwing star */
        "マシンガン",  /*  7: machine gun */
        "レーザーガン", /*  8: laser gun */
        "ばくだん",    /*  9: bomb */
        "けんじゅう",  /* 10: pistol */
        "ミサイル",    /* 11: missile */
        "ビームライフル", /* 12: beam rifle */
        "ハートビーム", /* 13: heart beam */
        "ひをふく",    /* 14: breathes fire */
        "けん",        /* 15: sword */
        "スピンアタック", /* 16: spin attack */
        Word()
    };

    /* A monkey without a weapon counts as found, with the number -1. */
    bool found = isUnnamed(this);
    s32 number = -1;
    s32 i = 0;
    while (!found && !isLast(words[i])) {
        found = hasAbility(this, words[i]);
        s32 next = i + 1;
        number = i;
        i = next;
    }
    return found ? number : -1;
}

MonkeyDB::~MonkeyDB()
{
    if (monkeys)
        MemoryManager_free(monkeys);
}

const MonkeyDescription *MonkeyDB::find(s32 index) const
{
    for (s32 i = 0; i < count; i++) {
        const MonkeyDescription *monkey = &monkeys[i];
        if (monkey->index == index)
            return monkey;
    }
    return 0;
}

const MonkeyDescription *MonkeyDB::findByBirthday(s32 month, s32 day) const
{
    s32 position = 0;
    return findByBirthday(month, day, &position);
}

const MonkeyDescription *MonkeyDB::findByBirthday(s32 month, s32 day, s32 *position) const
{
    while (*position < count) {
        const MonkeyDescription *monkey = &monkeys[*position];
        if (monkey->birthMonth == month && monkey->birthDay == day) {
            ++*position;
            return monkey;
        }
        ++*position;
    }
    return 0;
}

/* One element "m" of the file is one monkey. */
void MonkeyReader::startElement(const char *name, const char **attributes)
{
    if (!strcmp(name, "m")) {
        MonkeyDescription monkey;
        for (s32 i = 0; attributes[i]; i += 2) {
            const char *key = attributes[i];
            const char *value = attributes[i + 1];
            if (!strcmp(key, "idx")) {
                monkey.index = atoi(value);
            } else if (!strcmp(key, "alert")) {
                monkey.alert = atoi(value);
            } else if (!strcmp(key, "spd")) {
                monkey.speed = atoi(value);
            } else if (!strcmp(key, "aggr")) {
                monkey.aggression = atoi(value);
            } else if (!strcmp(key, "mad")) {
                monkey.madness = atoi(value);
            } else if (!strcmp(key, "col")) {
                monkey.trousers = getTrousers(value);
            } else if (!strcmp(key, "abil")) {
                monkey.ability = Word(value);
            } else if (!strcmp(key, "birth")) {
                char *end;
                monkey.birthMonth = strtol(value, &end, 10);
                monkey.birthDay = atoi(end + 1);
            } else if (!strcmp(key, "charm")) {
                monkey.charm = !strcmp(value, "true");
            } else if (front) {
                if (!strcmp(key, "anim_f"))
                    monkey.animation = Word(value);
            } else {
                if (!strcmp(key, "anim_b"))
                    monkey.animation = Word(value);
            }
        }
        list.push_back(monkey);
    }
}

s32 MonkeyReader::getTrousers(const char *colour)
{
    if (!strcmp(colour, "\xE9\xBB\x92"))     /* kuro */
        return TROUSERS_BLACK;
    if (!strcmp(colour, "\xE9\x9D\x92"))     /* ao */
        return TROUSERS_BLUE;
    if (!strcmp(colour, "\xE6\xB0\xB4"))     /* mizu */
        return TROUSERS_LIGHT_BLUE;
    if (!strcmp(colour, "\xE7\xB7\x91"))     /* midori */
        return TROUSERS_GREEN;
    if (!strcmp(colour, "\xE8\xB5\xA4"))     /* aka */
        return TROUSERS_RED;
    if (!strcmp(colour, "\xE7\x99\xBD"))     /* shiro */
        return TROUSERS_WHITE;
    if (!strcmp(colour, "\xE9\xBB\x84"))     /* ki */
        return TROUSERS_YELLOW;
    return TROUSERS_OTHER;
}
