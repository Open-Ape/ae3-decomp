/* Biorhythm result lookup. Names are inferred from the three wave helpers and the date records they read. */
#include "common.h"

typedef struct Biorhythm Biorhythm;

/* One row of the result table: a wave level and the value it stands for. */
typedef struct {
    f32 level;
    f32 value;
} BiorhythmRow;

enum { ENDPOINT_ROWS = 4, LAST_ROW = 11 };

f32 func_001F6FCC(Biorhythm *self, s32 person, f32 day);
f32 func_001F7094(Biorhythm *self, s32 person, f32 day);
f32 func_001F715C(Biorhythm *self, s32 person, f32 day);
s32 func_001F7224(Biorhythm *self, f32 value, f32 center, f32 halfRange);

/* The first four rows are compared with the change over the day, the others with the level at noon. */
f32 func_001F72A0(Biorhythm *self, BiorhythmRow *rows, s32 person, s32 wave) {
    f32 result = 0.0f;
    f32 start = 0.0f;
    f32 end = 0.0f;
    f32 noon = 0.0f;
    f32 half;
    s32 i;

    switch (wave) {
    case 0:
        start = func_001F6FCC(self, person, 0.0f);
        noon = func_001F6FCC(self, person, 0.5f);
        end = func_001F6FCC(self, person, 1.0f);
        break;
    case 1:
        start = func_001F7094(self, person, 0.0f);
        noon = func_001F7094(self, person, 0.5f);
        end = func_001F7094(self, person, 1.0f);
        break;
    case 2:
        start = func_001F715C(self, person, 0.0f);
        noon = func_001F715C(self, person, 0.5f);
        end = func_001F715C(self, person, 1.0f);
        break;
    }

    half = (end - start) * 0.5f;
    for (i = 0; i < ENDPOINT_ROWS; i++) {
        if (func_001F7224(self, rows[i].level, start + half, half)) {
            break;
        }
    }
    if (i != ENDPOINT_ROWS) {
        result = rows[i].value;
    } else {
        for (; i < LAST_ROW; i++) {
            half = (rows[i + 1].level - rows[i].level) * 0.5f;
            if (func_001F7224(self, noon, rows[i].level + half, half)) {
                result = rows[i].value;
                break;
            }
        }
    }
    return result;
}
