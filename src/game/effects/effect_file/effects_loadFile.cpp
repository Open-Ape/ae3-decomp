/* A function of effect_file.cpp in a file of its own, because it needs its own declaration of the string class. */
#include "common.h"

struct EfxLibrary;
struct SearchPath;
struct Allocator;

/* A whole file in memory. */
struct LoadedFile { void *data; s32 size; Allocator *allocator; };

/* The part of EffObject (game/effects/effect_data.h) that is used here. */
struct EffObject { u8 unknown_00[0xF4]; s32 group; };
enum { EFFECTS_STATIC = 0, EFFECTS_SINGLE = 5 };

/* What this function uses of std::string, with plain names (see EffectTexture_loadFile). */
struct StringHead { u32 length, capacity; s32 otherUsers; };
struct StringAllocator { char unused; } __attribute__((aligned(16)));
struct String { char *letters; };
struct Locals { String path; StringAllocator allocator; };

extern "C" {
extern EfxLibrary *effects_library;
extern const char D_006CDDC8[];         /* ".efx" */
extern char D_0072BFB4;                 /* the 0 at the end of a text */
SearchPath *EfxLibrary_effectPath(EfxLibrary *);
void SearchPath_rewind(SearchPath *);           /* back to the first folder */
const char *SearchPath_getNext(SearchPath *);    /* the next folder */
void string_constructWithCString(String *, const char *, const StringAllocator *);    /* the constructor */
String &string_appendCharsN(String *, const char *, u32);                     /* append */
u32 string_findCharsN(const String *, const char *, u32, u32);              /* find */
void string_Rep_M_dispose(StringHead *, StringAllocator *);                    /* frees the letters if nobody else uses them */
void allocator_destruct_Char(StringAllocator *);
void allocator_destruct_base_Char(String *);
u32 strlen(const char *);
void *_Znwj(u32);
void _ZdlPv(void *);
Allocator **FileBuffer_getDefaultAllocator();                                            /* the memory for files */
void FileBuffer_construct(LoadedFile *, const char *path, Allocator *, u8);    /* reads a whole file */
void FileBuffer_destruct(void *);                                             /* frees it */
EffObject *EfxLibrary_add(EfxLibrary *, void *text, s32 size, s32 group);
}

static inline void release(String *path, StringAllocator *allocator)
{
    string_Rep_M_dispose((StringHead *)path->letters - 1, allocator);
    allocator_destruct_Char(allocator);
    allocator_destruct_base_Char(path);
}

/* Loads one description from the first folder of the search path (effects_setFolder); ".efx" is added if it is missing. Returns 0
 * if that does not work. Nothing calls it. */
extern "C" EffObject *effects_loadFile(const char *name)
{
    Locals locals;
    StringAllocator *allocator = &locals.allocator;
    SearchPath *folders = EfxLibrary_effectPath(effects_library);
    SearchPath_rewind(folders);
    string_constructWithCString(&locals.path, SearchPath_getNext(folders), allocator);
    string_appendCharsN(&locals.path, name, strlen(name));
    if (string_findCharsN(&locals.path, D_006CDDC8, 0, strlen(D_006CDDC8)) == (u32)-1) {
        string_appendCharsN(&locals.path, D_006CDDC8, strlen(D_006CDDC8));
    }
    /* matching device: the file takes over the register of the name. */
    name = (const char *)_Znwj(sizeof(LoadedFile));
    LoadedFile *file = (LoadedFile *)name;
    locals.path.letters[((StringHead *)locals.path.letters - 1)->length] = D_0072BFB4;
    const char *path = locals.path.letters;
    FileBuffer_construct(file, path, (Allocator *)FileBuffer_getDefaultAllocator(), 0);
    EffObject *effect = EfxLibrary_add(effects_library, file->data, file->size, EFFECTS_STATIC);
    FileBuffer_destruct(file);
    _ZdlPv(file);
    if (!effect) {
        release(&locals.path, allocator);
        return NULL;
    }
    effect->group = EFFECTS_SINGLE;
    release(&locals.path, allocator);
    return effect;
}
