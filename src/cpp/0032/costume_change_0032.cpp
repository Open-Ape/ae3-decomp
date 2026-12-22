/* Changes the costume of the player character. Kind 0 restores the plain look; any other kind starts one of the
   costumes and adds one to the saved costume count. Returns the new costume object. Field names are inferred. */
#include "common.h"

union Name { char text[32]; u128 q[2]; };

struct Look { u8 pad0[0x20]; f32 glow, solid; };
struct Part { u8 pad0[8]; void *light; };
struct Slot { u8 pad0[4]; Part *part; };
struct Body {
    u8 pad0[4];
    Look *look;
    u8 pad8[0x2E4 - 8];
    Slot *slot;
    u8 pad2E8[0x3D0 - 0x2E8];
    u8 sound[0x478 - 0x3D0];
    u8 changing;
};

struct Costume;
struct Stage;
extern "C" {
extern const Name D_00709D10, D_00709D30;   /* "costume_count" */
extern void *D_00697CF4;
void func_0035097C(s32);
void func_0034A9CC(void *);
void func_00348560(void *);
Costume *func_003317B8(Body *);
void func_003482C0(void *, void *, s32, const char *, f32);
void func_00349B2C(void *, const char *);
const Stage *func_0032348C();
void func_002464B0(void *, const Stage *, f32, f32);
void func_00168AD8(f32, f32);
f32 func_00324184();
void *func_00271710();
s32 func_003713F8(void *, Name *);
void func_00371424(void *, Name *, s32);
void func_0034AC38();
Costume *func_003271D8(Body *);
Costume *func_003302F4(Body *);
Costume *func_0032D160(Body *);
Costume *func_00329A78(Body *);
Costume *func_00327C24(Body *);
Costume *func_00323310(Body *);
Costume *func_00328F68(Body *);
void func_00324138(Look *, f32);
}

extern "C" Costume *func_00326194(Body *self, s32 kind, u8 effects, f32 time)
{
    void *sound = self->sound;
    Costume *costume;
    func_0035097C(kind);
    func_0034A9CC(D_00697CF4);
    func_00348560(sound);
    if (kind == 0) {
        costume = func_003317B8(self);
        if (effects) {
            func_003482C0(sound, NULL, 3, "fx_pl_com_dress_flash", 1.0f);
            func_00349B2C(sound, "COM2_PC_Damage_Ice");
            func_00349B2C(sound, "COM3_NSYS_Heashin_Cage_End");
            void *light = self->slot->part->light;
            func_002464B0(light, func_0032348C(), 0.7f, 0.6f);
            func_00168AD8(0.3f, 0.3f);
        }
        time = 0.0f;
    } else {
        if (time == 0.0f)
            time = func_00324184();
        s32 count;
        {
            void *save = func_00271710();
            Name name = D_00709D10;
            count = func_003713F8(save, &name);
        }
        {
            void *save = func_00271710();
            count++;
            Name name = D_00709D30;
            func_00371424(save, &name, count);
        }
        func_0034AC38();
        if (kind == 2)
            costume = func_003271D8(self);
        else if (kind == 3)
            costume = func_003302F4(self);
        else if (kind == 4)
            costume = func_0032D160(self);
        else if (kind == 5)
            costume = func_00329A78(self);
        else if (kind == 6)
            costume = func_00327C24(self);
        else if (kind == 7)
            costume = func_00323310(self);
        else
            costume = func_00328F68(self);
    }
    func_00324138(self->look, time);
    f32 glow = 0.0f, solid = 0.0f;
    if (effects)
        glow = 0.25f;
    else
        solid = 1.0f;
    self->look->glow = glow;
    self->look->solid = solid;
    self->changing = 0;
    return costume;
}
