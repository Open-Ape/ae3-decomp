/* matching device: -fno-expensive-optimizations -fno-gcse preserve the token loop. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
void EnemyGenerator_setProfile(void *, s32);
int enemy_splitWords();
void *enemy_System_findSpawnPlace();
void * entities_find();
void Octaword_fromText(void *, const char *);
M2C_UNK State_enemyspawn_parseOptions();
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
extern M2C_UNK EnemySpawn_AnimTimerAction_vtable;
extern M2C_UNK EnemySpawn_ManagerTriggerAction_vtable;
extern M2C_UNK EnemySpawn_TriggerAction_vtable;
extern s128 D_0071B200; /* "Trigger" */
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
    Entity *entry;
    void *next;
    void *table;
    void *self;

    self = arg0;
    if (M2C_FIELD(arg0, void **, 0x58) == NULL) {
        if (D_0072D590 == 0) {
            D_0072D560 = &EnemySpawn_TriggerAction_vtable;
            D_0072D590 = 1;
        }
        if (D_0072D588 == 0) {
            D_0072D578 = &EnemySpawn_ManagerTriggerAction_vtable;
            D_0072D588 = 1;
        }
        if (D_0072D580 == 0) {
            D_0072D570 = &EnemySpawn_AnimTimerAction_vtable;
            D_0072D580 = 1;
        }
        row = 1;
        table = enemy_System_findSpawnPlace(M2C_FIELD(self, s32 *, 0x14) + 0x10);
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
                if (enemy_splitWords(sp, (sp + 0x20), 8) >= 2) {
                    if (strcmp((const char *)&D_0071BB68, M2C_FIELD(sp, char **, 0x20)) == 0) {
                        key = (s128 *)(sp + 0x40);
                        Octaword_fromText(key, M2C_FIELD(sp, char **, 0x24));
                        /* matching device: set up the name in a1 before the destination. */
                        register s128 *name asm("a1") = key;
                        EnemyGenerator_setProfile(self + 0x5C, (s32)name);
                    }
                }
                next = M2C_FIELD(self, void **, 0x58);
                if (next != NULL) {
                    count = M2C_FIELD(next, s32 *, 0x54);
                    goto check_row;
                }
            }
        }
        State_enemyspawn_parseOptions(self, M2C_FIELD(self, s32 *, 0x14) + 0x100);
        entry = entities_find(M2C_FIELD(self, s32 *, 0x14) + 0x1A0);
        if (entry != NULL) {
            M2C_FIELD(self, s32 *, 0xC0) = entry->vtable->query(entry, D_0071B200);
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
