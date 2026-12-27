#include "common.h"
typedef unsigned int size_t;

/* Build the five text colours and the GS RGBAQ word for the shadow. */
union Name { char s[32]; u128 q[2]; };
struct Entry { u8 pad[0x20]; s32 r, g, b; };
struct Db;

extern "C" {
extern const Name D_006DB590; /* "red" */
extern const Name D_006DB5B0; /* "green" */
extern const Name D_006DB5D0; /* "yellow" */
extern const Name D_006DB5F0; /* "blue" */
extern const Name D_006DB610; /* "white" */
extern char D_006DB630[];     /* "font_clut.exdb" */
extern char D_006DB640[];     /* "shadow" */
void *operator_new(size_t) throw() __attribute__((malloc));
void operator_delete(void *) throw();
s32 Exdbfont_clut_getTypeName() throw();
s32 configPool_findTable(const char *, s32) throw();
s32 Exdbfont_clut_findRow(Db *, const Name &) throw();
Name Octaword_fromText(const char *s) throw();
u64 gs_packRgbaq(s32, s32, s32, s32, f32) throw();
}

struct Ref {
    Db *db;
    Ref(const char *file) throw();
};

/* Only the first lookup during initial creation inlines the database open. */
struct FirstRef {
    Db *db;
    FirstRef(const char *file) throw()
    {
        Name scratch; /* matching device: reserve the first lookup's 32-byte temporary */
        db = (Db *)configPool_findTable(file, Exdbfont_clut_getTypeName());
    }
};

inline void *operator new(size_t, void *p) throw() { return p; }
static inline u32 rgb(Db *db, const Name &key)
{
    u32 b = (u32)((Entry *)Exdbfont_clut_findRow(db, key))->b << 16;
    s32 g = ((Entry *)Exdbfont_clut_findRow(db, key))->g;
    s32 r = ((Entry *)Exdbfont_clut_findRow(db, key))->r;
    return b | (g << 8) | r;
}

struct Palette {
    u32 col[5];
    u64 shadow;
    static void *operator new(size_t n) { return operator_new(n); }
    static void operator delete(void *p) { operator_delete(p); }
    Palette(bool first) throw()
    {
        Name key;
        key.q[0] = D_006DB590.q[0];
        key.q[1] = D_006DB590.q[1];
        col[0] = rgb(first ? FirstRef(D_006DB630).db : Ref(D_006DB630).db, key);
        key.q[0] = D_006DB5B0.q[0];
        key.q[1] = D_006DB5B0.q[1];
        col[1] = rgb(Ref(D_006DB630).db, key);
        key.q[0] = D_006DB5D0.q[0];
        key.q[1] = D_006DB5D0.q[1];
        col[2] = rgb(Ref(D_006DB630).db, key);
        key.q[0] = D_006DB5F0.q[0];
        key.q[1] = D_006DB5F0.q[1];
        col[3] = rgb(Ref(D_006DB630).db, key);
        key.q[0] = D_006DB610.q[0];
        key.q[1] = D_006DB610.q[1];
        col[4] = rgb(Ref(D_006DB630).db, key);
        u32 buf;
        Ref *p = new (&buf) Ref(D_006DB630);
        Db *sdb = p->db;
        Entry *e = (Entry *)Exdbfont_clut_findRow(sdb, Octaword_fromText(D_006DB640));
        shadow = gs_packRgbaq(e->b, e->g, e->r, 0x80, 1.0f);
    }
};

extern "C" {
extern Palette *D_0063F8E4;
}

static inline void reset()
{
    delete D_0063F8E4;
    D_0063F8E4 = new Palette(false);
}

/* Reads the colors of texts and of their shadow from font_clut.exdb, at the start and again when an area is restarted. */
extern "C" void fontColors_load()
{
    if (D_0063F8E4 == 0) {
        D_0063F8E4 = new Palette(true);
    } else {
        reset();
    }
}
