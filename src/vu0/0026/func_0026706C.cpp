/* matching device: -mvu0-use-vf1-vf31 makes the VU registers available for the identity rows. */
#include "common.h"

struct File { void *entries; };
extern "C" {
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C();
s32 func_00252BC4(void **, File *, const char *, const char *);
}

struct Reader { void *table; u8 pad[12]; };
struct List { void *items; };
struct Entry { const char *name; s32 other, value, size; };
struct Name { s128 lo, hi; };
extern "C" {
s32 func_0024DBAC(File *);
s32 func_0024DC68(File *);
void func_0024DC54(File *);
/* matching device: the second argument is passed as a word here; the matched definition takes a pointer. */
void func_0026DD4C(Reader *, s32);
void func_0026D030(List *);
void func_0026DF38(Reader *, const char *, List *);
s32 func_0026D120(List *);
Entry *func_0026D214(List *, s32);
void func_0026D0D0(List *);
void func_0026DDC8(Reader *);
void Octaword_fromText(Name *, const char *);
}

#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));
struct Matrix { s128 x, y, z, w; };
struct Data { u8 pad[0x44]; s32 id, gap[2]; f32 x, y, z, w; };
struct Handle { u8 pad[0x32], active, flag; };
struct Record { u8 pad[20]; };
struct Vector { Record **first, **last, **limit; };
struct Frame {
    Name name;
    Reader reader;
    Matrix first, second;
    Record *record;
    File file;
    List list;
};
extern "C" {
void *func_00281870();
void *func_0028197C(void *, Name *);
void func_0027CE10(void *);
void func_00441F40(Matrix *);
void func_00240ADC(Record *, s32, Matrix *);
void func_00514198(Vector *, Record **, Record **);
/* matching device: the result is only tested here; the matched definition returns a pointer to the text. */
s32 func_0026DDF4(Entry *, const char *);
/* matching device: the name and matrix are pointers here; the matched definition takes references. */
Handle *func_0027F8CC(void *, Name *, Matrix *, s32);
/* matching device: the first argument is a pointer here; the matched definition takes a word. */
void func_0026B524(Handle *, s32);
/* matching device: the last argument is passed as a word here; the matched definition takes a pointer. */
void func_0027FF84(void *, Name *, s32);
void func_0027D5E4(void *);
/* matching device: the second argument is passed as a word here; the matched definition takes a pointer. */
void func_0027D5FC(void *, s32);
/* matching device: this call passes a second value; the matched definition declares only the group. */
void func_002810DC(void *, s32);
/* matching device: this call passes a second value; the matched definition declares only the group. */
void func_002810F4(void *, s32);
void func_0027EFE4(void *, s32);
/* matching device: the second to fourth arguments are pointers here; the matched definition takes words. */
void func_002814A0(void *, Data *, Data *, u8 *, s32, s128, s128);
extern Vector D_006496E0;
extern Name D_006ECD10;
extern const char D_006ECD30[], D_006ECD38[], D_006ECD40[], D_006ECD48[];
extern const char D_006ECD50[], D_006ECD58[], D_006ECD60[], D_006ECD68[];
extern const char D_006ECD70[], D_006ECD78[], D_006ECD80[], D_006ECD88[], D_006ECD98[];
}

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 holds the unit W vector that forms the basis. */
register Vec unit asm("vf0");

static inline void setIdentity(Matrix &matrix)
{
    Pair zero = (Pair)(s128)0;
    /* matching device: the rows are held as quadwords, which orders the row stores as in the game. */
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 y = (u128)__builtin_mips5900_pcpyud((Pair)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    matrix.w = w;
    matrix.x = x;
    matrix.y = y;
    matrix.z = z;
}

static inline void makeIdentity(Matrix &matrix, Matrix &copy)
{
    func_00441F40(&matrix);
    setIdentity(matrix);
    copy = matrix;
}

/* Loads a scene description: for each group in the file it reads eight lists of entries and registers them. */
extern "C" void func_0026706C(const char *path)
{
    Frame f;
    func_0024DA28(&f.file);
    func_00252BC4(func_00252E1C(), &f.file, path, D_006ECD30);
    void *table = func_00281870();
    f.name = D_006ECD10;
    void *group = func_0028197C(table, &f.name);
    func_0027CE10(group);
    for (; !func_0024DBAC(&f.file); func_0024DC54(&f.file)) {
        func_0026DD4C(&f.reader, func_0024DC68(&f.file));
        func_0026D030(&f.list);
        func_0026DF38(&f.reader, D_006ECD38, &f.list);
        for (s32 i = 0; i < func_0026D120(&f.list); ++i) {
            s32 data = func_0026D214(&f.list, i)->value;
            Record *p = new Record;
            /* matching device: written out here; through the helper's references the address of the copy is ready too
               early. */
            func_00441F40(&f.second);
            setIdentity(f.second);
            f.first = f.second;
            func_00240ADC(p, data, &f.first);
            f.record = p;
            Record **last = D_006496E0.last;
            if (last != D_006496E0.limit) {
                if (last) *last = p;
                D_006496E0.last = last + 1;
            } else {
                func_00514198(&D_006496E0, last, &f.record);
            }
        }
        func_0026DF38(&f.reader, D_006ECD40, &f.list);
        for (s32 i = 0; i < func_0026D120(&f.list); ++i) {
            if (func_0026DDF4(func_0026D214(&f.list, i), D_006ECD78)) {
                s32 flag = func_0026DDF4(func_0026D214(&f.list, i), D_006ECD80) != 0;
                Octaword_fromText(&f.name, func_0026D214(&f.list, i)->name);
                makeIdentity(f.first, f.second);
                Handle *p = func_0027F8CC(group, &f.name, &f.second, flag);
                p->active = 1;
                if (func_0026DDF4(func_0026D214(&f.list, i), D_006ECD88))
                    func_0026B524(p, 11);
                if (!func_0026DDF4(func_0026D214(&f.list, i), D_006ECD98))
                    p->flag = 0;
            }
        }
        func_0026DF38(&f.reader, D_006ECD48, &f.list);
        for (s32 i = 0; i < func_0026D120(&f.list); ++i) {
            Octaword_fromText(&f.name, func_0026D214(&f.list, i)->name);
            func_0027FF84(group, &f.name, func_0026D214(&f.list, i)->value);
        }
        func_0026DF38(&f.reader, D_006ECD50, &f.list);
        if (func_0026D120(&f.list) > 0) {
            func_0027D5E4(group);
            for (s32 i = 0; i < func_0026D120(&f.list); ++i)
                func_0027D5FC(group, func_0026D214(&f.list, i)->value);
        }
        func_0026DF38(&f.reader, D_006ECD58, &f.list);
        for (s32 i = 0; i < func_0026D120(&f.list); ++i)
            func_002810DC(group, func_0026D214(&f.list, i)->value);
        func_0026DF38(&f.reader, D_006ECD60, &f.list);
        for (s32 i = 0; i < func_0026D120(&f.list); ++i)
            func_002810F4(group, func_0026D214(&f.list, i)->value);
        func_0026DF38(&f.reader, D_006ECD68, &f.list);
        for (s32 i = 0; i < func_0026D120(&f.list); ++i)
            func_0027EFE4(group, func_0026D214(&f.list, i)->value);
        func_0026DF38(&f.reader, D_006ECD70, &f.list);
        for (s32 i = 0; i < func_0026D120(&f.list); ++i) {
            Data *p = (Data *)func_0026D214(&f.list, i)->value;
            s128 zero = m2c_ee_ppacw_bits(0.0f, 0.0f);
            f32 x = p->x, y = p->y, z = p->z, w = p->w;
            s128 xy = m2c_ee_ppacw(zero, m2c_ee_ppacw_bits(y, x));
            s128 zw = m2c_ee_ppacw(zero, m2c_ee_ppacw_bits(w, z));
            func_002814A0(group, p, p, (u8 *)p + 0x20, p->id, xy, zw);
        }
        func_0026D0D0(&f.list);
        func_0026DDC8(&f.reader);
    }
    func_0024DAC0(&f.file);
}
