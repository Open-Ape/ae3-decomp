/*
 * The folders in which effects and their textures are looked for, and the list of error messages of the effects (see the
 * header). Besides the functions below, the compiler makes the members of std::vector and std::deque that they need. The global
 * objects are created and destroyed in search_path_objects.cpp.
 *
 * The folder of this file has a build.flags of its own: the paths of the standard library, and two options without which the
 * compiler decides differently what of the library it puts inline (-finline-limit=400) and how it addresses the members
 * (-fforce-addr). The files in src/lib/libstdcxx-3.2 need the same two.
 */
#include <bits/c++config.h>
#define __USE_MALLOC 1          /* containers take their memory from malloc */
#include <deque>
#include <stdarg.h>
#include <string>
#include <vector>
#include "game/system/search_path.h"

/* matching device: placement new that is known to give an address: without `throw()` the compiler does not test it. */
enum InPlace { IN_PLACE };
inline void *operator new(__SIZE_TYPE__, InPlace, void *place) { return place; }

/* Made by SearchPath with new; 0x14 bytes. */
struct SearchPathData {
    std::string base;                   /* 0x00 */
    std::vector<std::string> folders;   /* 0x04 */
    u32 next;                           /* 0x10: number of the folder that SearchPath_getNext returns next */

    SearchPathData() : base(""), next(0) {}
};

SearchPath::SearchPath()
{
    data = new SearchPathData;
}

SearchPath::~SearchPath()
{
    delete data;
}

extern "C" {
extern std::deque<std::string> effectErrors;    /* oldest first */
extern std::string effectErrors_taken;          /* what effectErrors_takeFirst returned last */

extern std::string searchPath_folder;           /* what SearchPath_getNext returned last; made by its first call */
extern s8 searchPath_folderExists;

int atexit(void (*function)());
void searchPath_destroyFolder();                /* in search_path_objects.cpp, with the constructors and destructors of the others */

s32 vsnprintf(char *text, u32 size, const char *format, va_list arguments);    /* vsnprintf */

void SearchPath_setBase(SearchPath *self, const char *folder)
{
    self->data->base = std::string(folder);
}

void SearchPath_clear(SearchPath *self)
{
    self->data->folders.clear();
}

void SearchPath_add(SearchPath *self, const char *folder)
{
    self->data->folders.push_back(std::string(folder));
}

void SearchPath_rewind(SearchPath *self)
{
    self->data->next = 0;
}

const char *SearchPath_getNext(SearchPath *self)
{
    const char *result = 0;
    if (self->data->next < self->data->folders.size()) {
        if (!searchPath_folderExists) {
            new (IN_PLACE, &searchPath_folder) std::string;
            searchPath_folderExists = true;
            atexit(searchPath_destroyFolder);
        }
        searchPath_folder = self->data->base + self->data->folders[self->data->next];
        self->data->next++;
        result = searchPath_folder.c_str();
    }
    return result;
}

void effectErrors_add(const char *format, ...)
{
    char text[1024];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(text, sizeof(text), format, arguments);
    effectErrors.push_back(std::string(text));
}

const char *effectErrors_takeFirst()
{
    if (effectErrors.empty())
        return 0;
    effectErrors_taken = effectErrors.front();
    effectErrors.pop_front();
    return effectErrors_taken.c_str();
}

}
