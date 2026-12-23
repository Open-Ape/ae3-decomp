typedef struct { int words[8]; } Key;
typedef struct { int record; unsigned short left, right; } Team;
typedef struct {
    void *vtable;
    int reserved[2];
    Team teams[5];
} Object;

extern char D_006B0AC0[], D_00703E70[], D_00703E80[];
extern int sprintf(char *, const char *, ...);
extern void *func_002716BC(void);
extern void Octaword_fromText(Key *, const char *);
extern void func_00371424(void *, Key *, int);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    char name[32];
    Key key;
    int i, pair;
    char *row;
    void *archive, *second;

    p->vtable = D_006B0AC0;
    for (i = 0; i < 5; i++) {
        sprintf(name, D_00703E70, i + 1);
        archive = func_002716BC();
        Octaword_fromText(&key, name);
        /* Keep the eight-byte stride separate from the 12-byte header. */
        row = (char *)p + (i << 3);
        func_00371424(archive, &key, ((Team *)(row + 12))->record);
        sprintf(name, D_00703E80, i + 1);
        pair = ((Team *)(row + 12))->left | ((unsigned)((Team *)(row + 12))->right << 16);
        second = func_002716BC();
        Octaword_fromText(&key, name);
        func_00371424(second, &key, pair);
    }
}

void func_00305210(Object *p)
{
    destroy(p);
}

void func_00305308(Object *p)
{
    destroy(p);
}

void func_00305400(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
