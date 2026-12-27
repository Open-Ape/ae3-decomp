#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef struct { s32 x, y; } Pair;
typedef struct { s32 code; s32 rest[6]; } Item;

void TextLabel_setStays();
void TextLabel_setInstant();
void TextLabel_setFadesIn();
void TextLabel_setScale(s32, s128);
s32 text_create();
s32 text_createUtf8();
void CTask_kill();
void *CursorGrid_getPlace();
void Octaword_fromText(void *, const void *);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
int sprintf(char *, const char *, ...);

extern Item D_00696690[][8];
extern f32 D_00696878[8];
extern char D_00703FB0[];
extern char D_00703FC0[];
extern M2C_UNK D_00703FD0;
extern M2C_UNK D_00703FE0;
extern M2C_UNK D_00703FF0; /* "???", in the Japanese version three full-width question marks */

void ApeThrowSelect_showChosenMonkeys(void *arg, s32 index)
{
    /* The text, coordinate pair and two names share this stack frame. */
    char buffer[0x60] __attribute__((aligned(16)));
    s128 v, lo;
    /* matching device: pack the upper pair in s0 for both calls. */
    register s128 hi asm("s0");
    f32 position;
    f32 value;
    void *name;
    s32 x;
    s32 x2;
    s32 y;
    s32 y2;
    s32 base;
    s32 group;
    s32 second;
    s32 first;
#ifdef VERSION_SCPS_15096
    /* matching device: preserve the byte offset in s6. */
    register s32 offset asm("s6");
    /* matching device: pass the new handle in a0 on both paths. */
    register s32 current asm("a0");
#else
    f32 unit;
    /* matching device: preserve the byte offset in s7. */
    register s32 offset asm("s7");
#endif
    s32 selectedOffset;
    s32 otherOffset;
    s32 i;
    s32 cell;
    void *coords;
    void *coords2;
    void *slot;
    void *self;
    void *dst;

    self = arg;
    group = index;
    offset = index * 4;
    slot = self + offset;
    coords = CursorGrid_getPlace(arg + 0x1B90);
    M2C_FIELD(buffer, Pair *, 0x10) = *(Pair *)coords;
    x = M2C_FIELD(buffer, Pair *, 0x10).x;
    y = M2C_FIELD(buffer, Pair *, 0x10).y;
    first = x + (y * 2);
    M2C_FIELD(self, f32 *, 0x4D0) = (f32) ((x * 4) + y + 1);
    if (SHandle_isAlive(M2C_FIELD(slot, s32 *, 0x1C08)) & 0xFF) {
        CTask_kill(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C08)));
    }
    base = group * 8;
    if (M2C_FIELD((((base + first) * 4) + self), s32 *, 0x1BC8) != 0) {
        name = (buffer + 0x40);
        s32 stride = group * 0x508;
        M2C_FIELD(self + stride, f32 *, 0x9CC) = (f32) (D_00696878[first] + 30.0f);
        sprintf(buffer, D_00703FB0, D_00696690[group][first].code);
        Octaword_fromText(name, D_00703FC0);
        M2C_FIELD(slot, s32 *, 0x1C08) = text_create(&D_00703FD0, buffer, name);
#ifdef VERSION_SCPS_15096
        current = M2C_FIELD(slot, s32 *, 0x1C08);
        f32 lowWord = 0.73f;
        /* matching device: pack the two scale factors before reusing t7 for 1.0f. */
        register f32 highWord asm("t7") = 0.82f;
        lo = m2c_ee_ppacw_bits(highWord, lowWord);
#endif
    } else {
        s32 stride = group * 0x508;
        M2C_FIELD(self + stride, f32 *, 0x9CC) = 30.0f;
        M2C_FIELD(slot, s32 *, 0x1C08) = text_createUtf8(&D_00703FE0, &D_00703FF0);
#ifdef VERSION_SCPS_15096
        current = M2C_FIELD(slot, s32 *, 0x1C08);
        lo = m2c_ee_ppacw_bits(0.5f, 0.5f);
#endif
    }
    slot = self + offset;
#ifdef VERSION_SCPS_15096
    /* matching device: pack the upper lanes in s0 with the same input register as the second slot. */
    register f32 one asm("t7") = 1.0f;
    __asm__("ppacw %0,%1,%2" : "=r"(hi) : "r"(one), "r"(one));
    v = m2c_ee_ppacw(hi, lo);
    second = -1;
    TextLabel_setScale(SHandle_h2p(current), v);
#else
    unit = 1.0f;
    s32 lowWord = 0x3F3AE148;
    s32 highWord = 0x3F51EB85;
    /* matching device: keep the lower packed pair in t7 on the first path. */
    register s128 lower asm("t7");
    __asm__("ppacw %0,%1,%2" : "=r"(lower) : "r"(highWord), "r"(lowWord));
    lo = lower;
    /* matching device: reuse the float bits from the saved register. */
    __asm__("ppacw %0,%1,%2" : "=r"(hi) : "r"(unit), "r"(unit));
    v = m2c_ee_ppacw(hi, lo);
    second = -1;
    TextLabel_setScale(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C08)), v);
#endif
    TextLabel_setStays(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C08)), 1);
    TextLabel_setInstant(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C08)), 1);
    TextLabel_setFadesIn(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C08)), 0);
    if (*M2C_FIELD(self, s32 **, 0x1C30) == 2) {
        coords2 = CursorGrid_getPlace(self + 0x1BAC);
        M2C_FIELD(buffer, Pair *, 0x10) = *(Pair *)coords2;
        x2 = M2C_FIELD(buffer, Pair *, 0x10).x;
        y2 = M2C_FIELD(buffer, Pair *, 0x10).y;
        second = (x2 * 4) + y2;
        position = (f32) second;
        second = x2 + (y2 * 2);
        M2C_FIELD(self, f32 *, 0x4D4) = (f32) (position + 1.0f);
        if (SHandle_isAlive(M2C_FIELD(slot, s32 *, 0x1C10)) & 0xFF) {
            CTask_kill(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C10)));
        }
        cell = base + second;
        /* matching device: recompute the second handle address after the store. */
        __asm__("" : "+r"(offset));
        if (M2C_FIELD(((cell * 4) + self), s32 *, 0x1BC8) != 0) {
            name = (buffer + 0x20);
            s32 stride = group * 0x508;
            M2C_FIELD(self + stride, f32 *, 0x9E0) = (f32) (D_00696878[second] + 30.0f);
            sprintf(buffer, D_00703FB0, D_00696690[group][second].code);
            Octaword_fromText(name, D_00703FC0);
            M2C_FIELD(slot, s32 *, 0x1C10) = text_create(&D_00703FD0, buffer, name);
        } else {
            s32 stride = group * 0x508;
            M2C_FIELD(self + stride, f32 *, 0x9E0) = 30.0f;
            M2C_FIELD(slot, s32 *, 0x1C10) = text_createUtf8(&D_00703FE0, &D_00703FF0);
        }
        slot = self + offset;
        s32 lowWord = 0x3F3AE148;
        /* matching device: use t7 for the second input before packing the upper pair. */
        register s32 highWord asm("t7") = 0x3F51EB85;
        lo = m2c_ee_ppacw_bits(highWord, lowWord);
        /* matching device: reuse t7 for both 1.0f lanes. */
        register s32 one asm("t7") = 0x3F800000;
        __asm__("ppacw %0,%1,%2" : "=r"(hi) : "r"(one), "r"(one));
        v = m2c_ee_ppacw(hi, lo);
        TextLabel_setScale(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C10)), v);
        TextLabel_setStays(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C10)), 1);
        TextLabel_setInstant(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C10)), 1);
        TextLabel_setFadesIn(SHandle_h2p(M2C_FIELD(slot, s32 *, 0x1C10)), 0);
    }
    i = 0;
    selectedOffset = 4;
    otherOffset = 4;
    do {
        if (i != first && i != second) {
            dst = self + (group * 0x508) + otherOffset;
            value = 2.0f * (f32) M2C_FIELD((((group * 8 + i) * 4) + self), s32 *, 0x1BC8);
        } else {
            dst = self + (group * 0x508) + selectedOffset;
            value = (2.0f * (f32) M2C_FIELD((((group * 8 + i) * 4) + self), s32 *, 0x1BC8)) + 1.0f;
        }
        i += 1;
        M2C_FIELD(dst, f32 *, 0x13D8) = value;
        selectedOffset += 4;
        otherOffset += 4;
    } while (i < 8);
}
