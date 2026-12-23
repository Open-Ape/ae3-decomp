#include "quadword_pair.h"
#include "m2c_ee_packed.h"
#include "screen_layout.h"

/* Layout inferred from the two consecutive handles in each visible row. */
typedef struct {
    s32 id, value;
} Entry;

typedef struct {
    Entry *entries;
    s32 count;
} List;

typedef struct {
    s32 first, second;
} Row;

typedef struct {
    u8 pad00[0x70];
    List *list;
    u8 pad74[0xD4];
    s32 start;
    Row rows[7];
    u8 pad184[0x19];
    u8 show;
} Panel;

void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
f32 func_001E74AC(void *, f32);
void func_001E7708(void *, s128);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
QuadwordPair Octaword_fromText(const char *);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
void func_00534930(void *);
s32 sprintf(char *, const char *, ...);

extern u8 D_00649910[];
extern char D_006F27B8[], D_006F2A00[], D_006F2B70[], D_006F2B80[];
extern char D_006F2B90[], D_006F2B98[];

/* The later versions have narrower letters and another place for the first column. */
#ifdef VERSION_SCPS_15096
#define LETTER_WIDTH 0.6f
#define LETTER_HEIGHT 0.73f
#define FIRST_COLUMN 206.0f
#else
#define LETTER_WIDTH 0.35f
#define LETTER_HEIGHT 1.0f
#define FIRST_COLUMN 196.0f
#endif

void func_005349B0(Panel *self)
{
    char text[32];
    QuadwordPair key, alt;
    s32 i, row;
    if (self->list) {
        func_00534930(self);
        for (i = self->start, row = 0; i < self->list->count && row < 7; i++, row++) {
            s32 id = self->list->entries[i].id;
            Row *line = &self->rows[row];
            if (self->show || D_00649910[id + 0xCC]) {
                sprintf(text, D_006F2A00, id);
                alt = Octaword_fromText(D_006F2B70);
                line->first = func_001E8BE8(D_006F27B8, text, alt);
            } else {
                key = Octaword_fromText(D_006F2B70);
                line->first = func_001E8BE8(D_006F2B90, D_006F2B98, key);
            }
            if (func_0037052C(line->first) & 0xFF) {
                func_001E7708((void *)func_003704E8(line->first),
                              m2c_ee_vec4_bits(LETTER_WIDTH, LETTER_HEIGHT, 1.0f, 1.0f));
                func_001E744C((void *)func_003704E8(line->first), 1);
                func_001E7490((void *)func_003704E8(line->first), 0);
                func_001E7484((void *)func_003704E8(line->first), 1);
                PLACE_LABEL(func_003704E8(line->first),
                            m2c_ee_vec4_bits(FIRST_COLUMN, row * 27.0f + 120.0f, 1.0f, 1.0f));
                func_001E74AC((void *)func_003704E8(line->first), 0.0f);
            }
            sprintf(text, D_006F2B80, id);
            key = Octaword_fromText(D_006F2B70);
            line->second = func_001E8BE8(D_006F27B8, text, key);
            if (func_0037052C(line->second) & 0xFF) {
                func_001E7708((void *)func_003704E8(line->second),
                              m2c_ee_vec4_bits(LETTER_WIDTH, LETTER_HEIGHT, 1.0f, 1.0f));
                func_001E744C((void *)func_003704E8(line->second), 1);
                func_001E7490((void *)func_003704E8(line->second), 0);
                func_001E7484((void *)func_003704E8(line->second), 1);
                PLACE_LABEL(func_003704E8(line->second),
                            m2c_ee_vec4_bits(56.0f, row * 27.0f + 120.0f, 1.0f, 1.0f));
                func_001E74AC((void *)func_003704E8(line->second), 0.0f);
            }
        }
    }
}
