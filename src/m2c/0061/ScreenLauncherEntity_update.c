/* The receiver at +0xFC and trigger flag at +0xF8 are inferred from the two virtual calls. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void stageCommand_beginModelEvent(s32);
int EntityHandle_get(char *);
s32 EntityHandle_isValid(void *);
int getPlayer(void);
extern s128 D_0071DAB0, D_0071DE10;

typedef struct Target Target;
struct Target {
    struct {
        void (*set)(Target *, u8);
    } *vt;
};

void ScreenLauncherEntity_update(char *self) {
    char *handle = self + 0xF0;
    void **p = M2C_FIELD(self, void ***, 0x68);
    Target *target;
    s32 active;
    if (p) {
        M2C_FIELD(*p, void (**)(void **), 0xC)(p);
    }
    target = (Target *)(self + 0xFC);
    /* matching device: keep the receiver address live through the flag test. */
    __asm__("" : "+r"(target));
    active = 0;
    void **next = M2C_FIELD(self, void ***, 0x68);
    if (next) {
        active = M2C_FIELD(next, u8 *, 5);
    }
    target->vt->set(target, (u8)active);
    if (EntityHandle_isValid(handle)) {
        Entity *obj = (Entity *)EntityHandle_get(handle);
        TriggerPart *trigger = obj->vtable->query(obj, D_0071DE10);
        if (trigger->on) {
            if (M2C_FIELD(self, u8 *, 0xF8)) {
                return;
            }
            Entity *mgr = (Entity *)getPlayer();
            PlayerPart *iface = mgr->vtable->query(mgr, D_0071DAB0);
            iface->vtable->hold(iface, 1, 0);
            stageCommand_beginModelEvent((s32)(self + 0x60));
            self[0xF8] = 1;
        } else {
            self[0xF8] = 0;
        }
    }
}
