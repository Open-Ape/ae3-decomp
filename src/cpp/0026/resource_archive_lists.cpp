// func_0026DF98 and func_0026E24C are two copies of one constructor. They sort the records of a resource archive into
// one list per record type. The first copy has the vector calls for the first list expanded in place.
#include "common.h"

struct Name { u128 a, b; };

struct Entry {
    Name name;
    char *data;
    s32 size;
    Entry(const Name &n, char *d, s32 s) : name(n), data(d), size(s) {}
};

struct EntryVector {
    Entry *start, *finish, *end;
};

extern "C" {
void *malloc(u32);
void *func_0044E280(u32);                                          // malloc's out-of-memory retry
Entry *func_00517120(Entry *, Entry *, Entry *, s32);              // uninitialized copy
void func_00517168(EntryVector *, Entry *, const Entry &);         // insert with reallocation
void func_005174E8(Entry *, const Entry &);                        // construct
void func_00517548(Entry *, u32);                                  // deallocate
void func_005175BC(Entry *, Entry *, s32);                         // destroy
void func_005175CC(EntryVector *, u32);                            // reserve
void func_00517718(EntryVector *, const Entry &);                  // push_back
}

// The payload follows the 0x30-byte header and is padded to 16 bytes.
struct Record {
    u32 tag;
    u32 size;
    u32 pad[2];
    Name name;
    char data[1];
};

struct RecordCursor {
    Record *record;
    RecordCursor(Record *r) : record(r) {}
    Record *operator->() const { return record; }
    void next() { record = (Record *)((char *)record + ((record->size + 15) / 16) * 16 + 0x30); }
};

// Tags are three ASCII letters, read as a little-endian word.
enum {
    TAG_END = 0x646E65,
    TAG_PTS = 0x737470,
    TAG_TM2 = 0x326D74,
    TAG_ANM = 0x6D6E61,
    TAG_UIS = 0x736975,
    TAG_BIN = 0x6E6962,
    TAG_IPC = 0x637069,
    TAG_XML = 0x6C6D78
};

struct ArchiveLists {
    EntryVector points;    // 0x00 pts
    EntryVector textures;  // 0x0C tm2
    EntryVector anims;     // 0x18 anm
    EntryVector screens;   // 0x24 uis
    EntryVector binaries;  // 0x30 bin
    EntryVector packs;     // 0x3C ipc
    EntryVector documents; // 0x48 xml

    void clear()
    {
        points.start = 0;
        points.finish = 0;
        points.end = 0;
        textures.start = 0;
        textures.finish = 0;
        textures.end = 0;
        anims.start = 0;
        anims.finish = 0;
        anims.end = 0;
        screens.start = 0;
        screens.finish = 0;
        screens.end = 0;
        binaries.start = 0;
        binaries.finish = 0;
        binaries.end = 0;
        packs.start = 0;
        packs.finish = 0;
        packs.end = 0;
        documents.start = 0;
        documents.finish = 0;
        documents.end = 0;
    }
};

static inline void reserveFirst(EntryVector &v, u32 count)
{
    Entry *storage = (Entry *)malloc(count * sizeof(Entry));
    if (storage == 0)
        storage = (Entry *)func_0044E280(count * sizeof(Entry));
    func_00517120(0, 0, storage, 0);
    func_005175BC(v.start, v.finish, 0);
    func_00517548(v.start, v.end - v.start);
    v.start = storage;
    v.finish = storage;
    v.end = storage + count;
}

static inline void pushFirst(EntryVector &v, const Entry &entry)
{
    if (v.finish != v.end) {
        if (v.finish != 0)
            func_005174E8(v.finish, entry);
        v.finish++;
    } else {
        func_00517168(&v, v.finish, entry);
    }
}

extern "C" void func_0026DF98(ArchiveLists *self, Record *first)
{
    self->clear();
    reserveFirst(self->points, 4);
    func_005175CC(&self->textures, 4);
    RecordCursor record(first);
    /* matching device: unused local that keeps the 16-byte gap at the bottom of the frame. */
    u128 unused[1];
    for (;;) {
        switch (record->tag) {
        case TAG_PTS:
            pushFirst(self->points, Entry(record->name, record->data, record->size));
            break;
        case TAG_TM2:
            func_00517718(&self->textures, Entry(record->name, record->data, record->size));
            break;
        case TAG_ANM:
            func_00517718(&self->anims, Entry(record->name, record->data, record->size));
            break;
        case TAG_UIS:
            func_00517718(&self->screens, Entry(record->name, record->data, record->size));
            break;
        case TAG_BIN:
            func_00517718(&self->binaries, Entry(record->name, record->data, record->size));
            break;
        case TAG_IPC:
            func_00517718(&self->packs, Entry(record->name, record->data, record->size));
            break;
        case TAG_XML:
            func_00517718(&self->documents, Entry(record->name, record->data, record->size));
            break;
        case TAG_END:
            return;
        }
        record.next();
    }
}

extern "C" void func_0026E24C(ArchiveLists *self, Record *first)
{
    self->clear();
    func_005175CC(&self->points, 4);
    func_005175CC(&self->textures, 4);
    RecordCursor record(first);
    /* matching device: unused local that keeps the 16-byte gap at the bottom of the frame. */
    u128 unused[1];
    for (;;) {
        switch (record->tag) {
        case TAG_PTS:
            func_00517718(&self->points, Entry(record->name, record->data, record->size));
            break;
        case TAG_TM2:
            func_00517718(&self->textures, Entry(record->name, record->data, record->size));
            break;
        case TAG_ANM:
            func_00517718(&self->anims, Entry(record->name, record->data, record->size));
            break;
        case TAG_UIS:
            func_00517718(&self->screens, Entry(record->name, record->data, record->size));
            break;
        case TAG_BIN:
            func_00517718(&self->binaries, Entry(record->name, record->data, record->size));
            break;
        case TAG_IPC:
            func_00517718(&self->packs, Entry(record->name, record->data, record->size));
            break;
        case TAG_XML:
            func_00517718(&self->documents, Entry(record->name, record->data, record->size));
            break;
        case TAG_END:
            return;
        }
        record.next();
    }
}
