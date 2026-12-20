#include "common.h"

/* Handle layouts follow the constructors and the 16-byte table stride. */
struct File { void *entries; u8 pad[12]; };
struct Reader { void *table; u8 pad[12]; };
struct List { void *items; s32 index; u8 pad[8]; };
struct Entry { const char *name; s32 field4; s32 value; s32 fieldC; };

extern "C" {
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C();
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_0024DC84(File *, const char *);
void func_0026DD4C(Reader *, s32);
void func_0026D030(List *);
void func_0026DF38(Reader *, const char *, List *);
s32 func_0026D120(List *);
Entry *func_0026D214(List *, s32);
void func_0026D0D0(List *);
void func_0026DDC8(Reader *);
s32 strcmp(const char *, const char *);
}

static inline bool done(const List &list, s32 count) { return list.index >= count; }

struct Picture { u8 data[0x18]; };
extern "C" {
s32 func_0024DBAC(File *);
const char *func_0024DBEC(File *);
void func_0024DC54(File *);
s32 func_0024DC68(File *);
const char *func_002559A0();
void _ZN8Ipicture10initializeEii(Picture *, s32, s32);
void func_0018B740();
extern Picture D_0063F1B0[2];
extern s32 D_0063F1E0, D_0063F1E4, D_0063F1F0[10];
extern f32 D_0063F1E8;
extern const char D_006D0A80[], D_006D0A88[], D_006D0A98[];
}

extern "C" void func_0018B840()
{
    Reader reader;
    List list;
    File file;
    func_0024DA28(&file);
    void **mgr = func_00252E1C();
    func_00252BC4(mgr, &file, func_002559A0(), D_006D0A80);
    for (; !func_0024DBAC(&file); func_0024DC54(&file)) {
        if (strcmp(D_006D0A88, func_0024DBEC(&file)) == 0) {
            func_0026DD4C(&reader, func_0024DC68(&file));
            func_0026D030(&list);
            list.index = 0;
            func_0026DF38(&reader, D_006D0A98, &list);
            for (s32 i = 0; i < 10 && !done(list, func_0026D120(&list)); i++) {
                D_0063F1F0[i] = func_0026D214(&list, list.index)->value;
                list.index++;
            }
            func_0026D0D0(&list);
            func_0026DDC8(&reader);
            break;
        }
    }
    for (s32 i = 0; i < 2; i++)
        _ZN8Ipicture10initializeEii(&D_0063F1B0[i], 512, 448);
    D_0063F1E0 = D_0063F1E4 = 0;
    func_0018B740();
    D_0063F1E0 ^= 1;
    func_0018B740();
    D_0063F1E0 ^= 1;
    D_0063F1E8 = 1.0f;
    func_0024DAC0(&file);
}
