/* matching device: -fno-expensive-optimizations -fno-gcse preserve the token loop. */
#include "common.h"
#include "m2c_macros.h"
void func_001818A8(void *, s32);
int func_00187E30();
void *func_0018AF68();
void * entities_find_0020B130();
void Octaword_fromText(void *, const char *);
M2C_UNK func_00606870();
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
extern M2C_UNK D_006B6830;
extern M2C_UNK D_006B6840;
extern M2C_UNK D_006B6850;
extern s128 D_0071B200;
extern M2C_UNK *D_0071BB68;
extern M2C_UNK *D_0072D560;
extern M2C_UNK *D_0072D570;
extern M2C_UNK *D_0072D578;
extern s8 D_0072D580;
extern s8 D_0072D588;
extern s8 D_0072D590;

void State_enemyspawn_onPreDraw(void *arg0) {
    /* The 32-byte row, eight tokens and name are inferred from the calls below. */
    char sp[0x60] __attribute__((aligned(16)));
    M2C_UNK **choice;
    s128 *key;
    s32 offset;
    s32 row;
    s32 count;
    void **entry;
    void *next;
    void *table;
    void *self;

    self = arg0;
    if (M2C_FIELD(arg0, void **, 0x58) == NULL) {
        if (D_0072D590 == 0) {
            D_0072D560 = &D_006B6850;
            D_0072D590 = 1;
        }
        if (D_0072D588 == 0) {
            D_0072D578 = &D_006B6840;
            D_0072D588 = 1;
        }
        if (D_0072D580 == 0) {
            D_0072D570 = &D_006B6830;
            D_0072D580 = 1;
        }
        row = 1;
        table = func_0018AF68(M2C_FIELD(self, s32 *, 0x14) + 0x10);
        M2C_FIELD(self, void **, 0x58) = table;
        if (table != NULL) {
            count = M2C_FIELD(table, s32 *, 0x54);
            /* matching device: keep the source live through this point. */
            __asm__ volatile("" : : "r"(table) : "memory");
check_row:
            offset = row << 5;
            if (row < count) {
                /* matching device: compute the row offset in the branch delay slot. */
                __asm__ volatile("" : : "r"(offset));
                row += 1;
                strcpy(sp, M2C_FIELD(M2C_FIELD(self, void **, 0x58), char **, 0x5C) + offset);
                if (func_00187E30(sp, (sp + 0x20), 8) >= 2) {
                    if (strcmp((const char *)&D_0071BB68, M2C_FIELD(sp, char **, 0x20)) == 0) {
                        key = (s128 *)(sp + 0x40);
                        Octaword_fromText(key, M2C_FIELD(sp, char **, 0x24));
                        /* matching device: set up the name in a1 before the destination. */
                        register s128 *name asm("a1") = key;
                        func_001818A8(self + 0x5C, (s32)name);
                    }
                }
                next = M2C_FIELD(self, void **, 0x58);
                if (next != NULL) {
                    count = M2C_FIELD(next, s32 *, 0x54);
                    goto check_row;
                }
            }
        }
        func_00606870(self, M2C_FIELD(self, s32 *, 0x14) + 0x100);
        entry = entities_find_0020B130(M2C_FIELD(self, s32 *, 0x14) + 0x1A0);
        if (entry != NULL) {
            M2C_FIELD(self, s32 *, 0xC0) = M2C_FIELD(*entry, s32 (**)(void **, s128), 8)(entry, D_0071B200);
        }
        M2C_FIELD(self, s32 *, 0xC8) = 0;
        if (M2C_FIELD(self, u8 *, 0xD6) != 0) {
            choice = &D_0072D578;
        } else {
            choice = &D_0072D560;
        }
        M2C_FIELD(self, M2C_UNK ***, 0x124) = choice;
        M2C_FIELD(self, M2C_UNK ***, 0x110) = &D_0072D570;
    }
}
