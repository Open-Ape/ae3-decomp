/* matching device: folder disables expensive optimizations to preserve the digit calculation order. */
#include "common.h"

typedef struct { s128 first, second; } Name;

s32 func_0022E2E4(void);
s32 func_00362178(const Name *);
void func_0038D9CC(void **, s32);
void func_0038EFC8(s32, f32);
void func_0038F560(void **, f32);
void func_0038F5D4(void **, s32, f32);
void func_0038F6A8(void **, s32, f32, f32, f32, f32);

extern Name D_006F7410;
extern Name D_006F7430;
extern Name D_006F7450;
extern Name D_006F7470;
#ifdef VERSION_SCES_53642
extern u8 D_006354D0;
extern Name D_006F7490;
extern Name D_PAL_006F7860;
extern Name D_PAL_006F7880;
extern Name D_PAL_006F78A0;
#endif

typedef struct {
    u8 active;
    u8 pad[3];
    void **panel, **digits;
    f32 panelEnd, digitsEnd;
    f32 panelTime, digitsTime;
#ifdef VERSION_SCES_53642
    f32 cueTime;
#endif
    s32 slots[5];
} Timer;

void func_002B392C(Timer *timer)
{
    Name name;
    f32 panelTime;
    f32 digitsTime;
    f32 panelEnd;
    f32 digitsEnd;
    s32 seconds;
    s32 minutes;
    s32 ticks;

    if (timer->active != 0) {
        func_0038D9CC(timer->panel, 8);
        func_0038EFC8((s32)timer->panel, timer->panelTime);
        func_0038F560(timer->panel, (f32) (s32) timer->panelTime);
        func_0038F6A8(timer->panel, 0, 1.0f, 1.0f, 0, 0);
        panelEnd = timer->panelEnd;
        panelTime = timer->panelTime;
#ifdef VERSION_SCES_53642
        if (panelEnd <= panelTime) {
            timer->panelTime = panelEnd;
        } else if (D_006354D0) {
            timer->panelTime = panelTime + 0.599999964f;
            timer->cueTime += 0.5f;
        } else {
            timer->panelTime = panelTime + 0.5f;
        }
        ticks = func_0022E2E4();
        if (ticks == 0) {
            if (D_006354D0) {
                if (timer->cueTime == 1.0f) {
                    name = D_006F7410;
                    func_00362178(&name);
                }
                if (timer->cueTime == 26.0f) {
                    name = D_006F7430;
                    func_00362178(&name);
                }
                if (timer->cueTime == 51.0f) {
                    name = D_006F7450;
                    func_00362178(&name);
                }
                if (timer->cueTime == 75.0f) {
                    name = D_006F7470;
                    func_00362178(&name);
                }
            } else {
                if (timer->panelTime == 1.0f) {
                    name = D_006F7490;
                    func_00362178(&name);
                }
                if (timer->panelTime == 31.0f) {
                    name = D_PAL_006F7860;
                    func_00362178(&name);
                }
                if (timer->panelTime == 61.0f) {
                    name = D_PAL_006F7880;
                    func_00362178(&name);
                }
                if (timer->panelTime == 89.0f) {
                    name = D_PAL_006F78A0;
                    func_00362178(&name);
                }
            }
        }
#else
        if (!(panelEnd <= panelTime)) {
            panelEnd = panelTime + 0.5f;
        }
        timer->panelTime = panelEnd;
        ticks = func_0022E2E4();
        if (ticks == 0) {
            if (timer->panelTime == 1.0f) {
                name = D_006F7410;
                func_00362178(&name);
            }
            if (timer->panelTime == 31.0f) {
                name = D_006F7430;
                func_00362178(&name);
            }
            if (timer->panelTime == 61.0f) {
                name = D_006F7450;
                func_00362178(&name);
            }
            if (timer->panelTime == 89.0f) {
                name = D_006F7470;
                func_00362178(&name);
            }
        }
#endif
        func_0038D9CC(timer->digits, 8);
        func_0038EFC8((s32)timer->digits, timer->digitsTime);
        digitsEnd = timer->digitsEnd;
        digitsTime = timer->digitsTime;
        if (!(digitsEnd <= digitsTime)) {
            digitsEnd = digitsTime + 1.0f;
        }
        timer->digitsTime = digitsEnd;
        func_0038F5D4(timer->digits, timer->slots[0], (f32) ((s32) (ticks % 100) / 10));
        seconds = (s32) (ticks / 100) % 60;
        func_0038F5D4(timer->digits, timer->slots[1], (f32) (seconds % 10));
        func_0038F5D4(timer->digits, timer->slots[2], (f32) (seconds / 10));
        minutes = (s32) (ticks / 6000) % 60;
        func_0038F5D4(timer->digits, timer->slots[3], (f32) (minutes % 10));
        func_0038F5D4(timer->digits, timer->slots[4], (f32) (minutes / 10));
    }
}
