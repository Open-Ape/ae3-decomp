typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { Quad low, high; } Name;
typedef struct { Name first, second; } Pair;
extern int Octaword_fromText(Name *, const char *);
extern const char D_006D27C0[];
extern const char D_006D27D0[];
extern const char D_006D27E0[];
extern const char D_006D27F0[];
extern const char D_006D2800[];
extern const char D_006D2810[];
extern const char D_006D2820[];
extern const char D_006D2830[];
extern const char D_006D2840[];
extern const char D_006D2850[];
extern const char D_006D2868[];
extern const char D_006D2880[];
extern const char D_006D2890[];
extern const char D_006D28A8[];
extern const char D_006D28B8[];
extern const char D_006D28D0[];
extern const char D_006D28E0[];
extern const char D_006D28F0[];
extern Name D_00733270;
extern Name D_00733290;
extern Name D_007332B0;
extern Name D_007332D0;
extern Name D_007332F0;
extern Name D_00733310;
extern Name D_00733330;
extern Name D_00733350;
extern Name D_00733370;
extern Name D_00733390;
extern Name D_007334F0;
extern Name D_00733510;
extern Pair D_007333B0[];

/* Builds shared joint, mark and effect identifiers and five motion and command pairs during static initialization. */
void cameraEnemy_initStatics(int init, int priority)
{
    Name names[10];
    int skip = (priority ^ 65535) | (init ^ 1);

    if (!skip) {
        Octaword_fromText(&D_00733270, D_006D27C0);
        Octaword_fromText(&D_00733290, D_006D27D0);
        Octaword_fromText(&D_007332B0, D_006D27E0);
        Octaword_fromText(&D_007332D0, D_006D27F0);
        Octaword_fromText(&D_007332F0, D_006D2800);
        Octaword_fromText(&D_00733310, D_006D2810);
        Octaword_fromText(&D_00733330, D_006D2820);
        Octaword_fromText(&D_00733350, D_006D2830);
        Octaword_fromText(&D_00733370, D_006D2840);
        Octaword_fromText(&D_00733390, D_006D2850);
        /* The second initialization group tests the same guard again. */
        __asm__("" : "+r"(skip));
    }
    if (!skip) {
        Pair *pairs0 = D_007333B0;
        Octaword_fromText(&names[0], D_006D2868);
        Octaword_fromText(&names[1], D_006D2880);
        pairs0[0].first = names[0];
        D_007333B0[0].second = names[1];
        Octaword_fromText(&names[2], D_006D2868);
        Octaword_fromText(&names[3], D_006D2890);
        pairs0[1].first = names[2];
        pairs0[1].second = names[3];
        Octaword_fromText(&names[4], D_006D2868);
        Octaword_fromText(&names[5], D_006D28A8);
        pairs0[2].first = names[4];
        pairs0[2].second = names[5];
        Octaword_fromText(&names[6], D_006D2868);
        Octaword_fromText(&names[7], D_006D28B8);
        pairs0[3].first = names[6];
        pairs0[3].second = names[7];
        Octaword_fromText(&names[8], D_006D2868);
        Octaword_fromText(&names[9], D_006D28D0);
        pairs0[4].first = names[8];
        pairs0[4].second = names[9];
        Octaword_fromText(&D_007334F0, D_006D28E0);
        Octaword_fromText(&D_00733510, D_006D28F0);
        __asm__ volatile ("" ::: "memory");
    }
}
