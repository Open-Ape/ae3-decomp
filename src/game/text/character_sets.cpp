/*
 * A test of the fonts: a debug menu with a number for each character set and with ten texts of the file "monitor". When the
 * number of a set is raised, four lines of letters appear. Nothing in the game opens it any more.
 */
#include "game/text/fntpkt.h"
#include "game/text/font_cache.h"
#include "game/text/library.h"

/* CharacterTest::state */
enum {
    CHARACTER_TEST_HIDDEN = 0,
    CHARACTER_TEST_SHOWN = 1,
    CHARACTER_TEST_WAITS = 2    /* the letters have been removed; the next ones come after 50 frames */
};

/* The test of one character set. */
struct CharacterTest {
    s32 number;                 /* 0x00: the menu changes it; above 0 the letters are shown */
    s32 shownNumber;            /* 0x04: the number when they were made */
    s32 frames;                 /* 0x08: since then */
    s32 state;                  /* 0x0C */
    s32 wait;                   /* 0x10: frames */
    s32 label;                  /* 0x14: a handle */
    s32 set;                    /* 0x18: CharacterSet */
    s16 unknown_1C;             /* set to 0, never read */
};                              /* 0x20 */

struct CharacterTests {
    s32 frames;                 /* 0x00: counted by characterTest_isOpen, never read */
    CharacterTest tests[6];     /* 0x04 */
};

/* The items of the debug menus. */
struct DebugMenu;
extern "C" {
extern const void *DebugMenuItem_vtable[];                /* the table of virtual functions of their base class */
extern const void *DebugMenuItemInt_vtable[];                /* that of an item that changes a number */
extern const void *ShowTextItem_vtable[];
extern CharacterTests characterTests;
extern const char *testTextKeys[10];
extern s32 shownTestText;                       /* a handle */
extern TextVector D_0073A0D0;                   /* nothing reads it */

void _ZN14DebugMenuItemsC1Ev(DebugMenu *) throw();        /* constructor of a menu */
void DebugMenuItems_destruct(DebugMenu *) throw();        /* its destructor */
void DebugMenuItems_add(DebugMenu *, const struct DebugItem &) throw(); /* adds a copy of an item */
void *debugMenu_get() throw();                  /* the debug menu on the screen */
void DebugMenu_close(void *) throw();             /* clears it */
s32 DebugMenu_open(void *, s32 x, s32 y, s32 width, s32 height, DebugMenu *) throw(); /* opens it */
s32 DebugMenu_isOpen(void *);                      /* is it open? */

void *SHandle_h2p(s32 handle);                /* the object of a handle */
s32 SHandle_isAlive(s32 handle);                  /* does it exist? */
void CTask_kill(void *task);                 /* removes a text */
TextName Octaword_fromText(const char *text);

void CharacterTest_show(CharacterTest *self);
void CharacterTest_update(CharacterTest *self);
void CharacterTests_construct(CharacterTests *self);
}

struct DebugMenu {
    void *items;

    DebugMenu() { _ZN14DebugMenuItemsC1Ev(this); }
    ~DebugMenu() { DebugMenuItems_destruct(this); }
};

struct DebugItem {
    const void **table;
    const char *name;

    DebugItem(const void **table, const char *name) : table(table), name(name) {}
};

struct NamedItem : DebugItem {
    NamedItem(const char *name) : DebugItem(DebugMenuItem_vtable, name) {}
    NamedItem(const char *name, const void **own) : DebugItem(DebugMenuItem_vtable, name) { table = own; }
    ~NamedItem() { table = DebugMenuItem_vtable; }
};

/* An item that changes a number. */
struct NumberItem : NamedItem {
    s32 *const number;
    s32 least, greatest, step;

    NumberItem(const char *name, s32 *number, s32 least, s32 greatest, s32 step, const void **table)
        : NamedItem(name, table), number(number)
    {
        this->least = least;
        this->greatest = greatest;
        this->step = step;
    }
};

/* The name is handed on by its address, without another copy. */
typedef s32 CreateText(const char *file, const char *key, const TextName &style);

/* An item that shows the text whose key is its name. */
struct ShowTextItem : NamedItem {
    ShowTextItem(const char *key) : NamedItem(key) { table = ShowTextItem_vtable; }
};

extern "C" {

void characterTest_openMenu()
{
    DebugMenu_close(debugMenu_get());
    DebugMenu menu;
    const void **table = DebugMenuItemInt_vtable;
    CharacterTest *tests = characterTests.tests;
    DebugMenu *made = &menu;
    DebugMenuItems_add(made, NumberItem("ISO_8859_1", &tests[0].number, 0, 0x7FFFFFFF, 1, table));
    DebugMenuItems_add(made, NumberItem("LIMITED_JIS", &tests[4].number, 0, 0x7FFFFFFF, 1, table));
    DebugMenuItems_add(made, NumberItem("JIS", &tests[1].number, 0, 0x7FFFFFFF, 1, table));
    DebugMenuItems_add(made, NumberItem("Big5", &tests[2].number, 0, 0x7FFFFFFF, 1, table));
    DebugMenuItems_add(made, NumberItem("Unicode0xff00-0xffff", &tests[3].number, 0, 0x7FFFFFFF, 1, table));
    DebugMenuItems_add(made, NumberItem("KoreaCode", &tests[5].number, 0, 0x7FFFFFFF, 1, table));
    for (u32 i = 0; i < 10; i++)
        DebugMenuItems_add(made, ShowTextItem(testTextKeys[i]));
    struct { u8 state; } display = { *(u8 *)debugMenu_get() };
    DebugMenu_open(&display, 30, 30, 200, 200, made);
}

void characterTest_showFirst()
{
    CharacterTest_show(&characterTests.tests[0]);
}

void characterTest_update()
{
    CharacterTest *tests = characterTests.tests;
    CharacterTest_update(&tests[0]);
    CharacterTest_update(&tests[1]);
    CharacterTest_update(&tests[2]);
    CharacterTest_update(&tests[3]);
    CharacterTest_update(&tests[4]);
    CharacterTest_update(&tests[5]);
}

s32 characterTest_isOpen()
{
    characterTests.frames++;
    return DebugMenu_isOpen(debugMenu_get()) != 0;
}

/* The objects of this file. The compiler gives such a function two parameters: whether they are made or destroyed, and a
 * priority. */
void characterTest_initStatics(s32 begins, s32 priority)
{
    if (((priority ^ 0xFFFF) | (begins ^ 1)) == 0) {
        D_0073A0D0 = (TextVector)m2c_ee_vec4_bits(80.0f, 120.0f, 0.0f, 0.0f);
        CharacterTests_construct(&characterTests);
        shownTestText = 0;
    }
}

/* At the start of the program. */
void characterTest_runInitStatics()
{
    characterTest_initStatics(1, 0xFFFF);
}

/* Makes the text with the letters C0 to FE, 16 in a line, in the middle of the screen. The range of the set is asked for but
 * not used, so every set shows the same letters. */
void CharacterTest_show(CharacterTest *self)
{
    struct { u16 text[0x800]; u16 first, last; } made;
    characterSet_getRange(self->set, &made.first, &made.last);
    u16 *out = made.text;
    u16 letter = 0xC0;
    for (s32 line = 0; line < 1; line++) {
        for (u32 i = 0xC0; i < 0xFF; i++) {
            if (letter == 0)
                *out = ' ';
            else
                *out = letter;
            out++;
            if ((i & 15) == 15)
                *out++ = '\n';
            letter++;
        }
    }
    *out = 0;
    self->label = text_createWide("dummy", made.text);
    TextLabel_setScale((TextLabel *)SHandle_h2p(self->label), m2c_ee_vec4_bits(0.8f, 0.8f, 1.0f, 1.0f));
    TextLabel_setScreenPlace((TextLabel *)SHandle_h2p(self->label), m2c_ee_vec4_bits(0.5f, 0.1f, 1.0f, 1.0f));
    TextLabel_setCentred((TextLabel *)SHandle_h2p(self->label), 1);
}

/* One frame of a test. */
void CharacterTest_update(CharacterTest *self)
{
    switch (self->state) {
    case CHARACTER_TEST_HIDDEN:
        if (self->number > 0) {
            CharacterTest_show(self);
            self->state = CHARACTER_TEST_SHOWN;
            self->shownNumber = self->number;
            self->frames = 0;
        }
        break;
    case CHARACTER_TEST_SHOWN:
        if (++self->frames == 10) {
            /* The answers are not used. */
            for (s32 i = 30; i < 40; i++)
                TextLabel_getLetterBox((TextLabel *)SHandle_h2p(self->label), i);
        }
        if (self->shownNumber != self->number) {
            if ((u8)SHandle_isAlive(self->label))
                CTask_kill(SHandle_h2p(self->label));
            self->state = CHARACTER_TEST_WAITS;
            self->wait = 50;
        }
        break;
    case CHARACTER_TEST_WAITS:
        if (--self->wait <= 0)
            self->state = CHARACTER_TEST_HIDDEN;
        break;
    }
}

#define CONSTRUCT_TEST(test, characterSet) \
    (test).number = 0; \
    (test).shownNumber = 0; \
    (test).state = CHARACTER_TEST_HIDDEN; \
    (test).label = 0; \
    (test).set = characterSet; \
    (test).unknown_1C = 0

/* The menu calls the third test "Big5", but its set is that of GB2312. */
void CharacterTests_construct(CharacterTests *self)
{
    CONSTRUCT_TEST(self->tests[0], CHARACTER_SET_ISO8859_1);
    CONSTRUCT_TEST(self->tests[1], CHARACTER_SET_JIS0208);
    CONSTRUCT_TEST(self->tests[2], CHARACTER_SET_GB2312_UNICODE);
    CONSTRUCT_TEST(self->tests[3], CHARACTER_SET_FF00_UNICODE);
    CONSTRUCT_TEST(self->tests[4], CHARACTER_SET_LIMITED_JIS);
    CONSTRUCT_TEST(self->tests[5], CHARACTER_SET_KOREA_UNICODE);
    self->frames = 0;
}

void ShowTextItem_delete(ShowTextItem *self)
{
    self->table = DebugMenuItem_vtable;
    _ZdlPv(self);
}

void ShowTextItem_destruct(ShowTextItem *self)
{
    self->table = DebugMenuItem_vtable;
}

/* When the item is chosen: removes the last text and shows this one. */
void ShowTextItem_run(ShowTextItem *self)
{
    if ((u8)SHandle_isAlive(shownTestText))
        CTask_kill(SHandle_h2p(shownTestText));
    /* matching device: an unused place of the stack before the name. */
    TextName unused[1];
    const char *key = self->name;
    TextName style = Octaword_fromText("default");
    s32 label = ((CreateText *)text_create)("monitor", key, style);
    shownTestText = label;
    TextLabel_setScreenPlace((TextLabel *)SHandle_h2p(label), m2c_ee_vec4_bits(0.1f, 0.75f, 0.0f, 0.0f));
}

/* The menu keeps copies of its items. */
ShowTextItem *ShowTextItem_clone(ShowTextItem *self)
{
    ShowTextItem *copy = (ShowTextItem *)_Znwj(sizeof(ShowTextItem));
    copy->name = self->name;
    copy->table = ShowTextItem_vtable;
    return copy;
}

}
