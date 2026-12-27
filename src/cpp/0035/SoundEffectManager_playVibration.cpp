// Looks up name n under "sehandler" (luaParam_setNamespace / luaParam_getName); if the result is not the zero name, sends it
// with n to ScrollConsole_print and plays it via vibration_play(0, r, 1.0f, v / 127.0f) (likely a pad-vibration/SE event).
#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    bool IsZero() const { return emptyName(a) && emptyName(b); }
};

extern "C" {
extern char D_00713A80[];
extern char D_00713A90[];
extern char D_00713A98[];
extern s32 D_00697F90;
s32 luaParam_setNamespace(const char *s) throw();
Name luaParam_getName(const Name &n, const char *s) throw();
s32 SHandle_h2p(s32) throw();
s32 ScrollConsole_print(s32 o, const char *s, const Name &a, const Name &b) throw();
s32 vibration_play(s32 a, const Name &n, f32 x, f32 y) throw();
}

extern "C" void SoundEffectManager_playVibration(void *self, Name n, s32 v)
{
    luaParam_setNamespace(D_00713A80);
    Name r = luaParam_getName(n, D_00713A90);
    if (r.IsZero()) {
        return;
    }
    ScrollConsole_print(SHandle_h2p(D_00697F90), D_00713A98, n, r);
    vibration_play(0, r, 1.0f, v * 0.007874015718698502f);
}
