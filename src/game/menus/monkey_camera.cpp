/*
 * The monkey camera: the texts, marks and signs around the picture of a monkey that is introduced in a stage.
 * include/game/menus/monkey_camera.h describes how it is used.
 */
#include "game/menus/monkey_camera.h"
#include "game/menus/gadget_buttons.h"
#include "game/menus/monkey_book.h"
#include "game/menus/status_energy.h"
#include "m2c_ee_packed.h"

struct LayoutLoader { u8 unused; };     /* finds the layouts in the files of the menus */
struct ProfileTable;                    /* a table from names to rows */
struct StageInfo;

/* What the game knows about an area. */
struct AreaInfo {
    u8 pad00[0x68];
    const StageInfo *stage;             /* 0x68 */
};

/* The texts of a date. */
struct DateText { u8 data[16]; };

extern "C" {
extern StatusEnergy *D_006A3318;
extern LayoutLoader *boss_cutinLoader;        /* made when it is first needed */
extern MonkeyDB *D_0064968C;

extern bool monkeyCamera_isShown;
extern s8 monkeyCameraTask_isMade;
extern MonkeyCameraTask monkeyCameraTask;
extern const void *MonkeyCameraTask_vtable[];
extern const void *SceneProcess_vtable[];        /* the table of the base class of all such tasks */
extern const simd::Octaword monkeyCamera_profileFile;               /* "monkeyprofile.exdb" */
extern const simd::Octaword monkeyCamera_nameStyle, monkeyCamera_noteStyle;

void _ZdlPv(void *);
void atexit(void (*)());         /* atexit */
s32 sprintf(char *, const char *, ...);

s32 ExdbMonkeyProfile_getTypeName();
ProfileTable *configPool_findTable(const simd::Octaword *file, s32);
MonkeyProfile *ExdbMonkeyProfile_findRow(ProfileTable *, simd::Octaword name);
MonkeyInfo *MonkeyDB_find(MonkeyDB *, s32 number);
s32 MonkeyDescription_getAbilityNumber(MonkeyInfo *);        /* the number of its attack */
const simd::Octaword *stage_getAreaName();  /* the name of the present area */
AreaInfo *findArea(const simd::Octaword *area);
s32 isBossStage(const StageInfo *);   /* is it the stage of a boss? Only the lowest byte counts */

/* steps, see parts.h */
void StepRunner_construct(UiStep *);           /* constructor */
void StepRunner_destruct(UiStep *);           /* destructor */
void StepRunner_run(UiStep *);
void StepRunner_start(UiStep *, void (*)());
void StepRunner_change(UiStep *, void (*)());
void StepRunner_stop(UiStep *);
f32 StepRunner_increase(UiStep *, f32 value, f32 speed, f32 end);

/* layouts, see parts.h */
bool spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
LayoutLoader *getLayoutFinder();          /* the same as getLoader */
void *LayoutFinder_find(LayoutLoader *, const char *name, const char *file, const char *node);
void Layout_visitPictures(UiLayout *);
void Layout_setFile(UiLayout *, void *data);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32 layer);
s32 Layout_findPictureOrFirst(UiLayout *, const char *name);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_clearPictureFlags(UiLayout *, s32 part, u32 flags);
void Layout_setOpacity(UiLayout *, f32 opacity, u8);
void Layout_setPictureOpacity(UiLayout *, s32 part, u8, f32 opacity);
void Layout_setPicturePriority(UiLayout *, s32 part, s32 priority);
void Layout_setOffset(UiLayout *, f32 x, f32 y);
void Layout_setPictureOffset(UiLayout *, s32 part, f32 x, f32 y);
void Layout_setFrame(UiLayout *, f32 time);
void Layout_setPictureTextureFrame(UiLayout *, s32 part, f32 picture);
void Layout_setPictureScale(UiLayout *, s32 part, f32 scaleX, f32 scaleY);

/* texts, see parts.h */
s32 text_create(const char *file, const char *key, const simd::Octaword *style);
s32 text_createUtf8(const char *file, const DateText *text);
void DateText_construct(DateText *, s32 month, s32 day);     /* makes the text of a date */
s32 SHandle_isAlive(s32 text);
void *SHandle_h2p(s32 text);
void CTask_kill(void *text);
void TextLabel_setStays(void *text, s32 stays);
void TextLabel_setScreenPlace(void *text, s128 place);
void TextLabel_setScale(void *text, s128 size);
}

enum { LAYER = 8 };                     /* of the sprites */

static const f32 FADE_SPEED = 0.16f;    /* for each frame */
static const f32 SLIDE_SPEED = 0.24f;   /* at first */

/* ---- Helpers --------------------------------------------------------------------------------------------------------- */

static inline bool textExists(s32 text)
{
    return SHandle_isAlive(text) & 0xFF;
}

static inline void removeText(const s32 &text)
{
    if (textExists(text))
        CTask_kill(SHandle_h2p(text));
}

static inline s128 packVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* A text that stays until it is removed, at a place and with a size of its letters. */
#define PLACE_TEXT(text, x, y, size) \
    { \
        TextLabel_setStays(SHandle_h2p(text), 1); \
        TextLabel_setScreenPlace(SHandle_h2p(text), packVector(x, y, 0.0f, 0.0f)); \
        TextLabel_setScale(SHandle_h2p(text), packVector(size, size, 1.0f, 1.0f)); \
    }

static inline LayoutLoader *getLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutLoader;
    return boss_cutinLoader;
}

static inline UiLayout *newLayout()
{
    UiLayout *layout = new UiLayout;
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
    return layout;
}

static inline void loadLayout(UiLayout *layout, LayoutLoader *loader, const char *name)
{
    Layout_setFile(layout, LayoutFinder_find(loader, name, "/static", "ui_static"));
    Layout_createSprites(layout, LAYER);
}

static inline void freeLayout(UiLayout *&slot)
{
    if (slot) {
        Layout_clear(slot);
        UiLayout *layout = slot;
        if (layout) {
            Layout_clear(layout);
            _ZdlPv(layout);
        }
        slot = 0;
    }
}

template <class Part> static inline void deletePart(Part *part)
{
    if (part) {
        freeLayout(part->layout);
        _ZdlPv(part);
    }
}

/* The next frame of an animation that begins again at its end. */
static inline void advance(f32 &time, const f32 &end)
{
    if (end <= time)
        time = 0.0f;
    else
        time += 1.0f;
}

/* Draws the sign that the camera is running. */
static inline void drawLive()
{
    MonkeyCameraLive *live = monkeyCamera_live;
    Layout_setFlags(live->layout, SPRITE_ONCE);
    Layout_setFrame(live->layout, live->time);
    advance(monkeyCamera_live->time, monkeyCamera_live->end);
}

static inline void fadeHelp(MonkeyCameraHelp *help, f32 opacity)
{
    Layout_setOpacity(help->layout, opacity, 0);
    Layout_setPictureOpacity(help->layout, help->l1Part, 0, opacity * help->l1Opacity);
}

/* It comes in from the left while the opacity grows. */
static inline void drawHelp(MonkeyCameraHelp *help, f32 opacity)
{
    Layout_setFlags(help->layout, SPRITE_ONCE);
    Layout_setOffset(help->layout, opacity * 0.4f + -0.4f, 0.0f);
}

/* Draws the monkey and its pants. */
static inline void drawFigure()
{
    MonkeyCameraFigure *figure = monkeyCamera_figure;
    Layout_setFlags(figure->layout, SPRITE_ONCE);
    Layout_setFrame(figure->layout, figure->time);
    Layout_setPictureTextureFrame(figure->layout, figure->pantsPart, (f32)figure->pantsPicture);
    if (!figure->isCharmed)
        Layout_clearPictureFlags(figure->layout, figure->charmedPart, SPRITE_SHOWN);
    Layout_setFlags(figure->monkeyLayout, SPRITE_ONCE);
    Layout_setFrame(figure->monkeyLayout, figure->monkeyTime);
    MonkeyCameraFigure_advance(monkeyCamera_figure);
}

/* matching device: the words behind the layout as one array, from which retail reaches some of the columns. */
static inline s32 *firstWord(MonkeyCameraMarks *marks) { return marks->parts[0]; }

/* matching device: the address of isSettling[i] as a sum of two numbers, which the compiler does not turn into a pointer that
 * moves along. */
static inline bool &isSettling(MonkeyCameraMarks *marks, s32 i) { return *(bool *)((u32)i + (u32)marks + 0x7C); }

/* matching device: MonkeyCameraMarks::speed through its offset, for the order of the two numbers in the sum. */
static inline f32 *speeds(MonkeyCameraMarks *marks) { return (f32 *)((u8 *)marks + 0x68); }

enum { SLIDE = 20, DELAY = 32 };        /* MonkeyCameraMarks::slide and delay in that array */

/* ---- The camera ------------------------------------------------------------------------------------------------------ */

/* The row of a monkey, which is called by the name of its object in the stage. */
MonkeyProfile *monkeyCamera_findProfile(const simd::Octaword *monkey)
{
    ProfileTable *table = configPool_findTable(&monkeyCamera_profileFile, ExdbMonkeyProfile_getTypeName());
    return ExdbMonkeyProfile_findRow(table, *monkey);
}

/* The help stays at its place now, and the button L2 moves. */
void monkeyCamera_stepShown()
{
    if (!monkeyCamera_step.isStarted) {
        Layout_setOpacity(monkeyCamera_live->layout, 1.0f, 0);
        monkeyCamera_step.isStarted = true;
    }
    drawLive();
    drawHelp(monkeyCamera_help, 1.0f);
    MonkeyCameraHelp_animate(monkeyCamera_help);
    drawFigure();
    MonkeyCameraPlates_draw(monkeyCamera_plates);
    MonkeyCameraMarks_draw(monkeyCamera_marks);
    /* matching device: the last call is not a jump. */
    asm("");
}

/* Makes the texts in its first call. Then everything comes in and becomes visible, until the opacity is 1. */
void monkeyCamera_stepOpening()
{
    MonkeyProfile *profile = monkeyCamera_findProfile(&monkeyCamera_monkeyName);
    if (!monkeyCamera_step.isStarted) {
        char key[32];
        simd::Octaword style;
        simd::Octaword *stylePointer = &style;
        DateText birthday;

        monkeyCamera_opacity = 0.0f;
        sprintf(key, "ape_name%d", profile->number);
        style = monkeyCamera_nameStyle;
        monkeyCamera_nameText = text_create("monkeytext", key, stylePointer);
        PLACE_TEXT(monkeyCamera_nameText, 0.15f, 0.1f, 0.86f)

        sprintf(key, "ape_note%d", profile->number);
        style = monkeyCamera_noteStyle;
        monkeyCamera_noteText = text_create("monkeytext", key, stylePointer);
        PLACE_TEXT(monkeyCamera_noteText, 0.16f, 0.86f, 0.86f)

        MonkeyDB *database = D_0064968C;
        /* matching device: the address of the style stays in a register until here. */
        asm("" : "+r"(database) : "r"(stylePointer));
        MonkeyInfo *info = MonkeyDB_find(database, monkeyCamera_findProfile(&monkeyCamera_monkeyName)->number);
        MonkeyCameraMarks_setRow(monkeyCamera_marks, MonkeyCameraMarks::ALERT, info->alert);
        MonkeyCameraMarks_setRow(monkeyCamera_marks, MonkeyCameraMarks::SPEED, info->speed);
        MonkeyCameraMarks_setRow(monkeyCamera_marks, MonkeyCameraMarks::AGGRESSION, info->aggression);
        MonkeyCameraMarks_setRow(monkeyCamera_marks, MonkeyCameraMarks::TEMPER, info->temper);
        MonkeyCameraFigure_setPants(monkeyCamera_figure, info->pants);
        monkeyCamera_figure->isCharmed = info->isCharmed;

        DateText_construct(&birthday, info->birthMonth, info->birthDay);
        monkeyCamera_birthdayText = text_createUtf8("monkeytext", &birthday);
        PLACE_TEXT(monkeyCamera_birthdayText, 0.74f, 0.23f, 0.6f)

        MonkeyCameraPlates *plates = monkeyCamera_plates;
        s32 attack = MonkeyDescription_getAbilityNumber(info);
        Layout_setPictureTextureFrame(plates->layout, Layout_findPictureOrFirst(plates->layout, "kougeki_spec"), attack);
        monkeyCamera_plates->slide = 0.0f;
        monkeyCamera_plates->speed = SLIDE_SPEED;
        monkeyCamera_plates->isSettling = false;

        MonkeyCameraMarks *marks = monkeyCamera_marks;
        for (s32 i = 0; i < MonkeyCameraMarks::COLUMNS; i++) {
            firstWord(marks)[SLIDE + i] = 0;
            speeds(marks)[i] = SLIDE_SPEED;
            isSettling(marks, i) = false;
            firstWord(marks)[DELAY + i] = i + 4;
        }
        monkeyCamera_step.isStarted = true;
    }

    if (monkeyCamera_opacity >= 1.0f)
        StepRunner_change(&monkeyCamera_step, monkeyCamera_stepShown);

    Layout_setOpacity(monkeyCamera_live->layout, monkeyCamera_opacity, 0);
    drawLive();
    fadeHelp(monkeyCamera_help, monkeyCamera_opacity);
    drawHelp(monkeyCamera_help, monkeyCamera_opacity);
    Layout_setOpacity(monkeyCamera_figure->layout, monkeyCamera_opacity, 0);
    drawFigure();
    Layout_setOpacity(monkeyCamera_plates->layout, monkeyCamera_opacity, 0);
    MonkeyCameraPlates_draw(monkeyCamera_plates);
    Layout_setOpacity(monkeyCamera_marks->layout, monkeyCamera_opacity, 0);
    MonkeyCameraMarks_draw(monkeyCamera_marks);
    monkeyCamera_opacity = StepRunner_increase(&monkeyCamera_step, monkeyCamera_opacity, FADE_SPEED, 1.0f);
}

void monkeyCamera_stepStart()
{
    StepRunner_change(&monkeyCamera_step, monkeyCamera_stepOpening);
}

/* Called when a stage begins. */
void monkeyCamera_create()
{
    spriteLayers_create(LAYER, 0x40, 0);

    MonkeyCameraLive *live = new MonkeyCameraLive;
    live->layout = 0;
    live->layout = newLayout();
    loadLayout(live->layout, getLoader(), "sc_live");
    Layout_clearFlags(live->layout, SPRITE_ALWAYS);
    monkeyCamera_live = live;
    live->end = live->layout->data->length - 1.0f;
    live->time = 0.0f;

    MonkeyCameraHelp *help = new MonkeyCameraHelp;
    help->layout = 0;
    help->layout = newLayout();
    loadLayout(help->layout, getLayoutFinder(), "sc_help");
    Layout_clearFlags(help->layout, SPRITE_ALWAYS);
    help->l1Part = Layout_findPictureOrFirst(help->layout, "but_l1");
    help->l2Part = Layout_findPictureOrFirst(help->layout, "but_l2");
    help->l1Opacity = 0.5f;
    help->l2Scale = 1.0f;
    help->l2ScaleSpeed = 0.0f;
    help->frames = 0;
    monkeyCamera_help = help;

    MonkeyCameraFigure *figure = new MonkeyCameraFigure;
    MonkeyCameraFigure_construct(figure);
    monkeyCamera_figure = figure;

    MonkeyCameraPlates *plates = new MonkeyCameraPlates;
    plates->layout = 0;
    plates->layout = newLayout();
    loadLayout(plates->layout, getLayoutFinder(), "sc_base");
    Layout_clearFlags(plates->layout, SPRITE_ALWAYS);
    Layout_visitPictures(plates->layout);
    plates->leftParts[0] = Layout_findPictureOrFirst(plates->layout, "base_keikai");
    plates->leftParts[1] = Layout_findPictureOrFirst(plates->layout, "base_subayasa");
    plates->leftParts[2] = Layout_findPictureOrFirst(plates->layout, "keikai");
    plates->leftParts[3] = Layout_findPictureOrFirst(plates->layout, "subayasa");
    plates->slide = 0.0f;
    plates->isSettling = false;
    monkeyCamera_plates = plates;

    MonkeyCameraMarks *marks = new MonkeyCameraMarks;
    MonkeyCameraMarks_construct(marks);
    monkeyCamera_marks = marks;
    monkeyCamera_isShown = false;
}

/* Called when the stage ends. */
void monkeyCamera_delete()
{
    removeText(monkeyCamera_nameText);
    removeText(monkeyCamera_noteText);
    removeText(monkeyCamera_birthdayText);
    StepRunner_stop(&monkeyCamera_step);
    monkeyCamera_isShown = false;
    deletePart(monkeyCamera_live);
    deletePart(monkeyCamera_help);
    MonkeyCameraFigure *figure = monkeyCamera_figure;
    if (figure) {
        MonkeyCameraFigure_destruct(figure);
        _ZdlPv(figure);
    }
    deletePart(monkeyCamera_plates);
    deletePart(monkeyCamera_marks);
    spriteLayers_delete(LAYER);
}

void monkeyCamera_open(const simd::Octaword *monkey)
{
    monkeyCamera_monkeyName = *monkey;
    GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, FADE_SPEED);
    StatusEnergy_fadeTo(D_006A3318, 0.0f, FADE_SPEED);
    StepRunner_start(&monkeyCamera_step, monkeyCamera_stepStart);
    monkeyCamera_isShown = true;
    monkeyCamera_help->unknown_1C = 0.092f;
}

void monkeyCamera_close()
{
    removeText(monkeyCamera_nameText);
    removeText(monkeyCamera_noteText);
    removeText(monkeyCamera_birthdayText);
    GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, FADE_SPEED);
    StatusEnergy_fadeTo(D_006A3318, 1.0f, FADE_SPEED);
    StepRunner_stop(&monkeyCamera_step);
    monkeyCamera_isShown = false;
}

bool monkeyCamera_isOpen()
{
    return monkeyCamera_isShown;
}

/* ---- Made by the compiler: the task object and the variables of this file -------------------------------------------- */

extern "C" {
void monkeyCamera_destructTask();
void monkeyCamera_initStatics(s32 isStart, s32 priority);
void monkeyCamera_construct_globals();
void monkeyCamera_destruct_globals();
}

MonkeyCameraTask *monkeyCamera_getTask()
{
    if (!monkeyCameraTask_isMade) {
        monkeyCameraTask.vtable = MonkeyCameraTask_vtable;
        monkeyCameraTask_isMade = true;
        atexit(monkeyCamera_destructTask);
    }
    return &monkeyCameraTask;
}

void monkeyCamera_initStatics(s32 isStart, s32 priority)
{
    s32 otherPriority = priority ^ 0xFFFF;
    if ((otherPriority | (isStart ^ 1)) == 0) {         /* isStart == 1 && priority == 0xFFFF */
        StepRunner_construct(&monkeyCamera_step);
        monkeyCamera_nameText = 0;
        monkeyCamera_noteText = 0;
        monkeyCamera_birthdayText = 0;
    }
    if ((otherPriority | isStart) == 0)                 /* isStart == 0 && priority == 0xFFFF */
        StepRunner_destruct(&monkeyCamera_step);
}

void monkeyCamera_destructTask()
{
    MonkeyCameraTask_destruct(&monkeyCameraTask);
}

void monkeyCamera_construct_globals()
{
    monkeyCamera_initStatics(1, 0xFFFF);
}

void monkeyCamera_destruct_globals()
{
    monkeyCamera_initStatics(0, 0xFFFF);
}

/* ---- MonkeyCameraHelp: the buttons ----------------------------------------------------------------------------------- */

/* L2 becomes large about every 48 frames and shrinks again, quickly at first. */
void MonkeyCameraHelp_animate(MonkeyCameraHelp *self)
{
    f32 scale = self->l2Scale * 1.25f;
    Layout_setPictureScale(self->layout, self->l2Part, scale, scale);
    if (self->l2Scale > 1.0f)
        self->l2Scale -= self->l2ScaleSpeed;
    else if (self->l2Scale < 1.0f)
        self->l2Scale += self->l2ScaleSpeed;
    self->l2ScaleSpeed *= 0.86f;
    if (self->frames++ >= 48) {
        self->frames = 0;
        self->l2ScaleSpeed = SLIDE_SPEED;
        self->l2Scale = 1.5f;
    }
}

/* ---- MonkeyCameraFigure: the monkey and its pants -------------------------------------------------------------------- */

void MonkeyCameraFigure_construct(MonkeyCameraFigure *self)
{
    self->layout = 0;
    UiLayout *layout = newLayout();
    self->layout = layout;
    loadLayout(layout, getLoader(), "sc_stat");
    Layout_clearFlags(self->layout, SPRITE_ALWAYS);
    Layout_visitPictures(self->layout);
    self->pantsPart = Layout_findPictureOrFirst(self->layout, "pants");
    self->monkeyPart = Layout_findPictureOrFirst(self->layout, "saru");
    self->charmedPart = Layout_findPictureOrFirst(self->layout, "sayaka");
    Layout_setPicturePriority(self->layout, self->pantsPart, 0);
    Layout_setPicturePriority(self->layout, self->monkeyPart, 0);
    self->pantsPicture = 0;
    self->monkeyLayout = 0;
    self->end = self->layout->data->length - 1.0f;
    self->time = 0.0f;

    UiLayout *monkeyLayout = newLayout();
    self->monkeyLayout = monkeyLayout;
    loadLayout(monkeyLayout, getLoader(), "sc_stat_saru");
    Layout_clearFlags(self->monkeyLayout, SPRITE_ALWAYS);
    Layout_visitPictures(self->monkeyLayout);
    self->monkeyEnd = self->monkeyLayout->data->length - 1.0f;
    self->monkeyTime = 0.0f;
}

void MonkeyCameraFigure_destruct(MonkeyCameraFigure *self)
{
    freeLayout(self->layout);
    freeLayout(self->monkeyLayout);
}

/* Every color is in the table, so the search always ends. */
void MonkeyCameraFigure_setPants(MonkeyCameraFigure *self, s32 color)
{
    for (s32 i = 0;; i++) {
        if (color == monkeyCamera_pantsColors[i]) {
            Layout_setPictureTextureFrame(self->layout, self->pantsPart, (f32)i);
            self->pantsPicture = i;
            return;
        }
    }
}

void MonkeyCameraFigure_advance(MonkeyCameraFigure *self)
{
    advance(self->time, self->end);
    advance(self->monkeyTime, self->monkeyEnd);
}

/* ---- MonkeyCameraPlates: the plates behind the marks ----------------------------------------------------------------- */

/* The picture of the attack is left out in the stages with a boss. */
void MonkeyCameraPlates_draw(MonkeyCameraPlates *self)
{
    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_setOffset(self->layout, 0.4f - self->slide * 0.4f, 0.0f);
    Layout_setPictureOffset(self->layout, self->leftParts[0], self->slide * 0.4f + -0.4f, 0.0f);
    Layout_setPictureOffset(self->layout, self->leftParts[1], self->slide * 0.4f + -0.4f, 0.0f);
    Layout_setPictureOffset(self->layout, self->leftParts[2], self->slide * 0.4f + -0.4f, 0.0f);
    Layout_setPictureOffset(self->layout, self->leftParts[3], self->slide * 0.4f + -0.4f, 0.0f);
    if (self->slide > 1.0f) {
        self->isSettling = true;
        self->slide -= self->speed;
    } else if (self->slide < 1.0f) {
        self->slide += self->speed;
    }
    self->speed *= 0.86f;
    if (self->isSettling)
        self->speed *= 0.56f;
    if (isBossStage(findArea(stage_getAreaName())->stage) & 0xFF)
        Layout_clearPictureFlags(self->layout, Layout_findPictureOrFirst(self->layout, "kougeki_spec"), SPRITE_ONCE);
}

/* ---- MonkeyCameraMarks: five marks for each property ----------------------------------------------------------------- */

void MonkeyCameraMarks_construct(MonkeyCameraMarks *self)
{
    char name[32];

    self->layout = 0;
    UiLayout *layout = newLayout();
    self->layout = layout;
    loadLayout(layout, getLoader(), "sc_star");
    Layout_clearFlags(self->layout, SPRITE_ALWAYS);
    for (s32 i = 0; i < MonkeyCameraMarks::COLUMNS; i++) {
        sprintf(name, "s_keikai_%d", i);
        /* matching device: the sum of two numbers, for the order of its instructions. */
        s32 *column = (s32 *)((u32)(i * 4) + (u32)firstWord(self));
        column[MonkeyCameraMarks::ALERT * 5] = Layout_findPictureOrFirst(self->layout, name);
        sprintf(name, "s_subayasa_%d", i);
        column[MonkeyCameraMarks::SPEED * 5] = Layout_findPictureOrFirst(self->layout, name);
        sprintf(name, "s_kougeki_%d", i);
        column[MonkeyCameraMarks::AGGRESSION * 5] = Layout_findPictureOrFirst(self->layout, name);
        sprintf(name, "s_tanki_%d", i);
        column[MonkeyCameraMarks::TEMPER * 5] = Layout_findPictureOrFirst(self->layout, name);
        isSettling(self, i) = false;
        column[SLIDE] = 0;
    }
}

/* Picture 1 is a full mark, 0 an empty one. */
void MonkeyCameraMarks_setRow(MonkeyCameraMarks *self, s32 row, s32 marks)
{
    for (s32 i = 0; i < MonkeyCameraMarks::COLUMNS; i++) {
        if (i >= marks)
            Layout_setPictureTextureFrame(self->layout, firstWord(self)[row * MonkeyCameraMarks::COLUMNS + i], 0.0f);
        else
            Layout_setPictureTextureFrame(self->layout, firstWord(self)[row * MonkeyCameraMarks::COLUMNS + i], 1.0f);
    }
}

/* MonkeyCameraMarks_draw is in monkey_camera/MonkeyCameraMarks_draw.cpp. */

/* ---- MonkeyCameraTask ------------------------------------------------------------------------------------------------ */

void MonkeyCameraTask_delete(MonkeyCameraTask *self)
{
    self->vtable = SceneProcess_vtable;
    _ZdlPv(self);
}

void MonkeyCameraTask_destruct(MonkeyCameraTask *self)
{
    self->vtable = SceneProcess_vtable;
}

/* Called in every frame of a stage. */
void MonkeyCameraTask_run(MonkeyCameraTask *)
{
    if (monkeyCamera_isOpen())
        StepRunner_run(&monkeyCamera_step);
}

void MonkeyCameraTask_doNothing(MonkeyCameraTask *)
{
}
