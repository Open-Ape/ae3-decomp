#include "m2c_ee_packed.h"

/* Film test set-up of the cinema studio. The debug window either plays every ape and actor clip in turn or fills the
   film from its own choices; the camera, the marks and the sound track are then written for the whole film. */

/* x, y, z, w from the low lane up. */
/* matching device: always inlined, because the function is over the inline limit. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w) __attribute__((always_inline));
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

typedef int Words __attribute__((vector_size(16)));

/* Not zero when any of the four words differs from zero. */
static inline s32 differs(s128 value)
{
    Words equal = __builtin_mips5900_pceqw((Words)value, (Words)(s128)0);
    s32 lanes;
    /* matching device: gather the four word comparisons in one register. */
    asm("ppach %0,$0,%1" : "=r"(lanes) : "r"(equal));
    return ~lanes;
}

static inline s32 isZero(s128 value)
{
    s32 zero = differs(value) == 0;
    /* matching device: keep the 0/1 flag as a value instead of folding it into the branch. */
    asm("" : "+r"(zero));
    return zero;
}

/* Builds an object in place. */
inline void *operator new(unsigned int, void *p) { return p; }

struct Pair { s128 lo, hi; };

/* 32-byte text key, copied as one block. */
struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &o) { *(Pair *)this = *(const Pair *)&o; }
    bool empty() const { return isZero(lo) && isZero(hi); }
    /* Same test for the random picks, where the result is cleared after the first flag is known. */
    u8 emptyLate() const
    {
        s32 different = differs(lo);
        s32 first;
        s32 none;
        /* matching device: compute the flag before the result is cleared, so the clear fills the delay slot. */
        asm("sltiu %0,%2,1" : "=r"(first), "=r"(none) : "r"(different));
        none = 0;
        if (first)
            none = isZero(hi) != 0;
        return none;
    }
};

struct Clip { s32 id; s32 value; };
struct ClipList {
    Clip *items;
    s32 count;
    /* The destructor reads the array as an untyped pointer; the compiler then loads it again after the last use. */
    ~ClipList() { if (*(void **)&items) operator delete[](*(void **)&items); }
};

/* The part of a film this function sets. Field names are inferred. */
struct Film {
    u8 pad0[0x64];
    s16 apes[4];
    s8 kind;
    u8 pad6D[4];
    s8 music;
};

/* Settings of the debug window. Field names are inferred from their use here and in the text display. */
struct Settings {
    bool single;             /* 0x00 */
    s32 stage;               /* 0x04 */
    s32 clip;                /* 0x08 */
    s32 number;              /* 0x0C */
    bool numbersDone;        /* 0x10 */
    s32 rounds;              /* 0x14 */
    bool useApes;            /* 0x18 */
    bool sameApe;            /* 0x19 */
    bool randomApes;         /* 0x1A */
    s32 ape;                 /* 0x1C */
    bool fillTracks;         /* 0x20 */
    s32 apes[16];            /* 0x24 */
    bool useMusic;           /* 0x64 */
    bool randomMusic;        /* 0x65 */
    s32 music;               /* 0x68 */
    bool useSound;           /* 0x6C */
    bool randomSound;        /* 0x6D */
    s32 sound;               /* 0x70 */
    bool useCaption;         /* 0x74 */

    s32 &apeAt(s32 n) { return *(apes + n); }
    void nextStage()
    {
        if (stage >= 21) {
            stage = 0;
            rounds++;
        } else {
            stage++;
        }
        clip = 0;
    }
    void nextNumber()
    {
        if (number >= 184) {
            number = 0;
            numbersDone = true;
        } else {
            number++;
        }
    }
    void nextApe()
    {
        if (ape >= 15)
            ape = 0;
        else
            ape++;
    }
};
struct Window { u8 pad[0x1C]; Settings settings; };

struct Mark { f32 x, y, z, w; f32 value; s16 id; };
struct Cast { u8 pad[0x64]; Mark *tracks[4]; };
struct Caption { s16 start, end; char text[64]; };

struct Camera;
struct Sound;
struct Studio;
struct Captions;
struct Random;

extern "C" {
Film *func_0012FB3C(Studio *);
void func_001305AC(Studio *);
void func_0025CC5C(ClipList *, const Name *);
Name func_00116B30(Cast *, s32);
s32 func_00117568(Cast *, s32, s32, s32);
void func_001156B8(Camera *, s32, s32, s128);
void func_00115738(Camera *, s32, s32, s128);
void func_001157E4(Camera *, s32, s32, f32);
void func_00131B8C(Sound *, s32, s32);
Name func_00131C10(Sound *, s32);
void func_00116260(Captions *);
void func_00116524(Captions *, s32, const Caption *);
s32 func_0036F508(Random *, s32, s32);
int sprintf(char *, const char *, ...);

extern Camera *D_006A5AA0;
extern Cast *D_006A5AA4;
extern Sound *D_006A5AA8;
extern Studio *D_006A5AAC;
extern Captions *D_006A5AB0;
extern Window *D_006A5AB4;
extern Random D_00698E48;
extern s8 D_00730E48;       /* set once the stage names are copied */
extern Name D_00730E50[22]; /* stage names, "zero" to "snake" */
extern const Name D_006CB150, D_006CB170, D_006CB190, D_006CB1B0, D_006CB1D0, D_006CB1F0, D_006CB210, D_006CB230,
    D_006CB250, D_006CB270, D_006CB290, D_006CB2B0, D_006CB2D0, D_006CB2F0, D_006CB310, D_006CB330, D_006CB350,
    D_006CB370, D_006CB390, D_006CB3B0, D_006CB3D0, D_006CB3F0;
}

static inline void place(Mark &mark, f32 x, f32 y, f32 z, f32 w)
{
    mark.x = x;
    mark.y = y;
    mark.z = z;
    mark.w = w;
}

extern "C" void func_0014BB08(void)
{
    Studio *studio = D_006A5AAC;
    Window *window = D_006A5AB4;
    Film *film = func_0012FB3C(studio);
    Settings *settings = &window->settings;
    s32 i;

    if (settings->single) {
        if (!D_00730E48) {
            new (&D_00730E50[0]) Name(D_006CB150);
            new (&D_00730E50[1]) Name(D_006CB170);
            new (&D_00730E50[2]) Name(D_006CB190);
            new (&D_00730E50[3]) Name(D_006CB1B0);
            new (&D_00730E50[4]) Name(D_006CB1D0);
            new (&D_00730E50[5]) Name(D_006CB1F0);
            new (&D_00730E50[6]) Name(D_006CB210);
            new (&D_00730E50[7]) Name(D_006CB230);
            new (&D_00730E50[8]) Name(D_006CB250);
            new (&D_00730E50[9]) Name(D_006CB270);
            new (&D_00730E50[10]) Name(D_006CB290);
            new (&D_00730E50[11]) Name(D_006CB2B0);
            new (&D_00730E50[12]) Name(D_006CB2D0);
            new (&D_00730E50[13]) Name(D_006CB2F0);
            new (&D_00730E50[14]) Name(D_006CB310);
            new (&D_00730E50[15]) Name(D_006CB330);
            new (&D_00730E50[16]) Name(D_006CB350);
            new (&D_00730E50[17]) Name(D_006CB370);
            new (&D_00730E50[18]) Name(D_006CB390);
            new (&D_00730E50[19]) Name(D_006CB3B0);
            new (&D_00730E50[20]) Name(D_006CB3D0);
            new (&D_00730E50[21]) Name(D_006CB3F0);
            /* matching device: a volatile store keeps the guard update in its place. */
            *(volatile s8 *)&D_00730E48 = 1;
        }
        if (settings->numbersDone) {
            for (s32 i = 0; i < 4; i++) {
                ClipList *list = (ClipList *)operator new(sizeof(ClipList));
                func_0025CC5C(list, &D_00730E50[settings->stage]);
                if (settings->clip >= list->count - 1)
                    settings->nextStage();
                else
                    settings->clip++;
                delete list;
            }
            settings->number = 0;
            settings->numbersDone = false;
        }
        /* The clip and stage start values belong to the loop: set before it, they get extra copies. */
        for (s32 i = 0, clip = settings->clip, stage = settings->stage; i < 4; i++) {
            ClipList *list = (ClipList *)operator new(sizeof(ClipList));
            func_0025CC5C(list, &D_00730E50[stage]);
            s32 id = list->items[clip].id;
            film->apes[i] = id;
            if (clip >= list->count - 1) {
                clip = 0;
                stage = stage >= 21 ? 0 : stage + 1;
            } else {
                clip++;
            }
            delete list;
        }
        func_001305AC(D_006A5AAC);
        s32 end = 0;
        while (true) {
            Name name = func_00116B30(D_006A5AA4, settings->number);
            if (!name.empty()) {
                func_00117568(D_006A5AA4, 0, settings->number, end);
                func_00117568(D_006A5AA4, 1, settings->number, end);
                func_00117568(D_006A5AA4, 2, settings->number, end);
                end = func_00117568(D_006A5AA4, 3, settings->number, end);
                settings->nextNumber();
                if (end >= 900)
                    break;
            } else {
                settings->nextNumber();
            }
        }
        for (i = 0; i < 900; i++) {
            for (s32 track = 0; track < 4; track++)
                place(D_006A5AA4->tracks[track][i], track * 20 - 30, -50.0f, 0.0f, 1.0f);
        }
        for (i = 0; i < 900; i++) {
            func_001156B8(D_006A5AA0, 0, i, Vec4(0.0f, 0.0f, 40.0f, 0.0f));
            func_00115738(D_006A5AA0, 0, i, Vec4(0.0f, 8.0f, 0.0f, 0.0f));
            func_001157E4(D_006A5AA0, 0, i, 60.0f);
        }
        for (s32 frame = 0; frame < 900; frame += 8)
            func_00131B8C(D_006A5AA8, frame, 0);
        func_00116260(D_006A5AB0);
        return;
    }

    if (settings->useApes) {
        if (settings->randomApes) {
            s32 pick[4];
            bool again;
            do {
                again = false;
                pick[0] = func_0036F508(&D_00698E48, 0, 256) % 15;
                pick[1] = func_0036F508(&D_00698E48, 0, 256) % 15;
                pick[2] = func_0036F508(&D_00698E48, 0, 256) % 15;
                pick[3] = func_0036F508(&D_00698E48, 0, 256) % 15;
                for (i = 0; i < 4; i++) {
                    /* matching device: the inner counter gets the last free register. */
                    register s32 j asm("$9");
                    const s32 *other;
                    for (j = 0, other = pick; j < 4; j++, other++) {
                        if ((i != j) & (pick[i] == *other))
                            again = true;
                    }
                }
            } while (again);
            for (i = 0; i < 4; i++)
                film->apes[i] = settings->apeAt(pick[i]);
        } else {
            settings->nextApe();
            for (i = 0; i < 4; i++) {
                film->apes[i] = settings->apeAt(settings->ape);
                if (!settings->sameApe)
                    settings->nextApe();
            }
        }
    } else {
        film->apes[0] = -1;
        film->apes[1] = -1;
        film->apes[2] = -1;
        film->apes[3] = -1;
    }
    film->kind = 1;
    if (settings->useMusic) {
        if (settings->randomMusic)
            film->music = func_0036F508(&D_00698E48, 0, 20) + 1;
        else
            film->music = settings->music;
    } else {
        film->music = 0;
    }
    func_001305AC(D_006A5AAC);
    for (i = 0; i < 900; i++) {
        func_001156B8(D_006A5AA0, 0, i, Vec4(0.0f, 0.0f, 40.0f, 0.0f));
        func_00115738(D_006A5AA0, 0, i, Vec4(0.0f, 8.0f, 0.0f, 0.0f));
        func_001157E4(D_006A5AA0, 0, i, 60.0f);
    }
    if (settings->fillTracks) {
        for (i = 0; i < 4; i++) {
            s32 end = 0;
            do {
                s32 number = func_0036F508(&D_00698E48, 0, 256);
                while (func_00116B30(D_006A5AA4, number).emptyLate())
                    number = func_0036F508(&D_00698E48, 0, 256);
                end = func_00117568(D_006A5AA4, i, number, end);
            } while (end < 900);
        }
    }
    for (i = 0; i < 900; i++) {
        for (s32 track = 0; track < 4; track++) {
            Mark &mark = D_006A5AA4->tracks[track][i];
            mark.x = track * 20 - 30;
            mark.y = -50.0f;
            mark.z = 0.0f;
            mark.w = 1.0f;
            if (!settings->fillTracks) {
                mark.id = 0;
                mark.value = 0.0f;
            }
        }
    }
    for (i = 0; i < 900; i += 8) {
        if (settings->useSound) {
            if (settings->randomSound) {
                s32 sound = func_0036F508(&D_00698E48, 0, 74);
                while (func_00131C10(D_006A5AA8, sound).emptyLate())
                    sound = func_0036F508(&D_00698E48, 0, 74);
                func_00131B8C(D_006A5AA8, i, sound);
            } else {
                func_00131B8C(D_006A5AA8, i, settings->sound);
            }
        } else {
            func_00131B8C(D_006A5AA8, i, 0);
        }
    }
    func_00116260(D_006A5AB0);
    if (settings->useCaption) {
        Caption caption;
        caption.start = 0;
        caption.end = 899;
        sprintf(caption.text, "負荷テストデバック中\n負荷テストデバック中");
        func_00116524(D_006A5AB0, 0, &caption);
    }
}
