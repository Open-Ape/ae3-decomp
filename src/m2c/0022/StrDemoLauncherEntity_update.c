#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

typedef struct {
    s32 type, id;
    s128 low, high;
} Request;

extern void music_playStream(const char *);
extern void music_stop(void);
extern void stageCommand_beginModelEvent(s32);
extern void **TravelDemoManagerEntity_create(s32, void *);
extern s32 strncmp(const char *, const char *, u32);
extern char D_006E6D48[];
extern s128 D_006E6D70; /* "stationDemoIF" */

void StrDemoLauncherEntity_update(u8 *self)
{
    Request req;

    if (!self[0xD0] && self[0xD8]) {
        char *name = (char *)self + 0xB0;

        self[0xE8] = 0;
        /* matching device: keep the two flag stores in order. */
        __asm__ volatile("" ::: "memory");
        self[0xD8] = 0;
        if (!strncmp(D_006E6D48, name, 2)) {
            void **a, **b;

            req.type = 3;
            req.id = 21;
            req.low = M2C_FIELD(self, s128 *, 0xB0);
            req.high = M2C_FIELD(self, s128 *, 0xC0);
            a = TravelDemoManagerEntity_create((s32)name, &req);
            b = ((Entity *)a)->vtable->query((Entity *)a, D_006E6D70);
            M2C_FIELD(*b, void (**)(void **), 0xC)(b);
        } else {
            music_playStream(NULL);
            music_stop();
            stageCommand_beginModelEvent((s32)(self + 0x60));
        }
    }
}
