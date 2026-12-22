/* Small functions. Most of them were generated and have placeholder names and types; those with a struct or a version
   switch are written by hand. */

void func_001E1998(void) {
}

void func_001E19C8(void) {
}

void func_001E1F78(void) {
}

void func_001E1F80(void) {
}

void func_001E1F9C(void) {
}

/* A color: 8 bits for each part in one word; in the Japanese version the 64 bits of a GS register. */
#ifdef VERSION_SCPS_15096
typedef unsigned long long Color;
#else
typedef unsigned int Color;
#endif

/* The sprite that src/m2c/001D/func_001DF43C.c draws. */
struct Sprite {
    char pad0[40];
    int z;
    Color color;
    short mode;
};

void func_001E26A4(struct Sprite *p, Color v) {
    p->color = v;
}

void func_001E26C4(struct Sprite *p, int v) {
    p->z = v;
}

void func_001E26CC(struct Sprite *p, int v) {
    p->mode = v;
}

void func_001E2740(char *p) {
    *(int *)(p + 4) = 0;
}

void func_001E2748(void) {
}

void func_001E2A84(void) {
}

void func_001E2A8C(void) {
}

void func_001E2A94(void) {
}

void func_001E2A9C(void) {
}

void func_001E2AA4(void) {
}

void func_001E2AAC(void) {
}

/* A glyph with its copy of the record that src/cpp_fforce_addr/001E/func_001E612C.cpp fills in. */
struct Glyph {
    char pad0[24];
    unsigned short id;
    struct {
        char name[32];
        int index;
        float x, y, width, height, u, v, adjustment;
        Color color;
        int alpha, field48, field4C;
        short mode;
        char flag;
        float scaleX, scaleY;
        Color components[5];
        char first, normal;
    } record;
};

void func_001E3510(struct Glyph *p, int v) {
    p->record.normal = v;
}

void func_001E3A44(void) {
}

void func_001E3A4C(void) {
}

/* The text panel that src/vu0/004C/func_004CAF28.cpp builds, as far as it is used here. */
struct Track {
    char pad[0xA0];
#ifndef VERSION_SCPS_15096
    int fA0, fA4, fA8; /* not in the Japanese version */
#endif
    char padAC[0xE0 - 0xAC];
#ifndef VERSION_SCPS_15096
    int frame;         /* not in the Japanese version */
#endif
    char padE4[4];
    int fE8;
};
struct State {
    char pad[0x18];
    struct Track *track;
};

int func_001E4934(struct State *p) {
    return p->track->fE8;
}

void func_001E7444(void) {
}

void func_001E81C8(void) {
}

void func_001E823C(void) {
}

void func_001E8244(void) {
}

void func_001E824C(void) {
}

void func_001E8254(void) {
}

void func_001E8378(void) {
}

void func_001E9300(void) {
}

void func_001E9308(void) {
}

void func_001E9310(void) {
}

void func_001E9318(void) {
}

extern unsigned char D_0063F934;
unsigned char func_001E9518(void) {
    return D_0063F934;
}

extern int D_0063F920;
int func_001E9664(void) {
    return D_0063F920;
}

extern int D_0063F930;
int func_001E96DC(void) {
    return D_0063F930;
}

/* Loads the font for a mode; the later versions have nothing left to do here. */
#ifdef VERSION_SCPS_15096
extern char **D_0063F968;
extern unsigned char D_0072BFB4;
extern const char D_006DBD90[], D_006DBDB0[];
void func_001EA9E4(const char *);
void func_00627718(char **, char **);

void func_001EAB00(int mode) {
    switch (mode) {
    case 0:
        func_001EA9E4(D_006DBDB0);
        break;
    case 1:
        func_001EA9E4(D_006DBD90);
        break;
    case 2:
        func_00627718(&D_0063F968[2], D_0063F968);
        func_001EA9E4("mgs_rodin_18x18.apefnt");
        break;
    case 3: {
        char **fonts = D_0063F968;
        char *name = fonts[2];
        name[((int *)name)[-3]] = D_0072BFB4;
        func_001EA9E4(fonts[2]);
        break;
    }
    }
}
#else
void func_001EAB00(void) {
}
#endif

/* The body is left out of all versions; only the Japanese one still has a trace of it. */
#ifdef VERSION_SCPS_15096
void func_001EAE68(void *font) {
    /* matching device: the text buffer of the missing body, which still takes stack space. */
    char text[0x20];
}
#else
void func_001EAE68(void) {
}
#endif

void func_001EAE70(int entry, int id) {
}

/* The class of the fonts in src/cpp/001E/func_001EB964.cpp. */
struct Font {
    char pad[0x1C];
#ifndef VERSION_SCPS_15096
    int f1C; /* not in the Japanese version: what follows is 4 bytes lower there */
#endif
    int id;
    char *a;
};

char *func_001EB0CC(struct Font *p) {
    return p->a + 128;
}

void func_001EC584(void) {
}

int func_001ECD78(char *p) {
    return *(int *)(p + 0);
}

void func_001ED8F8(void) {
}

int func_001EEAF0(char *p) {
    return *(int *)(*(char **)(p + 20) + 4);
}

void func_001EEE24(void) {
}

void func_001EEE2C(void) {
}

extern int D_0063F9B0;
int func_001EEE34(void) {
    return D_0063F9B0;
}
