#include "common.h"
#include "m2c_macros.h"

typedef struct S S;
typedef struct Entry Entry;
typedef void *(*GetObject)(Entry *);
struct Entry {
    GetObject *methods;
};
typedef Entry *(*Lookup)(void **, s128);
typedef struct { s32 a, b; } StatePair;

void func_0020B8F0(s32);
int func_0020BA94(void);
void func_0020BC3C(s32, s32, f32);
void **func_0032161C(void);
M2C_UNK **func_00321720(s32);
void *func_0032176C(void);
void func_00344760(void *);
void func_00344798(void *);
s32 func_0034670C(void *);
int func_00350988(void);
s32 func_00351218(S *);

extern u8 D_00697218;
extern s128 D_0070F490;
extern const StatePair D_0070F558;

s32 func_005A040C(S *task)
{
    s32 handle;
    s32 active;
    register s32 flags asm("t7"); /* matching device: retain the flag word in t7. */
    s8 enabled;
    Entry *entry;
    register GetObject *methods asm("t7"); /* matching device: keep the vtable in t7. */
    void **table;
    void *owner;
    void *source;
    void *object;

    owner = M2C_FIELD(task, void **, 0x20);
    M2C_FIELD(owner, s32 *, 0x48C) = 0x1A40;
    if (func_0034670C(owner)) {
        M2C_FIELD(owner, s32 *, 0x48C) &= ~0x1000;
    }
    M2C_FIELD(owner, s32 *, 0x840) = 0xE;
    enabled = 0;
    func_00344798(owner);
    func_00344760(owner);
    if (!func_00350988()) {
        enabled = D_00697218 != 0;
    }
    M2C_FIELD(task, s8 *, 0x60) = enabled;
    source = (void *)func_0020BA94();
    M2C_FIELD(task, s128 *, 0x40) = M2C_FIELD(source, s128 *, 0x10);
    M2C_FIELD(task, s128 *, 0x50) = M2C_FIELD(source, s128 *, 0x20);
    handle = (s32)func_00321720(M2C_FIELD(owner, s32 *, 0));
    M2C_FIELD(task, s32 *, 0x70) = handle;
    func_0020B8F0(handle);
    func_0020BC3C(M2C_FIELD(task, s32 *, 0x70), 0, 0.17f);
#ifdef VERSION_SCPS_15096
    M2C_FIELD(func_0032161C(), s32 *, 4) = 2;
#else
    M2C_FIELD(func_0032161C(), s32 *, 4) = 0;
#endif

    table = func_0032176C();
    entry = M2C_FIELD(*table, Lookup *, 0x18)(table, D_0070F490);
    if (entry) {
        active = 0;
        if (!func_00350988()) {
            active = D_00697218 != 0;
        }
        if (active & 0xFF) {
            methods = entry->methods;
            object = methods[0](entry);
            flags = M2C_FIELD(object, s32 *, 0x21C) & ~0x200;
        } else {
            methods = entry->methods;
            object = methods[0](entry);
            flags = 0x200;
        }
        M2C_FIELD(object, s32 *, 0x21C) = flags;
    }

    M2C_FIELD(task, s32 *, 0x64) = 0;
    M2C_FIELD(task, s32 *, 0x74) = 0;
    M2C_FIELD(task, StatePair *, 0x2C) = D_0070F558;
    M2C_FIELD(task, s32 *, 0x68) = 0;
    M2C_FIELD(task, s32 *, 0x78) = 0;
    M2C_FIELD(task, s32 *, 0x7C) = 0;
    return func_00351218(task);
}
