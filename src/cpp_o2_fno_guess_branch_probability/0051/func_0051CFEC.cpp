#include "common.h"

/* matching device: -O2 -fno-guess-branch-probability preserves the loop exit. */
struct Entry { s32 id; u8 pad[0x8C]; };

struct EntryIter {
    Entry *cur;
    explicit EntryIter(Entry *const &p) : cur(p) {}
    Entry *const &base() const { return cur; }
    Entry &operator*() const { return *cur; }
    EntryIter operator++(int) { EntryIter old = *this; ++cur; return old; }
};

inline bool operator!=(const EntryIter &a, const EntryIter &b) { return a.base() != b.base(); }

struct EntryVec {
    Entry *start, *finish, *capacity;
    EntryIter begin() { return EntryIter(start); }
    EntryIter end() { return EntryIter(finish); }
};

extern "C" void func_00284674(s32);
extern "C" s32 func_0051D9EC(void *, s32);

extern "C" void func_0051CFEC(EntryVec *v, s32 value)
{
    func_00284674(value);
    EntryIter last = v->end();
    for (EntryIter it = v->begin(); it != last; it++) {
        if ((*it).id == value) {
            func_0051D9EC(v, (s32)it.cur);
            return;
        }
    }
    /* matching device: keep the end iterator live at loop exit. */
    __asm__("" : "+r"(last));
}
