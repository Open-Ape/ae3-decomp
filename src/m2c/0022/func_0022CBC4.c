#include "common.h"

typedef struct {
    const char *name;
    const char *primary;
    const char *alternate;
    s32 unknown[2];
} Entry;

void *func_0022C92C(void *, const char *);
_Bool func_002374E8(const char *);
s32 func_0023758C(void);
void *func_002716BC(void);
s32 func_003713F8(void *, const s128 *);
s32 strcmp(const char *, const char *);
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
static inline _Bool useAlternate(void) { return D_006354CC == 1; }
#else
extern u8 D_00647930;
#endif
extern s32 D_00649910;
extern const char D_006E6D10[], D_006E6D18[], D_006E6D20[], D_006E6D28[], D_006E6D30[];
extern Entry D_006E7030[], D_006E7140[];

const char *func_0022CBC4(const char *key, u8 useSecond)
{
    Entry *entry;
    const char *value;
    s128 name[2];

    entry = useSecond ? D_006E7140 : D_006E7030;
    while (entry->name != NULL) {
        if (strcmp(key, entry->name) == 0) {
            if (!D_00649910) {
                value = entry->primary;
            } else {
                value = entry->alternate;
            }
            func_0022C92C(name, value);
            if (!(func_003713F8(func_002716BC(), name) & 0xFF)) {
                if (strcmp(value, D_006E6D10) == 0) {
#ifdef VERSION_SCPS_15096
                    if (useAlternate()) {
#else
                    if (D_00647930) {
#endif
                        if (func_002374E8(D_006E6D28) || func_002374E8(D_006E6D30)) {
                            goto next;
                        }
                    } else if (!func_002374E8(D_006E6D20)) {
                        goto next;
                    }
                }
                if (strcmp(value, D_006E6D18) == 0 && !func_0023758C()) {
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
