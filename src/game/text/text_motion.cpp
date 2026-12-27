/*
 * The motions with which letters appear, and the effects with which a letter is drawn; include/game/text/text_motion.h
 * describes both. LetterMotion_update runs in each frame of a letter; LetterEffects_get is asked when the letters are drawn.
 */

#include "game/text/text_motion.h"
#include "name_compare.h"

typedef simd::Floats Floats;
extern "C" {
void _ZdlPv(void *) throw();
f32 Random_float(void *random, f32 low, f32 high);     /* a random number between two others */
u64 fontColors_getShadow();                                    /* the color "shadow" of font_clut.exdb, 0 without that file */
extern u8 gameRandom[];                                 /* the random numbers of the game */

void LetterMotion_updateNone(LetterMotion *);
void LetterMotion_updateNormalSpawn(LetterMotion *);
void LetterMotion_updateCrossSpawn(LetterMotion *);
void LetterMotion_updateSideZoom(LetterMotion *);
void LetterMotion_updateGetu(LetterMotion *);
void LetterMotion_updateSideZoomSmall(LetterMotion *);
void LetterMotion_updateScaleIn(LetterMotion *);
void MotionState_reset(MotionState *) throw();
void LetterCopy_construct(LetterCopy *) throw();
void LetterEffects_construct(LetterEffects *) throw();
void LetterEffects_destruct(LetterEffects *) throw();
}

/* The VU0's own constant (0, 0, 0, 1). */
register Floats unit asm("vf0");

static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w) { return m2c_ee_vec4_bits(x, y, z, w); }
/* The same for x and y alone. */
__attribute__((always_inline)) static inline u128 makePair(f32 x, f32 y)
{
    return m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 0.0f), m2c_ee_ppacw_bits(y, x));
}
static inline u128 multiply(u128 a, u128 b)
{
    Floats product = __builtin_mips5900_vmul(15, (Floats)a, (Floats)b, product);
    return (u128)product;
}

extern "C" {

/* The motions */

void MotionState_reset(MotionState *self)
{
    self->scale = makeVector(1.0f, 1.0f, 0.0f, 0.0f);
    self->offset = (u128)unit;
    self->column = 0;
    self->opacity = 1.0f;
}

/* no callers */
void LetterMotion_setKind(LetterMotion *self, s32 kind) { self->state->kind = kind; }

void LetterMotion_updateNone(LetterMotion *) {}

/* The letter begins as a thin line and comes to its shape; every other letter is a line that lies, the ones between stand. */
void LetterMotion_updateCrossSpawn(LetterMotion *self)
{
    switch (self->state->phase) {
    case 0:
        self->state->phase = 1;
        self->state->stretch = 5.0f;
        /* fall through */
    case 1:
        self->state->stretch += (1.0f - self->state->stretch) * 0.45454544f;
        if (self->state->column & 1)
            self->state->scale = makeVector(self->state->stretch, 1.0f / self->state->stretch, 0.0f, 0.0f);
        else
            self->state->scale = makeVector(1.0f / self->state->stretch, self->state->stretch, 0.0f, 0.0f);
        break;
    }
}

/* The letter comes up from below its place and springs between wide and high until it has its shape. The later it stands in
 * the line, the deeper it begins and the slower it comes. */
void LetterMotion_updateNormalSpawn(LetterMotion *self)
{
    switch (self->state->phase) {
    case 0:
        self->state->amount = -2.0f - self->state->column * 2.0f;
        self->state->scale = makePair(Random_float(gameRandom, 0.7f, 0.9f), Random_float(gameRandom, 0.5f, 0.8f));
        self->state->phase = 1;
        self->state->stretch = 0.5f;
        self->state->offset = makePair(0.0f, -self->state->amount);
        self->state->stretch = Random_float(gameRandom, 0.6f, 0.9f);
        /* fall through */
    case 1:
        self->state->stretchSpeed += (1.0f - self->state->stretch) * 0.09f;
        self->state->stretch += self->state->stretchSpeed;
        self->state->stretchSpeed *= 0.68f;
        if (self->state->stretch == 0.0f)
            self->state->stretch = 0.01f;
        self->state->scale = makePair(self->state->stretch, 1.0f / self->state->stretch);
        self->state->amount += -self->state->amount / ((self->state->column + 1) * 0.05f + 2.0f);
        self->state->offset = makePair(0.0f, -self->state->amount);
        break;
    }
}

}

/* Both kinds of SIDE_ZOOM: the letter begins wide and flat. Once, from the left to the right of the line, each letter is five
 * times as wide for one frame. */
template <bool IS_SMALL> static inline void updateSideZoom(LetterMotion *self)
{
    switch (self->state->phase) {
    case 0:
        self->state->amount = IS_SMALL ? 3.5f : 7.5f;
        self->state->scale = makePair(IS_SMALL ? 3.5f : 7.5f, 1.0f);
        self->state->phase = 1;
        /* fall through */
    case 1:
        self->state->scale = makePair(self->state->amount, 1.0f / self->state->amount);
        if (self->state->frame == self->state->column / 3 + 5)
            self->state->scale = multiply(makePair(5.0f, 1.0f), self->state->scale);
        self->state->amount += (1.0f - self->state->amount) * (1.0f / 3.0f);
        break;
    }
}

extern "C" {

void LetterMotion_updateSideZoom(LetterMotion *self) { updateSideZoom<false>(self); }
void LetterMotion_updateSideZoomSmall(LetterMotion *self) { updateSideZoom<true>(self); }

/* Probably for the word that is shown when a monkey is caught. The letters come out of thin lines; from frame 50 on one after
 * the other jumps to more than three times its size and shrinks back; after frame 170 they become thin lines again and are
 * gone. */
void LetterMotion_updateGetu(LetterMotion *self)
{
    switch (self->state->phase) {
    case 0:
        self->state->stretch = 25.0f;
        self->state->amount = 1.0f;
        self->state->phase = 1;
        /* fall through */
    case 1: {
        bool isGone = false;
        if (self->state->frame < 171) {
            self->state->stretch += (1.0f - self->state->stretch) * (1.0f / 3.0f);
        } else {
            self->state->stretch += (0.02f - self->state->stretch) * 0.318309873f;
            if (self->state->stretch < 0.1f)
                isGone = true;
        }
        if (self->state->column & 1)
            self->state->scale = makePair(self->state->stretch, 1.0f / self->state->stretch);
        else
            self->state->scale = makePair(1.0f / self->state->stretch, self->state->stretch);
        self->state->scale = multiply(self->state->scale, makePair(self->state->amount, self->state->amount));
        if (self->state->frame == self->state->column + 50)
            self->state->amount = 5.0f;
        self->state->amount += (1.0f - self->state->amount) * (2.0f / 5.0f);
        if (isGone)
            self->state->scale = (u128)unit;
        break;
    }
    }
}

/* The letter grows in about five frames. In the first one the scale is below 0. */
void LetterMotion_updateScaleIn(LetterMotion *self)
{
    switch (self->state->phase) {
    case 0:
        self->state->phase = 1;
        self->state->stretch = -0.5f;
        /* fall through */
    case 1:
        self->state->stretch += 0.3f;
        if (1.0f < self->state->stretch) {
            self->state->stretch = 1.0f;
            self->state->phase = 2;
        }
        self->state->scale = makeVector(self->state->stretch, self->state->stretch, 1.0f, 1.0f);
        break;
    case 2:
        self->state->scale = makeVector(self->state->stretch, self->state->stretch, 1.0f, 1.0f);
        break;
    }
}

/* One frame of the motion. */
void LetterMotion_update(LetterMotion *self)
{
    MotionState *state = self->state;
    ++state->frame;
    switch (state->kind) {
    case LETTER_MOTION_NONE:
        LetterMotion_updateNone(self);
        break;
    case LETTER_MOTION_NORMAL_SPAWN:
        LetterMotion_updateNormalSpawn(self);
        break;
    case LETTER_MOTION_CROSS_SPAWN:
        LetterMotion_updateCrossSpawn(self);
        break;
    case LETTER_MOTION_SIDE_ZOOM:
        LetterMotion_updateSideZoom(self);
        break;
    case LETTER_MOTION_GETU:
        LetterMotion_updateGetu(self);
        break;
    case LETTER_MOTION_SIDE_ZOOM_SMALL:
        LetterMotion_updateSideZoomSmall(self);
        break;
    case LETTER_MOTION_SCALE_IN:
        LetterMotion_updateScaleIn(self);
        break;
    }
}

MotionState *LetterMotion_getState(LetterMotion *self) { return self->state; }

static inline void constructMotion(LetterMotion *self, s32 kind)
{
    MotionState *state = (MotionState *)_Znwj(sizeof(MotionState));
    MotionState_reset(state);
    state->kind = kind;
    self->state = state;
    state->begin(0.0f);
}

void LetterMotion_construct_base(LetterMotion *self, s32 kind) { constructMotion(self, kind); }
void LetterMotion_construct(LetterMotion *self, s32 kind) { constructMotion(self, kind); }
void LetterMotion_destruct_base(LetterMotion *self) { _ZdlPv(self->state); }
void LetterMotion_destruct(LetterMotion *self) { _ZdlPv(self->state); }

/* A name as it stands in a source. */
union NameText {
    char text[32];
    simd::Octaword name;
};
#define NAME(letters) copyOf(({ static const NameText constant = {letters}; &constant; }))
static inline simd::Octaword copyOf(const NameText *constant) { return constant->name; }

static inline bool isSame(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

/* matching device: isSame, but the register of the parameter (a0) is not used again before the end of the comparison. */
static inline bool isSameFirst(const simd::Octaword &a, const simd::Octaword &b)
{
    u64 difference;
    s32 same;
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(equalWords(a.lo, b.lo)));
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(difference) : "a0");
    return same && sameName(a.hi, b.hi);
}

s32 letterMotion_findKind(simd::Octaword name)
{
    simd::Octaword none = NAME("NON");
    if (isSameFirst(name, none))
        return LETTER_MOTION_NONE;
    simd::Octaword normalSpawn = NAME("NORMAL_SPAWN");
    if (isSame(name, normalSpawn))
        return LETTER_MOTION_NORMAL_SPAWN;
    simd::Octaword crossSpawn = NAME("CROSS_SPAWN");
    if (isSame(name, crossSpawn))
        return LETTER_MOTION_CROSS_SPAWN;
    simd::Octaword sideZoom = NAME("SIDE_ZOOM");
    if (isSame(name, sideZoom))
        return LETTER_MOTION_SIDE_ZOOM;
    simd::Octaword sideZoomSmall = NAME("SIDE_ZOOM_SMALL");
    if (isSame(name, sideZoomSmall))
        return LETTER_MOTION_SIDE_ZOOM_SMALL;
    simd::Octaword getu = NAME("GETU");
    if (isSame(name, getu))
        return LETTER_MOTION_GETU;
    simd::Octaword scaleIn = NAME("SCALE_IN");
    return isSame(name, scaleIn) ? LETTER_MOTION_SCALE_IN : LETTER_MOTION_NONE;
}

/* The effects */

inline LetterEffectTable::LetterEffectTable()
{
    f32 zero = 0.0f;
    added[0].y = zero;
    added[0].x = zero;
    added[0].blend = BLEND_ADD;
    makeOutline();
    addedWithShadow[0].y = 2.0f;
    addedWithShadow[0].x = 2.0f;
    addedWithShadow[0].blend = BLEND_SUBTRACT;
    addedWithShadow[1].y = zero;
    addedWithShadow[1].x = zero;
    addedWithShadow[1].blend = BLEND_ADD;
    darkened[0].y = zero;
    darkened[0].x = zero;
    darkened[0].blend = BLEND_SUBTRACT;
}

/* Eight copies in the color of the shadow, 1.5 pixels around the letter, and the letter itself over them. */
inline void LetterEffectTable::makeOutline()
{
    u64 shadow = fontColors_getShadow();
    outline[0].x = -1.5f;
    outline[0].y = -1.5f;
    LetterCopy_setColor(&outline[0], shadow);
    outline[0].blend = BLEND_MIX;
    outline[1].x = 0.0f;
    outline[1].y = -1.5f;
    LetterCopy_setColor(&outline[1], shadow);
    outline[1].blend = BLEND_MIX;
    outline[2].x = 1.5f;
    outline[2].y = -1.5f;
    LetterCopy_setColor(&outline[2], shadow);
    outline[2].blend = BLEND_MIX;
    outline[3].x = -1.5f;
    outline[3].y = 0.0f;
    LetterCopy_setColor(&outline[3], shadow);
    outline[3].blend = BLEND_MIX;
    outline[4].x = 1.5f;
    outline[4].y = 0.0f;
    LetterCopy_setColor(&outline[4], shadow);
    outline[4].blend = BLEND_MIX;
    outline[5].x = -1.5f;
    outline[5].y = 1.5f;
    LetterCopy_setColor(&outline[5], shadow);
    outline[5].blend = BLEND_MIX;
    outline[6].x = 0.0f;
    outline[6].y = 1.5f;
    LetterCopy_setColor(&outline[6], shadow);
    outline[6].blend = BLEND_MIX;
    outline[7].x = 1.5f;
    outline[7].y = 1.5f;
    LetterCopy_setColor(&outline[7], shadow);
    outline[7].blend = BLEND_MIX;
    outline[8].blend = BLEND_MIX;
    outline[8].y = 0.0f;
    outline[8].x = 0.0f;
}

static inline void constructCopy(LetterCopy *self)
{
    f32 zero = 0.0f;
    self->hasColor = false;
    self->blend = BLEND_ADD;
    self->y = zero;
    self->color = 0;
    self->x = zero;
}

void LetterCopy_construct_base(LetterCopy *self) { constructCopy(self); }
void LetterCopy_construct(LetterCopy *self) { constructCopy(self); }

void LetterCopy_setColor(LetterCopy *self, u64 color)
{
    self->color = color;
    self->hasColor = true;
}

u64 LetterCopy_getColor(LetterCopy *self, u64 letterColor) { return self->hasColor ? self->color : letterColor; }

/* The pictures that make up a letter, in the order in which they are drawn, and how many there are. */
LetterCopy *LetterEffects_get(LetterEffects *self, s32 effect, s32 *count)
{
    *count = 0;
    switch (effect) {
    case LETTER_EFFECT_ADDED:
        *count = 1;
        return self->table->added;
    case LETTER_EFFECT_ADDED_WITH_SHADOW:
        *count = 2;
        return self->table->addedWithShadow;
    case LETTER_EFFECT_OUTLINE:
        *count = 9;
        return self->table->outline;
    case LETTER_EFFECT_DARKENED:
        *count = 1;
        return self->table->darkened;
    default:
        *count = 0;
        return 0;
    }
}

static inline void constructEffects(LetterEffects *self)
{
    self->table = new LetterEffectTable;
}

void LetterEffects_construct_base(LetterEffects *self) { constructEffects(self); }
void LetterEffects_construct(LetterEffects *self) { constructEffects(self); }

static inline void destructEffects(LetterEffects *self)
{
    LetterEffectTable *table = self->table;
    if (table)
        _ZdlPv(table);
}

void LetterEffects_destruct_base(LetterEffects *self) { destructEffects(self); }
void LetterEffects_destruct(LetterEffects *self) { destructEffects(self); }

/* Made when the game loads its static data, after the color of the shadow is known. The Japanese version makes a new object
 * each time, the later ones keep the first. */
void letterEffects_create()
{
#ifdef VERSION_SCPS_15096
    LetterEffects *old = letterEffects;
    if (old) {
        LetterEffects_destruct(old);
        _ZdlPv(old);
    }
#else
    if (letterEffects)
        return;
#endif
    LetterEffects *effects = (LetterEffects *)_Znwj(sizeof(LetterEffects));
    LetterEffects_construct(effects);
    letterEffects = effects;
}

void letterEffects_delete()
{
    LetterEffects *effects = letterEffects;
    if (effects) {
        LetterEffects_destruct(effects);
        _ZdlPv(effects);
        letterEffects = 0;
    }
}

}
