#include "common.h"

typedef struct { s128 data[4]; } Matrix;
extern Matrix boss_Goliac2_stageToWorld;

typedef struct {
    int a, unused, b, c;
    s128 x, pad, y;
    Matrix matrix;
    int state;
} Record;

