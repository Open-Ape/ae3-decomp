/* A function of texture.cpp in a file of its own, because it needs its own declaration of the string class. */
#include "common.h"

/* What this function uses of std::string (GCC 3.2, bits/basic_string.h), with plain names. The letters are shared by all copies;
 * in front of them lies how long the text is and how many use it. */
struct StringAllocator { StringAllocator() throw() {} char unused; } __attribute__((aligned(16)));
struct StringHead;
struct String;
struct SearchPath;
struct EfxLibrary;

extern "C" {
void string_constructWithCString(String *self, const char *text, const StringAllocator *) throw();    /* the constructor */
void string_Rep_M_destroy(StringHead *self, const StringAllocator *) throw();                  /* frees the letters */
void allocator_destruct_Char(StringAllocator *) throw();      /* two empty destructors */
void allocator_destruct_base_Char(String *) throw();
void string_appendCharsN(String *self, const char *text, u32 length) throw();                 /* append */
u32 strlen(const char *) throw();
extern const char D_0072BFB4;                       /* the 0 at the end of a text */
extern const char D_006CE108[];                     /* ".tm2" */
extern EfxLibrary *effects_library;
SearchPath *EfxLibrary_texturePath(EfxLibrary *) throw();
void SearchPath_rewind(SearchPath *) throw();           /* back to the first folder */
const char *SearchPath_getNext(SearchPath *) throw();    /* the next folder with its slash; 0 behind the last one */
}

static inline s32 exchangeAndAdd(s32 *place, s32 amount) { s32 before = *place; *place += amount; return before; }

struct StringHead {
    u32 length, capacity;
    s32 otherUsers;
    void release(const StringAllocator *allocator)
    {
        if (exchangeAndAdd(&otherUsers, -1) <= 0)
            string_Rep_M_destroy(this, allocator);
    }
};

struct String {
    char *letters;

    String(const char *text, const StringAllocator &allocator = StringAllocator()) { string_constructWithCString(this, text, &allocator); }
    ~String()
    {
        StringAllocator allocator;
        head()->release(&allocator);
        allocator_destruct_Char(&allocator);
        allocator_destruct_base_Char(this);
    }
    StringHead *head() const { return &((StringHead *)letters)[-1]; }
    String &operator+=(const char *text) { string_appendCharsN(this, text, strlen(text)); return *this; }
    const char *c_str() const { letters[head()->length] = D_0072BFB4; return letters; }
} __attribute__((aligned(16)));

/* The texture (EffectTexture in game/effects/texture.h) and its name as this function uses them. */
/* matching device: the name is a pair of vectors of integers here, which decides over the way it is copied. */
typedef int VecWords __attribute__((vector_size(16)));
struct NameWords { VecWords low, high; };
extern "C" NameWords Octaword_fromText(const char *text) throw();

struct EffectTexture {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void unknown_08();
    virtual s32 load(const char *path, const NameWords &name) throw();
};
enum { EFFECT_FAILED = 0x8000, TEXTURE_LOADED_ANYWAY = 0x8064 };

/* Called for each texture that is used for the first time: tries "<folder><name>.tm2" in all folders of the search path. */
extern "C" s32 EffectTexture_loadFile(EffectTexture *self, const char *name)
{
    SearchPath *folders = EfxLibrary_texturePath(effects_library);
    SearchPath_rewind(folders);
    while (const char *folder = SearchPath_getNext(folders)) {
        String path(folder);
        path += name;
        path += D_006CE108;
        s32 result = self->load(path.c_str(), Octaword_fromText(name));
        if (!(result & EFFECT_FAILED) || result == TEXTURE_LOADED_ANYWAY)
            return 0;
    }
    return EFFECT_FAILED;
}
