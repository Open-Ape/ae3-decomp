#include "cinema_state.h"

/* Request fields are inferred from the status checks. */
typedef struct {
    char pad[0x10];
    u8 complete;
    char gap[0xF];
    int result;
    int reserved;
    int count;
    int unknown[2];
    int mode;
} SaveRequest;

/* The icon.sys header of a memory card save. */
typedef struct {
    char magic[4];
    u16 reserved;
    u16 newline;
    int reserved8;
    int opacity;
    int background[4][4];
    float light_direction[3][4];
    float light_color[3][4];
    float ambient[4];
    u8 title[0x44];
    char icon_view[0x40];
    char icon_copy[0x40];
    char icon_delete[0x40];
    char reserved1C4[0x200];
} IconHeader;

typedef struct {
    char pad[0x18];
    int slot;
} SlotInfo;

extern s8 D_0072C798;
extern char D_00771530[];
extern IconHeader D_0072ECB8;
extern u8 D_0072F07C;
extern int D_0072F080;
extern int language_current;
extern u8 language_isEuropean;
extern u8 D_006319A0[];
extern u8 D_006319B0[0x2A], D_006319E0[0x26], D_00631A08[0x32];
#ifdef VERSION_SCES_53642
/* The European version adds titles for languages 4 and 5. */
extern u8 D_PAL_00631DC0[0x1E], D_PAL_00631DE0[0x34], D_PAL_00631E18[0x24];
#define ENGLISH_TITLE D_PAL_00631E18
#else
extern u8 D_00631A40[0x24];
#define ENGLISH_TITLE D_00631A40
#endif
extern int D_006318E0[4][4];
extern float D_00631920[3][4], D_00631950[3][4], D_00631980[4];
extern char *D_00631990[3];
extern char D_006C5C38[], D_006C5C48[], D_006C5CC0[];

extern void MemoryCard_construct(void *);
extern void MemoryCard_update(void *);
extern char *filmSave_getProductCode(void);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
/* matching device: a renamed memcpy keeps the calls, the compiler would copy inline. */
extern void *copy_bytes(void *, const void *, unsigned int) asm("memcpy");
extern void *memset(void *, int, unsigned int);
extern void MemoryCard_setFolder(void *, char *);
extern void MemoryCard_write(void *, const char *, void *, int);
extern SlotInfo *filmSave_getInstance(int);
extern void *filmEffect_getInstance(int);
extern void FilmEffect_drawColor(void *, int, float, float, float, float);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void filmSave_showSaveFailed(void);
extern void filmSave_writeRecord(void);

/* matching device: repeat the initialization guard at each request access. */
static inline void ensure_request(void) {
    if (!D_0072C798) {
        MemoryCard_construct(D_00771530);
        D_0072C798 = 1;
    }
}

/* matching device: take the request address after checking initialization. */
static inline SaveRequest *request(void) {
    ensure_request();
    return (SaveRequest *)D_00771530;
}

/* Full width Shift JIS letters: every character is 0x82 and one more byte. */
#define PUT_WIDE(i, code) \
    (D_0072ECB8.title[(i) * 2] = 0x82, D_0072ECB8.title[(i) * 2 + 1] = (code))

/* Copies one of the title tables and adds the two digits of the slot number. */
#define APPEND(code) (D_0072ECB8.title[D_0072F080++] = (code))

#define TITLE_FROM(text, line) do { \
    for (D_0072F080 = 0; D_0072F080 < (int)sizeof(text); D_0072F080++) \
        D_0072ECB8.title[D_0072F080] = text[D_0072F080]; \
    APPEND(0x82); \
    APPEND(D_006319A0[(filmSave_getInstance(0)->slot + 1) / 10]); \
    APPEND(0x82); \
    APPEND(D_006319A0[(filmSave_getInstance(0)->slot + 1) % 10]); \
    D_0072ECB8.newline = (line); \
} while (0)

#ifdef VERSION_SCPS_15096
#define PUT_SJIS(i, code) \
    (D_0072ECB8.title[(i) * 2] = (code) >> 8, D_0072ECB8.title[(i) * 2 + 1] = (code) & 0xFF)

/* Writes the description that the browser of the console needs: the title of the save in wide letters with its number,
 * colors and light. */
void filmSave_writeIconInfo(void) {
    char path[256];
    int slot;
    if (start(cinema())) {
        D_0072F07C = 0;
        memset(&D_0072ECB8, 0, sizeof(D_0072ECB8));
        copy_bytes(D_0072ECB8.magic, D_006C5CC0, 4);
        /* Saru Cinema Save Data in Shift JIS, followed by the two slot digits. */
        PUT_SJIS(0, 0x8354);
        PUT_SJIS(1, 0x838B);
        PUT_SJIS(2, 0x8356);
        PUT_SJIS(3, 0x836C);
        PUT_SJIS(4, 0x837D);
        PUT_SJIS(5, 0x835A);
        PUT_SJIS(6, 0x815B);
        PUT_SJIS(7, 0x8375);
        PUT_SJIS(8, 0x8366);
        PUT_SJIS(9, 0x815B);
        PUT_SJIS(10, 0x835E);
        PUT_WIDE(11, D_006319A0[(filmSave_getInstance(0)->slot + 1) / 10]);
        PUT_WIDE(12, D_006319A0[(filmSave_getInstance(0)->slot + 1) % 10]);
        D_0072ECB8.newline = 22;
        D_0072ECB8.opacity = 0x40;
        copy_bytes(D_0072ECB8.background, D_006318E0, sizeof(D_006318E0));
        copy_bytes(D_0072ECB8.light_direction, D_00631920, sizeof(D_00631920));
        copy_bytes(D_0072ECB8.light_color, D_00631950, sizeof(D_00631950));
        copy_bytes(D_0072ECB8.ambient, D_00631980, sizeof(D_00631980));
        strcpy(D_0072ECB8.icon_view, D_00631990[0]);
        strcpy(D_0072ECB8.icon_copy, D_00631990[1]);
        strcpy(D_0072ECB8.icon_delete, D_00631990[2]);
        slot = filmSave_getInstance(0)->slot + 10;
        sprintf(path, D_006C5C38, slot);
        MemoryCard_setFolder(request(), path);
        MemoryCard_write(request(), D_006C5C48, &D_0072ECB8, sizeof(D_0072ECB8));
    }
    if (in_phase(cinema(), 0)) {
        MemoryCard_update(request());
        if (request()->mode != 2 || request()->count)
            D_0072F07C = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072F07C)
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
        else if (request()->result >= 0)
            CinemaState_setNext(cinema(), filmSave_writeRecord);
        else
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
    }
}
#undef PUT_SJIS
#else
/* Writes the description that the browser of the console needs: the title of the save in wide letters with its number,
 * colors and light. */
void filmSave_writeIconInfo(void) {
    char path[256];
    int slot;
    if (start(cinema())) {
        D_0072F07C = 0;
        memset(&D_0072ECB8, 0, sizeof(D_0072ECB8));
        copy_bytes(D_0072ECB8.magic, D_006C5CC0, 4);
        if (language_isEuropean) {
            if (language_current == 6)
                TITLE_FROM(D_006319B0, 22);
            else if (language_current == 7)
                TITLE_FROM(D_006319E0, 24);
            else if (language_current == 8)
                TITLE_FROM(D_00631A08, 22);
#ifdef VERSION_SCES_53642
            else if (language_current == 5)
                TITLE_FROM(D_PAL_00631DC0, 30);
            else if (language_current == 4)
                TITLE_FROM(D_PAL_00631DE0, 24);
#endif
            else
                TITLE_FROM(ENGLISH_TITLE, 26);
        } else if (language_current == 14) {
            /* SARUCINEMADATA */
            PUT_WIDE(0, 0x72);
            PUT_WIDE(1, 0x60);
            PUT_WIDE(2, 0x71);
            PUT_WIDE(3, 0x74);
            PUT_WIDE(4, 0x62);
            PUT_WIDE(5, 0x68);
            PUT_WIDE(6, 0x6D);
            PUT_WIDE(7, 0x64);
            PUT_WIDE(8, 0x6C);
            PUT_WIDE(9, 0x60);
            PUT_WIDE(10, 0x63);
            PUT_WIDE(11, 0x60);
            PUT_WIDE(12, 0x73);
            PUT_WIDE(13, 0x60);
            PUT_WIDE(14, D_006319A0[(filmSave_getInstance(0)->slot + 1) / 10]);
            PUT_WIDE(15, D_006319A0[(filmSave_getInstance(0)->slot + 1) % 10]);
            D_0072ECB8.newline = 20;
        } else if (language_current == 2) {
            /* MonkeyMoviedata */
            PUT_WIDE(0, 0x6C);
            PUT_WIDE(1, 0x8F);
            PUT_WIDE(2, 0x8E);
            PUT_WIDE(3, 0x8B);
            PUT_WIDE(4, 0x85);
            PUT_WIDE(5, 0x99);
            PUT_WIDE(6, 0x6C);
            PUT_WIDE(7, 0x8F);
            PUT_WIDE(8, 0x96);
            PUT_WIDE(9, 0x89);
            PUT_WIDE(10, 0x85);
            PUT_WIDE(11, 0x84);
            PUT_WIDE(12, 0x81);
            PUT_WIDE(13, 0x94);
            PUT_WIDE(14, 0x81);
            PUT_WIDE(15, D_006319A0[(filmSave_getInstance(0)->slot + 1) / 10]);
            PUT_WIDE(16, D_006319A0[(filmSave_getInstance(0)->slot + 1) % 10]);
            D_0072ECB8.newline = 22;
        } else {
            /* SaruCinemaSaveData */
            PUT_WIDE(0, 0x72);
            PUT_WIDE(1, 0x81);
            PUT_WIDE(2, 0x92);
            PUT_WIDE(3, 0x95);
            PUT_WIDE(4, 0x62);
            PUT_WIDE(5, 0x89);
            PUT_WIDE(6, 0x8E);
            PUT_WIDE(7, 0x85);
            PUT_WIDE(8, 0x8D);
            PUT_WIDE(9, 0x81);
            PUT_WIDE(10, 0x72);
            PUT_WIDE(11, 0x81);
            PUT_WIDE(12, 0x96);
            PUT_WIDE(13, 0x85);
            PUT_WIDE(14, 0x63);
            PUT_WIDE(15, 0x81);
            PUT_WIDE(16, 0x94);
            PUT_WIDE(17, 0x81);
            PUT_WIDE(18, D_006319A0[(filmSave_getInstance(0)->slot + 1) / 10]);
            PUT_WIDE(19, D_006319A0[(filmSave_getInstance(0)->slot + 1) % 10]);
            D_0072ECB8.newline = 20;
        }
        D_0072ECB8.opacity = 0x40;
        copy_bytes(D_0072ECB8.background, D_006318E0, sizeof(D_006318E0));
        copy_bytes(D_0072ECB8.light_direction, D_00631920, sizeof(D_00631920));
        copy_bytes(D_0072ECB8.light_color, D_00631950, sizeof(D_00631950));
        copy_bytes(D_0072ECB8.ambient, D_00631980, sizeof(D_00631980));
        strcpy(D_0072ECB8.icon_view, D_00631990[0]);
        strcpy(D_0072ECB8.icon_copy, D_00631990[1]);
        strcpy(D_0072ECB8.icon_delete, D_00631990[2]);
        slot = filmSave_getInstance(0)->slot + 10;
        sprintf(path, D_006C5C38, filmSave_getProductCode(), slot);
        MemoryCard_setFolder(request(), path);
        MemoryCard_write(request(), D_006C5C48, &D_0072ECB8, sizeof(D_0072ECB8));
    }
    if (in_phase(cinema(), 0)) {
        MemoryCard_update(request());
        if (request()->mode != 2 || request()->count)
            D_0072F07C = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072F07C)
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
        else if (request()->result >= 0)
            CinemaState_setNext(cinema(), filmSave_writeRecord);
        else
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
    }
}
#endif
