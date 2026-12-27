#include "common.h"
#include "m2c_ee_packed.h"

struct Name { s128 lo, hi; };

struct ActionPair {
    Name animation, command;

    ActionPair() {}
    ActionPair(const char *, const char *);
};

extern "C" {
void Octaword_fromText(Name *, const char *);
extern const char D_006D5F88[], D_006D5F98[], D_006D5FA8[], D_006D5FB8[];
extern const char D_006D5FC8[], D_006D5FD8[], D_006D5FE8[], D_006D5FF8[];
extern const char D_006D6010[], D_006D6028[], D_006D6038[], D_006D6048[];
extern const char D_006D6058[], D_006D6068[], D_006D6080[], D_006D6098[];
extern const char D_006D60B0[], D_006D60C8[], D_006D60E0[], D_006D60F8[];
extern const char D_006D6110[], D_006D6128[], D_006D6138[], D_006D6150[];
extern const char D_006D6160[], D_006D6178[], D_006D6188[], D_006D6198[];
extern const char D_006D61B0[], D_006D61C8[], D_006D61E0[], D_006D61F8[];
extern const char D_006D6200[], D_006D6218[], D_006D6220[], D_006D6238[];
extern const char D_006D6248[], D_006D6260[], D_006D6270[], D_006D6288[];
extern const char D_006D62A0[], D_006D62B8[], D_006D62C8[];
extern s128 D_00735460;
extern Name D_00735200;
extern Name D_00735220;
extern Name D_00735240;
extern Name D_00735260;
extern Name D_00735280;
extern Name D_007352A0;
extern Name D_007352C0;
extern Name D_007352E0;
extern Name D_00735300;
extern Name D_00735320;
extern Name D_00735340;
extern Name D_00735360;
extern Name D_00735380;
extern Name D_007353A0;
extern Name D_007353C0;
extern Name D_007353E0;
extern Name D_00735400;
extern Name D_00735420;
extern Name D_00735440;
extern Name D_00735830;
extern ActionPair D_00735470[3];
extern ActionPair D_00735530[4];
extern ActionPair D_00735630[5];
extern ActionPair D_00735770[1];
extern ActionPair D_007357B0[2];
extern char Elephant_CameraRequest_vtable[], D_006D62D8[];
extern struct {
    void *vtable;
    const char *name;
    s32 value;
    s32 padC;
    s32 state;
} D_0063F570;
}

inline ActionPair::ActionPair(const char *clip, const char *script)
{
    Octaword_fromText(&animation, clip);
    Octaword_fromText(&command, script);
}

/* At startup, prepares the names of model marks, sensors and effects, the animation commands, and the camera request
 * used by the elephant. */
extern "C" void elephant_initStatics(s32 init, s32 priority)
{
    s32 otherPriority = priority ^ 0xFFFF;
    s32 otherMode = init ^ 1;
    s32 skip = otherPriority | otherMode;
    if (!skip) {
        Octaword_fromText(&D_00735200, D_006D5F88);
        Octaword_fromText(&D_00735220, D_006D5F98);
        Octaword_fromText(&D_00735240, D_006D5FA8);
        Octaword_fromText(&D_00735260, D_006D5FB8);
        Octaword_fromText(&D_00735280, D_006D5FC8);
        Octaword_fromText(&D_007352A0, D_006D5FD8);
        Octaword_fromText(&D_007352C0, D_006D5FE8);
        Octaword_fromText(&D_007352E0, D_006D5FF8);
        Octaword_fromText(&D_00735300, D_006D6010);
        Octaword_fromText(&D_00735320, D_006D6028);

        /* matching device: preserve the separate initialization guards. */
        asm("" : "+r"(skip));
    }

    if (!skip) {
        Octaword_fromText(&D_00735340, D_006D6038);
        Octaword_fromText(&D_00735360, D_006D6048);
        Octaword_fromText(&D_00735380, D_006D6058);
        Octaword_fromText(&D_007353A0, D_006D6068);
        Octaword_fromText(&D_007353C0, D_006D6080);
        Octaword_fromText(&D_007353E0, D_006D6098);
        Octaword_fromText(&D_00735400, D_006D60B0);
        Octaword_fromText(&D_00735420, D_006D60C8);
        Octaword_fromText(&D_00735440, D_006D60E0);

        /* matching device: pack the two lane pairs before combining them. */
        s128 xy = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 zw = m2c_ee_ppacw_bits(1.0f, 1.0f);
        D_00735460 = m2c_ee_ppacw(zw, xy);

        /* matching device: retest the mode and priority before building the tables. */
        asm("" : "+r"(otherMode));
    }

    if (!(otherPriority | otherMode)) {
        ActionPair *anger = D_00735470;
        ActionPair *back = D_00735530;
        ActionPair *walk = D_00735630;
        ActionPair *catchAction = D_00735770;
        ActionPair *rush = D_007357B0;

        /* matching device: initialize the first three pairs one name at a time
           so the repeated clip and command addresses share a register. */
        ActionPair pair0;
        Octaword_fromText(&pair0.animation, D_006D60F8);
        Octaword_fromText(&pair0.command, D_006D6128);
        anger[0] = pair0;
        ActionPair pair1;
        const char *quake = D_006D6138;
        Octaword_fromText(&pair1.animation, D_006D6110);
        /* matching device: finish loading the command in the call delay slot. */
        register const char *key asm("a1") = quake;
        asm("" : "+r"(key));
        Octaword_fromText(&pair1.command, key);
        anger[1] = pair1;
        ActionPair pair2;
        Octaword_fromText(&pair2.animation, D_006D6110);
        Octaword_fromText(&pair2.command, D_006D6150);
        anger[2] = pair2;

        ActionPair pair3(D_006D6160, D_006D6188);
        back[0] = pair3;
        ActionPair pair4(D_006D6198, D_006D61B0);
        back[1] = pair4;
        ActionPair pair5(D_006D61C8, D_006D61E0);
        back[2] = pair5;
        ActionPair pair6(D_006D60F8, D_006D6178);
        back[3] = pair6;

        ActionPair pair7(D_006D60F8, D_006D61F8);
        walk[0] = pair7;
        ActionPair pair8(D_006D6200, D_006D6218);
        walk[1] = pair8;
        ActionPair pair9(D_006D6220, D_006D6238);
        walk[2] = pair9;
        ActionPair pair10(D_006D6248, D_006D6260);
        walk[3] = pair10;
        ActionPair pair11(D_006D60F8, D_006D6178);
        walk[4] = pair11;

        ActionPair pair12(D_006D6288, D_006D62A0);
        catchAction[0] = pair12;

        ActionPair pair13(D_006D6270, D_006D62B8);
        rush[0] = pair13;
        ActionPair pair14(D_006D6270, D_006D6150);
        rush[1] = pair14;

        Octaword_fromText(&D_00735830, D_006D62C8);

        D_0063F570.vtable = Elephant_CameraRequest_vtable;
        D_0063F570.name = D_006D62D8;
        D_0063F570.value = 150;
        D_0063F570.state = 0;
    }
}
