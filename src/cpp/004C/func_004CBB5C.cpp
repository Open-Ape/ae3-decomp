#include "text_panel.h"

struct CommandIterator { TextCommand **cur; };
struct DeleteObject {};

extern "C" {
extern char D_006DB8E8[];
void func_001E2194(void *, const char *); /* frees memory */
DeleteObject func_004CC26C(CommandIterator, CommandIterator, DeleteObject); /* deletes each command */
void *memmove(void *, const void *, u32);
}

/* Iterator over a list of letters, compared through references as in the C++ library. */
struct LettersIterator {
    u16 **p;
    LettersIterator() : p(0) {}
    LettersIterator(u16 **const &q) : p(q) {}
    u16 *&operator*() const { return *p; }
    LettersIterator &operator++() { ++p; return *this; }
    u16 **const &base() const { return p; }
};
static inline bool operator!=(const LettersIterator &a, const LettersIterator &b) { return a.base() != b.base(); }

/* Empties a list: erases the range from the first to the last one, which leaves nothing to move. */
template <class Item>
static inline void clear(Item **&first, Item **&last)
{
    Item **begin = first, **end = last;
    memmove(begin, end, 0);
    s32 count = end - begin;
    last -= count;
}
#define CLEAR(list) clear(list.first, list.last)

/* Frees the letters and the readings of a text, deletes the commands that were made for it, and empties all four
   lists. */
extern "C" void func_004CBB5C(TextPanel *self)
{
    LettersIterator i;
    for (i = LettersIterator(self->texts.first); i != LettersIterator(self->texts.last); ++i)
        func_001E2194(*i, D_006DB8E8);
    for (i = LettersIterator(self->readings.first); i != LettersIterator(self->readings.last); ++i)
        func_001E2194(*i, D_006DB8E8);
    CLEAR(self->texts);
    CLEAR(self->commands);
    CLEAR(self->readings);
    CommandIterator last = { self->ownCommands.last }, first = { self->ownCommands.first };
    func_004CC26C(first, last, DeleteObject());
    CLEAR(self->ownCommands);
}
