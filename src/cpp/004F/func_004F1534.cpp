#include "common.h"

struct Name {
    u128 lo, hi;
    Name(const Name &n) { *this = n; }
};

struct Menu { u8 pad[0x24C]; s32 state; };
struct State { u8 pad[8]; void *group; u8 padC[12]; Menu *menu; };

extern u8 D_00647930;
extern s32 D_00647CAC;
extern const Name D_006E75B0, D_006E75D0;
extern const char D_006E75F0[], D_006E75F8[], D_006E7600[], D_006E7610[];
extern const char D_006E7620[], D_006E7628[], D_006E7630[], D_006E7638[];

extern "C" {
void func_0015A7C0(void *);
void func_0015A830(void *);
void func_0015A8A0(void *);
void func_0015A910(void *);
void func_0015A980(void *);
void func_0015A9F0(void *);
void *func_002072A0(void);
void func_0020895C(void);
s32 **func_0021AEC0(const Name &, s32, s32);
void func_0023736C(void);
void *func_00237FC0(void);
s32 func_0025B980(Menu *);
Name Octaword_fromText(const char *) throw();

void *func_004F1534(State *self)
{
    if (!func_0025B980(self->menu)) {
        switch (self->menu->state) {
        case 1:
            return func_0021AEC0(Name(D_006E75B0), 0, 0);
        case 2:
            return func_00237FC0();
        case 3:
#ifndef VERSION_SCPS_15096
            if (D_00647930) {
                func_0020895C();
                goto cycle;
            }
#endif
            func_0023736C();
            return func_002072A0();
        case 4:
#ifndef VERSION_SCPS_15096
    cycle:
            if (D_00647930) {
                Name names[] = {
                    Octaword_fromText(D_006E75F0), Octaword_fromText(D_006E75F8),
                    Octaword_fromText(D_006E7600), Octaword_fromText(D_006E7610)
                };
                s32 i = D_00647CAC++;
                if (D_00647CAC >= 4)
                    D_00647CAC = 0;
                return func_0021AEC0(names[i], 0, 0);
            } else
#endif
            {
                Name names[] = {
                    Octaword_fromText(D_006E7620), Octaword_fromText(D_006E7610),
                    Octaword_fromText(D_006E7628), Octaword_fromText(D_006E7610),
                    Octaword_fromText(D_006E7630), Octaword_fromText(D_006E7610),
                    Octaword_fromText(D_006E75F8), Octaword_fromText(D_006E7610),
                    Octaword_fromText(D_006E75F0), Octaword_fromText(D_006E7610),
                    Octaword_fromText(D_006E7638)
                };
                s32 i = D_00647CAC++;
                if (D_00647CAC >= 11)
                    D_00647CAC = 0;
                return func_0021AEC0(names[i], 0, 0);
            }
        default:
            return func_0021AEC0(Name(D_006E75D0), 0, 0);
        }
    } else {
        void *group = &self->group;
        func_0015A7C0(group);
        func_0015A8A0(group);
        func_0015A910(group);
        func_0015A980(group);
        func_0015A9F0(group);
        func_0015A830(group);
        return 0;
    }
}
}
