/* Biorhythm result lookup. Names are inferred from the three wave helpers and the date records they read. */
#include "common.h"

typedef struct Biorhythm Biorhythm;

/* One row of the result table: a wave level and the value it stands for. */
typedef struct {
    f32 level;
    f32 value;
} BiorhythmRow;

enum { ENDPOINT_ROWS = 4, LAST_ROW = 11 };

f32 FortuneReading_getPhysicalPhase(Biorhythm *self, s32 person, f32 day);
f32 FortuneReading_getEmotionalPhase(Biorhythm *self, s32 person, f32 day);
f32 FortuneReading_getIntellectualPhase(Biorhythm *self, s32 person, f32 day);
s32 FortuneReading_isAngleNear(Biorhythm *self, f32 value, f32 center, f32 halfRange);

/* The first four rows are compared with the change over the day, the others with the level at noon. */
f32 FortuneReading_rateBiorhythm(Biorhythm *self, BiorhythmRow *rows, s32 person, s32 wave) {
    f32 result = 0.0f;
    f32 start = 0.0f;
    f32 end = 0.0f;
    f32 noon = 0.0f;
    f32 half;
    s32 i;

    switch (wave) {
    case 0:
        start = FortuneReading_getPhysicalPhase(self, person, 0.0f);
        noon = FortuneReading_getPhysicalPhase(self, person, 0.5f);
        end = FortuneReading_getPhysicalPhase(self, person, 1.0f);
        break;
    case 1:
        start = FortuneReading_getEmotionalPhase(self, person, 0.0f);
        noon = FortuneReading_getEmotionalPhase(self, person, 0.5f);
        end = FortuneReading_getEmotionalPhase(self, person, 1.0f);
        break;
    case 2:
        start = FortuneReading_getIntellectualPhase(self, person, 0.0f);
        noon = FortuneReading_getIntellectualPhase(self, person, 0.5f);
        end = FortuneReading_getIntellectualPhase(self, person, 1.0f);
        break;
    }

    half = (end - start) * 0.5f;
    for (i = 0; i < ENDPOINT_ROWS; i++) {
        if (FortuneReading_isAngleNear(self, rows[i].level, start + half, half)) {
            break;
        }
    }
    if (i != ENDPOINT_ROWS) {
        result = rows[i].value;
    } else {
        for (; i < LAST_ROW; i++) {
            half = (rows[i + 1].level - rows[i].level) * 0.5f;
            if (FortuneReading_isAngleNear(self, noon, rows[i].level + half, half)) {
                result = rows[i].value;
                break;
            }
        }
    }
    return result;
}
