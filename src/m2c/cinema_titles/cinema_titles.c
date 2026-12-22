/* matching device: -fno-optimize-sibling-calls; register pin s4 */
#include "common.h"

typedef struct { s128 name[2]; } CinemaName;
extern void func_00371424(void *, CinemaName *, int);
extern void *func_002716BC(void);

typedef struct {
    char title[32], unknown[32], director[32];
    int ids[4];
    int extra[6];
} CinemaTitleEntry;

extern CinemaTitleEntry D_00631AF8[];
extern u8 func_0012FF24(void *, int);

CinemaTitleEntry *func_0012FE40(void *owner, int id) {
    int i, j;
    for (i = 0; i < 22; i++) {
        if (func_0012FF24(owner, i)) {
            for (j = 0; j < 4; j++) {
                if (id == D_00631AF8[i].ids[j])
                    return &D_00631AF8[i];
            }
        }
    }
    return 0;
}

extern char D_006C7690[], D_0072FA00[];
extern CinemaName D_0072F700[];
extern void func_001E8728(char *, char *, char *, int);
extern int func_0042C44C(const char *, const char *);

void func_00130268(void *owner, const char *title) {
    int i;
    /* Retail probes 24 addresses even though only 22 entries have title keys. */
    for (i = 0; i < 24; i++) {
        /* The Japanese version compares the title itself and goes on after a hit; the later versions look its text up. */
#ifdef VERSION_SCPS_15096
        if (!func_0042C44C(D_00631AF8[i].title, title)) {
            func_00371424(func_002716BC(), &D_0072F700[i], 1);
        }
#else
        func_001E8728(D_006C7690, D_00631AF8[i].title, D_0072FA00, 64);
        if (!func_0042C44C(D_0072FA00, title)) {
            func_00371424(func_002716BC(), &D_0072F700[i], 1);
            break;
        }
#endif
    }
}

typedef struct {
    u8 tag[4];
    char title[64], director[32];
    short ids[4];
    u8 enabled, pad6D[2], value;
    u8 first, second;
    short extra[4];
    u8 pad7A, mode, options[4], flags[6], index;
    u8 pad87[0x79];
} CinemaRecord;

typedef struct {
    int pad, count, unknown;
    CinemaRecord *records;
} CinemaCatalog;

extern char D_0072FA40[];
extern CinemaName D_006C7980;
extern int func_0042BE90(char *, const char *, ...);
extern int func_003713F8(void *, CinemaName *);

void func_00130318(CinemaCatalog *owner) {
#ifdef VERSION_SCPS_15096
    /* matching device: here the catalog is in s3 and the byte offset of its current record in s4. */
    register CinemaCatalog *catalog asm("s3") = owner;
#else
    /* Retail keeps the catalog in s4 and the byte offset of its current record in s5. */
    register CinemaCatalog *catalog asm("s4") = owner;
#endif
    int count = catalog->count;
    int i;
    for (i = 0; i < 24; i++) {
        if (func_0012FF24(catalog, i) == 1) {
            void *text;
            CinemaName key;
            catalog->records[count].tag[0] = 's';
            catalog->records[count].tag[1] = '0';
            catalog->records[count].tag[2] = 5;
            catalog->records[count].tag[3] = 0;
#ifdef VERSION_SCPS_15096
            func_0042BE90(catalog->records[count].title, D_00631AF8[i].title);
#else
            func_001E8728(D_006C7690, D_00631AF8[i].title, D_0072FA40, 64);
            func_0042BE90(catalog->records[count].title, D_0072FA40);
#endif
            func_0042BE90(catalog->records[count].director, D_00631AF8[i].director);
            catalog->records[count].ids[0] = D_00631AF8[i].ids[0];
            catalog->records[count].ids[1] = D_00631AF8[i].ids[1];
            catalog->records[count].ids[2] = D_00631AF8[i].ids[2];
            catalog->records[count].ids[3] = D_00631AF8[i].ids[3];
            catalog->records[count].enabled = 1;
            catalog->records[count].value = 0;
            catalog->records[count].first = D_00631AF8[i].extra[4];
            catalog->records[count].second = D_00631AF8[i].extra[5];
            catalog->records[count].extra[0] = D_00631AF8[i].extra[0];
            catalog->records[count].extra[1] = D_00631AF8[i].extra[1];
            catalog->records[count].extra[2] = D_00631AF8[i].extra[2];
            catalog->records[count].extra[3] = D_00631AF8[i].extra[3];
            catalog->records[count].options[0] = D_00631AF8[i].extra[5];
            catalog->records[count].options[1] = D_00631AF8[i].extra[5];
            catalog->records[count].options[2] = D_00631AF8[i].extra[5];
            catalog->records[count].options[3] = D_00631AF8[i].extra[5];
            text = func_002716BC();
            key = D_006C7980;
            if (func_003713F8(text, &key) == 2)
                catalog->records[count].mode = 3;
            else
                catalog->records[count].mode = 0;
            catalog->records[count].flags[0] = 0;
            catalog->records[count].flags[1] = 0;
            catalog->records[count].flags[2] = 0;
            catalog->records[count].flags[3] = 0;
            catalog->records[count].flags[4] = 0;
            catalog->records[count].flags[5] = 0;
            catalog->records[count].index = i;
            count++;
        }
    }
    catalog->count = count;
}
