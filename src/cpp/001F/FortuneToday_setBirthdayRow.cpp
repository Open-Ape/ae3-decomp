#include "m2c_ee_packed.h"
#include "quadword_pair.h"

/* Inferred from the two string tables and the three parallel arrays. */
struct Selection { s32 field0, first, second; };
struct Record { u8 pad[0x40]; s32 id; };
struct Detail { u8 pad[0x88]; s32 value; };
struct Panel {
    u8 pad[0x12BC];
    void *owner;
    u8 pad12C0[0x5C];
    s32 label[31], icon[31];
    Detail *details[31];
};

extern "C" {
#ifdef VERSION_SCPS_15096
u32 sceScfGetDateNotation(void);
#else
extern u8 language_isEuropean;
#endif
/* The numbers of the months and of the days, and the slash between them. The Japanese version has them in full-width
   characters, as it has the three question marks of D_006DDCA8. */
extern const char *D_00647540[], *D_00647570[];
extern char D_006DDC80[], D_006DDC88[], D_006DDC98[], D_006DDCA8[];
extern char D_006DDCB0[], D_006DDCC0[], D_006DDCC8[];
extern u8 playerStatus[];
extern void *D_0064968C;
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
s32 sprintf(char *, const char *, ...);
s32 SHandle_isAlive(s32);
s32 SHandle_h2p(s32);
void CTask_kill(void *);
s32 text_createUtf8(const char *, s32);
s32 text_create(const char *, const char *, QuadwordPair);
void TextLabel_setStays(void *, s32);
void TextLabel_setInstant(void *, s32);
void TextLabel_setFadesIn(void *, s32);
void TextLabel_setLook(void *, s32);
void TextLabel_setSettleFrame(void *, s32);
void TextLabel_setScale(void *, m2c_ee_v4si);
Record *MonkeyDB_findByBirthday(void *, s32, s32, s32 *);
void Octaword_fromText(QuadwordPair *, const char *);
s32 FortuneReading_getStarSign(void *, Selection *);
}

/* Fills one row with a date, the name of a monkey born on it (??? if not caught yet) and the star sign; used by
 * calendar and result. */
extern "C" void FortuneToday_setBirthdayRow(Panel *self, u32 index, Selection *choice)
{
    char label[32], key[64];
    QuadwordPair desc;
    s32 cursor;

#ifdef VERSION_SCPS_15096
    if (sceScfGetDateNotation() < 2) {
        strcpy(label, D_00647540[choice->first - 1]);
        strcat(label, D_006DDC80);
        strcat(label, D_00647570[choice->second - 1]);
    } else {
        strcpy(label, D_00647570[choice->second - 1]);
        strcat(label, D_006DDC80);
        strcat(label, D_00647540[choice->first - 1]);
    }
#else
    if (language_isEuropean) {
        strcpy(label, D_00647570[choice->second - 1]);
        strcat(label, D_006DDC80);
        strcat(label, D_00647540[choice->first - 1]);
    } else {
        strcpy(label, D_00647540[choice->first - 1]);
        strcat(label, D_006DDC80);
        strcat(label, D_00647570[choice->second - 1]);
    }
#endif

    /* matching device: use a four-byte offset for each parallel array. */
#define ROW ((Panel *)((u8 *)self + (index << 2)))
    if ((u8)SHandle_isAlive(ROW->label[0]))
        CTask_kill((void *)SHandle_h2p(ROW->label[0]));
    ROW->label[0] = text_createUtf8(D_006DDC88, (s32)label);
    TextLabel_setScale((void *)SHandle_h2p(ROW->label[0]), (m2c_ee_v4si)m2c_ee_vec4_bits(0.6f, 0.7f, 1, 1));
    TextLabel_setStays((void *)SHandle_h2p(ROW->label[0]), 1);
    TextLabel_setFadesIn((void *)SHandle_h2p(ROW->label[0]), 0);
    TextLabel_setSettleFrame((void *)SHandle_h2p(ROW->label[0]), 0);
    if ((u8)SHandle_isAlive(ROW->icon[0]))
        CTask_kill((void *)SHandle_h2p(ROW->icon[0]));

    cursor = 0;
    Record *best = 0;
    for (;;) {
        Record *entry = MonkeyDB_findByBirthday(D_0064968C, choice->first, choice->second, &cursor);
        if (!entry)
            break;
        if (!best || playerStatus[entry->id + 0xCC])
            best = entry;
    }
    if (!best) {
        ROW->icon[0] = text_createUtf8(D_006DDC88, (s32)D_006DDC98);
        TextLabel_setLook((void *)SHandle_h2p(ROW->icon[0]), 101);
    } else if (!playerStatus[best->id + 0xCC]) {
        ROW->icon[0] = text_createUtf8(D_006DDC88, (s32)D_006DDCA8);
    } else {
        sprintf(key, D_006DDCB0, best->id);
        Octaword_fromText(&desc, D_006DDCC0);
        ROW->icon[0] = text_create(D_006DDCC8, key, desc);
    }
#ifdef VERSION_SCPS_15096
    TextLabel_setScale((void *)SHandle_h2p(ROW->icon[0]), (m2c_ee_v4si)m2c_ee_vec4_bits(0.7f, 0.7f, 1, 1));
#else
    TextLabel_setScale((void *)SHandle_h2p(ROW->icon[0]), (m2c_ee_v4si)m2c_ee_vec4_bits(0.6f, 0.7f, 1, 1));
#endif
    TextLabel_setStays((void *)SHandle_h2p(ROW->icon[0]), 1);
    TextLabel_setFadesIn((void *)SHandle_h2p(ROW->icon[0]), 0);
    TextLabel_setInstant((void *)SHandle_h2p(ROW->icon[0]), 1);
    TextLabel_setSettleFrame((void *)SHandle_h2p(ROW->icon[0]), 0);
    ROW->details[0]->value = FortuneReading_getStarSign(self->owner, choice);
#undef ROW
}
