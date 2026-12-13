#include "quadword_pair.h"

/* Partial layouts used by the selection update routines. */
typedef struct {
    u8 pad00[0x24];
    s32 value;
    u8 pad28[4];
    s8 increasing;
} Entry;

typedef struct {
    u8 pad00[0x174];
    s32 state;
} Controller;

Entry *func_001524C0(Controller *, s16);
s32 func_0012FF24(s32, s32);
s32 func_00152250(Controller *, s32);
s32 func_00362178(const QuadwordPair *);
s32 func_0038AA78(s32 *, s32);
extern QuadwordPair D_006CBF00;
extern QuadwordPair D_006CBF20;
extern QuadwordPair D_006CBF40;
extern QuadwordPair D_006CBFA0;
extern QuadwordPair D_006CBFC0;
extern QuadwordPair D_006CBFE0;
extern QuadwordPair D_006CC2B0;
extern QuadwordPair D_006CC2D0;
extern QuadwordPair D_006CC2F0;
extern QuadwordPair D_006CC4D0;
extern QuadwordPair D_006CC4F0;
extern QuadwordPair D_006CC510;
extern QuadwordPair D_006CC670;
extern QuadwordPair D_006CC690;
extern QuadwordPair D_006CC6B0;
extern QuadwordPair D_006CC710;
extern QuadwordPair D_006CC730;
extern QuadwordPair D_006CC750;
extern s32 D_00699D38;
extern s32 D_006A5AAC;

void func_00153804(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = func_001524C0(controller, 0);
    if (func_0038AA78(&D_00699D38, 0) == 5) {
        key = D_006CBF00;
        func_00362178(&key);
        controller->state = 3;
    } else if (func_00152250(controller, 1) != 0) {
        if (entry->value != 0) {
            key = D_006CBF20;
            func_00362178(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((func_00152250(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CBF40;
        func_00362178(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

void func_00153FA0(Controller *controller)
{
    QuadwordPair key;
    s32 input;
    s32 value;
    Entry *entry;

    entry = func_001524C0(controller, 1);
    input = func_0038AA78(&D_00699D38, 0);
    if (input == 5) {
        value = entry->value;
        if (value == 0) {
            controller->state = input;
        } else if (value == 1) {
            controller->state = 4;
        }
        key = D_006CBFA0;
        func_00362178(&key);
    } else if (func_00152250(controller, 1) != 0) {
        if (entry->value != 1) {
            key = D_006CBFC0;
            func_00362178(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((func_00152250(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CBFE0;
        func_00362178(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

void func_001559EC(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = func_001524C0(controller, 3);
    if (func_0038AA78(&D_00699D38, 0) == 5) {
        if (func_0012FF24(D_006A5AAC, entry->value) != 0) {
            key = D_006CC2B0;
            func_00362178(&key);
            controller->state = 0xA;
        }
    } else if (func_00152250(controller, 1) != 0) {
        if (entry->value != 0x14) {
            key = D_006CC2D0;
            func_00362178(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((func_00152250(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC2F0;
        func_00362178(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

void func_00157078(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = func_001524C0(controller, 5);
    if (func_0038AA78(&D_00699D38, 0) == 5) {
        key = D_006CC4D0;
        func_00362178(&key);
        controller->state = 0xD;
    } else if (func_00152250(controller, 1) != 0) {
        if (entry->value != 0) {
            key = D_006CC4F0;
            func_00362178(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((func_00152250(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC510;
        func_00362178(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

void func_001580D0(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = func_001524C0(controller, 7);
    if (func_0038AA78(&D_00699D38, 0) == 5) {
        key = D_006CC670;
        func_00362178(&key);
        controller->state = 0xF;
    } else if (func_00152250(controller, 1) != 0) {
        if (entry->value != 0) {
            key = D_006CC690;
            func_00362178(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((func_00152250(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC6B0;
        func_00362178(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

void func_00158864(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = func_001524C0(controller, 8);
    if (func_0038AA78(&D_00699D38, 0) == 5) {
        key = D_006CC710;
        func_00362178(&key);
        controller->state = 0x10;
    } else if (func_00152250(controller, 1) != 0) {
        if (entry->value != 0) {
            key = D_006CC730;
            func_00362178(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((func_00152250(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC750;
        func_00362178(&key);
        entry->increasing = 0;
        entry->value--;
    }
}
