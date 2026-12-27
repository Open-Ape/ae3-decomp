typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { Quad low, high; } Name;
typedef struct { Name first, second; } Pair;
extern int Octaword_fromText(Name *, const char *);
extern const char D_006D2B40[];
extern const char D_006D2F58[];
extern const char D_006D2F68[];
extern const char D_006D2F78[];
extern const char D_006D2F88[];
extern const char D_006D2FA0[];
extern const char D_006D2FB0[];
extern const char D_006D2FC0[];
extern const char D_006D2FD0[];
extern const char D_006D2FE8[];
extern const char D_006D3000[];
extern const char D_006D3018[];
extern const char D_006D3038[];
extern const char D_006D3060[];
extern const char D_006D3050[];
extern const char D_006D3078[];
extern const char D_006D3090[];
extern const char D_006D30A8[];
extern const char D_006D30B8[];
extern const char D_006D30D0[];
extern const char D_006D30E8[];
extern const char D_006D3100[];
extern const char D_006D3118[];
extern const char D_006D3128[];
extern const char D_006D3140[];
extern const char D_006D3158[];
extern const char D_006D3168[];
extern Name D_007335B0;
extern Name D_007335D0;
extern Name D_007335F0;
extern Name D_00733610;
extern Name D_00733630;
extern Name D_00733650;
extern Name D_00733670;
extern Name D_00733690;
extern Name D_007336B0;
extern Name D_007336D0;
extern Name D_00733930;
extern Name D_00733950;
extern Pair D_007336F0[];
extern Pair D_007338F0[];

/* Builds the shared names and motion command tables for PowerLoader when called with initialization priority 65535. */
void powerLoader_initStatics(int init, int priority)
{
    Name names[18];
    int skip = (priority ^ 65535) | (init ^ 1);

    if (!skip) {
        Octaword_fromText(&D_007335B0, D_006D2B40);
        Octaword_fromText(&D_007335D0, D_006D2F58);
        Octaword_fromText(&D_007335F0, D_006D2F68);
        Octaword_fromText(&D_00733610, D_006D2F78);
        Octaword_fromText(&D_00733630, D_006D2F88);
        Octaword_fromText(&D_00733650, D_006D2FA0);
        Octaword_fromText(&D_00733670, D_006D2FB0);
        Octaword_fromText(&D_00733690, D_006D2FC0);
        Octaword_fromText(&D_007336B0, D_006D2FD0);
        Octaword_fromText(&D_007336D0, D_006D2FE8);
        /* The second initialization group tests the same guard again. */
        __asm__("" : "+r"(skip));
    }
    if (!skip) {
        Pair *pairs0 = D_007336F0;
        Pair *pairs1 = D_007338F0;
        Octaword_fromText(&names[0], D_006D3000);
        Octaword_fromText(&names[1], D_006D3018);
        pairs0[0].first = names[0];
        D_007336F0[0].second = names[1];
        Octaword_fromText(&names[2], D_006D3038);
        Octaword_fromText(&names[3], D_006D3060);
        pairs0[1].first = names[2];
        pairs0[1].second = names[3];
        Octaword_fromText(&names[4], D_006D3038);
        Octaword_fromText(&names[5], D_006D3050);
        pairs0[2].first = names[4];
        pairs0[2].second = names[5];
        Octaword_fromText(&names[6], D_006D3038);
        Octaword_fromText(&names[7], D_006D3078);
        pairs0[3].first = names[6];
        pairs0[3].second = names[7];
        Octaword_fromText(&names[8], D_006D3090);
        Octaword_fromText(&names[9], D_006D30A8);
        pairs0[4].first = names[8];
        pairs0[4].second = names[9];
        Octaword_fromText(&names[10], D_006D30B8);
        Octaword_fromText(&names[11], D_006D3050);
        pairs0[5].first = names[10];
        pairs0[5].second = names[11];
        Octaword_fromText(&names[12], D_006D30D0);
        Octaword_fromText(&names[13], D_006D30E8);
        pairs0[6].first = names[12];
        pairs0[6].second = names[13];
        Octaword_fromText(&names[14], D_006D3100);
        Octaword_fromText(&names[15], D_006D3118);
        pairs0[7].first = names[14];
        pairs0[7].second = names[15];
        Octaword_fromText(&names[16], D_006D3128);
        Octaword_fromText(&names[17], D_006D3140);
        pairs1[0].first = names[16];
        D_007338F0[0].second = names[17];
        Octaword_fromText(&D_00733930, D_006D3158);
        Octaword_fromText(&D_00733950, D_006D3168);
        __asm__ volatile ("" ::: "memory");
    }
}
