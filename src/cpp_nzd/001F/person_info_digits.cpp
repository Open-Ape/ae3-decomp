/* Shows the entered birth date and blood type of one person. Names are inferred from the date limits used by
   FortuneSynastry_readPerson and from the texture windows set here. */
#include "common.h"

struct Sprite {
    u8 pad00[0x64];
    f32 u0, v0, u1, v1;
    u8 pad74[0x14];
    s32 tile;

    void setWindow(f32 left, f32 top, f32 right, f32 bottom)
    {
        u0 = left;
        v0 = top;
        u1 = right;
        v1 = bottom;
    }

    /* The digit texture holds ten cells in a row. */
    void setDigit(s32 digit)
    {
        setWindow(digit * 0.1f, 0.0f, (digit + 1) * 0.1f, 0.985f);
    }

    /* Each blood type covers two cells of its texture. */
    void setBloodType(s32 type)
    {
        setWindow(type * 0.5f, 0.0f, (type + 1) * 0.5f, 0.98f);
    }
};

/* Rows: year (two), month, day and blood type. */
struct PersonInfo {
    u8 pad000[0x754];
    s32 person;
    s32 bloodType;
    s32 year, month, day;
    u8 pad768[0x8CC - 0x768];
    Sprite *rows[2][5][4];
};

/* matching device: -mno-check-zero-division for the nonzero digit divisors. */
extern "C" void FortuneSynastry_showPerson(PersonInfo *self)
{
#ifdef VERSION_SCPS_15096
    s32 value = self->year;
    self->rows[self->person][0][0]->tile = value / 1000;
    value %= 1000;
    self->rows[self->person][0][1]->tile = value / 100;
    value %= 100;
    self->rows[self->person][1][0]->tile = value / 10;
    value %= 10;
    self->rows[self->person][1][1]->tile = value;

    value = self->month;
    self->rows[self->person][2][0]->tile = value / 10;
    self->rows[self->person][2][1]->tile = value % 10;

    value = self->day;
    self->rows[self->person][3][0]->tile = value / 10;
    self->rows[self->person][3][1]->tile = value % 10;

    self->rows[self->person][4][0]->tile = self->bloodType;
    self->rows[self->person][4][1]->tile = self->bloodType;
#else
    s32 value = self->year;
    self->rows[self->person][0][0]->setDigit(value / 1000);
    value %= 1000;
    self->rows[self->person][0][1]->setDigit(value / 100);
    value %= 100;
    self->rows[self->person][1][0]->setDigit(value / 10);
    value %= 10;
    self->rows[self->person][1][1]->tile = value;
    self->rows[self->person][1][1]->setDigit(value);

    value = self->month;
    self->rows[self->person][2][0]->setDigit(value / 10);
    self->rows[self->person][2][1]->setDigit(value % 10);

    value = self->day;
    self->rows[self->person][3][0]->setDigit(value / 10);
    self->rows[self->person][3][1]->setDigit(value % 10);

    self->rows[self->person][4][0]->setBloodType(self->bloodType);
    self->rows[self->person][4][1]->setBloodType(self->bloodType);
#endif
}
