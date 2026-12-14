#include "common.h"

struct Entry {
    const char *key;
    s32 kind;
    s32 value;
    s32 extra;
};
struct Reader { s32 w[4]; };
struct List;
struct BdIter;

extern "C" {
extern char D_0071ECB8[], D_0071ECC0[], D_0071ECD0[];
extern char D_0071ECD8[], D_0071ECF0[], D_0071ED08[], D_0071ED18[];
extern char D_0071ED28[], D_0071ED38[], D_0071ED48[], D_0071ED58[];
void func_0024DA28(BdIter *) throw();
void func_0024DAC0(BdIter *) throw();
void **func_00252E1C() throw();
void *func_002559A0() throw();
s32 func_00252BC4(s32 *, BdIter *, void *, const char *) throw();
s32 func_0024DC84(BdIter *, const char *) throw();
void func_0026DD4C(Reader *, s32 *) throw();
void func_0026D030(List *) throw();
void func_0026DF38(Reader *, const char *, List *) throw();
s32 func_0026D120(List *) throw();
s32 func_0026D214(List *, s32) throw();
void func_0026D0D0(List *) throw();
void func_0026DDC8(Reader *) throw();
s32 **func_005256DC(s32) throw();
void func_002B167C(s32 **, s32, s32, s32, s32, s32, s32, s32, s32) throw();
s32 strcmp(const char *, const char *) throw();
}

struct Vec;
struct BdIter {
    Vec *p;
    BdIter() { func_0024DA28(this); }
    ~BdIter() { func_0024DAC0(this); }
};
struct List {
    void *p;
    List() { func_0026D030(this); }
    ~List() { func_0026D0D0(this); }
};

struct B_0039AB04 {
    void *owner;
    bool active;
    f32 speed;
    s32 padC;
    bool visible;
    u8 pad11[0x33];
    f32 limit;
    u8 pad48[8];

    B_0039AB04(void *);
};

B_0039AB04::B_0039AB04(void *parent)
    : owner(parent), active(false), speed(2.0f), visible(false)
{
    s32 a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0;
    Reader reader;
    BdIter stream;
    BdIter *it = &stream;
    func_00252BC4((s32 *)func_00252E1C(), it, func_002559A0(), D_0071ECB8);
    s32 *data = (s32 *)func_0024DC84(it, D_0071ECC0);
    if (data) {
        func_0026DD4C(&reader, data);
        {
            List entries;
            List *list = &entries;
            func_0026DF38(&reader, D_0071ECD0, list);
            for (s32 i = 0; i < func_0026D120(list); ++i) {
                const char *key = ((Entry *)func_0026D214(list, i))->key;
                if (strcmp(key, D_0071ECD8) == 0)
                    a = ((Entry *)func_0026D214(list, i))->value;
                else if (strcmp(key, D_0071ECF0) == 0)
                    b = ((Entry *)func_0026D214(list, i))->value;
                else if (strcmp(key, D_0071ED08) == 0)
                    c = ((Entry *)func_0026D214(list, i))->value;
                else if (strcmp(key, D_0071ED18) == 0)
                    d = ((Entry *)func_0026D214(list, i))->value;
                else if (strcmp(key, D_0071ED28) == 0)
                    e = ((Entry *)func_0026D214(list, i))->value;
                else if (strcmp(key, D_0071ED38) == 0)
                    f = ((Entry *)func_0026D214(list, i))->value;
                else if (strcmp(key, D_0071ED48) == 0)
                    h = ((Entry *)func_0026D214(list, i))->value;
                else if (strcmp(key, D_0071ED58) == 0)
                    g = ((Entry *)func_0026D214(list, i))->value;
            }
        }
        func_0026DDC8(&reader);
    }
    func_002B167C(func_005256DC(0), a, b, c, d, e, f, g, h);
    limit = 4000.0f;
}

