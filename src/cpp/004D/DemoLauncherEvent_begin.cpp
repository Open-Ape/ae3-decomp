#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

struct Name { s128 lo, hi; };

/* The unset name is zero in both halves. */
struct NoName : Name { NoName() { lo = 0; hi = 0; } };

/* matching device: "same" is an extra input of the low test, so its clear stays in the delay slot;
   the final inversion is kept as its own instruction. */
inline s32 operator!=(const Name &a, const Name &b)
{
    s128 eq = m2c_ee_pceqw(a.lo, b.lo);
    s128 packed;
    s32 same;
    asm("ppach %0,$0,%2" : "=r"(packed), "=r"(same) : "r"(eq));
    u64 inv = ~(u64)packed;
    s32 low;
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(inv), "r"(same));
    same = 0;
    if (low)
        same = sameName(a.hi, b.hi) != 0;
    s32 differs;
    asm("xori %0,%1,1" : "=r"(differs) : "r"(same));
    return differs;
}
extern "C" void Octaword_fromText(Name *, const char *) throw();
extern "C" void luaParam_getName(Name *, const char *, const char *) throw();

/* The string representation and the allocator temporaries follow the release calls. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap; s32 ref; };
struct String;
struct Settings {
    Name group, names[3];
    f32 x, y;
    bool flags[2];
    Settings();
};

extern "C" {
void string_constructWithCString(String *, const char *, const Alloc *) throw();
void string_Rep_M_dispose(Rep *, Alloc *) throw();
void allocator_destruct_Char(Alloc *) throw();
void allocator_destruct_base_Char(String *) throw();
extern char D_0072BFB4;
extern const char D_006DFE70[], D_006DFF00[], D_006DFF10[8], D_006DFF18[], D_006DFF20[], D_006DFF30[8], D_006DFF40[];
extern s128 D_006DFE20, D_006DFEF0;
extern void *D_006A3318, *gadgetButtons_instance;
void EntityKinds_constructFromFour(s32 *, s32, s32, s32, s32);
void entities_killKinds(s32);
void EntityKinds_constructFromEight(s32 *, s32, s32, s32, s32, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
Entity *getPlayer();
Entity *getTrapSingle();
void MessagePipe_send(void *, const Name *);
s32 stage_isSnakeGame();
void StatusEnergy_fadeTo(void *, f32, f32);
void GadgetButtons_fadeTo(void *, f32, f32);
void mgsStatus_setVisible(s32);
void screenFade_showBars(s32);
void music_fadeTo(f32, f32);
void soundFilter_clearLists();
void soundFilter_addDemoSound(const Name *);
void soundFilter_addDemoMute(const Name *);
void *scrollConsoles_find(const char *);
void *SHandle_h2p(void *);
void ScrollConsole_print(void *, const char *, ...);
void DemoCameraSettings_construct(Settings *) throw();
void DemoCameraPlayer_start(void *, const Settings *);
void chipItems_setTimeRuns(s32);
}
inline Settings::Settings() { DemoCameraSettings_construct(this); }

struct String {
    char *p;
    template <u32 N> String(const char (&s)[N], const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose(rep(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    Rep *rep() const { return (Rep *)p - 1; }
    const char *c_str() const
    {
        const char &zero = D_0072BFB4;
        p[rep()->len] = zero;
        return p;
    }
} __attribute__((aligned(16)));
String operator+(const String &, const String &) throw() __asm__("string_concat");
String toString(s32) throw() __asm__("numberToReversedText");

/* Partial layout: the title name, the direct name and the three listed names feed the settings. */
struct Self {
    u8 pad0[4];
    u8 started;
    u8 pad5[0xB];
    Name group;
    u8 pad30[0x20];
    Name direct;
    u8 pad70[0x20];
    Name names[3];
    u8 padF0[0x210];
    f32 y, x;
    u8 pad308[0x28];
    u8 slow;
    u8 pad331[0xF];
    u8 player[1];
};

/* Starts a demo: stops most objects and the item clock, holds the player, lowers the music if wanted and starts the
 * camera motions. */
extern "C" void DemoLauncherEvent_begin(Self *self)
{
    s32 first, second;

    self->started = 1;
    EntityKinds_constructFromFour(&first, 7, 0, 0, 0);
    entities_killKinds(first);
    EntityKinds_constructFromEight(&second, 1, 2, 5, 6, 8, 0, 0, 0);
    entities_setRunningKinds(second);
    ((PlayerPart *)getPlayer()->query(D_006DFE20))->hold(true, 0);
    {
        PlayerPart *pipe = (PlayerPart *)getTrapSingle()->query(D_006DFEF0);
        Name event;
        Octaword_fromText(&event, D_006DFF00);
        MessagePipe_send(pipe, &event);
    }
    if (!stage_isSnakeGame()) {
        StatusEnergy_fadeTo(D_006A3318, 0.0f, 0.083f);
        GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 0.083f);
    } else {
        mgsStatus_setVisible(0);
    }
    screenFade_showBars(0);
    music_fadeTo(self->slow ? 0.4f : 1.0f, 0.33f);
    soundFilter_clearLists();
    s32 i;
    for (i = 0; i < 10; ++i) {
        Name name;
        luaParam_getName(&name, (String(D_006DFF10) + toString(i)).c_str(), D_006DFE70);
        if (name != NoName()) {
            soundFilter_addDemoSound(&name);
            ScrollConsole_print(SHandle_h2p(scrollConsoles_find(D_006DFF18)), D_006DFF20, &name);
        }
    }
    for (i = 0; i < 10; ++i) {
        Name name;
        luaParam_getName(&name, (String(D_006DFF30) + toString(i)).c_str(), D_006DFE70);
        if (name != NoName()) {
            soundFilter_addDemoMute(&name);
            ScrollConsole_print(SHandle_h2p(scrollConsoles_find(D_006DFF18)), D_006DFF40, &name);
        }
    }

    Settings settings;
    s128 groupLo = self->group.lo;
    s128 groupHi = self->group.hi;
    s128 directLo = self->direct.lo;
    bool empty = false;
    settings.group.lo = groupLo;
    u64 packed = equalWords(directLo, 0);
    u64 inv;
    s32 low;
    /* matching device: the memory input keeps the upper group store in the delay slot. */
    asm("nor %0,$0,%1" : "=r"(inv) : "r"(packed));
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(inv), "m"(settings.group.hi));
    settings.group.hi = groupHi;
    if (low)
        empty = emptyName(self->direct.hi);
    s32 hasDirect = !empty;
    if (hasDirect) {
        settings.names[0] = self->direct;
    } else {
        settings.names[0] = self->names[0];
        settings.names[1] = self->names[1];
        settings.names[2] = self->names[2];
    }
    settings.flags[0] = 0;
    settings.y = self->y;
    settings.x = self->x;
    DemoCameraPlayer_start(self->player, &settings);
    chipItems_setTimeRuns(0);
}
