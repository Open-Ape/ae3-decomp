#include "common.h"
#include "demo_disc.h"

typedef struct {
    const char *name;
    const char *primary;
    const char *alternate;
    s32 unknown[2];
} Entry;

void *strDemo_getSeenKey(void *, const char *);
_Bool gameProgress_isAt(const char *);
s32 gameProgress_hasCaughtAllMonkeys(void);
void *getGameValues(void);
s32 Variables_getNumber(void *, const s128 *);
s32 strcmp(const char *, const char *);
extern s32 playerStatus;
extern const char D_006E6D10[], D_006E6D18[], D_006E6D20[], D_006E6D28[], D_006E6D30[];
extern Entry D_006E7030[], D_006E7140[];

/* Name of the real-time demo that belongs to a stage and was not seen yet, before or after the stage; 0 if there is
 * none. */
const char *strDemo_findUnseen(const char *key, u8 useSecond)
{
    Entry *entry;
    const char *value;
    s128 name[2];

    entry = useSecond ? D_006E7140 : D_006E7030;
    while (entry->name != NULL) {
        if (strcmp(key, entry->name) == 0) {
            if (!playerStatus) {
                value = entry->primary;
            } else {
                value = entry->alternate;
            }
            strDemo_getSeenKey(name, value);
            if (!(Variables_getNumber(getGameValues(), name) & 0xFF)) {
                if (strcmp(value, D_006E6D10) == 0) {
                    if (isDemo()) {
                        if (gameProgress_isAt(D_006E6D28) || gameProgress_isAt(D_006E6D30)) {
                            goto next;
                        }
                    } else if (!gameProgress_isAt(D_006E6D20)) {
                        goto next;
                    }
                }
                if (strcmp(value, D_006E6D18) == 0 && !gameProgress_hasCaughtAllMonkeys()) {
                    goto next;
                }
                return value;
            }
        }
next:
        entry++;
    }
    return NULL;
}
