#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

extern "C" {
extern char D_006DBD48[];
Name Octaword_fromText(const char *s) throw();
void textFiles_removeFortune(void) throw();
void text_removeFile(const Name &) throw();
void tasks_deleteDead(void) throw();
}
/* Removes a group of texts by its name when the area or scene that used it ends. */
extern "C" void textFiles_remove(Name n)
{
    if (n == Octaword_fromText(D_006DBD48)) {
        textFiles_removeFortune();
    } else {
        text_removeFile(n);
    }
    tasks_deleteDead();
}
