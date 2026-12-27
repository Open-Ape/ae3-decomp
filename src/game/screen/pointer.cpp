/*
 * The pointer of the menus, which slides to the chosen entry, and the pictures of the answers yes and no with a pointer of
 * their own. A menu loads them, gives them a goal, and calls update and draw in every frame.
 */
#include "game/screen/pointer.h"
#include "game/screen/window.h"
#include "m2c_ee_packed.h"

typedef simd::Floats Floats;
typedef int Doublewords __attribute__((mode(V2DI)));

/* Finds a layout in any archive and file by its name. The object has no members. */
struct LayoutFinder {};

extern "C" {
extern f32 game_pictureRate;              /* frames per second */
extern LayoutFinder *boss_cutinLoader;    /* made by whoever needs it first */

void _ZdlPv(void *block);

/* One float of a vector, read and replaced. */
f32 simd_Vector_get(u128 vector, s32 lane);
u128 simd_Vector_with(u128 vector, s32 lane, f32 value);

const LayoutFile *LayoutFinder_find(LayoutFinder *self, const char *name, const char *archive, const char *file);
void Layout_visitPictures(Layout *self);                           /* asks for each picture of the file, without effect */
void Layout_setFile(Layout *self, const LayoutFile *file);   /* makes the tracks and the slots of the pictures */
void Layout_clear(Layout *self);                           /* deletes the pictures, as the destructor does */
void Layout_createSprites(Layout *self, s32 layer);                /* makes the pictures in a layer of sprites */
void Layout_setFlags(Layout *self, s32 flags);                /* sets bits of all pictures (PictureFlag) */
void Layout_clearFlags(Layout *self, s32 flags);                /* clears bits of all pictures */
void Layout_setOpacity(Layout *self, f32 opacity, u8 scaled);   /* scaled: times the opacity in the file */
void Layout_setPictureOpacity(Layout *self, s32 picture, u8 scaled, f32 opacity);  /* the same for one picture */
s32 Layout_findPictureOrFirst(Layout *self, const char *name);          /* the number of a picture, 0 if there is none of that name */
void Layout_setOffset(Layout *self, f32 x, f32 y);             /* moves all pictures away from their places in the file */
u128 Layout_getPicturePoint(Layout *self, s32 picture, s32 corner);  /* the place of a picture; 0 is the corner it is placed by */
/* Gives the pictures what the motion has in a frame: place, opacity, part of the texture and scale. What a picture has no keys
 * for stays as it is. */
void Layout_setFrame(Layout *self, f32 frame);
}

/* The low pair is packed first. */
static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = m2c_ee_ppacw_bits(y, x);
    u128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The one object that finds layouts by name in a directory; it is made at the first call. */
static inline LayoutFinder *getLayoutFinder()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutFinder;
    return boss_cutinLoader;
}

static inline void deleteLayout(Layout *layout)
{
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
}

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
        /* matching device: read the low word as a float. */
        asm("sll %0,%1,0" : "=r"(value) : "r"(shiftToLane(vector->quad, lane)));
        return value;
    }
    const Lane &operator=(f32 value) const
    {
        vector->quad = simd_Vector_with(vector->quad, lane, value);
        return *this;
    }
    const Lane &operator=(const Lane &other) const { return *this = simd_Vector_get(other.vector->quad, other.lane); }
    /* The same as `=` without a call. */
    const Lane &putInPlace(f32 value) const
    {
        Doublewords word, mask = (Doublewords)(u128)0xFFFFFFFF;
        /* matching device: takes the low word of the float, and rotates it and the mask into the lane. */
        asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
        asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(16 - lane * 4));
        mask = __builtin_mips5900_pnor(mask, (Doublewords)(u128)0);
        vector->quad = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Doublewords)vector->quad, mask), word);
        return *this;
    }
};

/* ------------------------------------------------------------------------------------------------------------- the pointer */

MenuPointer::MenuPointer()
{
    layout = 0;
    isShown = false;
}

MenuPointer::~MenuPointer()
{
    MenuPointer_unload(this);
}

extern "C" {

#ifdef VERSION_SCPS_15096
void MenuPointer_load(MenuPointer *self, s32 layer)
#else
void MenuPointer_load(MenuPointer *self, s32 layer, const char *archive, const char *file)
#endif
{
    self->layout = new Layout;
    Layout *layout = self->layout;
#ifdef VERSION_SCPS_15096
    Layout_setFile(layout, LayoutFinder_find(getLayoutFinder(), "ui_pointer", "/static", "ui_static"));
#else
    Layout_setFile(layout, LayoutFinder_find(getLayoutFinder(), "ui_pointer", archive, file));
#endif
    Layout_createSprites(layout, layer);
    Layout_clearFlags(self->layout, PICTURE_SHOWN | PICTURE_SHOWN_ONCE);

    Lane(self->place, 0) = Lane(self->place, 1) = (f32)Lane(self->place, 2).putInPlace(0.0f);
    Lane(self->goal, 0) = Lane(self->goal, 1) = Lane(self->goal, 2) = 0.0f;
    self->moveSpeed = 0.0f;
    self->fadeSpeed = 0.0f;
    self->opacityGoal = 0.0f;
    self->opacity = 0.0f;
    self->frame = 0.0f;
    self->lastFrame = self->layout->file->length - 1.0f;
}

void MenuPointer_unload(MenuPointer *self)
{
    if (self->layout) {
        Layout_clear(self->layout);
        deleteLayout(self->layout);
        self->layout = 0;
    }
}

void MenuPointer_show(MenuPointer *self, s32 shown)
{
    self->isShown = shown;
}

void MenuPointer_moveTo(MenuPointer *self, f32 x, f32 y, f32 speed)
{
    self->moveSpeed = speed;
    if (speed == 0.0f) {
        Lane(self->place, 0) = Lane(self->goal, 0) = x;
        Lane(self->place, 1) = Lane(self->goal, 1) = y;
        Lane(self->place, 2) = Lane(self->goal, 2) = 0.0f;
    } else {
        Lane(self->goal, 0) = x;
        Lane(self->goal, 1) = y;
        Lane(self->goal, 2) = 0.0f;
    }
}

void MenuPointer_setUnused(MenuPointer *self, f32 value, f32 speed)
{
    self->unusedSpeed = speed;
    if (speed == 0.0f)
        self->unusedValue = self->unusedGoal = value;
    self->unusedGoal = value;
}

void MenuPointer_fadeTo(MenuPointer *self, f32 opacity, f32 speed)
{
    self->fadeSpeed = speed;
    if (speed == 0.0f)
        self->opacity = self->opacityGoal = opacity;
    self->opacityGoal = opacity;
}

/* Place and opacity go by frames, whatever the frame rate is; only the motion goes by the time. */
void MenuPointer_update(MenuPointer *self)
{
    Floats place = self->place;
    Floats way = __builtin_mips5900_vsub(15, self->goal, place, place);
    way = __builtin_mips5900_vmulf(15, way, self->moveSpeed, way);
    self->place = __builtin_mips5900_vadd(15, place, way, place);
    self->opacity += (self->opacityGoal - self->opacity) * self->fadeSpeed;
    if (!(self->lastFrame <= self->frame))
        self->frame += 60.0f / game_pictureRate;
}

/* The motion comes last: keys for the place or the opacity in the file would undo what is set here. */
void MenuPointer_draw(MenuPointer *self)
{
    if (self->layout && self->isShown) {
        Layout_setFlags(self->layout, PICTURE_SHOWN_ONCE);
        Layout_setOffset(self->layout, Lane(self->place, 0), Lane(self->place, 1));
        Layout_setOpacity(self->layout, self->opacity, false);
        Layout_setFrame(self->layout, self->frame);
    }
}

}

/* ------------------------------------------------------------------------------------------------------------- yes and no */

YesNoAnswers::YesNoAnswers()
{
    layout = 0;
    pointer = 0;
}

YesNoAnswers::~YesNoAnswers()
{
    YesNoAnswers_unload(this);
}

static inline void setOffset(YesNoAnswers *self, u128 offset)
{
    self->offset = offset;
    Layout_setOffset(self->layout, Lane(self->offset, 0), Lane(self->offset, 1));
}

extern "C" {

void YesNoAnswers_load(YesNoAnswers *self, s32 layer, u8 no, u8 atFilePlace)
{
    self->layout = new Layout;
    Layout *layout = self->layout;
    Layout_setFile(layout, LayoutFinder_find(getLayoutFinder(), "ui_yesno", "/static", "ui_static"));
    Layout_createSprites(layout, layer);
    Layout_clearFlags(self->layout, PICTURE_SHOWN | PICTURE_SHOWN_ONCE);
    Layout_visitPictures(self->layout);
    setOffset(self, makeVector(0.0f, 0.1f, 0.0f, 0.0f));

    self->pictures[ANSWER_YES] = Layout_findPictureOrFirst(self->layout, "yes1");
    self->pictures[ANSWER_NO] = Layout_findPictureOrFirst(self->layout, "no1");

    MenuPointer *pointer = new MenuPointer;
    self->pointer = pointer;
#ifdef VERSION_SCPS_15096
    MenuPointer_load(pointer, layer);
#else
    MenuPointer_load(pointer, layer, "/static", "ui_static");
#endif
    MenuPointer_show(self->pointer, true);
    if (atFilePlace)
        YesNoAnswers_setOffset(self, makeVector(0.0f, 0.0f, 0.0f, 0.0f));

    simd::Vector place;
    if (no) {
        self->chosen = ANSWER_NO;
        YesNoAnswers_choose(self, ANSWER_NO, 0.2f);
        place = Layout_getPicturePoint(self->layout, self->pictures[ANSWER_NO], 0);
    } else {
        self->chosen = ANSWER_YES;
        YesNoAnswers_choose(self, ANSWER_YES, 0.2f);
        place = Layout_getPicturePoint(self->layout, self->pictures[ANSWER_YES], 0);
    }
    self->opacity = 1.0f;
    /* This replaces the goal of YesNoAnswers_choose, with the distance of `no` for both. All callers choose once more after it. */
    MenuPointer_moveTo(self->pointer, Lane(place, 0) + 0.05f, Lane(place, 1) + 0.02f, 1.0f);
}

void YesNoAnswers_unload(YesNoAnswers *self)
{
    if (self->layout) {
        Layout_clear(self->layout);
        deleteLayout(self->layout);
        self->layout = 0;
    }
    if (self->pointer) {
        delete self->pointer;
        self->pointer = 0;
    }
}

void YesNoAnswers_setOffset(YesNoAnswers *self, u128 offset)
{
    setOffset(self, offset);
}

void YesNoAnswers_choose(YesNoAnswers *self, s32 answer, f32 speed)
{
    f32 distances[2] = { 0.07f, 0.05f };    /* from the place of a picture to the pointer */
    simd::Vector place;

    self->chosen = answer;
    place = Layout_getPicturePoint(self->layout, self->pictures[answer], 0);
    MenuPointer_moveTo(self->pointer, Lane(place, 0) + distances[self->chosen], Lane(place, 1) + 0.02f, speed);
}

void YesNoAnswers_setOpacity(YesNoAnswers *self, f32 opacity)
{
    self->opacity = opacity;
}

s32 YesNoAnswers_isYes(YesNoAnswers *self)
{
    return self->chosen == ANSWER_YES;
}

void YesNoAnswers_update(YesNoAnswers *self)
{
    MenuPointer_update(self->pointer);
}

void YesNoAnswers_draw(YesNoAnswers *self)
{
    Layout_setFlags(self->layout, PICTURE_SHOWN_ONCE);
    if (self->chosen == ANSWER_YES) {
        Layout_setPictureOpacity(self->layout, self->pictures[ANSWER_YES], false, self->opacity);
        Layout_setPictureOpacity(self->layout, self->pictures[ANSWER_NO], false, self->opacity * 0.5f);
    } else {
        Layout_setPictureOpacity(self->layout, self->pictures[ANSWER_YES], false, self->opacity * 0.5f);
        Layout_setPictureOpacity(self->layout, self->pictures[ANSWER_NO], false, self->opacity);
    }
    MenuPointer_fadeTo(self->pointer, self->opacity, 1.0f);
    MenuPointer_draw(self->pointer);
}

}
