/* Builds the node pool and the name map of a scene from its packed node table. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* One packed node. Field names are inferred. */
struct Entry {
    char name[0x40];
    f32 first[4], second[4], third[3];
    u8 pad6C[4];
    s32 kind, childCount, linked;
    u8 pad7C[4];
    char children[1][32]; /* childCount names, and one more when linked is set */
};
struct Table { s32 count; s32 offsets[1]; };

struct Reader {
    const u8 *data;
    const Table *table;
    const u8 *entries;

    Reader(const void *file)
    {
        data = (const u8 *)file;
        table = (const Table *)file;
        /* matching device: the sum starts with the scaled count. */
        entries = (const u8 *)(table->count * 16 + (u32)file + 0x20);
    }
    ~Reader() {}

    const Entry *entry(s32 i) const
    {
        if (i >= table->count)
            return 0;
        /* matching device: the byte offset is added to the table address, not the other way round. */
        return (const Entry *)(data + *(const s32 *)((const u8 *)table + (i << 2) + 4));
    }
};

struct Pool;
struct Map { void *impl; };
struct Node;

/* matching device: throw() leaves out the cleanup code of the new expressions. */
extern "C" {
extern const char D_006ED720[]; /* "_origin" */
Name Octaword_fromText(const char *);
void func_0036F150(Pool *, s32 size, s32 count, s32 grow) throw();
void *func_0036F1EC(Pool *) throw();
void func_0036D498(Map *);
void func_0036D610(Map *, const Name &, Node *);
void func_00518E94(Node *, const Name &, u128, u128, u128, s32 count, s32 linked, s32 kind) throw();
}

struct Pool {
    s32 words[4];
    Pool(s32 size, s32 count, s32 grow) { func_0036F150(this, size, count, grow); }
};

struct Node {
    Name name;
    u128 first, second, third;
    s32 kind, childCount, linked;
    Name *children;

    Node(const char *n, u128 a, u128 b, u128 c, s32 count, s32 linked, s32 kind)
    {
        /* matching device: the name is passed as a temporary here, which gives it its own stack slot. */
        func_00518E94(this, Octaword_fromText(n), a, b, c, count, linked, kind);
    }
    Node(const Entry *e)
    {
        /* matching device: the vectors are packed from the last to the first. */
        u128 c = makeVec4(e->third[0], e->third[1], e->third[2], 0.0f);
        u128 b = makeVec4(e->second[0], e->second[1], e->second[2], e->second[3]);
        u128 a = makeVec4(e->first[0], e->first[1], e->first[2], e->first[3]);
        Name key = Octaword_fromText(e->name);
        func_00518E94(this, key, a, b, c, e->childCount, e->linked, e->kind);
    }
    void *operator new(__SIZE_TYPE__, Pool *pool) throw() { return func_0036F1EC(pool); }

    void setChild(s32 i, const Name &child) { children[i] = child; }
};

struct Scene {
    Pool *pool;
    Map map;
};

static inline void insert(Map *map, const Name &key, Node *node) { func_0036D610(map, key, node); }

extern "C" void func_00518AA8(Scene *self, const void *file)
{
    Map *map = &self->map;
    func_0036D498(map);
    Reader *reader = new Reader(file);
    self->pool = new Pool(sizeof(Node), reader->table->count + 1, 1);
    insert(map, Octaword_fromText(D_006ED720),
           new (self->pool) Node(D_006ED720, makeVec4(0.0f, 0.0f, 0.0f, 0.0f), makeVec4(0.0f, 0.0f, 0.0f, 0.0f),
                                 makeVec4(0.0f, 0.0f, 0.0f, 0.0f), 0, 0, 0));
    for (s32 i = 0; i < reader->table->count; i++) {
        const Entry *e = reader->entry(i);
        Node *node = new (self->pool) Node(e);
        s32 j;
        for (j = 0; j < e->childCount; j++)
            node->setChild(j, Octaword_fromText(e->children[j]));
        if (e->linked)
            node->setChild(j, Octaword_fromText(e->children[j]));
        insert(map, Octaword_fromText(e->name), node);
    }
    delete reader;
}
