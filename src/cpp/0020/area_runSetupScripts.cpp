/* Loads every "luc" script found in the script folder and, when one of them defines the expected version name,
 * calls its start function. Returns 1 when that call was made. Class and field names are inferred. */
#include "common.h"
#include "name_compare.h"

struct FileIter;
/* A name of up to 32 characters. */
struct Name { u128 lo, hi; };
struct Args { const char *function, *argument, *end; };

extern "C" {
void luaParams_clear() throw();
/* matching device: the script state is held as s32 here and as a pointer in the definition. */
void script_registerFunctions(s32 state) throw();
const char *area_getPlayerSpawnTag() throw();
void **fileReader() throw();
const char *stageFiles_getDirectory() throw();
s32 FileReader_listDirectory(void **manager, FileIter *files, const char *folder, const char *extension) throw();
void FileList_construct(FileIter *) throw();
void FileList_destruct(FileIter *) throw();
s32 FileList_atEnd(FileIter *) throw();
s32 FileList_getSize(FileIter *) throw();
const char *FileList_getName(FileIter *) throw();
void FileList_next(FileIter *) throw();
void *FileList_getData(FileIter *) throw();
void LuaScript_construct(s32 *state) throw();
void LuaScript_destruct(s32 *state) throw();
const char *LuaScript_doBuffer(s32 *state, void *data, s32 size, const char *name) throw();
/* matching device: the argument list is passed by value here and as a pointer in the definition; both reach the call the same way. */
void LuaScript_callWithTable(s32 *state, const char *format, Args args) throw();
Name LuaScript_getName(s32 *state, const char *key) throw();
extern const Name D_006DE130;
extern const char D_006DE150[], D_006DE158[], D_006DE170[], D_006DE180[];
}

/* Iterator over the files matching a folder and an extension. */
struct FileIter {
    void *entries;
    FileIter() { FileList_construct(this); }
    ~FileIter() { FileList_destruct(this); }
    s32 done() { return FileList_atEnd(this); }
    void next() { FileList_next(this); }
    void *data() { return FileList_getData(this); }
    s32 size() { return FileList_getSize(this); }
    const char *name() { return FileList_getName(this); }
};

/* Owner of one Lua state. */
struct Script {
    s32 state;
    Script() { LuaScript_construct(&state); }
    ~Script() { LuaScript_destruct(&state); }
    void load(void *data, s32 size, const char *name) { LuaScript_doBuffer(&state, data, size, name); }
    Name global(const char *key) { return LuaScript_getName(&state, key); }
};

static inline bool operator==(const Name &a, const Name &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

extern "C" s32 area_runSetupScripts()
{
    bool loaded = false;
    luaParams_clear();
    Script script;
    script_registerFunctions(script.state);
    FileIter files;
    FileReader_listDirectory(fileReader(), &files, stageFiles_getDirectory(), D_006DE150);
    for (; !files.done(); files.next()) {
        loaded = true;
        script.load(files.data(), files.size(), files.name());
    }
    if (loaded) {
        Name version = script.global(D_006DE158);
        Name expected;
        expected = D_006DE130;
        if (version == expected) {
            Args args = {D_006DE170, area_getPlayerSpawnTag(), 0};
            LuaScript_callWithTable(&script.state, D_006DE180, args);
            return 1;
        }
    }
    return 0;
}
