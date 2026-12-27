#include "common.h"
#include "m2c_macros.h"

void *_Znwj(unsigned int);
s32 ExdbGrenadeParam_findRow();
int ExdbGrenadeParam_getTypeName();
M2C_UNK Entity_construct_base();
s32 configPool_findTable();
void Model_setLevelRange(void *, s32, f32, f32);
void *Scene_createModel();
void *getSceneManager();
s32 SceneManager_find();
M2C_UNK Octaword_fromText();
extern s64 D_006A2F28;
extern M2C_UNK MGSMineEntity_vtable;
typedef struct { s128 a, b; } Name;
extern Name D_006FB6C0;
extern M2C_UNK D_006FB6E0;
extern M2C_UNK D_006FB6F0;

void *MGSMineEntity_create(void *arg0, M2C_UNK *arg1, void *arg2)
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
    Entity_construct_base(obj, &D_006FB6E0, 0x90, arg0, 5);
    M2C_FIELD(obj, M2C_UNK **, 0) = &MGSMineEntity_vtable;
    id = D_006A2F28++;
    M2C_FIELD(obj, s64 *, 0x70) = id;
    table = configPool_findTable(&D_006FB6F0, ExdbGrenadeParam_getTypeName());
    Octaword_fromText(&key, arg1);
    M2C_FIELD(obj, s32 *, 0x78) = ExdbGrenadeParam_findRow(table, &key);
    groupName = D_006FB6C0;
    group = SceneManager_find(getSceneManager(), &groupName);
    Octaword_fromText(&entryName, M2C_FIELD(obj, s32 *, 0x78) + 0x100);
    handle = Scene_createModel(group, &entryName, arg2, 0);
    M2C_FIELD(obj, void **, 0x7C) = handle;
    Model_setLevelRange(handle, 0, 0.0f, 600.0f);
    M2C_FIELD(obj, s32 *, 0x84) = 0;
    M2C_FIELD(obj, s128 *, 0x60) = (s128) M2C_FIELD(arg2, s128 *, 0x30);
    M2C_FIELD(obj, f32 *, 0x80) = 1.0f;
    return obj;
}
