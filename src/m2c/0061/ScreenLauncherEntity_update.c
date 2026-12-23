/* The receiver at +0xFC and trigger flag at +0xF8 are inferred from the two virtual calls. */
#include "common.h"
#include "m2c_macros.h"

void func_00207F90(s32);
int func_0020B468(char *);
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
        void **obj = (void **)func_0020B468(handle);
        void *trigger = M2C_FIELD(*obj, void *(**)(void **, s128), 8)(obj, D_0071DE10);
        if (M2C_FIELD(trigger, u8 *, 4)) {
            if (M2C_FIELD(self, u8 *, 0xF8)) {
                return;
            }
            void **mgr = (void **)getPlayer();
            void **iface = M2C_FIELD(*mgr, void **(**)(void **, s128), 8)(mgr, D_0071DAB0);
            M2C_FIELD(*iface, void (**)(void **, s32, s32), 8)(iface, 1, 0);
            func_00207F90((s32)(self + 0x60));
            self[0xF8] = 1;
        } else {
            self[0xF8] = 0;
        }
    }
}
