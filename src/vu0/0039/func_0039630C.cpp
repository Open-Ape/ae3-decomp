/* matching device: -mvu0-use-vf1-vf31 enables the vector transforms. */
#include "common.h"
#include "m2c_ee_packed.h"

struct File { void *entries; };
extern "C" {
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C();
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_0024DC84(File *, const char *);
s32 func_0024DC9C(File *, const char *);
s32 func_00252C18(void **);
s32 func_00252B3C(void **, const char *, s32, s32);
void func_00252B8C(void **, const char *);
void func_001E825C(s32, s32, const char *, s32);
}

struct Reader { void *table; u8 pad[12]; };
struct List { void *items; };
struct Entry { const char *name; s32 other, value, size; };
struct Name { s128 lo, hi; };
struct Group { u32 field0, field4; };
struct Clip { s32 pad[2]; f32 end; };
struct Item { u8 pad[0x2C]; f32 start, end; u8 gap[0x54]; Clip **resource; };
extern "C" {
s32 func_0024DBAC(File *);
s32 func_0024DC68(File *);
s32 func_0024DBD0(File *);
const char *func_0024DBEC(File *);
void func_0024DC54(File *);
void func_00252C38(void **);
void func_0026DD4C(Reader *, s32);
void func_0026D030(List *);
void func_0026DF38(Reader *, const char *, List *);
s32 func_0026D120(List *);
Entry *func_0026D214(List *, s32);
void func_0026D0D0(List *);
void func_0026DDC8(Reader *);
void func_0026DF50(Reader *);
s32 strcmp(const char *, const char *);
void func_00288498(s32, s32, s32);
void func_0035AB88(Name *, const char *);
void func_002A8A74(Group *);
/* matching device: this caller passes the name, value and slot; the matched definition names only the object. */
Item *func_002A8DF4(Group *, const Name *, s32, s32);
Item *func_002A8F60(Group *, const Name *);
void func_002A8930(Item *, s32);
void func_0038D280(void *);
}

typedef int Words __attribute__((vector_size(16)));
static inline int equal(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    int result;
    /* matching device: pack the word masks and test that all four lanes agree. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool same(const Name &a, const Name &b)
{
    return equal(a.lo, b.lo) && equal(a.hi, b.hi);
}

typedef float Vec __attribute__((vector_size(16)));
struct Frame { Name name; Reader reader; Name target; char buf[64]; Name key; File file; List list; };
extern "C" {
/* matching device: this caller passes the object; the matched definition takes no arguments. */
void func_003A5FA0(void *);
void func_003A6A98(void *, s128);
void func_00394F14(void *);
void func_0028FA34(s32, Name *, f32, f32);
const char *func_002559A0();
Name *func_00207F78();
void func_0038E364(void *, s32);
/* matching device: this caller also passes a name in a1. */
void func_002A89A0(Item *, const char *, f32);
s32 sprintf(char *, const char *, ...);
extern Name D_0071E8B0;
extern const char D_0071E8D0[], D_0071E8D8[], D_0071E8E8[], D_0071E8F0[];
extern const char D_0071E8F8[], D_0071E900[], D_0071E908[], D_0071E918[], D_0071E928[], D_0071E938[];
}

static inline s128 transform(u8 *self, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, (*(Vec *)(self + 0x930)), v, 1, (*(Vec *)(self + 0x930)));
    acc = __builtin_mips5900_vmaddbc(15, acc, (*(Vec *)(self + 0x940)), v, 2, (*(Vec *)(self + 0x940)));
    acc = __builtin_mips5900_vmaddbc(15, acc, (*(Vec *)(self + 0x950)), v, 4, (*(Vec *)(self + 0x950)));
    return (s128)__builtin_mips5900_vmaddbc(15, acc, (*(Vec *)(self + 0x960)), v, 8, (*(Vec *)(self + 0x960)));
}

extern "C" void func_0039630C(u8 *self)
{
    Frame f;
    *(s32 *)(self + 0xA34) = 0;
    self[0xA24] = 1;
    *(s32 *)(self + 0xD90) = 30;
    func_003A5FA0(self);
    func_003A6A98(self, transform(self, *(Vec *)(self + 0xCC0)));
    func_00394F14(self);
    {
        /* matching device: the address and then the second half share one register,
           and the halves are stored as float vectors to keep the store order. */
        register const Words *source asm("$14") = (const Words *)&D_0071E8B0;
        Words lo = *(const Words *)&D_0071E8B0;
        register Words hi asm("$14") = source[1];
        *(s32 *)(self + 0xA28) = 2;
        ((Vec *)&f.name)[0] = (Vec)lo;
        ((Vec *)&f.name)[1] = (Vec)hi;
        func_0028FA34(0, &f.name, 1.0f, 1.0f);
    }
    func_00288498(24, 16, 32);
    func_0024DA28(&f.file);
    void **mgr = func_00252E1C();
    func_00252BC4(mgr, &f.file, func_002559A0(), D_0071E8D0);
    s32 data = func_0024DC84(&f.file, D_0071E8D8);
    if (data) {
        func_0026DD4C(&f.reader, data);
        func_0026D030(&f.list);
        func_0026DF38(&f.reader, D_0071E8E8, &f.list);
        for (s32 i = 0; i < func_0026D120(&f.list); ++i) {
            func_0035AB88(&f.name, func_0026D214(&f.list, i)->name);
            func_0035AB88(&f.target, D_0071E918);
            if (same(f.name, f.target)) {
                for (s32 j = 0; j < 8; ++j) {
                    sprintf(f.buf, D_0071E928, j);
                    func_0035AB88(&f.key, f.buf);
                    f.name = f.key;
                    func_002A8DF4((Group *)(self + 0xA3C), &f.name, func_0026D214(&f.list, i)->value, 24);
                    Item *item = func_002A8F60((Group *)(self + 0xA3C), &f.name);
                    func_0038E364(item->resource, 3);
                    func_002A8930(item, 0);
                    func_0038D280(item->resource);
                }
            } else {
                func_002A8DF4((Group *)(self + 0xA3C), &f.name, func_0026D214(&f.list, i)->value, 24);
                Item *item = func_002A8F60((Group *)(self + 0xA3C), &f.name);
                func_0035AB88(&f.key, D_0071E938);
                if (same(f.name, f.key))
                    func_002A8930(item, 0);
                else
                    func_002A8930(item, 1);
                item->end = (*item->resource)->end - 1.0f;
                item->start = 1.0f;
                func_0038E364(item->resource, 2);
                func_0038D280(item->resource);
            }
        }
        func_0026D0D0(&f.list);
        func_0026DDC8(&f.reader);
    }
    func_0035AB88(&f.key, D_0071E8F0);
    Item *item = func_002A8F60((Group *)(self + 0xA3C), &f.key);
    func_0038E364(item->resource, 7);
#define mode (*(s32 *)(self + 0xB90))
#define a (*(s128 *)(self + 0xA50))
#define b (*(s128 *)(self + 0xA60))
    mode = 0;
    a = m2c_ee_vec4_bits(-0.000075f, 0, -0.00008f, 0);
    b = m2c_ee_vec4_bits(-0.01f, 0, 0.05f, 0);
    f.key = *func_00207F78();
    func_0035AB88(&f.target, D_0071E8F8);
    if (same(f.key, f.target)) {
        a = m2c_ee_vec4_bits(0.000038f, 0, 0.000038f, 0);
        b = m2c_ee_vec4_bits(0.004f, 0, -0.01f, 0);
        mode = 2;
    } else {
        func_0035AB88(&f.name, D_0071E908);
        if (same(f.key, f.name)) {
            a = m2c_ee_vec4_bits(0.000045f, 0, 0.00005f, 0);
            b = m2c_ee_vec4_bits(0.01f, 0, 0.05f, 0);
            mode = 1;
        }
    }
    func_002A89A0(item, D_0071E900, (f32)mode);
    func_0024DAC0(&f.file);
}
