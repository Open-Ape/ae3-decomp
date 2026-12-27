/*
 * VibrationReader::endElement: a part of src/game/game/vibration.cpp that stays a file of its own.
 * matching device: it needs -fno-gcse, so that the list is read again after it was made.
 */
#include "game/game/vibration.h"

inline void *operator new(u32, void *place) throw() { return place; }

/* An iterator of the C++ library: a pointer in a class. */
class Iterator {
    VibrationWave **current;

public:
    explicit Iterator(VibrationWave **const &place) : current(place) {}
};

struct WaveVector;

extern "C" {
extern WaveVector *vibrationWaves;
int strcmp(const char *, const char *);
void vector_insert_VibrationWave(WaveVector *self, Iterator place, void *const &wave);
}

/* VibrationWaves as a vector of the C++ library. */
struct WaveVector {
    void **first, **last, **end;

    WaveVector() : first(0), last(0), end(0) {}

    void push_back(void *const &wave)
    {
        if (last != end) {
            new (last) void *(wave);
            ++last;
        } else {
            vector_insert_VibrationWave(this, Iterator((VibrationWave **)last), wave);
        }
    }
};

/* The end of a wave enters it into the list of all waves. */
void VibrationReader::endElement(const char *element)
{
    if (strcmp(element, "Wave") == 0) {
        /* matching device: the function has room for two numbers that it does not use. */
        s32 unused[2];
        if (vibrationWaves == 0)
            vibrationWaves = new WaveVector;
        /* matching device: over a number, so that a copy of the pointer is handed on. */
        vibrationWaves->push_back((void *)(s32)wave);
        wave = 0;
    } else if (strcmp(element, "ActuatorLite") == 0 || strcmp(element, "ActuatorHeavy") == 0) {
        motor = READ_NOTHING;
    }
}
