/*
 * The counter of the chips. In the original file it stands between the functions of the energy and MonkeyCounter. How it counts
 * (ChipCounter_update, ChipCounter_add) matches only with the option -fforce-addr. The rest of the class matches without it too,
 * but its constants lie as in the original only when the class is together.
 */
#include "game/menus/status_display_internal.h"

static inline __attribute__((always_inline)) void construct(ChipCounter *self)
{
    LOAD_LAYOUT(self->layout, "info_gchip", COUNTER_LAYER, SPRITE_DRAWN);
    Layout_setTextureMode(self->layout, 5);
    Layout_visitPictures(self->layout);
    self->isLeaving = true;
    self->length = self->layout->data->length;
    self->slide = 0;
    self->frames = 0;
    self->shown = statusValues_get()->chips;
    self->chip = Layout_findPictureOrFirst(self->layout, "chip");
    self->times = Layout_findPictureOrFirst(self->layout, "x");
    self->numbers[0] = Layout_findPictureOrFirst(self->layout, "num0");
    self->numbers[1] = Layout_findPictureOrFirst(self->layout, "num1");
    self->numbers[2] = Layout_findPictureOrFirst(self->layout, "num2");
    self->numbers[3] = Layout_findPictureOrFirst(self->layout, "num3");
    f32 zero = 0.0f;
    self->jumps[0] = self->jumps[1] = self->jumps[2] = self->jumps[3] = zero;
    for (s32 i = 0; i < ChipCounter::PARTS; ++i)
        self->offsets[i] = 0;
    self->offsetEnd = 0;
}

void ChipCounter_construct_base(ChipCounter *self)
{
    construct(self);
}

void ChipCounter_construct(ChipCounter *self)
{
    construct(self);
}

void ChipCounter_destruct_base(ChipCounter *self)
{
    freeLayout(self->layout);
}

void ChipCounter_destruct(ChipCounter *self)
{
    freeLayout(self->layout);
}

/*
 * Every frame: counts by 1 to the real number and moves the counter. While it is in the picture (frames up to 240) it only
 * counts; then it slides, inwards until the number is right, and after another 240 frames outwards. The parts come down from
 * different heights, one behind the other.
 */
void ChipCounter_update(ChipCounter *self)
{
    StatusValues *values = statusValues_get();
    s32 i;

    if (self->frames <= 240.0f) {
        if (self->shown < values->chips) {
            ++self->shown;
            self->isRising = true;
        } else if (self->shown > values->chips) {
            --self->shown;
            self->isRising = false;
        }
        self->frames += 1.0f;
    } else if (self->isLeaving) {
        self->slide += 1.0f;
        if (self->length - 1.0f <= self->slide) {
            for (i = 0; i < ChipCounter::PARTS; ++i)
                self->offsets[i] = -(i * 0.04f);
            self->offsetEnd = 0.0f;
            self->slide = self->length - 1.0f;
        }
    } else if (self->slide <= 0.0f) {
        self->slide = 0.0f;
        self->frames = 0.0f;
        if (self->isRising) {
            if (self->shown < values->chips) {
                ++self->shown;
            } else {
                self->shown = values->chips;
                self->isLeaving = true;
            }
        } else if (self->shown > values->chips) {
            --self->shown;
        } else {
            self->shown = values->chips;
            self->isLeaving = true;
        }
    } else {
        self->slide -= 1.0f;
    }

    bool isStaying = !self->isLeaving;
    if (self->frames <= 240.0f || isStaying) {
        for (i = 0; i < ChipCounter::PARTS; ++i) {
            self->offsets[i] += 0.01f;
            if (self->offsetEnd <= self->offsets[i])
                self->offsets[i] = self->offsetEnd;
        }
    }

    for (i = 0; i < ChipCounter::DIGITS; ++i) {
        self->jumps[i] *= 0.64f;
        if (self->jumps[i] <= 0.0f)
            self->jumps[i] = 0.0f;
    }
}

/* Shows a digit in a place of the counter. It jumps when it changes, unless it is still jumping. */
#define SHOW_DIGIT(place, value)                                                \
    do {                                                                        \
        s32 digit = value;                                                      \
        if (self->digits[place] != digit && self->jumps[place] <= 0.2f)         \
            self->jumps[place] = 1.0f;                                          \
        self->digits[place] = digit;                                            \
    } while (0)

/*
 * Every frame: draws the number. Below 1000 it has three digits, which stand in the parts of the first three; places in front of
 * the number are half transparent zeros. A digit that has just changed is moved and stretched: upwards when the number rises.
 */
void ChipCounter_draw(ChipCounter *self)
{
    u8 digits[4];

    if (self->shown >= MAX_CHIPS) {
        digits[3] = 9;
        digits[2] = 9;
        digits[1] = 9;
        digits[0] = 9;
    } else {
        digits[0] = self->shown / 1000;
        digits[3] = self->shown % 10;
        digits[1] = (self->shown % 1000) / 100;
        digits[2] = ((self->shown % 1000) % 100) / 10;
    }
    SHOW_DIGIT(0, digits[0]);
    SHOW_DIGIT(1, digits[1]);
    SHOW_DIGIT(2, digits[2]);
    SHOW_DIGIT(3, digits[3]);

    f32 up = 1.0f;
    Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
    Layout_setPlaceFrame(self->layout, self->slide);
    if (!self->isRising)
        up = -1.0f;
    if (self->shown >= 1000) {
        Layout_setPictureOpacity(self->layout, self->numbers[0], 0, 1.0f);
        if (self->shown < 100)
            Layout_setPictureOpacity(self->layout, self->numbers[1], 0, 0.5f);
        else
            Layout_setPictureOpacity(self->layout, self->numbers[1], 0, 1.0f);
        if (self->shown < 10)
            Layout_setPictureOpacity(self->layout, self->numbers[2], 0, 0.5f);
        else
            Layout_setPictureOpacity(self->layout, self->numbers[2], 0, 1.0f);
        Layout_setPictureTextureFrame(self->layout, self->numbers[0], (f32)(s8)self->digits[0]);
        Layout_setPictureTextureFrame(self->layout, self->numbers[1], (f32)(s8)self->digits[1]);
        Layout_setPictureTextureFrame(self->layout, self->numbers[2], (f32)(s8)self->digits[2]);
        Layout_setPictureTextureFrame(self->layout, self->numbers[3], (f32)(s8)self->digits[3]);
        Layout_setPictureOffset(self->layout, self->numbers[0], 0.0f, self->offsets[2] - self->jumps[0] * up * 0.03f);
        Layout_setPictureOffset(self->layout, self->numbers[1], 0.0f, self->offsets[3] - self->jumps[1] * up * 0.03f);
        Layout_setPictureOffset(self->layout, self->numbers[2], 0.0f, self->offsets[4] - self->jumps[2] * up * 0.03f);
        /* retail takes the offset of the third digit for the fourth one too */
        Layout_setPictureOffset(self->layout, self->numbers[3], 0.0f, self->offsets[4] - self->jumps[3] * up * 0.03f);
        Layout_setPictureScale(self->layout, self->numbers[0], 1.0f, self->jumps[0] * up * 0.4f + 1.0f);
        Layout_setPictureScale(self->layout, self->numbers[1], 1.0f, self->jumps[1] * up * 0.4f + 1.0f);
        Layout_setPictureScale(self->layout, self->numbers[2], 1.0f, self->jumps[2] * up * 0.4f + 1.0f);
        Layout_setPictureScale(self->layout, self->numbers[3], 1.0f, self->jumps[3] * up * 0.4f + 1.0f);
    } else {
        if (self->shown < 100)
            Layout_setPictureOpacity(self->layout, self->numbers[0], 0, 0.5f);
        else
            Layout_setPictureOpacity(self->layout, self->numbers[0], 0, 1.0f);
        if (self->shown < 10)
            Layout_setPictureOpacity(self->layout, self->numbers[1], 0, 0.5f);
        else
            Layout_setPictureOpacity(self->layout, self->numbers[1], 0, 1.0f);
        Layout_setPictureTextureFrame(self->layout, self->numbers[0], (f32)(s8)self->digits[1]);
        Layout_setPictureTextureFrame(self->layout, self->numbers[1], (f32)(s8)self->digits[2]);
        Layout_setPictureTextureFrame(self->layout, self->numbers[2], (f32)(s8)self->digits[3]);
        Layout_setPictureOffset(self->layout, self->numbers[0], 0.0f, self->offsets[2] - self->jumps[1] * up * 0.03f);
        Layout_setPictureOffset(self->layout, self->numbers[1], 0.0f, self->offsets[3] - self->jumps[2] * up * 0.03f);
        Layout_setPictureOffset(self->layout, self->numbers[2], 0.0f, self->offsets[4] - self->jumps[3] * up * 0.03f);
        Layout_setPictureScale(self->layout, self->numbers[0], 1.0f, self->jumps[1] * up * 0.4f + 1.0f);
        Layout_setPictureScale(self->layout, self->numbers[1], 1.0f, self->jumps[2] * up * 0.4f + 1.0f);
        Layout_setPictureScale(self->layout, self->numbers[2], 1.0f, self->jumps[3] * up * 0.4f + 1.0f);
        Layout_clearPictureFlags(self->layout, self->numbers[3], SPRITE_DRAWN);
    }
    Layout_setPictureOffset(self->layout, self->chip, 0.0f, self->offsets[0]);
    Layout_setPictureOffset(self->layout, self->times, 0.0f, self->offsets[1]);
    Layout_setOpacity(self->layout, StatusEnergy_opacity(D_006A3318), 0);
}

/* Adds chips (or takes them away); the sum stays between 0 and 9999. The counter slides in and counts to it. */
void ChipCounter_add(ChipCounter *self, s32 chips)
{
    StatusValues *values = statusValues_get();
    self->isLeaving = false;
    self->frames = chips == 0 ? 241.0f : 240.0f;
    values->chips = clampChips(values->chips + chips);
}

/* Sets the number of chips, 0 to 9999. The counter jumps to it without counting. */
void ChipCounter_set(ChipCounter *self, s32 chips)
{
    StatusValues *values = statusValues_get();
    self->isLeaving = false;
    self->frames = 240.0f;
    s32 number = clampChips(chips);
    self->shown = number;
    values->chips = number;
}
