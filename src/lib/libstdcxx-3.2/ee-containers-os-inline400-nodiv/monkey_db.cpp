// MonkeyDB::MonkeyDB(const void*, unsigned int, MonkeyDB::ModeID) (name from the game's own debug text at
// 0x006EBA78): reads the descriptions of the monkeys from an XML file and keeps them in one array. Both copies of the
// constructor come from here; the compiler builds more of the list's functions into the first one. The names of the
// members, and the names of the modes, are inferred.
/* matching device: -finline-limit=400 decides which functions of the list are built in, -fforce-addr keeps addresses in
   registers, and -mno-check-zero-division drops the check on the constant element size. */
#include <deque>
#include "common.h"

/* The virtual tables are in the game's data. */
#pragma interface

struct MonkeyDescription {
    s128 words[7];
};

/* Reads an XML file (placeholder name: the address of its destructor). */
struct B_0036C308 {
    void *expat;

    B_0036C308();
    virtual ~B_0036C308();
    virtual void startElement(const char *name, const char **attributes);
    virtual void endElement(const char *name);
};

/* Collects the descriptions (placeholder name: the address of its deleting destructor). */
struct B_0050CDBC : B_0036C308 {
    bool second;
    std::deque<MonkeyDescription> list;

    B_0050CDBC(bool mode) : second(mode) {}
    virtual ~B_0050CDBC() {}
    virtual void startElement(const char *name, const char **attributes);
    virtual void endElement(const char *name);
};

class MonkeyDB {
public:
    enum ModeID { MODE_0, MODE_1, MODE_2 };

    MonkeyDB(const void *data, unsigned int size, ModeID mode);

    u32 count;
    MonkeyDescription *items;
};

extern "C" {
extern const char D_006EBA78[]; /* "MonkeyDB::MonkeyDB(const void*, unsigned int, MonkeyDB::ModeID)" */
extern const char D_006EBAB8[]; /* "MonkeyDescription" */
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0036C3B4(B_0036C308 *, const void *data, u32 size, s32 last); /* reads a file */
}

MonkeyDB::MonkeyDB(const void *data, unsigned int size, ModeID mode) : items(0)
{
    if (data) {
        B_0050CDBC reader(mode == MODE_2);
        func_0036C3B4(&reader, data, size, 1);
        u32 found = reader.list.size();
        if (found) {
            count = found;
            items = (MonkeyDescription *)func_0036EDAC(found * sizeof(MonkeyDescription), D_006EBAB8, D_006EBA78);
            for (u32 i = 0; i < reader.list.size(); i++)
                items[i] = reader.list[i];
        }
    }
}
