#include "m2c_ee_packed.h"
#include "name_compare.h"

/* A stage name of up to 32 characters, compared 16 bytes at a time. */
struct Name {
    s128 q[2];
    Name() { q[0] = 0; q[1] = 0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
    Name &operator=(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; return *this; }
    operator const char *() const { return (const char *)this; }
    bool operator==(const Name &o) const { return sameName(q[0], o.q[0]) && sameName(q[1], o.q[1]); }
    bool isEmpty() const { return emptyName(q[0]) && emptyName(q[1]); }
};

struct Entry {
    Name name;
    u8 pad20[0x50];
};

struct EntryList {
    u8 pad[0x20];
    Entry *entries;
    s32 count;
    const Entry &at(s32 i) const { return entries[i]; }
};

/* Each row holds a stage name and the name of the stage that follows it. */
struct Sequence {
    const char *rows[11][2];
};

extern "C" {
extern const Name D_006F9170, D_006F9190, D_006F91B0;
extern const char D_006F91D0[];
extern const Sequence D_006F9270;
Name mgsCodec_getProgress();
EntryList *findStage(Name);
Name Octaword_fromText(const char *);
void mgsCodecScreen_startCall(const Name &, s32);
s32 strcmp(const char *, const char *);
}

/* Returns the name that follows the current stage in the list, or an empty name at its end. */
extern "C" Name mgsCodec_getNextArea()
{
    Name current = mgsCodec_getProgress();
    if (mgsCodec_getProgress().isEmpty())
        return D_006F9170;
    if (strcmp(mgsCodec_getProgress(), D_006F91D0) == 0)
        return D_006F9190;
    EntryList *list = findStage(D_006F91B0);
    for (s32 i = 0; i < list->count - 1; i++) {
        if (current == list->at(i).name)
            return list->at(i + 1).name;
    }
    return Name();
}

/* Starts the stage that follows the current one. Returns 1 when there is none. */
extern "C" s32 mgsCodec_startCall()
{
    s32 mode = 1;
    Name current = mgsCodec_getProgress();
    Name next;
    Sequence sequence = D_006F9270;
    if (mgsCodec_getProgress().isEmpty()) {
        mode = 3;
        next = Octaword_fromText(sequence.rows[0][1]);
    }
    for (s32 i = 0; i < 11; i++) {
        if (strcmp(sequence.rows[i][0], current) == 0) {
            next = Octaword_fromText(sequence.rows[i][1]);
            break;
        }
    }
    if (next.isEmpty())
        return 1;
    mgsCodecScreen_startCall(next, mode);
    return 0;
}
