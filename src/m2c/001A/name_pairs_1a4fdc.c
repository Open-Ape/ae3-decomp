typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { Quad low, high; } Name;
typedef struct { Name first, second; } Pair;
extern int Octaword_fromText(Name *, const char *);
extern const char D_006D3608[];
extern const char D_006D3618[];
extern const char D_006D3628[];
extern const char D_006D3638[];
extern const char D_006D3648[];
extern const char D_006D3658[];
extern const char D_006D3668[];
extern const char D_006D3678[];
extern const char D_006D3688[];
extern const char D_006D3698[];
extern const char D_006D36B0[];
extern const char D_006D36C8[];
extern const char D_006D36D8[];
extern const char D_006D3700[];
extern const char D_006D36F0[];
extern const char D_006D3718[];
extern const char D_006D3730[];
extern const char D_006D3748[];
extern const char D_006D3758[];
extern const char D_006D3770[];
extern const char D_006D3788[];
extern const char D_006D37A0[];
extern const char D_006D37B8[];
extern const char D_006D37C8[];
extern const char D_006D37E0[];
extern const char D_006D37F8[];
extern const char D_006D3808[];
extern const char D_006D3818[];
extern const char D_006D3830[];
extern const char D_006D3848[];
extern Name D_00733BD0;
extern Name D_00733BF0;
extern Name D_00733C10;
extern Name D_00733C30;
extern Name D_00733C50;
extern Name D_00733C70;
extern Name D_00733C90;
extern Name D_00733CB0;
extern Name D_00733CD0;
extern Name D_00733CF0;
extern Name D_00733F50;
extern Name D_00733F70;
extern Name D_00733F90[];
extern Pair D_00733D10[];
extern Pair D_00733F10[];

/* Builds shared joint, marker, effect and motion command names for the shield robot at initialization priority 65535. */
void shieldRobot_initStatics(int init, int priority)
{
    Name names[18];
    int skip = (priority ^ 65535) | (init ^ 1);

    if (!skip) {
        Octaword_fromText(&D_00733BD0, D_006D3608);
        Octaword_fromText(&D_00733BF0, D_006D3618);
        Octaword_fromText(&D_00733C10, D_006D3628);
        Octaword_fromText(&D_00733C30, D_006D3638);
        Octaword_fromText(&D_00733C50, D_006D3648);
        Octaword_fromText(&D_00733C70, D_006D3658);
        Octaword_fromText(&D_00733C90, D_006D3668);
        Octaword_fromText(&D_00733CB0, D_006D3678);
        Octaword_fromText(&D_00733CD0, D_006D3688);
        Octaword_fromText(&D_00733CF0, D_006D3698);
        /* The second initialization group tests the same guard again. */
        __asm__("" : "+r"(skip));
    }
    if (!skip) {
        Pair *pairs0 = D_00733D10;
        Pair *pairs1 = D_00733F10;
        Octaword_fromText(&names[0], D_006D36B0);
        Octaword_fromText(&names[1], D_006D36C8);
        pairs0[0].first = names[0];
        D_00733D10[0].second = names[1];
        Octaword_fromText(&names[2], D_006D36D8);
        Octaword_fromText(&names[3], D_006D3700);
        pairs0[1].first = names[2];
        pairs0[1].second = names[3];
        Octaword_fromText(&names[4], D_006D36D8);
        Octaword_fromText(&names[5], D_006D36F0);
        pairs0[2].first = names[4];
        pairs0[2].second = names[5];
        Octaword_fromText(&names[6], D_006D36D8);
        Octaword_fromText(&names[7], D_006D3718);
        pairs0[3].first = names[6];
        pairs0[3].second = names[7];
        Octaword_fromText(&names[8], D_006D3730);
        Octaword_fromText(&names[9], D_006D3748);
        pairs0[4].first = names[8];
        pairs0[4].second = names[9];
        Octaword_fromText(&names[10], D_006D3758);
        Octaword_fromText(&names[11], D_006D36F0);
        pairs0[5].first = names[10];
        pairs0[5].second = names[11];
        Octaword_fromText(&names[12], D_006D3770);
        Octaword_fromText(&names[13], D_006D3788);
        pairs0[6].first = names[12];
        pairs0[6].second = names[13];
        Octaword_fromText(&names[14], D_006D37A0);
        Octaword_fromText(&names[15], D_006D37B8);
        pairs0[7].first = names[14];
        pairs0[7].second = names[15];
        Octaword_fromText(&names[16], D_006D37C8);
        Octaword_fromText(&names[17], D_006D37E0);
        pairs1[0].first = names[16];
        D_00733F10[0].second = names[17];
        Octaword_fromText(&D_00733F50, D_006D37F8);
        Octaword_fromText(&D_00733F70, D_006D3808);
        Octaword_fromText(&D_00733F90[0], D_006D3818);
        Octaword_fromText(&D_00733F90[1], D_006D3830);
        register Name *last __asm__("a0") = &D_00733F90[2];
        Octaword_fromText(last, D_006D3848);
        __asm__ volatile ("" ::: "memory");
    }
}
