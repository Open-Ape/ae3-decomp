typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { Quad low, high; } Name;
typedef struct { Name first, second; } Pair;
extern int Octaword_fromText(Name *, const char *);
extern const char D_006D1AB0[];
extern const char D_006D1AC0[];
extern const char D_006D1AD0[];
extern const char D_006D1AE0[];
extern const char D_006D1AF0[];
extern const char D_006D1B00[];
extern const char D_006D1B10[];
extern const char D_006D1B20[];
extern const char D_006D1B30[];
extern const char D_006D1B40[];
extern const char D_006D1B58[];
extern const char D_006D1B68[];
extern const char D_006D1B78[];
extern const char D_006D1B88[];
extern const char D_006D1BA8[];
extern const char D_006D1BB0[];
extern const char D_006D1BC0[];
extern Name D_00732C40;
extern Name D_00732C60;
extern Name D_00732C80;
extern Name D_00732CA0;
extern Name D_00732CC0;
extern Name D_00732CE0;
extern Name D_00732D00;
extern Name D_00732D20;
extern Name D_00732D40;
extern Name D_00732D60;
extern Name D_00732E40;
extern Name D_00732E60;
extern Pair D_00732D80[];
extern Pair D_00732DC0[];

/* Prepares the thief's joint, mark and effect names along with flight and teleport motion options at startup. */
void thief_initStatics(int init, int priority)
{
    Name names[6];
    int skip = (priority ^ 65535) | (init ^ 1);

    if (!skip) {
        Octaword_fromText(&D_00732C40, D_006D1AB0);
        Octaword_fromText(&D_00732C60, D_006D1AC0);
        Octaword_fromText(&D_00732C80, D_006D1AD0);
        Octaword_fromText(&D_00732CA0, D_006D1AE0);
        Octaword_fromText(&D_00732CC0, D_006D1AF0);
        Octaword_fromText(&D_00732CE0, D_006D1B00);
        Octaword_fromText(&D_00732D00, D_006D1B10);
        Octaword_fromText(&D_00732D20, D_006D1B20);
        Octaword_fromText(&D_00732D40, D_006D1B30);
        Octaword_fromText(&D_00732D60, D_006D1B40);
        /* The second initialization group tests the same guard again. */
        __asm__("" : "+r"(skip));
    }
    if (!skip) {
        Pair *pairs0 = D_00732D80;
        Octaword_fromText(&names[0], D_006D1B58);
        const char *shared = D_006D1B78;
        Pair *pairs1 = D_00732DC0;
        Octaword_fromText(&names[1], D_006D1B68);
        pairs0[0].first = names[0];
        D_00732D80[0].second = names[1];
        Octaword_fromText(&names[2], shared);
        Octaword_fromText(&names[3], D_006D1B88);
        pairs1[0].first = names[2];
        D_00732DC0[0].second = names[3];
        Octaword_fromText(&names[4], shared);
        Octaword_fromText(&names[5], D_006D1BA8);
        pairs1[1].first = names[4];
        pairs1[1].second = names[5];
        Octaword_fromText(&D_00732E40, D_006D1BB0);
        Octaword_fromText(&D_00732E60, D_006D1BC0);
        __asm__ volatile ("" ::: "memory");
    }
}
