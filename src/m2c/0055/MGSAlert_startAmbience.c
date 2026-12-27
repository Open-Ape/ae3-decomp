#include "common.h"
#include "m2c_ee_packed.h"

/* The table uses one lookup string and three optional names per row. */
typedef struct { u128 a, b; } Name;
extern const char *D_00693DA8[][4];
extern const char D_007010E8[], D_00701118[];
int strcmp(const char *, const char *);
Name Octaword_fromText(const char *);
s32 sound_playAt(Name *, s128, int, int, int, int, int, f32);
void sound_play(Name *);

/* Starts the background sounds of the area such as wind; festival and seagulls sound from a fixed place. */
void MGSAlert_startAmbience(void *self, const char *text)
{
    /* matching device: hold the row index in s1 through the lookup. */
    register int i asm("s1");
    int j;
    Name name;
    for (i = 0; i < 10; ++i)
        if (!strcmp(D_00693DA8[i][0], text))
            break;
    /* matching device: initialize the column before releasing the row index. */
    j = 1;
    asm("" : "+r"(i));
    for (; j < 4; ++j) {
        const char **slot = &D_00693DA8[i][j];
        if (!**slot)
            break;
        if (!strcmp(*slot, D_007010E8)) {
            s128 pos = m2c_ee_vec4_bits(70.0f, 66.0f, 70.0f, 1.0f);
            name = Octaword_fromText(*slot);
            sound_playAt(&name, pos, 64, 64, 0, 0, 0, 1.0f);
        } else if (!strcmp(*slot, D_00701118)) {
            /* matching device: spill the second position across the name call. */
            volatile s128 pos = m2c_ee_vec4_bits(510.0f, 200.0f, 200.0f, 1.0f);
            name = Octaword_fromText(*slot);
            sound_playAt(&name, pos, 64, 64, 0, 0, 0, 1.0f);
        } else {
            name = Octaword_fromText(*slot);
            sound_play(&name);
        }
    }
}
