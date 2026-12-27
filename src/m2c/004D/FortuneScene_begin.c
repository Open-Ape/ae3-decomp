#include "common.h"

/* Inferred from the 32-byte key, the stream calls and the final member store. */
typedef struct { s128 a, b; } Name;
typedef struct { void *impl; u8 pad[12]; } Stream;
typedef struct { u8 pad[8]; void *object; } Owner;

void *_Znwj(u32);
void text_addFile(s32, s32, const char *, s32);
void textFiles_add(Name *, s32, s32);
void FileList_construct(Stream *);
void FileList_destruct(Stream *);
s32 FileList_findData(Stream *, const char *);
s32 FileList_findSize(Stream *, const char *);
s32 FileReader_load(void *, const char *, s32, s32);
s32 FileReader_listDirectory(void **, Stream *, const char *, const char *);
s32 FileReader_getDefaultAllocator(void *);
void **fileReader(void);
void SceneCamera_setAngle(s32, f32);
void stageFiles_loadDirectory(const char *);
void stageFiles_endPreload(void);
void Scene_addDefaultLights(void *);
void *getSceneManager(void);
void *SceneManager_create(void *, Name *);
void Octaword_fromText(Name *, const char *);
void stageSounds_loadForArea(Name *);
void MemoryManager_pushGroup(const char *);
void Fortune_construct(void *);
extern s32 D_0064943C;
extern const Name D_006DC8D0;
extern const char D_006DC8F0[], D_006DC8F8[], D_006DC900[], D_006DC910[];
extern const char D_006DC938[], D_006DC940[], D_006DC950[];

/* Opens the memory group, loads the files and texts of the fortune telling and starts its task list. */
void FortuneScene_begin(Owner *self)
{
    Name name;
    Stream stream;
    s32 handle = D_0064943C;

    SceneCamera_setAngle(handle, 60.0f);
    Octaword_fromText(&name, D_006DC8F0);
    stageSounds_loadForArea(&name);
    MemoryManager_pushGroup(D_006DC8F8);
    stageFiles_endPreload();
    stageFiles_loadDirectory(D_006DC900);
    Octaword_fromText(&name, D_006DC8F0);
    textFiles_add(&name, 0, 0);

    void **files = fileReader();
    FileReader_load(files, D_006DC910, FileReader_getDefaultAllocator(files), 0);
    FileList_construct(&stream);
    FileReader_listDirectory(files, &stream, D_006DC940, D_006DC938);
    s32 first = FileList_findData(&stream, D_006DC950);
    text_addFile(first, FileList_findSize(&stream, D_006DC950), D_006DC950, 2);

    void *group = getSceneManager();
    name = D_006DC8D0;
    Scene_addDefaultLights(SceneManager_create(group, &name));
    void *object = _Znwj(0x330);
    Fortune_construct(object);
    self->object = object;
    FileList_destruct(&stream);
}
