#include "common.h"

struct Name {
    u128 a, b;
    Name() { b = a = 0; }
};

/* Field layout inferred from the two six-name clears and the three text copies. */
struct Config {
    Name base[3];
    f32 x, y, z;
    Name list[12];
    f32 angle;
    Name text[3];
    f32 limit;
    Name last;
    bool flag;
};

extern "C" {
extern char D_006E3360[], D_006E3378[], D_006E3390[], D_006E33A0[];
void Octaword_fromText(Name *, const char *);

/* Start values for the settings of a cannon: accuracy 20, range 500, scale 0.5, the effects and the model of the ball. */
void CannonEntitySettings_construct(Config *p)
{
    p->base[0] = Name();
    p->base[1] = Name();
    p->base[2] = Name();
    p->z = 0.5f;
    p->x = 20.0f;
    p->y = 500.0f;
    p->angle = 0.7853982f;

    p->list[5] = Name();
    p->list[4] = Name();
    p->list[3] = Name();
    p->list[2] = Name();
    p->list[1] = Name();
    p->list[0] = Name();
    Name temp;
    p->list[11] = temp;
    p->list[10] = temp;
    p->list[9] = temp;
    p->list[8] = temp;
    p->list[7] = temp;
    p->list[6] = temp;

    Octaword_fromText(&temp, D_006E3360);
    p->text[0] = temp;
    Octaword_fromText(&temp, D_006E3378);
    p->text[1] = temp;
    Octaword_fromText(&temp, D_006E3390);
    p->text[2] = temp;
    p->limit = -10000.0f;
    Octaword_fromText(&temp, D_006E33A0);
    p->last = temp;
    p->flag = false;
}
}
