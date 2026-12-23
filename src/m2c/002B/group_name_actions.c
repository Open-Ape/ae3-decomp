/* matching device: MMI asm compare (pceqb/pand/pceqw/ppach/nor/sltiu), register pin t7 */
#include "common.h"

typedef struct { int unknown; u8 count; } List;
typedef struct { List *list; int pad[6]; u8 enabled; } Group;
typedef struct { u128 key, extra; } Name;
u128 func_0035A17C(const char *);
void *func_0038E4E0(Group *, int);
void Octaword_fromText(Name *, void *);
void func_0038F5D4(Group *, int, float);
extern const float D_006F7538[];
void func_0038F8EC(Group *, int, float, float, float);
void func_0038F440(Group *, int, float);
void func_0038E2C8(Group *, int, float, float);
void func_0038F998(Group *, int, float, float);
void func_0038DEB0(Group *, int, u8, float, float, float);
void func_0038EC34(Group *, int, float, float);
void func_0038EDF4(Group *, int, float, float, float, float);

/* Keep the MMI operations separate so GCC can schedule the loop between them.
 * Zero bytes in the pattern are wildcards. */
static inline int matches(u128 key, u128 pattern)
{
    u128 mask;
    int equal;
    __asm__("pceqb %0, %1, $0" : "=r"(mask) : "r"(pattern));
    __asm__("pceqb %0, %1, $0" : "=r"(mask) : "r"(mask));
    __asm__("pand %0, %1, %2" : "=r"(key) : "r"(key), "r"(mask));
    __asm__("pceqw %0, %1, %2" : "=r"(key) : "r"(key), "r"(pattern));
    __asm__("ppach %0, $0, %1" : "=r"(equal) : "r"(key));
    __asm__("nor %0, %1, $0" : "=r"(equal) : "r"(equal));
    __asm__("sltiu %0, %1, 1" : "=r"(equal) : "r"(equal));
    return equal;
}

void func_002B4904(Group *group, const char *text, float x)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            if (matches(name.key, pattern)) {
                func_0038F5D4(group, i, x);
                return;
            }
        }
    }
}

void func_002B4A98(Group *group, const char *text, float x)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            if (matches(name.key, pattern)) {
                register const float *ptr asm("t7") = D_006F7538;
                __asm__("" : "+r"(ptr));
                func_0038F8EC(group, i, x, *ptr, *ptr);
                return;
            }
        }
    }
}

void func_002B4C38(Group *group, const char *text, float x, float y)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            if (matches(name.key, pattern)) {
                func_0038E2C8(group, i, x, y);
                return;
            }
        }
    }
}

void func_002B4D0C(Group *group, const char *text, float x, float y)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            if (matches(name.key, pattern)) {
                func_0038F998(group, i, x, y);
                return;
            }
        }
    }
}

void func_002B4DE0(Group *group, const char *text, float x, float y, float z)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            if (matches(name.key, pattern)) {
                func_0038DEB0(group, i, 1, x, y, z);
                return;
            }
        }
    }
}

void func_002B4FB8(Group *group, const char *text, float x, float y)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            if (matches(name.key, pattern)) {
                func_0038EC34(group, i, x, y);
                return;
            }
        }
    }
}

void func_002B5158(Group *group, const char *text, float x, float y, float z, float w)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            if (matches(name.key, pattern)) {
                func_0038EDF4(group, i, x, y, z, w);
                return;
            }
        }
    }
}

void func_002B49C8(Group *group, const char *text, float x)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            int hit = matches(name.key, pattern);
            __asm__("" : "+r"(hit) : "r"(i));
            if (hit) {
                func_0038F5D4(group, i, x);
            }
        }
    }
}

void func_002B4B68(Group *group, const char *text, float x)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            int hit = matches(name.key, pattern);
            __asm__("" : "+r"(hit) : "r"(i));
            if (hit) {
                func_0038F440(group, i, x);
            }
        }
    }
}
