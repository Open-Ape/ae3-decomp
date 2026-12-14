#include "common.h"

typedef struct { s128 row[4]; } Matrix;
typedef struct { u8 pad[0xFC]; void *skeleton; } Model;
typedef struct { u8 pad[0x1C]; Model *model; } Actor;

extern Matrix *func_0023CDB4(void *);

Matrix *func_002764AC(Actor *self)
{
    return func_0023CDB4(self->model->skeleton);
}
