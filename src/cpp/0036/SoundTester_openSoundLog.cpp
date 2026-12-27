#include "common.h"

struct Name {
    u128 a, b;
};

struct Settings {
    s32 count;
    Name name;
    s32 x, y, w, h, size, mode;
    u8 enabled;
    void *data;
    Settings() : count(100), x(30), y(20), w(200), h(350), size(16), enabled(false), data(0) {}
};

extern "C" void Octaword_fromText(Name *, const char *);
extern "C" char D_00715398[], D_00697F94[];
extern "C" s32 D_00697F90;
extern "C" s32 scrollConsoles_add(Settings *);

/* Opens the debug console in which the sound system notes every started and stopped sound effect. */
extern "C" void SoundTester_openSoundLog(void)
{
    Settings settings;
    Name tmp;
    tmp.a = 0;
    tmp.b = 0;
    settings.name.a = 0;
    settings.name.b = 0;
    Octaword_fromText(&tmp, D_00715398);
    settings.name = tmp;
    settings.data = D_00697F94;
    D_00697F90 = scrollConsoles_add(&settings);
}
