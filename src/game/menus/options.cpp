/*
 * The options of the pause menu and of the title screen: shows the settings and changes them. The header says what each
 * setting means, which values it has and where it is kept.
 */
#include "game/menus/options.h"
#include "m2c_ee_packed.h"
#include "screen_layout.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* A name of a setting, of a sound, or a text as a value: 32 bytes. */
struct Name {
    union {
        char text[32];
        u128 words[2];              /* the first one can be a vector */
    };
} __attribute__((aligned(16)));

/* What a setting can be. Numbers are kept as one word. */
union Number {
    s32 integer;
    f32 real;
    b8 flag;
};

struct Settings;                        /* the table of named values */
struct LayoutLoader {};

extern "C" {
extern LayoutLoader *boss_cutinLoader;        /* the loader of the layouts, made when it is first needed */
extern const char *options_layoutNames[OPTIONS_LAYOUTS];
extern s32 options_layoutPriorities[OPTIONS_LAYOUTS];

void *_Znwj(u32);
void _ZdlPv(void *);
double sin(double);
double cos(double);
s32 strcmp(const char *, const char *) throw();
s32 sprintf(char *, const char *, ...) throw();

Settings *getGameValues();
Number Variables_getNumber(Settings *, const Name &);
void Variables_setNumber(Settings *, const Name &, Number);
Name Variables_getText(Settings *, const Name &);
void Variables_setText(Settings *, const Name &, const Name &);
void playStatus_setDefaultOptions();                   /* gives the settings their first values */
void screen_readShape();                   /* isWideScreen = wide_screen_flag */
void sound_play(const Name &);

s32 text_create(const char *, const char *, Name);
void TextLabel_setStays(void *, s32);
void CTask_kill(void *);
s32 SHandle_isAlive(s32);                 /* 1 in the lowest byte if the text is still there */
void *SHandle_h2p(s32);

void *LayoutFinder_find(LayoutLoader *, const char *, const char *, const char *);
void Layout_visitPictures(UiLayout *);
void Layout_setFile(UiLayout *, void *);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32);
void Layout_setFlags(UiLayout *, s32);
void Layout_clearFlags(UiLayout *, s32);
void Layout_setPictureBrightness(UiLayout *, s32, f32);       /* light of a part: color and opacity, above 1.0 with another blending */
void Layout_setPictureOpacity(UiLayout *, s32, u8, f32);
void Layout_setPictureColor(UiLayout *, s32, u8, f32, f32, f32);
void Layout_setTextureMode(UiLayout *, s32);
void Layout_setPriority(UiLayout *, s32);
s32 Layout_findPictureOrFirst(UiLayout *, const char *);
void Layout_setPictureOffset(UiLayout *, s32, f32, f32);
u128 Layout_getPicturePoint(UiLayout *, s32, s32);
void Layout_setFrame(UiLayout *, f32);
void Layout_setPlaceFrame(UiLayout *, f32);
void Layout_setPictureScale(UiLayout *, s32, f32, f32);
void MenuPointer_moveTo(Pointer *, f32, f32, f32);

u128 simd_Vector_with(u128, s32, f32);     /* the vector with one of its numbers replaced */
}

/* ---- Loading and freeing the pictures -------------------------------------------------------------------------------- */

static inline LayoutLoader *getLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutLoader;
    return boss_cutinLoader;
}

static inline void clearLayout(UiLayout *layout)
{
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
}

/* A gray tone of one of the seven monkeys that show how bright the television is. */
#define SET_GRAY(name, gray) \
    Layout_setPictureColor(brightnessLayouts[0], Layout_findPictureOrFirst(brightnessLayouts[0], name), 1, \
                  gray / 255.0f, gray / 255.0f, gray / 255.0f)

#define LOAD_SCREEN_LAYOUT(group, n, name) \
    { \
        UiLayout *layout = new UiLayout; \
        clearLayout(layout); \
        group##Layouts[n] = layout; \
        Layout_setFile(layout, LayoutFinder_find(getLoader(), name, "/static", "ui_static")); \
        Layout_createSprites(layout, 6); \
        Layout_clearFlags(group##Layouts[n], 0xC); \
        Layout_setTextureMode(group##Layouts[n], 5); \
        Layout_visitPictures(group##Layouts[n]); \
        group##Ends[n] = group##Layouts[n]->data->length - 1.0f; \
        group##Times[n] = 0.0f; \
    }

/* Loads all pictures and takes over the present settings. */
OptionsMenu::OptionsMenu()
{
    helpText = 0;
    for (s32 i = 0; i < OPTIONS_LAYOUTS; i++) {
        UiLayout *layout = new UiLayout;
        clearLayout(layout);
        layouts[i] = layout;
        Layout_setFile(layout, LayoutFinder_find(getLoader(), options_layoutNames[i], "/static", "ui_static"));
        Layout_createSprites(layout, 6);
        Layout_clearFlags(layouts[i], 0xC);
        Layout_setTextureMode(layouts[i], 5);
        Layout_setPriority(layouts[i], options_layoutPriorities[i]);
        Layout_visitPictures(layouts[i]);
        layoutEnds[i] = layouts[i]->data->length - 1.0f;
        layoutTimes[i] = 0.0f;
    }

    r1Parts[0] = Layout_findPictureOrFirst(layouts[LAYOUT_PAGE_BUTTONS], "s_r1guide");
    r1Parts[1] = Layout_findPictureOrFirst(layouts[LAYOUT_PAGE_BUTTONS], "s_r1");
    l1Parts[0] = Layout_findPictureOrFirst(layouts[LAYOUT_PAGE_BUTTONS], "s_l1guide");
    l1Parts[1] = Layout_findPictureOrFirst(layouts[LAYOUT_PAGE_BUTTONS], "s_l1");
    r1Scale = 1.0f;
    l1Scale = 1.0f;
    swayPhase = 0.0f;
    swayPhase2 = 0.0f;

    generalParts[GENERAL_RUBY] = Layout_findPictureOrFirst(layouts[LAYOUT_GENERAL], "furigana");
    generalParts[GENERAL_SUBTITLES] = Layout_findPictureOrFirst(layouts[LAYOUT_GENERAL], "jimaku");
    generalParts[GENERAL_VIBRATION] = Layout_findPictureOrFirst(layouts[LAYOUT_GENERAL], "shindou");
    generalParts[GENERAL_QUICK_COSTUME] = Layout_findPictureOrFirst(layouts[LAYOUT_GENERAL], "quickHenshin");
    generalParts[GENERAL_QUICK_GADGET] = Layout_findPictureOrFirst(layouts[LAYOUT_GENERAL], "quickMechaSelect");
    generalParts[GENERAL_RESET] = Layout_findPictureOrFirst(layouts[LAYOUT_BASE], "resetName");
    generalParts[GENERAL_RETURN] = Layout_findPictureOrFirst(layouts[LAYOUT_BASE], "retName");
    soundParts[SOUND_OUTPUT] = Layout_findPictureOrFirst(layouts[LAYOUT_SOUND], "sound");
    soundParts[SOUND_MUSIC_VOLUME] = Layout_findPictureOrFirst(layouts[LAYOUT_SOUND], "bgmname");
    soundParts[SOUND_EFFECT_VOLUME] = Layout_findPictureOrFirst(layouts[LAYOUT_SOUND], "sename");
    soundParts[SOUND_LISTENER] = Layout_findPictureOrFirst(layouts[LAYOUT_SOUND], "listening");
    soundParts[SOUND_RESET] = Layout_findPictureOrFirst(layouts[LAYOUT_BASE], "resetName");
    soundParts[SOUND_RETURN] = Layout_findPictureOrFirst(layouts[LAYOUT_BASE], "retName");
    screenParts[SCREEN_CAMERA_AXIS] = Layout_findPictureOrFirst(layouts[LAYOUT_SCREEN], "cameramove");
    screenParts[SCREEN_SHAPE] = Layout_findPictureOrFirst(layouts[LAYOUT_SCREEN], "camerasize");
    screenParts[SCREEN_POSITION] = Layout_findPictureOrFirst(layouts[LAYOUT_SCREEN], "camerapos");
    screenParts[SCREEN_BRIGHTNESS] = Layout_findPictureOrFirst(layouts[LAYOUT_SCREEN], "brightness");
    screenParts[SCREEN_RESET] = Layout_findPictureOrFirst(layouts[LAYOUT_BASE], "resetName");
    screenParts[SCREEN_RETURN] = Layout_findPictureOrFirst(layouts[LAYOUT_BASE], "retName");

    LOAD_SCREEN_LAYOUT(position, 2, "pm_op_pos_line");
    LOAD_SCREEN_LAYOUT(position, 0, "pm_op_pos_arrow");
    LOAD_SCREEN_LAYOUT(position, 1, "pm_op_pos_help");
    LOAD_SCREEN_LAYOUT(brightness, 0, "pm_bright_saru");
    SET_GRAY("saru0", 10.0f);
    SET_GRAY("saru1", 20.0f);
    SET_GRAY("saru2", 40.0f);
    SET_GRAY("saru3", 50.0f);
    SET_GRAY("saru4", 60.0f);
    SET_GRAY("saru5", 70.0f);
    SET_GRAY("saru6", 80.0f);
    LOAD_SCREEN_LAYOUT(brightness, 1, "pm_bright_help");
    LOAD_SCREEN_LAYOUT(brightness, 2, "pm_bright_window");
    row = GENERAL_FIRST_ROW;
    pointer = 0;
    OptionsMenu_open(this);
}

static inline void freeLayout(UiLayout *layout)
{
    Layout_clear(layout);
}

static inline void deleteLayout(UiLayout *layout)
{
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
}

static inline void removeHelp(OptionsMenu *self)
{
    if ((u8)SHandle_isAlive(self->helpText))
        CTask_kill(SHandle_h2p(self->helpText));
}

/* Frees the pictures and the help text. */
OptionsMenu::~OptionsMenu()
{
    for (s32 i = 0; i < OPTIONS_LAYOUTS; i++) {
        freeLayout(layouts[i]);
        deleteLayout(layouts[i]);
    }
    freeLayout(positionLayouts[0]);
    deleteLayout(positionLayouts[0]);
    freeLayout(positionLayouts[1]);
    deleteLayout(positionLayouts[1]);
    freeLayout(positionLayouts[2]);
    deleteLayout(positionLayouts[2]);
    freeLayout(brightnessLayouts[0]);
    deleteLayout(brightnessLayouts[0]);
    freeLayout(brightnessLayouts[1]);
    deleteLayout(brightnessLayouts[1]);
    freeLayout(brightnessLayouts[2]);
    deleteLayout(brightnessLayouts[2]);
    removeHelp(this);
}

/* ---- Reading and writing the settings -------------------------------------------------------------------------------- */

/* A text of up to 31 characters as a constant of 32 bytes; each use makes a constant of its own. */
#define NAME(text) (*({ static const Name name = {{text}}; &name; }))

static inline b8 isOn(Settings *settings, Name key) { return Variables_getNumber(settings, key).flag; }
static inline s32 getFlag(Settings *settings, Name key) { return Variables_getNumber(settings, key).flag; }
static inline f32 getLevel(Settings *settings, Name key) { return Variables_getNumber(settings, key).real; }
static inline Name getName(Settings *settings, Name key) { const Name &k = key; return Variables_getText(settings, k); }
static inline b8 isText(const char *text, const Name &name) { return strcmp(text, name.text) == 0; }

/* ---- Vectors with numbers that are changed one by one --------------------------------------------------------------- */

struct LaneVector;

/* One of the four numbers of a vector. */
struct Lane {
    LaneVector *const vector;
    const s32 index;
    Lane(LaneVector *vector, s32 index) : vector(vector), index(index) {}
    operator f32() const;
    void operator=(f32 value) const;
    void insert(f32 value) const;
};

struct LaneVector {
    u128 quad;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 shifted;
    /* matching device: the number is shifted to the lowest place; the nops keep the distance that mtsab needs. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->quad));
    f32 value;
    /* matching device: takes the lowest word of the 128 bits as a float. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

inline void Lane::operator=(f32 value) const { vector->quad = simd_Vector_with(vector->quad, index, value); }

/* The same as simd_Vector_with, in place. */
inline void Lane::insert(f32 value) const
{
    v2di old = (v2di)vector->quad;
    v2di mask, word;
    s32 shift = 16 - index * 4;
    mask = (v2di)(u128)0xFFFFFFFF;
    /* matching device: the float is masked as a raw register, without a move to an integer variable. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: one shift amount rotates the value and its mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    vector->quad = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)old, mask), word);
}

static inline LaneVector getVector(Settings *settings, Name key)
{
    const Name &name = key;
    LaneVector result;
    result.quad = Variables_getText(settings, name).words[0];
    return result;
}

static inline void setVector(Settings *settings, Name key, const LaneVector &vector)
{
    Name value;
    value.words[0] = vector.quad;
    value.words[1] = 0;
    Variables_setText(settings, key, value);
}

static inline b8 isOff(Settings *settings, Name key) { return (u8)Variables_getNumber(settings, key).integer ^ 1; }

static inline void setNumber(Settings *settings, Name key, s32 value)
{
    Number number;
    number.integer = value;
    Variables_setNumber(settings, key, number);
}

static inline void setLevel(Settings *settings, Name key, f32 level)
{
    Number number;
    number.real = level;
    Variables_setNumber(settings, key, number);
}

static inline void setName(Settings *settings, Name key, Name value) { Variables_setText(settings, key, value); }

/* The sound of a new choice.
 * matching device: vector stores conflict with the store of the light before them, as in retail. */
static inline void playChoice(const Name &name)
{
    Name copy;
    ((v4si *)&copy)[0] = (v4si)((const u128 *)&name)[0];
    ((v4si *)&copy)[1] = (v4si)((const u128 *)&name)[1];
    sound_play(copy);
}

static inline void playSound(Name name) { sound_play(name); }

/* Lights an answer if it is the present value of its setting. */
static inline void setLight(f32 &light, s32 value, s32 answer) { light = value == answer ? 1.0f : 0.0f; }
static inline void setLight(f32 &light, const Name &value, const char *answer) { light = strcmp(answer, value.text) == 0 ? 1.0f : 0.0f; }

/* matching device: the zero is stored as a whole number, which the compiler moves past stores of floats. */
static inline void clear(f32 &value) { *(s32 *)&value = 0; }

extern "C" {

/* Called by the constructor and each time the menu is opened: goes to the general page and lights the answers that match the
 * settings. Here the other answers are dark (0.0); OptionsMenu_draw brings them to 0.5. */
void OptionsMenu_open(OptionsMenu *self)
{
    f32 *time = self->layoutTimes;
    for (s32 i = OPTIONS_LAYOUTS - 1; i >= 0; --i)
        *time++ = 0.0f;
    self->page = OPTIONS_GENERAL_FIRST;
    setLight(self->generalLights[GENERAL_RUBY].left, getFlag(getGameValues(), NAME("ruby_flag")), 1);
    setLight(self->generalLights[GENERAL_RUBY].right, getFlag(getGameValues(), NAME("ruby_flag")), 0);
    setLight(self->generalLights[GENERAL_SUBTITLES].left, getFlag(getGameValues(), NAME("subtitle_flag")), 1);
    setLight(self->generalLights[GENERAL_SUBTITLES].right, getFlag(getGameValues(), NAME("subtitle_flag")), 0);
    setLight(self->generalLights[GENERAL_VIBRATION].left, getFlag(getGameValues(), NAME("vibration_flag")), 1);
    setLight(self->generalLights[GENERAL_VIBRATION].right, getFlag(getGameValues(), NAME("vibration_flag")), 0);
    setLight(self->generalLights[GENERAL_QUICK_COSTUME].left, getFlag(getGameValues(), NAME("quick_costume_flag")), 1);
    setLight(self->generalLights[GENERAL_QUICK_COSTUME].right, getFlag(getGameValues(), NAME("quick_costume_flag")), 0);
    setLight(self->generalLights[GENERAL_QUICK_GADGET].left, getFlag(getGameValues(), NAME("quick_mecha_flag")), 1);
    setLight(self->generalLights[GENERAL_QUICK_GADGET].right, getFlag(getGameValues(), NAME("quick_mecha_flag")), 0);

    Name output;
    output = getName(getGameValues(), NAME("sound_output_method"));
    setLight(self->outputLights[0], output, "stereo");
    setLight(self->outputLights[1], output, "monaural");
    setLight(self->outputLights[2], output, "dolby");
    {
        s32 last = (s32)(getLevel(getGameValues(), NAME("bgm_volume")) * 10.0f);
        for (s32 i = 0; i < VOLUME_BARS; ++i) {
            if (i <= last)
                self->musicLights[i] = 1.0f;
            else
                self->musicLights[i] = 0.0f;
        }
    }
    {
        s32 last = (s32)(getLevel(getGameValues(), NAME("se_volume")) * 10.0f);
        for (s32 i = 0; i < VOLUME_BARS; ++i) {
            if (i <= last)
                self->effectLights[i] = 1.0f;
            else
                self->effectLights[i] = 0.0f;
        }
    }

    Name listener;
    listener = getName(getGameValues(), NAME("listen_point"));
    setLight(self->listenerLights.left, listener, "camera");
    setLight(self->listenerLights.right, listener, "player");
    setLight(self->cameraAxisLights.left, getFlag(getGameValues(), NAME("reverse_vaxis_flag")), 1);
    setLight(self->cameraAxisLights.right, getFlag(getGameValues(), NAME("reverse_vaxis_flag")), 0);
    setLight(self->shapeLights.left, getFlag(getGameValues(), NAME("wide_screen_flag")), 0);
    {
        f32 &light = self->shapeLights.right;
        s32 isWide = getFlag(getGameValues(), NAME("wide_screen_flag"));
        /* matching device: keeps the value beside the 1.0 that is loaded next. */
        register f32 lit asm("$f1") = isWide == 1 ? 1.0f : 0.0f;
        light = lit;
    }
    clear(self->swayPhase2);
    self->positionLight = 0.0f;
    self->brightnessLight = 0.0f;
    self->resetLight = 0.0f;
    self->returnLight = 0.0f;
    self->r1Scale = 1.0f;
    self->swayPhase = 0.0f;
    self->l1Scale = 1.0f;
#ifndef VERSION_SCPS_15096
    self->row = GENERAL_FIRST_ROW;
#endif
}

/* Gives all settings their first values again; the screen has its normal shape then. */
void OptionsMenu_resetSettings(OptionsMenu *)
{
    playStatus_setDefaultOptions();
    screen_readShape();
}

/* Lets the pictures go back. The caller goes on drawing and updating until OptionsMenu_isClosed. */
void OptionsMenu_close(OptionsMenu *self)
{
    self->page = OPTIONS_CLOSING;
}

/* Removes the text that explains a row and, without hide, makes the one of the chosen row: "OPTION_000" for reset, "OPTION_001"
 * for return, one of its own for each other row and for the brightness. Its place is in pixels. */
#define SHOW_TEXT(number, key) \
    case number: \
        style = NAME("option"); \
        self->helpText = text_create("monitor", key, style); \
        break

void OptionsMenu_showHelp(OptionsMenu *self, u8 hide)
{
    Name style;

    removeHelp(self);
    if (hide)
        return;

    if ((u32)self->page < OPTIONS_SOUND) {
        switch (self->row) {
        SHOW_TEXT(GENERAL_RUBY, "OPTION_002");
        SHOW_TEXT(GENERAL_SUBTITLES, "OPTION_003");
        SHOW_TEXT(GENERAL_VIBRATION, "OPTION_004");
        SHOW_TEXT(GENERAL_QUICK_COSTUME, "OPTION_005");
        SHOW_TEXT(GENERAL_QUICK_GADGET, "OPTION_006");
        SHOW_TEXT(GENERAL_RESET, "OPTION_000");
        SHOW_TEXT(GENERAL_RETURN, "OPTION_001");
        }
    } else if (self->page == OPTIONS_SOUND) {
        switch (self->row) {
        SHOW_TEXT(SOUND_OUTPUT, "OPTION_007");
        SHOW_TEXT(SOUND_MUSIC_VOLUME, "OPTION_008");
        SHOW_TEXT(SOUND_EFFECT_VOLUME, "OPTION_009");
        SHOW_TEXT(SOUND_LISTENER, "OPTION_010");
        SHOW_TEXT(SOUND_RESET, "OPTION_000");
        SHOW_TEXT(SOUND_RETURN, "OPTION_001");
        }
    } else if (self->page == OPTIONS_SCREEN) {
        switch (self->row) {
        SHOW_TEXT(SCREEN_CAMERA_AXIS, "OPTION_011");
        SHOW_TEXT(SCREEN_SHAPE, "OPTION_012");
        SHOW_TEXT(SCREEN_POSITION, "OPTION_013");
        SHOW_TEXT(SCREEN_BRIGHTNESS, "OPTION_014");
        SHOW_TEXT(SCREEN_RESET, "OPTION_000");
        SHOW_TEXT(SCREEN_RETURN, "OPTION_001");
        }
    } else if (self->page == OPTIONS_BRIGHTNESS) {
        style = NAME("option");
        self->helpText = text_create("monitor", "OPTION_015", style);
    }

    if ((u8)SHandle_isAlive(self->helpText)) {
        TextLabel_setStays(SHandle_h2p(self->helpText), 1);
        PLACE_LABEL(SHandle_h2p(self->helpText), m2c_ee_vec4_bits(72, 298, 1, 0));
    }
}

/* The frame at which one of the eight animations is (LAYOUT_...). The pause menu waits with it until the window has begun to
 * open before it reads the input. */
f32 OptionsMenu_getLayoutTime(OptionsMenu *self, s32 layout)
{
    return self->layoutTimes[layout];
}

/* Whether all pictures are gone after OptionsMenu_close. The arrow runs in a loop and does not count. */
s32 OptionsMenu_isClosed(OptionsMenu *self)
{
    if (self->page != OPTIONS_CLOSING)
        return 0;
    f32 *time = self->layoutTimes;
    for (s32 i = 0; i < OPTIONS_LAYOUTS; i++, time++) {
        if (i != LAYOUT_ARROW && *time != 0.0f)
            return 0;
    }
    return 1;
}

/* Called for SELECT: puts the picture back into the middle of the screen while it is being moved. Always returns 1. */
s32 OptionsMenu_centerPicture(OptionsMenu *self)
{
    if (self->page == OPTIONS_POSITION) {
        LaneVector displacement;
        /* matching device: the first number is set without the helper function. */
        displacement[0].insert(0.0f);
        displacement[1] = 0.0f;
        setVector(getGameValues(), NAME("screen_displace"), displacement);
        playSound(NAME("COM3_NSYS_Camera_ZoomUP"));
    }
    return 1;
}

/* Called for CROSS and CIRCLE: resets the settings, opens the screen for the position or the brightness, or closes it. The
 * rows with two answers do nothing here. Returns 1 if the player leaves the menu. */
s32 OptionsMenu_accept(OptionsMenu *self)
{
    u32 page = self->page;
    if (page < OPTIONS_SOUND) {
        if (self->row == GENERAL_RESET) {
            playSound(NAME("COM3_NSYS_OK"));
            OptionsMenu_resetSettings(self);
        }
        if (self->row == GENERAL_RETURN) {
            playSound(NAME("COM3_NSYS_OK"));
            OptionsMenu_showHelp(self, 1);
            return 1;
        }
    } else if (page == OPTIONS_SOUND) {
        if (self->row == SOUND_RESET) {
            playSound(NAME("COM3_NSYS_OK"));
            OptionsMenu_resetSettings(self);
        }
        if (self->row == SOUND_RETURN) {
            playSound(NAME("COM3_NSYS_OK"));
            OptionsMenu_showHelp(self, 1);
            return 1;
        }
    } else if (page == OPTIONS_SCREEN) {
        if (self->row == SCREEN_POSITION) {
            Settings *settings = getGameValues();
            Name key = NAME("screen_displace");
            *(u128 *)self->oldDisplacement = Variables_getText(settings, key).words[0];
            self->positionTimes[0] = 0.0f;
            self->page = OPTIONS_POSITION;
            OptionsMenu_showHelp(self, 1);
            playSound(NAME("COM3_NSYS_OK"));
        }
        if (self->row == SCREEN_BRIGHTNESS) {
            self->page = OPTIONS_BRIGHTNESS;
            OptionsMenu_showHelp(self, 0);
            playSound(NAME("COM3_NSYS_OK"));
        }
        if (self->row == SCREEN_RESET) {
            playSound(NAME("COM3_NSYS_OK"));
            OptionsMenu_resetSettings(self);
        }
        if (self->row == SCREEN_RETURN) {
            playSound(NAME("COM3_NSYS_OK"));
            OptionsMenu_showHelp(self, 1);
            return 1;
        }
    } else if (page == OPTIONS_POSITION) {
        self->page = OPTIONS_POSITION_END;
        playSound(NAME("COM3_NSYS_OK"));
    } else if (page == OPTIONS_BRIGHTNESS) {
        self->page = OPTIONS_BRIGHTNESS_END;
        playSound(NAME("COM3_NSYS_OK"));
    }
    return 0;
}

/* Called for TRIANGLE and SQUARE, and for START: leaves the menu from a page (returns 1), or goes back to the page from one of
 * the two screens. The position of the picture is the only setting that gets its old value back. */
s32 OptionsMenu_cancel(OptionsMenu *self)
{
    Name key, value;
    u32 page = self->page;
    if (page < OPTIONS_CLOSING) {
        OptionsMenu_showHelp(self, 1);
        key = NAME("COM3_NSYS_Cansel");
        sound_play(key);
        return 1;
    }
    if (page == OPTIONS_POSITION) {
        Settings *settings = getGameValues();
        key = NAME("screen_displace");
        value.words[0] = *(u128 *)self->oldDisplacement;
        value.words[1] = 0;
        Variables_setText(settings, key, value);
        self->page = OPTIONS_POSITION_END;
        value = NAME("COM3_NSYS_Cansel");
        sound_play(value);
    } else if (page == OPTIONS_BRIGHTNESS) {
        self->page = OPTIONS_BRIGHTNESS_END;
        value = NAME("COM3_NSYS_Cansel");
        sound_play(value);
    }
    OptionsMenu_showHelp(self, 1);
    return 0;
}

/* Called for L1 and L2: screen -> general -> sound. The rows of the general page begin with 1 in the later versions, those of
 * the others with 0, so the row changes by one to stay at the same place. The Japanese version keeps the number; only the last
 * row is limited. */
void OptionsMenu_previousPage(OptionsMenu *self)
{
    s32 oldPage = self->page;
    if (oldPage == OPTIONS_GENERAL) {
        self->page = OPTIONS_SOUND;
#ifdef VERSION_SCPS_15096
        if (self->row >= SOUND_RETURN)
            self->row = SOUND_RETURN;
#else
        if (self->row >= SOUND_RETURN + 1)
            self->row = SOUND_RETURN;
        else
            self->row -= 1;
#endif
    } else if (oldPage == OPTIONS_SCREEN) {
        self->page = OPTIONS_GENERAL;
#ifdef VERSION_SCPS_15096
        if (self->row >= GENERAL_RETURN)
            self->row = GENERAL_RETURN;
#else
        if (self->row >= GENERAL_RETURN + 1)
            self->row = GENERAL_RETURN;
        else
            self->row += 1;
#endif
    } else if (oldPage == OPTIONS_GENERAL_FIRST) {
        self->page = OPTIONS_SOUND;
#ifdef VERSION_SCPS_15096
        if (self->row >= SOUND_RETURN)
            self->row = SOUND_RETURN;
#else
        if (self->row >= SOUND_RETURN + 1)
            self->row = SOUND_RETURN;
        else
            self->row -= 1;
#endif
    }

    if (oldPage != self->page) {
        self->l1Scale = 3.0f;
        self->l1ScaleStep = 0.56f;
        self->r1Scale = 1.0f;
        OptionsMenu_showHelp(self, 0);
        playSound(NAME("COM3_NSYS_Camera_ZoomUP"));
    }
}

/* Called for R1 and R2: sound -> general -> screen. The row changes as in OptionsMenu_previousPage. */
void OptionsMenu_nextPage(OptionsMenu *self)
{
    s32 oldPage = self->page;
    if (oldPage == OPTIONS_GENERAL) {
        self->page = OPTIONS_SCREEN;
#ifdef VERSION_SCPS_15096
        if (self->row >= SCREEN_RETURN)
            self->row = SCREEN_RETURN;
#else
        if (self->row >= SCREEN_RETURN + 1)
            self->row = SCREEN_RETURN;
        else
            self->row -= 1;
#endif
    } else if (oldPage == OPTIONS_SOUND) {
        self->page = OPTIONS_GENERAL;
#ifdef VERSION_SCPS_15096
        if (self->row >= GENERAL_RETURN)
            self->row = GENERAL_RETURN;
#else
        if (self->row >= GENERAL_RETURN + 1)
            self->row = GENERAL_RETURN;
        else
            self->row += 1;
        if (!self->row)
            self->row = GENERAL_FIRST_ROW;
#endif
    } else if (oldPage == OPTIONS_GENERAL_FIRST) {
        self->page = OPTIONS_SCREEN;
#ifdef VERSION_SCPS_15096
        if (self->row >= SCREEN_RETURN)
            self->row = SCREEN_RETURN;
#else
        if (self->row >= SCREEN_RETURN + 1)
            self->row = SCREEN_RETURN;
        else
            self->row -= 1;
#endif
    }

    if (oldPage != self->page) {
        self->r1Scale = 3.0f;
        self->r1ScaleStep = 0.56f;
        self->l1Scale = 1.0f;
        OptionsMenu_showHelp(self, 0);
        playSound(NAME("COM3_NSYS_Camera_ZoomUP"));
    }
}

/* Called for up: chooses the row above, or the last one from the first, and lets a row without answers flash. While the picture
 * is being moved it goes up by one step instead. On the brightness screen nothing happens. */
void OptionsMenu_moveUp(OptionsMenu *self)
{
    u32 page = self->page;
    if (page == OPTIONS_GENERAL) {
        self->row = self->row == GENERAL_FIRST_ROW ? GENERAL_RETURN : self->row - 1;
    } else if (page == OPTIONS_GENERAL_FIRST) {
        self->row = self->row == GENERAL_FIRST_ROW ? GENERAL_RETURN : self->row - 1;
    } else if (page == OPTIONS_SOUND) {
        self->row = self->row == 0 ? SOUND_RETURN : self->row - 1;
    } else if (page == OPTIONS_SCREEN) {
        self->row = self->row == 0 ? SCREEN_RETURN : self->row - 1;
    }

    if (page < OPTIONS_SOUND) {
        if (self->row == GENERAL_RESET)
            self->resetLight = 2.0f;
        if (self->row == GENERAL_RETURN)
            self->returnLight = 2.0f;
    } else if (page == OPTIONS_SOUND) {
        if (self->row == SOUND_RESET)
            self->resetLight = 2.0f;
        if (self->row == SOUND_RETURN)
            self->returnLight = 2.0f;
    } else if (page == OPTIONS_SCREEN) {
        if (self->row == SCREEN_POSITION)
            self->positionLight = 2.0f;
        if (self->row == SCREEN_BRIGHTNESS)
            self->brightnessLight = 2.0f;
        if (self->row == SCREEN_RESET)
            self->resetLight = 2.0f;
        if (self->row == SCREEN_RETURN)
            self->returnLight = 2.0f;
    } else if (page == OPTIONS_POSITION) {
        LaneVector displacement = getVector(getGameValues(), NAME("screen_displace"));
        displacement[1] = displacement[1] - 0.1f;
        if (displacement[1] <= -0.8f)
            displacement[1] = -0.8f;
        setVector(getGameValues(), NAME("screen_displace"), displacement);
    } else if (page == OPTIONS_BRIGHTNESS) {
        return;
    }
    playSound(NAME("COM3_NSYS_Cursor"));
    OptionsMenu_showHelp(self, 0);
}

/* Called for down, the same in the other direction. */
void OptionsMenu_moveDown(OptionsMenu *self)
{
    u32 page = self->page;
    if (page == OPTIONS_GENERAL) {
        self->row = self->row == GENERAL_RETURN ? GENERAL_FIRST_ROW : self->row + 1;
    } else if (page == OPTIONS_GENERAL_FIRST) {
        self->row = self->row == GENERAL_RETURN ? GENERAL_FIRST_ROW : self->row + 1;
    } else if (page == OPTIONS_SOUND) {
        self->row = self->row == SOUND_RETURN ? 0 : self->row + 1;
    } else if (page == OPTIONS_SCREEN) {
        self->row = self->row == SCREEN_RETURN ? 0 : self->row + 1;
    }

    if (page < OPTIONS_SOUND) {
        if (self->row == GENERAL_RESET)
            self->resetLight = 2.0f;
        if (self->row == GENERAL_RETURN)
            self->returnLight = 2.0f;
    } else if (page == OPTIONS_SOUND) {
        if (self->row == SOUND_RESET)
            self->resetLight = 2.0f;
        if (self->row == SOUND_RETURN)
            self->returnLight = 2.0f;
    } else if (page == OPTIONS_SCREEN) {
        if (self->row == SCREEN_POSITION)
            self->positionLight = 2.0f;
        if (self->row == SCREEN_BRIGHTNESS)
            self->brightnessLight = 2.0f;
        if (self->row == SCREEN_RESET)
            self->resetLight = 2.0f;
        if (self->row == SCREEN_RETURN)
            self->returnLight = 2.0f;
    } else if (page == OPTIONS_POSITION) {
        LaneVector displacement = getVector(getGameValues(), NAME("screen_displace"));
        displacement[1] = displacement[1] + 0.1f;
        if (displacement[1] >= 0.8f)
            displacement[1] = 0.8f;
        setVector(getGameValues(), NAME("screen_displace"), displacement);
    } else if (page == OPTIONS_BRIGHTNESS) {
        return;
    }
    playSound(NAME("COM3_NSYS_Cursor"));
    OptionsMenu_showHelp(self, 0);
}

/* Called for left. A row with two answers gets its left one, with a sound and a flash if it had the other. The sound output
 * goes round (stereo, dolby, monaural), but only when the last flash is nearly over (a light of at most 1.2). A volume goes down
 * by 0.1. The picture goes one step to the left while it is being moved. The shape of the screen takes effect at once. */
void OptionsMenu_chooseLeft(OptionsMenu *self)
{
    Name output, listener;
    if (self->page == OPTIONS_GENERAL_FIRST || self->page == OPTIONS_GENERAL) {
#define CHOOSE_ON(number, key, sound) \
        case number: \
            if (isOff(getGameValues(), key)) { \
                self->generalLights[number].left = 2.0f; \
                playChoice(sound); \
            } \
            break
        switch (self->row) {
        CHOOSE_ON(GENERAL_RUBY, NAME("ruby_flag"), NAME("COM3_NSYS_OK"));
        CHOOSE_ON(GENERAL_SUBTITLES, NAME("subtitle_flag"), NAME("COM3_NSYS_OK"));
        CHOOSE_ON(GENERAL_VIBRATION, NAME("vibration_flag"), NAME("COM3_NSYS_OK"));
        CHOOSE_ON(GENERAL_QUICK_COSTUME, NAME("quick_costume_flag"), NAME("COM3_NSYS_OK"));
        CHOOSE_ON(GENERAL_QUICK_GADGET, NAME("quick_mecha_flag"), NAME("COM3_NSYS_OK"));
        }
#undef CHOOSE_ON
        switch (self->row) {
        case GENERAL_RUBY: setNumber(getGameValues(), NAME("ruby_flag"), 1); break;
        case GENERAL_SUBTITLES: setNumber(getGameValues(), NAME("subtitle_flag"), 1); break;
        case GENERAL_VIBRATION: setNumber(getGameValues(), NAME("vibration_flag"), 1); break;
        case GENERAL_QUICK_COSTUME: setNumber(getGameValues(), NAME("quick_costume_flag"), 1); break;
        case GENERAL_QUICK_GADGET: setNumber(getGameValues(), NAME("quick_mecha_flag"), 1); break;
        }
    } else if (self->page == OPTIONS_SOUND) {
        switch (self->row) {
        case SOUND_OUTPUT: {
            f32 limit = 1.2f;
            output = getName(getGameValues(), NAME("sound_output_method"));
            if ((strcmp("stereo", output.text) == 0) & (self->outputLights[0] <= limit) & (self->outputLights[1] <= limit)) {
                setName(getGameValues(), NAME("sound_output_method"), NAME("dolby"));
                self->outputLights[2] = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            } else if ((strcmp("monaural", output.text) == 0) & (self->outputLights[1] <= limit) & (self->outputLights[2] <= limit)) {
                setName(getGameValues(), NAME("sound_output_method"), NAME("stereo"));
                self->outputLights[0] = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            } else if ((strcmp("dolby", output.text) == 0) & (self->outputLights[0] <= limit) & (self->outputLights[2] <= limit)) {
                setName(getGameValues(), NAME("sound_output_method"), NAME("monaural"));
                self->outputLights[1] = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        }
        case SOUND_MUSIC_VOLUME: {
            f32 level = getLevel(getGameValues(), NAME("bgm_volume"));
            level -= 0.1f;
            if (level <= 0.0f)
                level = 0.0f;
            else
                playChoice(NAME("COM3_NSYS_OK"));
            setLevel(getGameValues(), NAME("bgm_volume"), level);
            break;
        }
        case SOUND_EFFECT_VOLUME: {
            f32 level = getLevel(getGameValues(), NAME("se_volume"));
            level -= 0.1f;
            if (level <= 0.0f)
                level = 0.0f;
            else
                playChoice(NAME("COM3_NSYS_OK"));
            setLevel(getGameValues(), NAME("se_volume"), level);
            break;
        }
        case SOUND_LISTENER: {
            listener = getName(getGameValues(), NAME("listen_point"));
            if (isText("player", listener)) {
                setName(getGameValues(), NAME("listen_point"), NAME("camera"));
                self->listenerLights.left = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        }
        }
    } else if (self->page == OPTIONS_SCREEN) {
        switch (self->row) {
        case SCREEN_CAMERA_AXIS:
            if (isOff(getGameValues(), NAME("reverse_vaxis_flag"))) {
                self->cameraAxisLights.left = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        case SCREEN_SHAPE:
            if (isOn(getGameValues(), NAME("wide_screen_flag"))) {
                self->shapeLights.left = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        }
        switch (self->row) {
        case SCREEN_CAMERA_AXIS: setNumber(getGameValues(), NAME("reverse_vaxis_flag"), 1); break;
        case SCREEN_SHAPE: setNumber(getGameValues(), NAME("wide_screen_flag"), 0); break;
        }
    } else if (self->page == OPTIONS_POSITION) {
        LaneVector displacement = getVector(getGameValues(), NAME("screen_displace"));
        displacement[0] = displacement[0] - 0.1f;
        if (displacement[0] <= -0.8f)
            displacement[0] = -0.8f;
        setVector(getGameValues(), NAME("screen_displace"), displacement);
        playChoice(NAME("COM3_NSYS_Cursor"));
    }
    screen_readShape();
}

/* Called for right: the right answer; the sound output in the other direction (stereo, monaural, dolby); a volume goes up by 0.1,
 * and its new bar flashes; the picture goes to the right. */
void OptionsMenu_chooseRight(OptionsMenu *self)
{
    Name output, listener;
    if (self->page == OPTIONS_GENERAL_FIRST || self->page == OPTIONS_GENERAL) {
#define CHOOSE_OFF(number, key, sound) \
        case number: \
            if (isOn(getGameValues(), key)) { \
                self->generalLights[number].right = 2.0f; \
                playChoice(sound); \
            } \
            break
        switch (self->row) {
        CHOOSE_OFF(GENERAL_RUBY, NAME("ruby_flag"), NAME("COM3_NSYS_OK"));
        CHOOSE_OFF(GENERAL_SUBTITLES, NAME("subtitle_flag"), NAME("COM3_NSYS_OK"));
        CHOOSE_OFF(GENERAL_VIBRATION, NAME("vibration_flag"), NAME("COM3_NSYS_OK"));
        CHOOSE_OFF(GENERAL_QUICK_COSTUME, NAME("quick_costume_flag"), NAME("COM3_NSYS_OK"));
        CHOOSE_OFF(GENERAL_QUICK_GADGET, NAME("quick_mecha_flag"), NAME("COM3_NSYS_OK"));
        }
#undef CHOOSE_OFF
        switch (self->row) {
        case GENERAL_RUBY: setNumber(getGameValues(), NAME("ruby_flag"), 0); break;
        case GENERAL_SUBTITLES: setNumber(getGameValues(), NAME("subtitle_flag"), 0); break;
        case GENERAL_VIBRATION: setNumber(getGameValues(), NAME("vibration_flag"), 0); break;
        case GENERAL_QUICK_COSTUME: setNumber(getGameValues(), NAME("quick_costume_flag"), 0); break;
        case GENERAL_QUICK_GADGET: setNumber(getGameValues(), NAME("quick_mecha_flag"), 0); break;
        }
    } else if (self->page == OPTIONS_SOUND) {
        f32 level;
        switch (self->row) {
        case SOUND_OUTPUT: {
            f32 limit = 1.2f;
            output = getName(getGameValues(), NAME("sound_output_method"));
            if ((strcmp("stereo", output.text) == 0) & (self->outputLights[0] <= limit) & (self->outputLights[2] <= limit)) {
                setName(getGameValues(), NAME("sound_output_method"), NAME("monaural"));
                self->outputLights[1] = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            } else if ((strcmp("monaural", output.text) == 0) & (self->outputLights[0] <= limit) & (self->outputLights[1] <= limit)) {
                setName(getGameValues(), NAME("sound_output_method"), NAME("dolby"));
                self->outputLights[2] = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            } else if ((strcmp("dolby", output.text) == 0) & (self->outputLights[1] <= limit) & (self->outputLights[2] <= limit)) {
                setName(getGameValues(), NAME("sound_output_method"), NAME("stereo"));
                self->outputLights[0] = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        }
        case SOUND_MUSIC_VOLUME: {
            s32 bar = (s32)((getLevel(getGameValues(), NAME("bgm_volume")) + 0.01f) * 10.0f);
            if (bar != VOLUME_BARS) {
                level = (bar + 1) * (1.0f / 10.0f);
                setLevel(getGameValues(), NAME("bgm_volume"), level);
                self->musicLights[bar] = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        }
        case SOUND_EFFECT_VOLUME: {
            s32 bar = (s32)((getLevel(getGameValues(), NAME("se_volume")) + 0.01f) * 10.0f);
            if (bar != VOLUME_BARS) {
                level = (bar + 1) * (1.0f / 10.0f);
                setLevel(getGameValues(), NAME("se_volume"), level);
                self->effectLights[bar] = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        }
        case SOUND_LISTENER: {
            listener = getName(getGameValues(), NAME("listen_point"));
            if (isText("camera", listener)) {
                setName(getGameValues(), NAME("listen_point"), NAME("player"));
                self->listenerLights.right = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        }
        }
    } else if (self->page == OPTIONS_SCREEN) {
        switch (self->row) {
        case SCREEN_CAMERA_AXIS:
            if (isOn(getGameValues(), NAME("reverse_vaxis_flag"))) {
                self->cameraAxisLights.right = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        case SCREEN_SHAPE:
            if (isOff(getGameValues(), NAME("wide_screen_flag"))) {
                self->shapeLights.right = 2.0f;
                playChoice(NAME("COM3_NSYS_OK"));
            }
            break;
        }
        switch (self->row) {
        case SCREEN_CAMERA_AXIS: setNumber(getGameValues(), NAME("reverse_vaxis_flag"), 0); break;
        case SCREEN_SHAPE: setNumber(getGameValues(), NAME("wide_screen_flag"), 1); break;
        }
    } else if (self->page == OPTIONS_POSITION) {
        LaneVector displacement = getVector(getGameValues(), NAME("screen_displace"));
        displacement[0] = displacement[0] + 0.1f;
        if (displacement[0] >= 0.8f)
            displacement[0] = 0.8f;
        setVector(getGameValues(), NAME("screen_displace"), displacement);
        playChoice(NAME("COM3_NSYS_Cursor"));
    }
    screen_readShape();
}

}

/* ---- Drawing --------------------------------------------------------------------------------------------------------- */

/* The light of an answer: 1.0 for the chosen one, 0.5 for the others. A flash (2.0) fades to it. */
static inline void lightChosen(f32 &light)
{
    light *= 0.92f;
    if (light <= 1.0f)
        light = 1.0f;
}

static inline void lightOther(f32 &light)
{
    light *= 0.86f;
    if (light <= 0.5f)
        light = 0.5f;
}

/* Moves a light on and shows an answer with it. A macro: retail reads the layout again for each call. */
#define SHOW_ANSWER_AS(layout, part, isChosen, light, shown) \
    do { \
        if (isChosen) \
            lightChosen(light); \
        else \
            lightOther(light); \
        Layout_setPictureBrightness(self->layouts[layout], Layout_findPictureOrFirst(self->layouts[layout], part), shown); \
    } while (0)
#define SHOW_ANSWER(layout, part, isChosen, light) SHOW_ANSWER_AS(layout, part, isChosen, light, light)

/* The row for the kana is empty in the later versions. */
#ifdef VERSION_SCPS_15096
#define SHOW_RUBY_ANSWER(part, isChosen, light) SHOW_ANSWER(LAYOUT_GENERAL, part, isChosen, light)
#else
#define SHOW_RUBY_ANSWER(part, isChosen, light) SHOW_ANSWER_AS(LAYOUT_GENERAL, part, isChosen, light, 0.0f)
#endif

/* The opacity of one of the pictures with which a row without answers shows that it can be accepted. */
#define SET_OPACITY(layout, part, opacity) \
    Layout_setPictureOpacity(self->layouts[layout], Layout_findPictureOrFirst(self->layouts[layout], part), 0, opacity)

/* Draws a picture of the two screens in this frame. */
#define SHOW_LAYOUT(group, n) \
    do { \
        Layout_setFlags(self->group##Layouts[n], 8); \
        Layout_setFrame(self->group##Layouts[n], self->group##Times[n]); \
    } while (0)

/* matching device: the two phases are copied as different types, so that the second load can pass the first store. */
struct FirstPhase { f32 radians; };
struct SecondPhase { f32 radians; };

static inline f32 nextPhase(f32 phase, f32 step) { return phase >= 3.14f ? phase - 3.14f : phase + step; }
static inline void turnPhase(f32 &result, f32 phase, f32 step) { result = nextPhase(phase, step); }
static inline void slowDown(f32 &step) { step *= 0.86f; }

extern "C" {

/* Called in each frame while the menu is open, before OptionsMenu_update: gives all pictures their animation, light and scale
 * and lets the pointer glide to the chosen row. The pictures themselves are drawn with the layer of sprites. */
void OptionsMenu_draw(OptionsMenu *self)
{
    for (s32 i = 0; i < OPTIONS_LAYOUTS; i++) {
        Layout_setFlags(self->layouts[i], 8);
        Layout_setPlaceFrame(self->layouts[i], self->layoutTimes[i]);
    }

    /* The buttons L1 and R1 sway a little, except on the last page of their side, where they shrink to nothing. */
    f32 &phase = self->swayPhase;
    f32 sway = sin(phase) * 0.003f;
    f32 sway2 = cos(self->swayPhase2) * 0.006f;
    FirstPhase next;
    next.radians = nextPhase(phase, 0.2f);
    *(FirstPhase *)&phase = next;
    SecondPhase present = *(SecondPhase *)&self->swayPhase2;
    turnPhase(self->swayPhase2, present.radians, 0.1f);

    if (self->page == OPTIONS_SOUND) {
        Layout_setPictureScale(self->layouts[LAYOUT_PAGE_BUTTONS], self->l1Parts[0], self->l1Scale, self->l1Scale + sway2);
        Layout_setPictureScale(self->layouts[LAYOUT_PAGE_BUTTONS], self->l1Parts[1], self->l1Scale, self->l1Scale);
        if (self->l1Scale < 0.3f)
            self->l1Scale = 0.0f;
        else
            self->l1Scale -= self->l1ScaleStep;
        slowDown(self->l1ScaleStep);
    } else {
        Layout_setPictureScale(self->layouts[LAYOUT_PAGE_BUTTONS], self->l1Parts[0], self->l1Scale, self->l1Scale);
        Layout_setPictureScale(self->layouts[LAYOUT_PAGE_BUTTONS], self->l1Parts[1], self->l1Scale, self->l1Scale);
        Layout_setPictureOffset(self->layouts[LAYOUT_PAGE_BUTTONS], self->l1Parts[0], -(sway2 + sway), 0.0f);
        Layout_setPictureOffset(self->layouts[LAYOUT_PAGE_BUTTONS], self->l1Parts[1], -(sway2 + sway), 0.0f);
        if (self->l1Scale > 1.0f)
            self->l1Scale -= self->l1ScaleStep;
        else if (self->l1Scale < 1.0f)
            self->l1Scale += self->l1ScaleStep;
        slowDown(self->l1ScaleStep);
    }

    if ((self->page == OPTIONS_SCREEN) | (self->page == OPTIONS_POSITION_END)) {
        Layout_setPictureScale(self->layouts[LAYOUT_PAGE_BUTTONS], self->r1Parts[0], self->r1Scale, self->r1Scale);
        Layout_setPictureScale(self->layouts[LAYOUT_PAGE_BUTTONS], self->r1Parts[1], self->r1Scale, self->r1Scale);
        if (self->r1Scale < 0.3f)
            self->r1Scale = 0.0f;
        else
            self->r1Scale -= self->r1ScaleStep;
        slowDown(self->r1ScaleStep);
    } else {
        Layout_setPictureScale(self->layouts[LAYOUT_PAGE_BUTTONS], self->r1Parts[0], self->r1Scale, self->r1Scale);
        Layout_setPictureScale(self->layouts[LAYOUT_PAGE_BUTTONS], self->r1Parts[1], self->r1Scale, self->r1Scale);
        Layout_setPictureOffset(self->layouts[LAYOUT_PAGE_BUTTONS], self->r1Parts[0], sway2 + sway, 0.0f);
        Layout_setPictureOffset(self->layouts[LAYOUT_PAGE_BUTTONS], self->r1Parts[1], sway2 + sway, 0.0f);
        if (self->r1Scale > 1.0f)
            self->r1Scale -= self->r1ScaleStep;
        else if (self->r1Scale < 1.0f)
            self->r1Scale += self->r1ScaleStep;
        slowDown(self->r1ScaleStep);
    }

    /* The answers of the general page: "op_ans_0", the row, and 0 for on or 1 for off. */
    SHOW_RUBY_ANSWER("op_ans_000", isOn(getGameValues(), NAME("ruby_flag")), self->generalLights[GENERAL_RUBY].left);
    SHOW_RUBY_ANSWER("op_ans_001", !isOn(getGameValues(), NAME("ruby_flag")), self->generalLights[GENERAL_RUBY].right);
    SHOW_ANSWER(LAYOUT_GENERAL, "op_ans_010", isOn(getGameValues(), NAME("subtitle_flag")), self->generalLights[GENERAL_SUBTITLES].left);
    SHOW_ANSWER(LAYOUT_GENERAL, "op_ans_011", !isOn(getGameValues(), NAME("subtitle_flag")), self->generalLights[GENERAL_SUBTITLES].right);
    SHOW_ANSWER(LAYOUT_GENERAL, "op_ans_020", isOn(getGameValues(), NAME("vibration_flag")), self->generalLights[GENERAL_VIBRATION].left);
    SHOW_ANSWER(LAYOUT_GENERAL, "op_ans_021", !isOn(getGameValues(), NAME("vibration_flag")), self->generalLights[GENERAL_VIBRATION].right);
    SHOW_ANSWER(LAYOUT_GENERAL, "op_ans_030", isOn(getGameValues(), NAME("quick_costume_flag")), self->generalLights[GENERAL_QUICK_COSTUME].left);
    SHOW_ANSWER(LAYOUT_GENERAL, "op_ans_031", !isOn(getGameValues(), NAME("quick_costume_flag")), self->generalLights[GENERAL_QUICK_COSTUME].right);
    SHOW_ANSWER(LAYOUT_GENERAL, "op_ans_040", isOn(getGameValues(), NAME("quick_mecha_flag")), self->generalLights[GENERAL_QUICK_GADGET].left);
    SHOW_ANSWER(LAYOUT_GENERAL, "op_ans_041", !isOn(getGameValues(), NAME("quick_mecha_flag")), self->generalLights[GENERAL_QUICK_GADGET].right);

    Name output;
    output = getName(getGameValues(), NAME("sound_output_method"));
    SHOW_ANSWER(LAYOUT_SOUND, "op_ans_100", isText("stereo", output), self->outputLights[0]);
    SHOW_ANSWER(LAYOUT_SOUND, "op_ans_101", isText("monaural", output), self->outputLights[1]);
    SHOW_ANSWER(LAYOUT_SOUND, "op_ans_102", isText("dolby", output), self->outputLights[2]);

    /* The bars of the volumes. 0.01 makes up for the rounding of the steps of 0.1. */
    Name part;
    f32 volume = getLevel(getGameValues(), NAME("bgm_volume")) + 0.01f;
    for (s32 i = 0; i < VOLUME_BARS; i++) {
        if (i < (s32)(volume * 10.0f))
            lightChosen(self->musicLights[i]);
        else
            lightOther(self->musicLights[i]);
        sprintf(part.text, "bgmVol%02d", i);
        Layout_setPictureBrightness(self->layouts[LAYOUT_SOUND], Layout_findPictureOrFirst(self->layouts[LAYOUT_SOUND], part.text), self->musicLights[i]);
    }
    volume = getLevel(getGameValues(), NAME("se_volume")) + 0.01f;
    for (s32 i = 0; i < VOLUME_BARS; i++) {
        if (i < (s32)(volume * 10.0f))
            lightChosen(self->effectLights[i]);
        else
            lightOther(self->effectLights[i]);
        sprintf(part.text, "seVol%02d", i);
        Layout_setPictureBrightness(self->layouts[LAYOUT_SOUND], Layout_findPictureOrFirst(self->layouts[LAYOUT_SOUND], part.text), self->effectLights[i]);
    }

    Name listener;
    listener = getName(getGameValues(), NAME("listen_point"));
    SHOW_ANSWER(LAYOUT_SOUND, "op_ans_130", isText("camera", listener), self->listenerLights.left);
    SHOW_ANSWER(LAYOUT_SOUND, "op_ans_131", isText("player", listener), self->listenerLights.right);

    SHOW_ANSWER(LAYOUT_SCREEN, "op_ans_200", isOn(getGameValues(), NAME("reverse_vaxis_flag")), self->cameraAxisLights.left);
    SHOW_ANSWER(LAYOUT_SCREEN, "op_ans_201", !isOn(getGameValues(), NAME("reverse_vaxis_flag")), self->cameraAxisLights.right);
    SHOW_ANSWER(LAYOUT_SCREEN, "op_ans_210", !isOn(getGameValues(), NAME("wide_screen_flag")), self->shapeLights.left);
    SHOW_ANSWER(LAYOUT_SCREEN, "op_ans_211", isOn(getGameValues(), NAME("wide_screen_flag")), self->shapeLights.right);

    /* The rows without answers: a word and the button with which they are accepted. */
    if (self->page == OPTIONS_SCREEN) {
        if (self->row == SCREEN_POSITION)
            lightChosen(self->positionLight);
        else
            lightOther(self->positionLight);
    }
    SET_OPACITY(LAYOUT_SCREEN, "posDecideName", self->positionLight);
    SET_OPACITY(LAYOUT_SCREEN, "posDecideBase", self->positionLight);
    SET_OPACITY(LAYOUT_SCREEN, "posButtonCross", self->positionLight);
    SET_OPACITY(LAYOUT_SCREEN, "posButtonCircle", self->positionLight);
    if (self->page == OPTIONS_SCREEN) {
        if (self->row == SCREEN_BRIGHTNESS)
            lightChosen(self->brightnessLight);
        else
            lightOther(self->brightnessLight);
    }
    SET_OPACITY(LAYOUT_SCREEN, "brightDecideName", self->brightnessLight);
    SET_OPACITY(LAYOUT_SCREEN, "brightDecideBase", self->brightnessLight);
    SET_OPACITY(LAYOUT_SCREEN, "brightButtonCross", self->brightnessLight);
    SET_OPACITY(LAYOUT_SCREEN, "brightButtonCircle", self->brightnessLight);

    if (self->row == (self->page == OPTIONS_GENERAL_FIRST || self->page == OPTIONS_GENERAL ? GENERAL_RESET : SOUND_RESET))
        lightChosen(self->resetLight);
    else
        lightOther(self->resetLight);
    SET_OPACITY(LAYOUT_BASE, "resetDecideName", self->resetLight);
    SET_OPACITY(LAYOUT_BASE, "resetDecideBase", self->resetLight);
    SET_OPACITY(LAYOUT_BASE, "resetButtonCross", self->resetLight);
    SET_OPACITY(LAYOUT_BASE, "resetButtonCircle", self->resetLight);
    if (self->row == (self->page == OPTIONS_GENERAL_FIRST || self->page == OPTIONS_GENERAL ? GENERAL_RETURN : SOUND_RETURN))
        lightChosen(self->returnLight);
    else
        lightOther(self->returnLight);
    SET_OPACITY(LAYOUT_BASE, "retDecideName", self->returnLight);
    SET_OPACITY(LAYOUT_BASE, "retDecideBase", self->returnLight);
    SET_OPACITY(LAYOUT_BASE, "retButtonCross", self->returnLight);
    SET_OPACITY(LAYOUT_BASE, "retButtonCircle", self->returnLight);

    if (self->page == OPTIONS_POSITION) {
        SHOW_LAYOUT(position, 0);
        SHOW_LAYOUT(position, 1);
        SHOW_LAYOUT(position, 2);
    }
    if (self->page == OPTIONS_BRIGHTNESS) {
        SHOW_LAYOUT(brightness, 0);
        SHOW_LAYOUT(brightness, 1);
        SHOW_LAYOUT(brightness, 2);
    }

    /* The pointer goes to the middle of the name of the chosen row. */
    UiLayout *layout = self->layouts[LAYOUT_BASE];
    s32 row = 0;
    if (self->page == OPTIONS_GENERAL) {
        if (self->row < GENERAL_RESET)
            layout = self->layouts[LAYOUT_GENERAL];
        row = self->generalParts[self->row];
    } else if (self->page == OPTIONS_GENERAL_FIRST) {
        if (self->row < GENERAL_RESET)
            layout = self->layouts[LAYOUT_GENERAL];
        row = self->generalParts[self->row];
    } else if (self->page == OPTIONS_SOUND) {
        if (self->row < SOUND_RESET)
            layout = self->layouts[LAYOUT_SOUND];
        row = self->soundParts[self->row];
    } else if (self->page == OPTIONS_SCREEN || self->page == OPTIONS_POSITION_END) {
        if (self->row < SCREEN_RESET)
            layout = self->layouts[LAYOUT_SCREEN];
        row = self->screenParts[self->row];
    }
    LaneVector place;
    place.quad = Layout_getPicturePoint(layout, row, 4);
    if (self->pointer)
        MenuPointer_moveTo(self->pointer, place[0], place[1], 0.64f);
}

static inline f32 larger(f32 a, f32 b) { return a >? b; }

/*
 * Called in each frame after OptionsMenu_draw: moves the animations by one frame, those of the present page to their end and
 * the others back to 0. When a picture of the two screens is back, the page with the rows comes again.
 *
 * The animation of the general page has several parts: 0 to 10 comes in, 10 is at rest, 10 to 20 goes away for the sound page,
 * 21 to the end (22) is gone for the screen page.
 */
void OptionsMenu_update(OptionsMenu *self)
{
    if ((self->page != OPTIONS_CLOSING && self->page != OPTIONS_POSITION) & (self->page != OPTIONS_BRIGHTNESS)) {
        for (s32 i = LAYOUT_WINDOW; i <= LAYOUT_BASE; ++i) {
            if (self->layoutTimes[i] >= self->layoutEnds[i])
                self->layoutTimes[i] = self->layoutEnds[i];
            else
                self->layoutTimes[i] += 1.0f;
        }
    }

    if (self->page == OPTIONS_GENERAL_FIRST) {
        self->layoutTimes[LAYOUT_GENERAL] = self->layoutTimes[LAYOUT_BASE];
        self->layoutTimes[LAYOUT_SOUND] = 0.0f;
        self->layoutTimes[LAYOUT_SCREEN] = 0.0f;
    } else if (self->page == OPTIONS_CLOSING) {
        if ((s32)self->layoutTimes[LAYOUT_GENERAL] >= 20)
            self->layoutTimes[LAYOUT_GENERAL] = 0.0f;
        for (s32 i = 0; i < OPTIONS_LAYOUTS; ++i) {
            self->layoutTimes[i] -= 1.0f;
            if (self->layoutTimes[i] <= 0.0f)
                self->layoutTimes[i] = 0.0f;
        }
    } else if (self->page == OPTIONS_GENERAL) {
        if ((s32)self->layoutTimes[LAYOUT_GENERAL] == 22)
            self->layoutTimes[LAYOUT_GENERAL] = 10.0f;
        self->layoutTimes[LAYOUT_GENERAL] -= 1.0f;
        if (self->layoutTimes[LAYOUT_GENERAL] <= 10.0f)
            self->layoutTimes[LAYOUT_GENERAL] = 10.0f;
        self->layoutTimes[LAYOUT_SOUND] -= 1.0f;
        if (self->layoutTimes[LAYOUT_SOUND] <= 0.0f)
            self->layoutTimes[LAYOUT_SOUND] = 0.0f;
        self->layoutTimes[LAYOUT_SCREEN] -= 1.0f;
        if (self->layoutTimes[LAYOUT_SCREEN] <= 0.0f)
            self->layoutTimes[LAYOUT_SCREEN] = 0.0f;
    } else if (self->page == OPTIONS_SOUND) {
        self->layoutTimes[LAYOUT_GENERAL] += 1.0f;
        if (self->layoutTimes[LAYOUT_GENERAL] >= 20.0f)
            self->layoutTimes[LAYOUT_GENERAL] = 20.0f;
        self->layoutTimes[LAYOUT_SOUND] += 1.0f;
        if (self->layoutTimes[LAYOUT_SOUND] >= self->layoutEnds[LAYOUT_SOUND])
            self->layoutTimes[LAYOUT_SOUND] = self->layoutEnds[LAYOUT_SOUND];
        self->layoutTimes[LAYOUT_SCREEN] -= 1.0f;
        if (self->layoutTimes[LAYOUT_SCREEN] <= 0.0f)
            self->layoutTimes[LAYOUT_SCREEN] = 0.0f;
    } else if (self->page == OPTIONS_SCREEN) {
        if ((s32)self->layoutTimes[LAYOUT_GENERAL] == 10)
            self->layoutTimes[LAYOUT_GENERAL] = 21.0f;
        self->layoutTimes[LAYOUT_GENERAL] += 1.0f;
        if (self->layoutTimes[LAYOUT_GENERAL] >= self->layoutEnds[LAYOUT_GENERAL])
            self->layoutTimes[LAYOUT_GENERAL] = self->layoutEnds[LAYOUT_GENERAL];
        self->layoutTimes[LAYOUT_SCREEN] += 1.0f;
        if (self->layoutTimes[LAYOUT_SCREEN] >= self->layoutEnds[LAYOUT_SCREEN])
            self->layoutTimes[LAYOUT_SCREEN] = self->layoutEnds[LAYOUT_SCREEN];
        self->layoutTimes[LAYOUT_SOUND] -= 1.0f;
        if (self->layoutTimes[LAYOUT_SOUND] <= 0.0f)
            self->layoutTimes[LAYOUT_SOUND] = 0.0f;
    } else if (self->page == OPTIONS_POSITION) {
        if ((s32)self->layoutTimes[LAYOUT_GENERAL] >= 20)
            self->layoutTimes[LAYOUT_GENERAL] = 0.0f;
        for (s32 i = 0; i < OPTIONS_LAYOUTS; ++i) {
            self->layoutTimes[i] -= 1.0f;
            if (self->layoutTimes[i] <= 0.0f)
                self->layoutTimes[i] = 0.0f;
        }
        self->positionTimes[0] += 1.0f;
        if (self->positionTimes[0] >= self->positionEnds[0])
            self->positionTimes[0] = 0.0f;
        self->positionTimes[1] += 1.0f;
        if (self->positionTimes[1] >= self->positionEnds[1])
            self->positionTimes[1] = self->positionEnds[1];
        self->positionTimes[2] += 1.0f;
        if (self->positionTimes[2] >= self->positionEnds[2])
            self->positionTimes[2] = self->positionEnds[2];
    } else if (self->page == OPTIONS_POSITION_END) {
        self->layoutTimes[LAYOUT_GENERAL] = self->layoutEnds[LAYOUT_GENERAL];
        self->layoutTimes[LAYOUT_SCREEN] += 1.0f;
        if (self->layoutTimes[LAYOUT_SCREEN] >= self->layoutEnds[LAYOUT_SCREEN])
            self->layoutTimes[LAYOUT_SCREEN] = self->layoutEnds[LAYOUT_SCREEN];
        self->layoutTimes[LAYOUT_SOUND] = 0.0f;
        self->positionTimes[0] += 2.0f;
        if (self->positionTimes[0] >= self->positionEnds[0])
            self->positionTimes[0] = self->positionEnds[0];
        self->positionTimes[1] -= 2.0f;
        if (self->positionTimes[1] <= 0.0f)
            self->positionTimes[1] = 0.0f;
        self->positionTimes[2] = larger(0.0f, self->positionTimes[2] - 2.0f);
        if ((self->positionTimes[0] >= self->positionEnds[0]) & (self->positionTimes[1] <= 0.0f)) {
            self->page = OPTIONS_SCREEN;
            OptionsMenu_showHelp(self, 0);
        }
    } else if (self->page == OPTIONS_BRIGHTNESS) {
        if ((s32)self->layoutTimes[LAYOUT_GENERAL] >= 20)
            self->layoutTimes[LAYOUT_GENERAL] = 0.0f;
        for (s32 i = 0; i < OPTIONS_LAYOUTS; ++i) {
            self->layoutTimes[i] -= 1.0f;
            if (self->layoutTimes[i] <= 0.0f)
                self->layoutTimes[i] = 0.0f;
        }
        self->brightnessTimes[0] += 1.0f;
        if (self->brightnessTimes[0] >= self->brightnessEnds[0])
            self->brightnessTimes[0] = self->brightnessEnds[0];
        self->brightnessTimes[1] += 1.0f;
        if (self->brightnessTimes[1] >= self->brightnessEnds[1])
            self->brightnessTimes[1] = self->brightnessEnds[1];
        self->brightnessTimes[2] += 1.0f;
        if (self->brightnessTimes[2] >= self->brightnessEnds[2])
            self->brightnessTimes[2] = self->brightnessEnds[2];
    } else if (self->page == OPTIONS_BRIGHTNESS_END) {
        self->layoutTimes[LAYOUT_GENERAL] = self->layoutEnds[LAYOUT_GENERAL];
        self->layoutTimes[LAYOUT_SCREEN] += 1.0f;
        if (self->layoutTimes[LAYOUT_SCREEN] >= self->layoutEnds[LAYOUT_SCREEN])
            self->layoutTimes[LAYOUT_SCREEN] = self->layoutEnds[LAYOUT_SCREEN];
        self->layoutTimes[LAYOUT_SOUND] = 0.0f;
        self->brightnessTimes[0] += 1.0f;
        if (self->brightnessTimes[0] >= self->brightnessEnds[0])
            self->brightnessTimes[0] = 0.0f;
        self->brightnessTimes[1] += 1.0f;
        if (self->brightnessTimes[1] >= self->brightnessEnds[1])
            self->brightnessTimes[1] = 0.0f;
        self->brightnessTimes[2] += 1.0f;
        if (self->brightnessTimes[2] >= self->brightnessEnds[2])
            self->brightnessTimes[2] = 0.0f;
        if ((self->brightnessTimes[0] <= 0.0f) & (self->brightnessTimes[1] <= 0.0f) & (self->brightnessTimes[2] <= 0.0f)) {
            self->page = OPTIONS_SCREEN;
            OptionsMenu_showHelp(self, 0);
        }
    }

    if (self->layoutEnds[LAYOUT_ARROW] <= self->layoutTimes[LAYOUT_ARROW])
        self->layoutTimes[LAYOUT_ARROW] = 0.0f;
    else
        self->layoutTimes[LAYOUT_ARROW] += 1.0f;
}

}
