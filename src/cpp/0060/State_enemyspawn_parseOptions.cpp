#include "common.h"

/* The option names identify the fields. The input is expected to fit in the
   local buffer and supply all arguments for each option. */
struct OptionsState {
    u8 pad[0x5C];
    u8 mode[0x70];
    f32 delay, startDelay;
    bool manual;
    u8 padD5;
    bool manager;
    s32 first, second;
    u8 padE0[0x20];
    bool animTurn, release;
};

extern "C" {
char *strcpy(char *, const char *);
int strcmp(const char *, const char *);
int atoi(const char *);
f32 atoff(const char *);
s32 enemy_splitWords(char *, char **, s32);
void EnemyGenerator_boot(void *);
extern const char D_0071BCD0[], D_0071BCD8[], D_0071BCE0[], D_0071BCE8[], D_0071BCF0[],
    D_0071BCF8[], D_0071BD08[];

/* Reads the line of options of an enemy spawner: how it spawns, its delays, and what its animation does at the end. */
void State_enemyspawn_parseOptions(OptionsState *self, const char *options)
{
    char buffer[32];
    char *words[8];
    strcpy(buffer, options);
    s32 count = enemy_splitWords(buffer, words, 8);
    for (s32 i = 0; i < count; ++i) {
        if (strcmp(words[i], D_0071BCD0) == 0) {
            EnemyGenerator_boot(self->mode);
        } else if (strcmp(words[i], D_0071BCD8) == 0) {
            self->manual = true;
        } else if (strcmp(words[i], D_0071BCE0) == 0) {
            self->manager = true;
            self->first = atoi(words[++i]);
            self->second = atoi(words[++i]);
        } else if (strcmp(words[i], D_0071BCE8) == 0) {
            self->delay = atoff(words[++i]);
        } else if (strcmp(words[i], D_0071BCF0) == 0) {
            self->startDelay = atoff(words[++i]);
        } else if (strcmp(words[i], D_0071BCF8) == 0) {
            self->animTurn = true;
        } else if (strcmp(words[i], D_0071BD08) == 0) {
            self->release = true;
        }
    }
}
}
