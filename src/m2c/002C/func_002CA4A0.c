#include "common.h"
#include "m2c_macros.h"

void *_Znwj(unsigned int);
s32 func_001D54D4();
int func_001D5518();
M2C_UNK func_0020AE70();
s32 func_00246F88();
void func_00267DC0(void *, s32, f32, f32);
void *func_0027F8CC();
void *func_00281870();
s32 func_0028197C();
M2C_UNK func_0035AB88();
extern s64 D_006A2F28;
extern M2C_UNK D_006B06E8;
typedef struct { s128 a, b; } Name;
extern Name D_006FB6C0;
extern M2C_UNK D_006FB6E0;
extern M2C_UNK D_006FB6F0;

void *func_002CA4A0(void *arg0, M2C_UNK *arg1, void *arg2)
{
    /* matching device: reserve the first 32-byte slot so the three names start at sp+0x20. */
    Name reserved;
    Name key;
    Name groupName;
    Name entryName;
    s32 table;
    s32 group;
    void *handle;
    s64 id;
    void *obj;

    obj = _Znwj(0x90);
    func_0020AE70(obj, &D_006FB6E0, 0x90, arg0, 5);
    M2C_FIELD(obj, M2C_UNK **, 0) = &D_006B06E8;
    id = D_006A2F28++;
    M2C_FIELD(obj, s64 *, 0x70) = id;
    table = func_00246F88(&D_006FB6F0, func_001D5518());
    func_0035AB88(&key, arg1);
    M2C_FIELD(obj, s32 *, 0x78) = func_001D54D4(table, &key);
    groupName = D_006FB6C0;
    group = func_0028197C(func_00281870(), &groupName);
    func_0035AB88(&entryName, M2C_FIELD(obj, s32 *, 0x78) + 0x100);
    handle = func_0027F8CC(group, &entryName, arg2, 0);
    M2C_FIELD(obj, void **, 0x7C) = handle;
    func_00267DC0(handle, 0, 0.0f, 600.0f);
    M2C_FIELD(obj, s32 *, 0x84) = 0;
    M2C_FIELD(obj, s128 *, 0x60) = (s128) M2C_FIELD(arg2, s128 *, 0x30);
    M2C_FIELD(obj, f32 *, 0x80) = 1.0f;
    return obj;
}
