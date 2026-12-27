#include "common.h"

/* Names and layouts are inferred from the offsets into the loaded file and the table calls. */
struct Name {
    s128 v[2];
    /* matching device: the empty constructor leaves the empty array loop seen in retail. */
    Name() {}
};
struct FileHead {
    s32 nameCount, nameOffset, linkCount, linkOffset;
    s32 recordCount;
    s32 recordOffset[1];
};
struct FileRecord {
    char name[0x20];
    f32 from[4], to[4];
    s32 flags;
    u16 secondCount, second, firstCount, first, linkCount, link;
};
struct Record {
    s128 v[6];
};
struct Reader {
    u8 *base;
    FileHead *head;
    char (*names)[0x20];
    u16 *links;
    Reader(u8 *file)
        : base(file), head((FileHead *)file), names((char (*)[0x20])(file + head->nameOffset)),
          links((u16 *)(file + head->linkOffset)) {}
};

extern "C" {
void MemoryPool_construct(void *, s32, s32, s32) throw();
void NameMap_construct(void *) throw();
void *MemoryPool_allocate(void *) throw();
Name Octaword_fromText(const char *) throw();
/* matching device: the definition takes the three array addresses as integers. */
void pathSequence_construct(Record *, const Name &, u128, u128, Name *, s32, Name *, s32, Record **, s32, s32) throw();
/* matching device: the definition takes the record address as an integer value. */
void NameMap_add(void *, const Name *, Record *) throw();
}

struct Pool {
    s32 words[4];
};
struct Table {
    s32 word;
};
struct Names {
    Name *data;
    void allocate(s32 count) { data = new Name[count]; }
};
struct Set {
    Reader *reader;
    Pool pool;
    Names names;
    Record **links;
    Table table;
};

typedef s32 v4si __attribute__((mode(V4SI)));

static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    v4si zw, xy;
    /* matching device: pack the float words in general registers. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Turns the actionseq file of a stage into path sequences: converts names to keys, makes one record per sequence and
 * links the records. */
extern "C" void ActionSequences_read(Set *self, u8 *file)
{
    MemoryPool_construct(&self->pool, 0x60, 0x18, 1);
    NameMap_construct(&self->table);
    self->reader = new Reader(file);
    self->names.allocate(((FileHead *)file)->nameCount);
    self->links = new Record *[self->reader->head->linkCount];
    for (s32 i = 0; i < self->reader->head->nameCount; i++)
        self->names.data[i] = Octaword_fromText(self->reader->names[i]);
    for (s32 i = 0; i < self->reader->head->recordCount; i++) {
        s32 *offsets = self->reader->head->recordOffset;
        FileRecord *source = (FileRecord *)(self->reader->base + offsets[i]);
        Record *record = (Record *)MemoryPool_allocate(&self->pool);
        Name name = Octaword_fromText(source->name);
        Record made;
        pathSequence_construct(&made, name, makeVector(source->from[0], source->from[1], source->from[2], 0.0f),
                      makeVector(source->to[0], source->to[1], source->to[2], 0.0f),
                      self->names.data + source->first, source->firstCount,
                      self->names.data + source->second, source->secondCount,
                      self->links + source->link, source->linkCount, source->flags);
        *record = made;
        NameMap_add(&self->table, &name, record);
        for (s32 j = 0; j < self->reader->head->linkCount; j++)
            if (self->reader->links[j] == i)
                self->links[j] = record;
    }
}
