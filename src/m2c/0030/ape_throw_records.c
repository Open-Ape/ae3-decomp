typedef struct { int words[8]; } Key;
typedef struct { int record; unsigned short left, right; } Team;
typedef struct {
    void *vtable;
    int reserved[2];
    Team teams[5];
} Object;

extern char ApeThrowRanking_vtable[], D_00703E70[], D_00703E80[];
extern int sprintf(char *, const char *, ...);
extern void *getGameValues(void);
extern void Octaword_fromText(Key *, const char *);
extern void Variables_setNumber(void *, Key *, int);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    char name[32];
    Key key;
    int i, pair;
    char *row;
    void *archive, *second;

    p->vtable = ApeThrowRanking_vtable;
    for (i = 0; i < 5; i++) {
        sprintf(name, D_00703E70, i + 1);
        archive = getGameValues();
        Octaword_fromText(&key, name);
        /* Keep the eight-byte stride separate from the 12-byte header. */
        row = (char *)p + (i << 3);
        Variables_setNumber(archive, &key, ((Team *)(row + 12))->record);
        sprintf(name, D_00703E80, i + 1);
        pair = ((Team *)(row + 12))->left | ((unsigned)((Team *)(row + 12))->right << 16);
        second = getGameValues();
        Octaword_fromText(&key, name);
        Variables_setNumber(second, &key, pair);
    }
}

/* Copy for derived classes: writes the five best throws and their teams back into the saved game values. */
void ApeThrowRanking_destruct_base(Object *p)
{
    destroy(p);
}

/* Writes the five best throws and their teams back into the saved game values when Ape Throw ends. */
void ApeThrowRanking_destruct(Object *p)
{
    destroy(p);
}

/* Writes the ranking back into the saved game values and frees its memory. */
void ApeThrowRanking_delete(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
