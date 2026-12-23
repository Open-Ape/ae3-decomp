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
extern u8 D_006354D0;
#endif
/* The numbers of the months and of the days, and the slash between them. The Japanese version has them in full-width
   characters, as it has the three question marks of D_006DDCA8. */
extern const char *D_00647540[], *D_00647570[];
extern char D_006DDC80[], D_006DDC88[], D_006DDC98[], D_006DDCA8[];
extern char D_006DDCB0[], D_006DDCC0[], D_006DDCC8[];
extern u8 D_00649910[];
extern void *D_0064968C;
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
s32 sprintf(char *, const char *, ...);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
s32 func_001E8D68(const char *, s32);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
void func_001E74CC(void *, s32);
void func_001E3F58(void *, s32);
void func_001E7708(void *, m2c_ee_v4si);
Record *func_0025C2FC(void *, s32, s32, s32 *);
void Octaword_fromText(QuadwordPair *, const char *);
s32 func_001F6F88(void *, Selection *);
}

extern "C" void func_001FEE18(Panel *self, u32 index, Selection *choice)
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
    if (D_006354D0) {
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
    if ((u8)func_0037052C(ROW->label[0]))
        func_001F0268((void *)func_003704E8(ROW->label[0]));
    ROW->label[0] = func_001E8D68(D_006DDC88, (s32)label);
    func_001E7708((void *)func_003704E8(ROW->label[0]), (m2c_ee_v4si)m2c_ee_vec4_bits(0.6f, 0.7f, 1, 1));
    func_001E744C((void *)func_003704E8(ROW->label[0]), 1);
    func_001E7490((void *)func_003704E8(ROW->label[0]), 0);
    func_001E3F58((void *)func_003704E8(ROW->label[0]), 0);
    if ((u8)func_0037052C(ROW->icon[0]))
        func_001F0268((void *)func_003704E8(ROW->icon[0]));

    cursor = 0;
    Record *best = 0;
    for (;;) {
        Record *entry = func_0025C2FC(D_0064968C, choice->first, choice->second, &cursor);
        if (!entry)
            break;
        if (!best || D_00649910[entry->id + 0xCC])
            best = entry;
    }
    if (!best) {
        ROW->icon[0] = func_001E8D68(D_006DDC88, (s32)D_006DDC98);
        func_001E74CC((void *)func_003704E8(ROW->icon[0]), 101);
    } else if (!D_00649910[best->id + 0xCC]) {
        ROW->icon[0] = func_001E8D68(D_006DDC88, (s32)D_006DDCA8);
    } else {
        sprintf(key, D_006DDCB0, best->id);
        Octaword_fromText(&desc, D_006DDCC0);
        ROW->icon[0] = func_001E8BE8(D_006DDCC8, key, desc);
    }
#ifdef VERSION_SCPS_15096
    func_001E7708((void *)func_003704E8(ROW->icon[0]), (m2c_ee_v4si)m2c_ee_vec4_bits(0.7f, 0.7f, 1, 1));
#else
    func_001E7708((void *)func_003704E8(ROW->icon[0]), (m2c_ee_v4si)m2c_ee_vec4_bits(0.6f, 0.7f, 1, 1));
#endif
    func_001E744C((void *)func_003704E8(ROW->icon[0]), 1);
    func_001E7490((void *)func_003704E8(ROW->icon[0]), 0);
    func_001E7484((void *)func_003704E8(ROW->icon[0]), 1);
    func_001E3F58((void *)func_003704E8(ROW->icon[0]), 0);
    ROW->details[0]->value = func_001F6F88(self->owner, choice);
#undef ROW
}
