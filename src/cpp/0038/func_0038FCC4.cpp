#include "common.h"
extern "C" int strcmp(const char *, const char *);

struct File { u8 pad[16]; };
struct Reader { u8 pad[16]; };
struct List { s32 pad; s32 index; s32 rest[2]; };
struct Entry { char *name; s32 pad; s32 value; };

extern "C" {
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C(void);
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_0024DC84(File *, const char *);
void func_0026DD4C(Reader *, s32);
void func_0026D030(List *);
void func_0026DF38(Reader *, const char *, List *);
s32 func_0026D120(List *);
s32 func_0026D214(List *, s32);
void func_0026D0D0(List *);
void func_0026DDC8(Reader *);
extern char D_0071E208[], D_0071E210[];
}

static inline bool Done(const List &list, s32 n) { return list.index >= n; }

extern "C" s32 func_0038FCC4(void *self, const char *name, const char *path, const char *key)
{
    Reader reader;
    List list;
    File file;
    s32 result = 0;
    func_0024DA28(&file);
    func_00252BC4(func_00252E1C(), &file, path, D_0071E208);
    /* matching device: preserve argument preparation order. */
    register File *source asm("a0") = &file;
    const char *field = key;
    __asm__("" : "+r"(source));
    func_0026DD4C(&reader, func_0024DC84(source, field));
    const char *section = D_0071E210;
    func_0026D030(&list);
    list.index = 0;
    func_0026DF38(&reader, section, &list);
    for (; !Done(list, func_0026D120(&list)); list.index++) {
        Entry *p = (Entry *)func_0026D214(&list, list.index);
        if (strcmp(name, p->name) == 0) {
            result = ((Entry *)func_0026D214(&list, list.index))->value;
            break;
        }
    }
    func_0026D0D0(&list);
    func_0026DDC8(&reader);
    func_0024DAC0(&file);
    return result;
}
