/* matching device: -fno-optimize-sibling-calls; register pin s4 */
#include "common.h"

typedef struct { s128 name[2]; } CinemaName;
extern void Variables_setNumber(void *, CinemaName *, int);
extern void *getGameValues(void);

typedef struct {
    char title[32], unknown[32], director[32];
    int ids[4];
    int extra[6];
} CinemaTitleEntry;

extern CinemaTitleEntry D_00631AF8[];
extern u8 FilmList_isSetUnlocked(void *, int);

/* Ready-made film in which the monkey with this number acts, if that film is unlocked; the actor selection shows its
 * title. 0 if none. */
CinemaTitleEntry *FilmList_findReadyMadeFilmWithMonkey(void *owner, int id) {
    int i, j;
    for (i = 0; i < 22; i++) {
        if (FilmList_isSetUnlocked(owner, i)) {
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
extern void text_copy(char *, char *, char *, int);
extern int strcmp(const char *, const char *);

/* Remembers that the ready-made film with this title was watched; called when the theater starts a film that is not
 * the player's own. */
void FilmList_markShown(void *owner, const char *title) {
    int i;
    /* Retail probes 24 addresses even though only 22 entries have title keys. */
    for (i = 0; i < 24; i++) {
        /* The Japanese version compares the title itself and goes on after a hit; the later versions look its text up. */
#ifdef VERSION_SCPS_15096
        if (!strcmp(D_00631AF8[i].title, title)) {
            Variables_setNumber(getGameValues(), &D_0072F700[i], 1);
        }
#else
        text_copy(D_006C7690, D_00631AF8[i].title, D_0072FA00, 64);
        if (!strcmp(D_0072FA00, title)) {
            Variables_setNumber(getGameValues(), &D_0072F700[i], 1);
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
extern int sprintf(char *, const char *, ...);
extern int Variables_getNumber(void *, CinemaName *);

/* Adds every unlocked ready-made film with title, director, actors and settings to the end of the list, when studio or
 * theater opens. */
void FilmList_addReadyMadeFilms(CinemaCatalog *owner) {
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
        if (FilmList_isSetUnlocked(catalog, i) == 1) {
            void *text;
            CinemaName key;
            catalog->records[count].tag[0] = 's';
            catalog->records[count].tag[1] = '0';
            catalog->records[count].tag[2] = 5;
            catalog->records[count].tag[3] = 0;
#ifdef VERSION_SCPS_15096
            sprintf(catalog->records[count].title, D_00631AF8[i].title);
#else
            text_copy(D_006C7690, D_00631AF8[i].title, D_0072FA40, 64);
            sprintf(catalog->records[count].title, D_0072FA40);
#endif
            sprintf(catalog->records[count].director, D_00631AF8[i].director);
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
            text = getGameValues();
            key = D_006C7980;
            if (Variables_getNumber(text, &key) == 2)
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
