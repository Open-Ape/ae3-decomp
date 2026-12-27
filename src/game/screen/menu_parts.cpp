/*
 * The building blocks of the menus, the title and the mini games: a cursor on a grid and two menus made of it, a sprite that shows
 * that it is chosen, the music of a menu, and the tasks of which every menu consists. The header says what each class is for.
 */
#include "game/screen/menu_parts.h"
#include "game/screen/menu_keys.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

/* A text that a header of the original put into each of its files, unused here. matching device: it keeps the first number of this
 * file at its place. */
extern const char menuParts_topLevel[];
const char menuParts_topLevel[] = "top level";

typedef simd::Floats Floats;
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef int Doublewords __attribute__((mode(V2DI)));
typedef unsigned int size_t;

struct TextLabel;           /* a text on the screen (text_panel.h) */

extern "C" {
extern f32 game_pictureRate;      /* frames per second */
extern f32 game_pictureTime;      /* seconds per frame */

void *malloc(size_t size);
void free(void *block);
void *malloc_alloc_oom_malloc(size_t size);   /* what the library does when there is no memory */
void *memmove(void *to, const void *from, size_t bytes);
void free(void *block);    /* free, for the vector of locators */
void _ZdlPv(void *block);
void _ZdaPv(void *block);
s32 atexit(void (*function)());
s32 snprintf(char *text, size_t size, const char *format, ...);
s32 strcmp(const char *a, const char *b);
size_t strlen(const char *text);
f32 fastSin(f32 angle);
simd::Octaword Octaword_fromText(const char *text);

/* Objects behind handles. */
s32 SHandle_isAlive(s32 handle);          /* whether the object still exists */
TextLabel *SHandle_h2p(s32 handle);   /* the object */

/* Texts on the screen. */
s32 text_create(const char *file, const char *key, simd::Octaword style);     /* makes a label and returns its handle */
void CTask_kill(TextLabel *label);   /* removes it */
void TextLabel_setStays(TextLabel *label, s32 visible);
void TextLabel_setInstant(TextLabel *label, s32 atOnce);   /* all letters come at once */
void TextLabel_setFadesIn(TextLabel *label, s32 fadesIn);
void TextLabel_setScreenPlace(TextLabel *label, u128 place);   /* in parts of the screen, 0 to 1 */
void TextLabel_setScale(TextLabel *label, u128 scale);

/* Streams of music. */
void bgm_unload(s32 stream);         /* closes it */
void bgm_stop(s32 stream, u8 unknown);     /* stops it */
void bgm_setVolume(s32 stream, f32 volume);

/* One float of a vector. */
f32 simd_Vector_get(u128 vector, s32 lane);
u128 simd_Vector_with(u128 vector, s32 lane, f32 value);   /* returns the vector with another value in that place */
}

/* ------------------------------------------------------------------------------------------------------ one float of a vector */

/* matching device: the shift by a variable number of bytes has no C form. It brings the wanted lane down to the low word; the
 * three nops are part of the retail sequence. */
static inline u128 shiftToLane(u128 vector, s32 lane)
{
    u128 shifted;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(lane * 4), "r"(vector));
    return shifted;
}

/* A reference to one float of a vector. */
struct Lane {
    simd::Vector *const vector;
    s32 lane;

    Lane(simd::Vector &v, s32 n) : vector(&v), lane(n) {}
    operator f32() const
    {
        f32 value;
        asm("sll %0,%1,0" : "=r"(value) : "r"(shiftToLane(vector->quad, lane)));
        return value;
    }
    void operator=(f32 value) const { vector->quad = simd_Vector_with(vector->quad, lane, value); }
    void operator=(const Lane &other) { *this = (f32)other; }
    /* The same as `=`, with functions for the read and the write. */
    void copy(const Lane &other) const
    {
        f32 value = simd_Vector_get(other.vector->quad, other.lane);
        s32 n = lane;
        vector->quad = simd_Vector_with(vector->quad, n, value);
    }
    /* The same as `=` without a call. */
    void putInPlace(f32 value) const
    {
        u128 old = vector->quad;
        u128 mask = 0xFFFFFFFF;
        Doublewords word;
        /* matching device: takes the low word of the float, and rotates it and the mask into the lane. */
        asm("pand %0,%1,%2" : "=r"(word) : "0"(value), "r"(mask));
        asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(16 - lane * 4));
        Doublewords others = __builtin_mips5900_pnor((Doublewords)mask, (Doublewords)(u128)0);
        vector->quad = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Doublewords)old, others), word);
    }
};

/* matching device: abs.s through asm, since __builtin_fabsf is scheduled differently. */
static inline f32 absolute(f32 x)
{
    f32 result;
    asm("abs.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

static inline __attribute__((always_inline)) u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = m2c_ee_ppacw_bits(y, x);
    u128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline void setVector(simd::Vector &v, f32 x, f32 y, f32 z, f32 w)
{
    v = makeVector(x, y, z, w);
}

static inline bool isSameName(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

static inline simd::Vector operator+(simd::Vector a, simd::Vector b)
{
    simd::Vector sum;
    sum.quad = (u128)__builtin_mips5900_vadd(15, (Floats)a.quad, (Floats)b.quad, (Floats)a.quad);
    return sum;
}

static inline simd::Vector asVector(u128 quad)
{
    simd::Vector v;
    v.quad = quad;
    return v;
}

/* -------------------------------------------------------------------------------------------------------- a cursor on a grid */

/* An empty grid; it can be used after CursorGrid_setSize. */
CursorGrid::CursorGrid()
{
    place.x = 0;
    place.y = 0;
    width = 0;
    height = 0;
    mirrors = 0;
    cells = 0;
}

CursorGrid::~CursorGrid()
{
    if (cells)
        _ZdaPv(cells);
}

/* One more column and row than asked for: they hold the mark for the end. */
void CursorGrid_setSize(CursorGrid *self, s32 width, s32 height, u8 wrapsX, u8 wrapsY)
{
    self->width = width;
    self->height = height;
    if (self->cells)
        _ZdaPv(self->cells);
    self->cells = new s8[(width + 1) * (height + 1)];

    s32 x, y;
    s32 right = wrapsX ? CELL_WRAP : CELL_STOP;
    s32 bottom = wrapsY ? CELL_WRAP : CELL_STOP;

    for (y = 0; y < self->height; y++) {
        for (x = 0; x < self->width; x++)
            CursorGrid_setCell(self, x, y, 0);
        CursorGrid_setCell(self, x, y, right);
    }
    for (x = 0; x <= self->width; x++)
        CursorGrid_setCell(self, x, self->height, bottom);
}

void CursorGrid_setPlace(CursorGrid *self, s32 x, s32 y)
{
    self->place.x = x;
    self->place.y = y;
}

void CursorGrid_setPlaceTo(CursorGrid *self, const GridPlace *place)
{
    s32 x = place->x;
    s32 y = place->y;
    self->place.x = x;
    self->place.y = y;
}

GridPlace *CursorGrid_getPlace(CursorGrid *self)
{
    return &self->place;
}

void CursorGrid_setChosenCell(CursorGrid *self, s32 value)
{
    self->cells[self->place.x + self->place.y * (self->width + 1)] = value;
}

void CursorGrid_setRow(CursorGrid *self, s32 row, const s8 *values)
{
    s32 first = row * (self->width + 1);
    for (s32 x = 0; x < self->width; x++) {
        self->cells[first + x] = values[x];
        if (values[x] == CELL_STOP || values[x] == CELL_WRAP)
            break;
    }
}

void CursorGrid_setCell(CursorGrid *self, s32 x, s32 y, s32 value)
{
    self->cells[x + y * (self->width + 1)] = value;
}

void CursorGrid_fill(CursorGrid *self, s8 value)
{
    for (s32 y = 0; y < self->height; y++)
        for (s32 x = 0; x < self->width; x++)
            CursorGrid_setCell(self, x, y, value);
}

s32 CursorGrid_getChosenCell(CursorGrid *self)
{
    return self->cells[self->place.x + self->place.y * (self->width + 1)];
}

s32 CursorGrid_getCell(CursorGrid *self, s32 x, s32 y)
{
    return self->cells[x + y * (self->width + 1)];
}

static inline s32 getKey(MenuKeys *keys, bool repeats)
{
    return MenuKeys_get(keys, repeats ? KEY_REPEAT_FASTER : KEY_REPEAT_NONE);
}

static inline bool mirrorsX(const CursorGrid *self) { return self->mirrorsX; }

/* Goes on in the direction until it finds a cell that can be chosen. If CELL_STOP comes first, it goes back to the start. A row or
 * column that has only CELL_SKIP and CELL_WRAP would never end. */
s32 CursorGrid_update(CursorGrid *self, s32 controller, s32 repeats, u8 shoulders)
{
    MenuKeys *keys = &menuKeys[controller];
    bool repeated = repeats != 0;
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;

    if (getKey(keys, repeated) == MENU_KEY_UP) {
        if (self->mirrorsY) down = true;
        else up = true;
    }
    if (getKey(keys, repeated) == MENU_KEY_DOWN) {
        if (self->mirrorsY) up = true;
        else down = true;
    }
    if (getKey(keys, repeated) == MENU_KEY_LEFT || (shoulders && getKey(keys, repeated) == MENU_KEY_PREVIOUS)) {
        if (mirrorsX(self)) right = true;
        else left = true;
    }
    if (getKey(keys, repeated) == MENU_KEY_RIGHT || (shoulders && getKey(keys, repeated) == MENU_KEY_NEXT)) {
        if (mirrorsX(self)) left = true;
        else right = true;
    }

    if (up) {
        s32 start = self->place.y;
        for (;;) {
            if (--self->place.y < 0) self->place.y = self->height;
            switch (CursorGrid_getCell(self, self->place.x, self->place.y)) {
            case CELL_SKIP:
            case CELL_WRAP:
                continue;
            case CELL_STOP:
                self->place.y = start;
                return false;
            default:
                return true;
            }
        }
    }
    if (down) {
        s32 start = self->place.y;
        for (;;) {
            self->place.y++;
            switch (CursorGrid_getCell(self, self->place.x, self->place.y)) {
            case CELL_WRAP:
                self->place.y = -1;
                continue;
            case CELL_SKIP:
                continue;
            case CELL_STOP:
                self->place.y = start;
                return false;
            default:
                return true;
            }
        }
    }
    if (left) {
        s32 start = self->place.x;
        for (;;) {
            if (--self->place.x < 0) self->place.x = self->width;
            switch (CursorGrid_getCell(self, self->place.x, self->place.y)) {
            case CELL_SKIP:
            case CELL_WRAP:
                continue;
            case CELL_STOP:
                self->place.x = start;
                return false;
            default:
                return true;
            }
        }
    }
    if (right) {
        s32 start = self->place.x;
        for (;;) {
            self->place.x++;
            switch (CursorGrid_getCell(self, self->place.x, self->place.y)) {
            case CELL_WRAP:
                self->place.x = -1;
                continue;
            case CELL_SKIP:
                continue;
            case CELL_STOP:
                self->place.x = start;
                return false;
            default:
                return true;
            }
        }
    }
    return false;
}

/* ---------------------------------------------------------------------------------------------------------- a menu of texts */

static inline bool exists(s32 handle)
{
    return (u8)SHandle_isAlive(handle);
}

TextMenu::TextMenu()
{
    texts.items = 0;
    places.items = 0;
}

TextMenu::~TextMenu()
{
    TextMenu_clear(this);
}

void TextMenu_setPlace(TextMenu *self, s32 x, s32 y)
{
    CursorGrid_setPlace(self, x, y);
    TextMenu_placePointer(self);
}

void TextMenu_setPlaceTo(TextMenu *self, const GridPlace *place)
{
    CursorGrid_setPlaceTo(self, place);
    TextMenu_placePointer(self);
}

/* The way takes one frame: the pointer goes there at once. */
void TextMenu_placePointer(TextMenu *self)
{
    if (self->places.items) {
        GridPlace chosen = *CursorGrid_getPlace(self);
        simd::Vector place = self->origin + self->places.items[chosen.x + chosen.y * self->width] + self->pointerOffset;
        MenuPointer_moveTo(&self->pointer, Lane(place, 0), Lane(place, 1), 1.0f);
        MenuPointer_update(&self->pointer);
    }
}

/* The pointer goes to the text that was chosen before this frame: it begins to move one frame after the cursor. */
s32 TextMenu_update(TextMenu *self, s32 controller, s32 repeats, u8 shoulders)
{
    GridPlace chosen = *CursorGrid_getPlace(self);
    s32 moved = CursorGrid_update(self, controller, repeats, shoulders);
    if (self->texts.items) {
        for (s32 y = 0; y < self->height; ++y) {
            for (s32 x = 0; x < self->width; ++x) {
                s32 i = x + y * self->width;
                if (exists(self->texts[i].id)) {
                    simd::Vector place = self->origin + self->places.items[i];
                    TextLabel_setScreenPlace(SHandle_h2p(self->texts[i].id), place);
                }
            }
        }
    }
    simd::Vector place = self->origin + self->places.items[chosen.x + chosen.y * self->width] + self->pointerOffset;
    MenuPointer_moveTo(&self->pointer, Lane(place, 0), Lane(place, 1), self->pointerSpeed);
    MenuPointer_update(&self->pointer);
    MenuPointer_draw(&self->pointer);
    return moved;
}

/* The new size is set before the old texts are removed. Harmless in the game: no menu changes its size. */
void TextMenu_setSize(TextMenu *self, s32 width, s32 height, s32 wrapsX, s32 wrapsY)
{
    CursorGrid_setSize(self, width, height, wrapsX, wrapsY);
    TextMenu_clear(self);
    self->texts.allocate(width * height);
    self->places.allocate(width * height);
    self->origin = makeVector(0.0f, 0.0f, 0.0f, 0.0f);
}

void TextMenu_clear(TextMenu *self)
{
    if (self->texts.items) {
        for (s32 y = 0; y < self->height; y++) {
            for (s32 x = 0; x < self->width; x++) {
                s32 i = x + y * self->width;
                if (exists(self->texts[i].id))
                    CTask_kill(SHandle_h2p(self->texts[i].id));
            }
        }
        self->texts.free();
    }
    if (self->places.items)
        self->places.free();
    MenuPointer_unload(&self->pointer);
}

/* False only for four zeros. */
static inline bool isNotZero(u128 vector)
{
    return differentName(vector, makeVector(0.0f, 0.0f, 0.0f, 0.0f));
}

/* The same. matching device: it keeps a0 free, so that the handle of the text gets there only behind it. */
static inline bool isNotZeroKeepA0(u128 vector)
{
    s32 different;
    asm("nor %0,$0,%1\n\tsltu %0,$0,%0" : "=r"(different)
        : "r"(equalWords(vector, makeVector(0.0f, 0.0f, 0.0f, 0.0f))) : "a0");
    return different;
}

void TextMenu_setText(TextMenu *self, s32 x, s32 y, u128 place, u128 scale, const char *file, const char *key,
                      const simd::Octaword &style)
{
    simd::Octaword copyOfStyle = style;
    s32 i = x + y * self->width;
    GridPlace chosen = *CursorGrid_getPlace(self);
    (void)chosen;           /* read, but not used */
    if (file && key) {
        self->texts[i].id = text_create(file, key, copyOfStyle);
        if (isNotZero(scale))
            TextLabel_setScale(SHandle_h2p(self->texts[i].id), scale);
        TextLabel_setStays(SHandle_h2p(self->texts[i].id), true);
        TextLabel_setInstant(SHandle_h2p(self->texts[i].id), true);
        TextLabel_setFadesIn(SHandle_h2p(self->texts[i].id), false);
        TextLabel_setScreenPlace(SHandle_h2p(self->texts[i].id), self->origin + asVector(place));
    }
    self->places.items[i].quad = place;
}

void TextMenu_createPointer(TextMenu *self, s32 bank, u128 offset, f32 speed)
{
    MenuPointer *pointer = &self->pointer;
#ifdef VERSION_SCPS_15096
    MenuPointer_load(pointer, bank);
#else
    MenuPointer_load(pointer, bank, "/static", "ui_static");
#endif
    MenuPointer_fadeTo(pointer, 1.0f, 0.0f);
    MenuPointer_show(pointer, true);
    self->pointerSpeed = speed;
    self->pointerOffset = offset;
    TextMenu_placePointer(self);
}

/* --------------------------------------------------------------------------------------------------------------- a question */

YesNoMenu::YesNoMenu() : question(0)
{
    CursorGrid_setSize(this, 2, 1, false, false);
    origin = makeVector(0.0f, 0.0f, 0.0f, 0.0f);
}

YesNoMenu::~YesNoMenu()
{
    YesNoMenu_close(this);
}

s32 YesNoMenu_update(YesNoMenu *self, s32 controller, s32 repeats, u8 draws, s32 shoulders)
{
    s32 moved = CursorGrid_update(self, controller, repeats, shoulders);
    if (exists(self->question)) {
        simd::Vector place = self->origin + self->questionPlace;
        TextLabel_setScreenPlace(SHandle_h2p(self->question), place);
    }
    if (moved) {
        GridPlace chosen = *CursorGrid_getPlace(self);
        if (chosen.x == 0 && !YesNoAnswers_isYes(&self->answers))
            YesNoAnswers_choose(&self->answers, 0, 0.2f);
        else if (chosen.x == 1 && YesNoAnswers_isYes(&self->answers))
            YesNoAnswers_choose(&self->answers, 1, 0.2f);
    }
    if (draws) {
        YesNoAnswers_setOffset(&self->answers, self->origin + self->answersPlace);
        YesNoAnswers_update(&self->answers);
        YesNoAnswers_draw(&self->answers);
    }
    return moved;
}

void YesNoMenu_setQuestion(YesNoMenu *self, u128 place, u128 scale, const char *file, const char *key, const simd::Octaword &style)
{
    simd::Octaword copyOfStyle = style;
    if (file && key) {
        self->question = text_create(file, key, copyOfStyle);
        if (isNotZeroKeepA0(scale))
            TextLabel_setScale(SHandle_h2p(self->question), scale);
        TextLabel_setStays(SHandle_h2p(self->question), true);
        TextLabel_setInstant(SHandle_h2p(self->question), true);
        TextLabel_setFadesIn(SHandle_h2p(self->question), false);
        TextLabel_setScreenPlace(SHandle_h2p(self->question), self->origin + asVector(place));
    }
    self->questionPlace = place;
}

void YesNoMenu_open(YesNoMenu *self, s32 bank, u8 no, u128 place)
{
    YesNoAnswers *answers = &self->answers;
    YesNoAnswers_load(answers, bank, no, false);
    YesNoAnswers_setOpacity(answers, 1.0f);
    self->answersPlace = place;
    YesNoAnswers_setOffset(answers, self->origin + asVector(place));
    if (no) {
        CursorGrid_setPlace(self, 1, 0);
        YesNoAnswers_choose(answers, 1, 0.0f);
    } else {
        CursorGrid_setPlace(self, 0, 0);
        YesNoAnswers_choose(answers, 0, 0.0f);
    }
    YesNoAnswers_update(answers);
}

void YesNoMenu_close(YesNoMenu *self)
{
    if (exists(self->question))
        CTask_kill(SHandle_h2p(self->question));
    YesNoAnswers_unload(&self->answers);
}

/* ------------------------------------------------------------------------------------------- a picture that shows it is chosen */

static const f32 PI = 3.1415927f;
static const f32 FULL_TURN = 6.2831855f;

static inline void setSwingTimes(FocusSprite *self, s32 look, const u128 &seconds)
{
    FocusSprite_setSwingTime(self, look, SWING_START, seconds);
    FocusSprite_setSwingTime(self, look, SWING_HALF_TURN, seconds);
    FocusSprite_setSwingTime(self, look, SWING_FULL_TURN, seconds);
    FocusSprite_setSwingFades(self, look, true);
}

/* Without settings the sprite looks the same with and without the focus and does not swing. */
FocusSprite::FocusSprite()
{
    isStarted = false;
    state = FOCUS_OFF;
    u128 one = makeVector(1, 1, 1, 0);
    FocusSprite_setScales(this, one, one);
    u128 white = makeVector(128, 128, 128, 128);
    FocusSprite_setColors(this, white, white);
    FocusSprite_setScaleTime(this, FOCUSED, 0.0f);
    FocusSprite_setScaleTime(this, UNFOCUSED, 0.0f);
    FocusSprite_setSwingLimit(this, FOCUSED, -1.0f);
    FocusSprite_setSwingLimit(this, UNFOCUSED, -1.0f);
    FocusSprite_setSwingSize(this, FOCUSED, one);
    FocusSprite_setSwingSize(this, UNFOCUSED, one);
    u128 zero = makeVector(0, 0, 0, 0);
    FocusSprite_setSwingSpeed(this, FOCUSED, SWING_START, zero);
    FocusSprite_setSwingSpeed(this, FOCUSED, SWING_HALF_TURN, zero);
    FocusSprite_setSwingSpeed(this, FOCUSED, SWING_FULL_TURN, zero);
    FocusSprite_setSwingSpeed(this, UNFOCUSED, SWING_START, zero);
    FocusSprite_setSwingSpeed(this, UNFOCUSED, SWING_HALF_TURN, zero);
    FocusSprite_setSwingSpeed(this, UNFOCUSED, SWING_FULL_TURN, zero);
    setSwingTimes(this, FOCUSED, zero);
    setSwingTimes(this, UNFOCUSED, zero);
}

FocusSprite::~FocusSprite()
{
}

void FocusSprite_setScales(FocusSprite *self, u128 focused, u128 unfocused)
{
    self->scales[FOCUSED] = focused;
    self->scales[UNFOCUSED] = unfocused;
}

void FocusSprite_setColors(FocusSprite *self, u128 focused, u128 unfocused)
{
    self->lookColors[FOCUSED] = focused;
    self->lookColors[UNFOCUSED] = unfocused;
}

void FocusSprite_setScaleTime(FocusSprite *self, s32 look, f32 seconds)
{
    self->scaleTimes[look] = seconds;
}

void FocusSprite_setColorTime(FocusSprite *self, s32 look, f32 seconds)
{
    self->colorTimes[look] = seconds;
}

void FocusSprite_setSwingLimit(FocusSprite *self, s32 look, f32 seconds)
{
    self->swingLimits[look] = seconds;
}

void FocusSprite_setSwingSize(FocusSprite *self, s32 look, u128 size)
{
    self->swingSizes[look].quad = size;
}

void FocusSprite_setSwingSpeed(FocusSprite *self, s32 look, s32 part, u128 turnsPerSecond)
{
    (*(self->swingSpeeds + look))[part].quad = turnsPerSecond;
}

void FocusSprite_setSwingTime(FocusSprite *self, s32 look, s32 part, u128 seconds)
{
    (*(self->swingTimes + look))[part].quad = seconds;
}

void FocusSprite_setSwingFades(FocusSprite *self, s32 look, s32 fades)
{
    self->swingFades[look] = fades;
}

/* For the first frame of a menu. */
void FocusSprite_showFocus(FocusSprite *self, s32 focused)
{
    u32 color = 0;
    if (focused) {
        self->scale[0] = Lane(self->scales[FOCUSED], 0);
        self->scale[1] = Lane(self->scales[FOCUSED], 1);
        self->scale[2] = Lane(self->scales[FOCUSED], 2);
        for (s32 i = 0; i < 4; ++i)
            color |= (u32)Lane(self->lookColors[FOCUSED], i) << (i * 8);
        self->isStarted = false;
        self->state = FOCUS_ON;
    } else {
        self->scale[0] = Lane(self->scales[UNFOCUSED], 0);
        self->scale[1] = Lane(self->scales[UNFOCUSED], 1);
        self->scale[2] = Lane(self->scales[UNFOCUSED], 2);
        for (s32 i = 0; i < 4; ++i)
            color |= (u32)Lane(self->lookColors[UNFOCUSED], i) << (i * 8);
        self->isStarted = false;
        self->state = FOCUS_OFF;
    }
    self->colors[0] = color;
    self->colors[1] = color;
    self->colors[2] = color;
    self->colors[3] = color;
}

void FocusSprite_changeFocus(FocusSprite *self, s32 focused, s32 again)
{
    if (focused) {
        if ((self->state ^ FOCUS_ON) | again) {
            self->isStarted = false;
            self->state = FOCUS_GROWS;
        }
    } else if (self->state | again) {
        self->isStarted = false;
        self->state = FOCUS_SHRINKS;
    }
}

/* Moves the color by one frame towards another one; true when it is there. Unlike FocusSprite_grow this takes the step with its
 * sign, so it works only if the color with the focus is not darker than the one without: a darker one would go away from its goal. */
extern "C" bool FocusSprite_fade(FocusSprite *self, simd::Vector goal)
{
    bool arrived = true;
    u32 color = 0;

    for (s32 i = 0; i < 4; i++) {
        if (Lane(self->color, i) != Lane(goal, i)) {
            if (Lane(self->color, i) > Lane(goal, i)) {
                Lane(self->color, i).putInPlace(Lane(self->color, i) - Lane(self->colorStep, i));
                if (Lane(self->color, i) <= Lane(goal, i))
                    Lane(self->color, i).copy(Lane(goal, i));
                else
                    arrived = false;
            } else {
                Lane(self->color, i) = Lane(self->color, i) + Lane(self->colorStep, i);
                if (Lane(self->color, i) >= Lane(goal, i))
                    Lane(self->color, i).copy(Lane(goal, i));
                else
                    arrived = false;
            }
        }
        color |= (u32)Lane(self->color, i) << (i * 8);
    }
    self->colors[3] = self->colors[2] = self->colors[1] = self->colors[0] = color;
    return arrived;
}

/* Moves the scale by one frame towards another one; true when both x and y are there. */
extern "C" bool FocusSprite_grow(FocusSprite *self, simd::Vector goal)
{
    bool arrived = true;
    for (s32 i = 0; i < 2; ++i) {
        /* matching device: calculated with numbers, so that the index is added first. */
        f32 &scale = *(f32 *)(i * 4 + (u32)self + 0x38);
        if (scale != Lane(goal, i)) {
            if (scale > Lane(goal, i)) {
                scale -= absolute(Lane(self->scaleStep, i));
                if (scale <= Lane(goal, i))
                    scale = Lane(goal, i);
                else
                    arrived = false;
            } else {
                scale += absolute(Lane(self->scaleStep, i));
                if (scale >= Lane(goal, i))
                    scale = Lane(goal, i);
                else
                    arrived = false;
            }
        }
    }
    return arrived;
}

static inline s32 isStill(simd::Vector &strength)
{
    u8 still = 0;
    if (Lane(strength, 0) == 0.0f && Lane(strength, 1) == 0.0f)
        still = 1;
    return still != 0;
}

static inline f32 sine(const Lane &angle)
{
    return fastSin(angle);
}

/* One frame of the swing: scale = goal + sin(angle) * size * strength. Its speed and its time can change after half a turn and
 * after each full one. True when it has died out. */
extern "C" bool FocusSprite_swing(FocusSprite *self, s32 look)
{
    for (s32 i = 0; i < 2; i++) {
        if (self->swingFades[look]) {
            f32 step = 1.0f / (game_pictureRate * Lane(self->swingTime, i));
            Lane(self->strength, i) = Lane(self->strength, i) - step;
            if (Lane(self->strength, i) < 0.0f)
                Lane(self->strength, i) = 0.0f;
        }
        if (absolute(Lane(self->turned, i)) >= PI) {
            Lane(self->turned, i) = Lane(self->turned, i) + Lane(self->angleStep, i);
            if (absolute(Lane(self->turned, i)) >= FULL_TURN) {
                Lane(self->angleStep, i) = Lane(self->angleStep, i)
                    + FULL_TURN / game_pictureRate * Lane(self->swingSpeeds[look][SWING_FULL_TURN], i);
                if (self->swingFades[look])
                    Lane(self->swingTime, i) = Lane(self->swingTime, i) + Lane(self->swingTimes[look][SWING_FULL_TURN], i);
                if (Lane(self->turned, i) > 0.0f)
                    Lane(self->turned, i) = Lane(self->turned, i) - FULL_TURN;
                else
                    Lane(self->turned, i) = Lane(self->turned, i) + FULL_TURN;
            }
        } else {
            Lane(self->turned, i) = Lane(self->turned, i) + Lane(self->angleStep, i);
            if (absolute(Lane(self->turned, i)) >= PI) {
                Lane(self->angleStep, i) = Lane(self->angleStep, i)
                    + FULL_TURN / game_pictureRate * Lane(self->swingSpeeds[look][SWING_HALF_TURN], i);
                if (self->swingFades[look])
                    Lane(self->swingTime, i) = Lane(self->swingTime, i) + Lane(self->swingTimes[look][SWING_HALF_TURN], i);
            }
        }
    }
    if (self->swingLimits[look] != -1.0f) {
        self->swingAge += game_pictureTime;
        if (self->swingLimits[look] < self->swingAge) {
            Lane(self->strength, 0) = 0.0f;
            Lane(self->strength, 1) = 0.0f;
        }
    }
    bool ended = isStill(self->strength);
    Lane(self->angle, 0) = Lane(self->angle, 0) + Lane(self->angleStep, 0);
    Lane(self->angle, 1) = Lane(self->angle, 1) + Lane(self->angleStep, 1);
    if (look == FOCUSED) {
        self->scale[0] = Lane(self->scales[FOCUSED], 0)
            + sine(Lane(self->angle, 0)) * Lane(self->swingSizes[FOCUSED], 0) * Lane(self->strength, 0);
        self->scale[1] = Lane(self->scales[FOCUSED], 1)
            + sine(Lane(self->angle, 1)) * Lane(self->swingSizes[FOCUSED], 1) * Lane(self->strength, 1);
    } else {
        self->scale[0] = Lane(self->scales[UNFOCUSED], 0)
            + sine(Lane(self->angle, 0)) * Lane(self->swingSizes[look], 0) * Lane(self->strength, 0);
        self->scale[1] = Lane(self->scales[UNFOCUSED], 1)
            + sine(Lane(self->angle, 1)) * Lane(self->swingSizes[look], 1) * Lane(self->strength, 1);
    }
    return ended;
}

/* Calculates the steps per frame for the way to a look. */
static inline void startWay(FocusSprite *self, s32 look)
{
    Lane(self->scaleStep, 0) = Lane(self->scales[FOCUSED], 0) - Lane(self->scales[UNFOCUSED], 0);
    Lane(self->scaleStep, 1) = Lane(self->scales[FOCUSED], 1) - Lane(self->scales[UNFOCUSED], 1);
    Lane(self->scaleStep, 0) = Lane(self->scaleStep, 0) / (game_pictureRate * self->scaleTimes[look]);
    Lane(self->scaleStep, 1) = Lane(self->scaleStep, 1) / (game_pictureRate * self->scaleTimes[look]);

    Lane(self->color, 0) = (f32)(self->colors[0] & 0xFF);
    Lane(self->color, 1) = (f32)((self->colors[0] >> 8) & 0xFF);
    Lane(self->color, 2) = (f32)((self->colors[0] >> 16) & 0xFF);
    Lane(self->color, 3) = (f32)((self->colors[0] >> 24) & 0xFF);

    Lane(self->colorStep, 0) = Lane(self->lookColors[FOCUSED], 0) - Lane(self->lookColors[UNFOCUSED], 0);
    Lane(self->colorStep, 1) = Lane(self->lookColors[FOCUSED], 1) - Lane(self->lookColors[UNFOCUSED], 1);
    Lane(self->colorStep, 2) = Lane(self->lookColors[FOCUSED], 2) - Lane(self->lookColors[UNFOCUSED], 2);
    Lane(self->colorStep, 3) = Lane(self->lookColors[FOCUSED], 3) - Lane(self->lookColors[UNFOCUSED], 3);
    Lane(self->colorStep, 0) = Lane(self->colorStep, 0) / (game_pictureRate * self->colorTimes[FOCUSED]);
    Lane(self->colorStep, 1) = Lane(self->colorStep, 1) / (game_pictureRate * self->colorTimes[FOCUSED]);
    Lane(self->colorStep, 2) = Lane(self->colorStep, 2) / (game_pictureRate * self->colorTimes[FOCUSED]);
    Lane(self->colorStep, 3) = Lane(self->colorStep, 3) / (game_pictureRate * self->colorTimes[FOCUSED]);
    self->isStarted = true;
}

static inline void startSwing(FocusSprite *self, s32 look)
{
    setVector(self->angle, 0.0f, 0.0f, 0.0f, 0.0f);
    Lane(self->angleStep, 0) = FULL_TURN / game_pictureRate * Lane(self->swingSpeeds[look][SWING_START], 0);
    Lane(self->angleStep, 1) = FULL_TURN / game_pictureRate * Lane(self->swingSpeeds[look][SWING_START], 1);
    setVector(self->strength, 1.0f, 1.0f, 0.0f, 0.0f);
    self->swingTime.quad = self->swingTimes[look][SWING_START].quad;
    setVector(self->turned, 0.0f, 0.0f, 0.0f, 0.0f);
    self->swingAge = 0.0f;
    self->isStarted = true;
}

static inline bool growTo(FocusSprite *self, s32 look)
{
    bool arrived = false;
    if (FocusSprite_grow(self, self->scales[look]) || self->scaleTimes[look] == 0.0f)
        arrived = true;
    return arrived;
}

static inline void enterNextState(FocusSprite *self)
{
    self->isStarted = false;
    self->state++;
}

/* One frame: the way to the other look, then the swing. The swing also waits until the color is there. */
void FocusSprite::update()
{
    bool colorArrived;

    switch (state) {
    case FOCUS_OFF:
    case FOCUS_ON:
        break;
    case FOCUS_GROWS:
        if (!isStarted)
            startWay(this, FOCUSED);
        FocusSprite_fade(this, lookColors[FOCUSED]);
        if (growTo(this, FOCUSED))
            enterNextState(this);
        break;
    case FOCUS_SWINGS_ON:
        if (!isStarted)
            startSwing(this, FOCUSED);
        colorArrived = FocusSprite_fade(this, lookColors[FOCUSED]);
        if (FocusSprite_swing(this, FOCUSED) && colorArrived)
            enterNextState(this);
        break;
    case FOCUS_SHRINKS:
        if (!isStarted)
            startWay(this, UNFOCUSED);
        FocusSprite_fade(this, lookColors[UNFOCUSED]);
        if (growTo(this, UNFOCUSED))
            enterNextState(this);
        break;
    case FOCUS_SWINGS_OFF:
        if (!isStarted)
            startSwing(this, UNFOCUSED);
        colorArrived = FocusSprite_fade(this, lookColors[UNFOCUSED]);
        if (FocusSprite_swing(this, UNFOCUSED) && colorArrived) {
            isStarted = false;
            state = FOCUS_OFF;
        }
        break;
    }
}

/* ---------------------------------------------------------------------------------------------------------- the music of a menu */

MenuMusic::MenuMusic() : stream(0), isPlaying(false), volume(1.0f), targetVolume(1.0f), isFading(false)
{
}

/* Stops the music and closes the stream. */
MenuMusic::~MenuMusic()
{
    name = Octaword_fromText("");
    if (exists(stream)) {
        bgm_stop(stream, 0);
        bgm_unload(stream);
        name = Octaword_fromText("");
    }
    isFading = isPlaying = false;
}

void MenuMusic_fadeTo(MenuMusic *self, f32 volume, f32 seconds)
{
    if (seconds > 0.0f) {
        self->targetVolume = volume;
        self->isFading = true;
        self->volumeStep = (volume - self->volume) / (game_pictureRate * seconds);
    } else {
        s32 stream = self->stream;
        self->volume = volume;
        self->targetVolume = volume;
        bgm_setVolume(stream, volume);
        self->isFading = false;
    }
}

/* Music that has been faded to 0 counts as not playing; the stream stays open. */
void MenuMusic_update(MenuMusic *self)
{
    if (self->isFading && exists(self->stream)) {
        self->volume += self->volumeStep;
        if ((self->volumeStep < 0.0f && self->volume < self->targetVolume)
            || (self->volumeStep > 0.0f && self->targetVolume < self->volume)) {
            self->isFading = false;
            self->volume = self->targetVolume;
            if (self->volume == 0.0f)
                self->isPlaying = false;
        }
        s32 stream = self->stream;
        bgm_setVolume(stream, self->volume);
    }
}

/* ------------------------------------------------------------------------------------------------------------------------ tasks */

/* `static TaskList allTasks;` inside getAllTasks: made at the first call, destructed at the end of the program. Written out here,
 * because the compiler gives the function that destructs it a name of its own. */
extern "C" {
extern s8 allTasks_made;
extern u8 allTasks[];
void allTasks_destruct();
void GameTaskList_construct(TaskList *self);
void GameTaskList_destruct(TaskList *self);
}

TaskList *getAllTasks()
{
    if (!allTasks_made) {
        GameTaskList_construct((TaskList *)allTasks);
        allTasks_made = true;
        atexit(allTasks_destruct);
    }
    return (TaskList *)allTasks;
}

Task::Task()
{
    stepIndex[0] = 0;
    handler = 0;
    steps[handler][stepIndex[handler]] = 0;
    frames[handler][stepIndex[handler]] = 0;
    kinds[handler] = HANDLER_NONE;
    owner.previous = 0;
    owner.next = 0;
    owner.list = 0;
    owner.task = this;
    all.previous = 0;
    all.next = 0;
    all.list = 0;
    all.task = this;
    name = 0;
    lastHandler = -1;
    lastStep = -1;
}

/* Takes the task out of its two lists. A search or an update that stands at this task goes on with the next one. Then the
 * handler is called once more, if the task has a last handler or a last step. */
Task::~Task()
{
    TaskLink *link = &owner;
    TaskLink *previous = link->previous;
    if (previous) {
        previous->next = owner.next;
        if (owner.next)
            owner.next->previous = previous;
        if (Task_getOwner(this)->searchPlace == link)
            Task_getOwner(this)->searchPlace = owner.next;
        if (Task_getOwner(this)->updateNext == link)
            Task_getOwner(this)->updateNext = owner.next;
    }
    TaskLink *linkOfAll = &all;
    previous = linkOfAll->previous;
    if (previous) {
        previous->next = all.next;
        if (all.next)
            all.next->previous = previous;
        if (Task_getAll(this)->searchPlace == linkOfAll)
            Task_getAll(this)->searchPlace = all.next;
        /* A mistake of the game: it compares the link of the other list, so an update of the list of all tasks could go on at a
         * deleted task. Nothing updates that list. */
        if (Task_getAll(this)->updateNext == link)
            Task_getAll(this)->updateNext = owner.next;
    }
    if (lastHandler == -1 && lastStep == -1)
        return;
    if (lastHandler != -1)
        handler = lastHandler;
    if (lastStep == -1)
        lastStep = TASK_ENDS;
    steps[handler][stepIndex[handler]] = lastStep;
    Task_callHandler(this);
}

void Task_setName(Task *self, const char *name)
{
    ShortName_fromText(&self->name, name);
}

const u128 *Task_getName(Task *self)
{
    return &self->name;
}

s32 Task_getStep(Task *self)
{
    s32 handler = self->handler;
    return self->steps[handler][self->stepIndex[handler]];
}

/* The stack is a ring of eight steps: the ninth takes the place of the first. */
void Task_pushStep(Task *self, s32 step, s32 frames)
{
    s32 handler = self->handler;
    if (frames != 0)
        frames++;           /* Task_run counts down before it calls the handler */
    if (++*(self->stepIndex + handler) == TASK_STEPS)
        *(self->stepIndex + handler) = 0;
    self->steps[handler][self->stepIndex[handler]] = step;
    self->frames[handler][self->stepIndex[handler]] = frames;
}

void Task_pushNextStep(Task *self)
{
    Task_pushStep(self, Task_getStep(self) + 1, 0);
}

void Task_setStep(Task *self, s32 step)
{
    s32 handler = self->handler;
    self->steps[handler][self->stepIndex[handler]] = step;
}

void Task_nextStep(Task *self)
{
    Task_setStep(self, Task_getStep(self) + 1);
}

void Task_setLastStep(Task *self, s32 step)
{
    self->lastStep = step;
}

void Task_popStep(Task *self)
{
    s32 handler = self->handler;
    if (--*(self->stepIndex + handler) < 0)
        *(self->stepIndex + handler) = TASK_STEPS - 1;
}

void Task_setLastHandler(Task *self, s32 handler)
{
    if (handler == -1)
        handler = self->handler;
    self->lastHandler = handler;
}

void Task_popHandler(Task *self)
{
    if (--self->handler < 0)
        self->handler = TASK_HANDLERS - 1;
}

void Task_pushHandler(Task *self)
{
    if (++self->handler == TASK_HANDLERS)
        self->handler = 0;
    self->stepIndex[self->handler] = 0;
}

/* A step that was pushed for some frames is taken away in the frame after them, and the one below it runs at once. */
void Task_run(Task *self)
{
    {
        s32 handler = self->handler;
        s32 top = handler * TASK_STEPS + self->stepIndex[handler];
        s32 framesLeft = *(self->frames[0] + top);
        if (framesLeft != 0) {
            framesLeft--;
            *(self->frames[0] + top) = framesLeft;
            if (framesLeft == 0)
                Task_popStep(self);
        }
    }
    s32 handler = self->handler;
    s32 step = self->steps[handler][self->stepIndex[handler]];
    if (step == (s32)TASK_PAUSED)
        return;
    if (step == (s32)TASK_ENDS)
        delete self;
    else
        Task_callHandler(self);
}

void Task_joinOwner(Task *self, TaskLink *previous, TaskList *list)
{
    TaskLink *link = &self->owner;
    if (previous) {
        self->owner.previous = previous;
        self->owner.next = previous->next;
        previous->next = link;
        if (self->owner.next)
            self->owner.next->previous = link;
    }
    self->owner.list = list;
}

void Task_joinAll(Task *self, TaskLink *previous, TaskList *list)
{
    TaskLink *link = &self->all;
    if (previous) {
        self->all.previous = previous;
        self->all.next = previous->next;
        previous->next = link;
        if (self->all.next)
            self->all.next->previous = link;
    }
    self->all.list = list;
}

TaskList *Task_getOwner(Task *self)
{
    return self->owner.list;
}

TaskList *Task_getAll(Task *self)
{
    return self->all.list;
}

TaskList::TaskList()
{
    searchedName = 0;
    for (s32 i = 0; i < TASK_GROUPS + 1; i++) {
        marks[i].task = 0;
        marks[i].previous = &marks[i - 1];
        marks[i].next = &marks[i + 1];
    }
    marks[0].previous = 0;
    marks[TASK_GROUPS].next = 0;
    searchPlace = 0;
    updateNext = 0;
}

TaskList::~TaskList()
{
    TaskList_deleteAll(this);
}

/* One byte in 16 of its own on the stack. */
struct Answer {
    u8 value;
    u8 pad[15];
};

static inline s32 isSame(Words a, Words b)
{
    /* matching device: another order of the instructions than in sameName, with the result in v0 and t7. */
    register u128 mask asm("v0");
    register s32 differs asm("v0");
    asm("pceqw %0,%1,%2" : "=&r"(mask) : "r"(a), "r"(b));
    mask = (u128)__builtin_mips5900_ppach((Halves)mask, (Halves)mask);
    asm("sltiu %0,%1,-1" : "=r"(differs) : "r"(mask));
    register s32 same asm("t7") = differs ^ 1;
    asm("" : "+r"(same));
    return same;
}

/* A mistake of the game: after a find, searchPlace is already the link behind the found task, and the next search begins behind that
 * one. So the task directly behind a found one is overlooked; and if the found one was the last of its group, the search of a group
 * passes the mark and goes on in the next group. It does no harm: nothing in the game searches a second time. */
Task *TaskList_findNext(TaskList *self)
{
    TaskLink *link = self->searchPlace;
    while (link->next) {
        link = link->next;
        if (link->task) {
            Answer answer;
            Words name = (Words)*Task_getName(link->task);
            /* matching device: this name is read before the other one. */
            asm volatile("" ::: "memory");
            answer.value = isSame((Words)self->searchedName, name);
            if (answer.value) {
                self->searchPlace = link->next;
                return link->task;
            }
        } else if (self->searchesGroup == true) {
            break;
        }
    }
    self->searchPlace = link;
    return 0;
}

Task *TaskList_findInGroup(TaskList *self, const char *name, s32 group)
{
    self->searchesGroup = true;
    ShortName_fromText(&self->searchedName, name);
    self->searchPlace = &self->marks[group];
    return TaskList_findNext(self);
}

Task *TaskList_find(TaskList *self, const char *name)
{
    self->searchesGroup = false;
    ShortName_fromText(&self->searchedName, name);
    self->searchPlace = &self->marks[0];
    return TaskList_findNext(self);
}

Task *TaskList_findInGroupByName(TaskList *self, const u128 *name, s32 group)
{
    self->searchedName = *name;
    self->searchPlace = &self->marks[group];
    self->searchesGroup = true;
    return TaskList_findNext(self);
}

Task *TaskList_findByName(TaskList *self, const u128 *name)
{
    self->searchPlace = &self->marks[0];
    self->searchedName = *name;
    self->searchesGroup = false;
    return TaskList_findNext(self);
}

void TaskList_deleteGroup(TaskList *self, s32 group)
{
    TaskLink *link = self->marks[group].next;
    while (link) {
        Task *task = link->task;
        link = link->next;
        if (!task)
            break;
        delete task;
    }
}

void TaskList_deleteAll(TaskList *self)
{
    TaskLink *link = self->marks[0].next;
    while (link) {
        Task *task = link->task;
        link = link->next;
        delete task;
    }
}

void TaskList_deleteNamedInGroup(TaskList *self, const char *name, s32 group)
{
    Task *task = TaskList_findInGroup(self, name, group);
    while (task) {
        delete task;
        task = TaskList_findNext(self);
    }
}

void TaskList_deleteNamed(TaskList *self, const char *name)
{
    Task *task = TaskList_find(self, name);
    while (task) {
        delete task;
        task = TaskList_findNext(self);
    }
}

/* Unlike TaskList_update, this keeps the next place for itself: here a task must not delete the one behind it. */
s32 TaskList_updateGroup(TaskList *self, s32 group)
{
    s32 count = 0;
    TaskLink *link = self->marks[group].next;
    while (link) {
        Task *task = link->task;
        link = link->next;
        if (!task)
            break;
        count++;
        Task_run(task);
    }
    return count;
}

s32 TaskList_update(TaskList *self)
{
    s32 count = 0;
    self->updateNext = self->marks[0].next;
    while (self->updateNext) {
        Task *task = self->updateNext->task;
        self->updateNext = self->updateNext->next;
        if (task) {
            count++;
            Task_run(task);
        }
    }
    self->updateNext = 0;
    return count;
}

/* The end of a group is the place in front of the next mark. */
void TaskList_add(TaskList *self, Task *task, s32 group)
{
    TaskList *all = getAllTasks();
    Task_joinAll(task, all->marks[group + 1].previous, all);
    if (all == self)
        Task_joinOwner(task, 0, self);
    else
        Task_joinOwner(task, self->marks[group + 1].previous, self);
}

void allTasks_destruct()
{
    GameTaskList_destruct((TaskList *)allTasks);
}

/* ---------------------------------------------------------------------------------------- inline functions, as separate copies */

u128 *ShortName_fromText(u128 *name, const char *text)
{
    *name = 0;
    for (s32 i = 0; i < 16; i++) {
        u8 letter = text[i];
        if (!letter)
            break;
        ((u8 *)name)[i] = letter;
    }
    return name;
}
