/*
 * The table of the loaded I3R files (include/game/files/i3r_table.h).
 */
/* matching device: the lists take their memory from malloc, as in the library of the game. */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>
#include "game/files/i3r_table.h"
#include "game/system/name_map.h"
#include "name_compare.h"

using simd::Octaword;

/* Whether two texts of up to 31 characters are the same. */
static inline bool isSame(const Octaword &a, const Octaword &b)
{
    return sameNameAsm2(a.lo, b.lo) && sameNameAsm2(a.hi, b.hi);
}

/* A pool whose elements are all of one type. */
template <class T> struct Pool : MemoryPool {
    Pool(s32 count, UsingHeap heap)
    {
        /* matching device: two statements without any code. The compiler counts them when it decides whether to call this
         * function or to put it in its place; probably they were checks of the development version. */
        do {} while (0);
        do {} while (0);
        MemoryPool_construct(this, sizeof(T), count, heap);
    }
};

/* The map from names, made together with the object that it is a part of. */
struct OwnNameMap : NameMap {
    OwnNameMap() { NameMap_construct(this); }
};

/* Items by number. A new item takes its number from a list of free ones, and a removed one gives it back. */
template <class T> struct NumberedList {
    T *items;                               /* 0x00: 0 where there is none */
    s32 *freeNumbers;                       /* 0x04: the free ones stand from place `count` on */
    s32 count;                              /* 0x08 */
    s32 capacity;                           /* 0x0C */

    NumberedList(s32 capacity)
    {
        items = (T *)operator new(capacity * sizeof(T));
        freeNumbers = (s32 *)operator new(capacity * sizeof(s32));
        this->capacity = capacity;
        count = 0;
        for (s32 i = 0; i < capacity; i++)
            freeNumbers[i] = i;
        for (s32 i = 0; i < capacity; i++)
            items[i] = 0;
    }
    s32 add(T item)
    {
        s32 number = freeNumbers[count++];
        items[number] = item;
        return number;
    }
    void remove(s32 number)
    {
        count--;
        items[number] = 0;
        freeNumbers[count] = number;
    }
    bool isUsed(s32 number)
    {
        if (number < 0 || number >= capacity)
            return false;
        return items[number] != 0;
    }
};

/*
 * Values that are found by a name or by a number. There can be `capacity` of them, which add does not check. remove frees the
 * entry, but not what its value points to.
 */
template <class T> struct NumberedNameMap {
    struct Entry {
        s32 number;                         /* 0x00 */
        T value;                            /* 0x04 */
        Octaword name;                      /* 0x10 */
    };

    OwnNameMap names;                       /* 0x00: the entries by name */
    Pool<Entry> pool;                       /* 0x04 */
    NumberedList<Entry *> entries;          /* 0x14 */

    NumberedNameMap(s32 capacity);
    s32 add(const Octaword &name, T value);
    Entry *find(const Octaword &name);
    bool remove(s32 number);
    s32 getNames(Octaword *out, s32 max);
    T get(s32 number) { return entries.items[number]->value; }
};

template <class T> NumberedNameMap<T>::NumberedNameMap(s32 capacity) : pool(64, MemoryPool::HEAP_NEW), entries(capacity)
{
}

template <class T> s32 NumberedNameMap<T>::add(const Octaword &name, T value)
{
    Entry *entry = (Entry *)MemoryPool_allocate(&pool);
    entry->value = value;
    entry->number = entries.add(entry);
    entry->name = name;
    NameMap_add(&names, &name, entry);
    return entry->number;
}

template <class T> typename NumberedNameMap<T>::Entry *NumberedNameMap<T>::find(const Octaword &name)
{
    return (Entry *)NameMap_find(&names, &name);
}

template <class T> bool NumberedNameMap<T>::remove(s32 number)
{
    Entry *entry = entries.items[number];
    if (entry != 0) {
        entries.remove(entry->number);
        NameMap_remove(&names, &entry->name);
        MemoryPool_free(&pool, entry);
        return true;
    }
    return false;
}

template <class T> s32 NumberedNameMap<T>::getNames(Octaword *out, s32 max)
{
    s32 found = 0;
    s32 capacity = entries.capacity;
    for (s32 i = 0; i < capacity && found < max; i++) {
        if (entries.isUsed(i)) {
            out++;
            out[-1] = entries.items[i]->name;
            found++;
        }
    }
    return found;
}

/* A pair of texts that belongs to an entry. */
struct I3rProperty {
    Octaword name;
    Octaword value;

    I3rProperty(const Octaword &name, const Octaword &value) : name(name), value(value) {}
    I3rProperty(const I3rProperty &other) : name(other.name), value(other.value) {}
};

struct I3rRange {
    f32 start;
    f32 end;
    s32 words[0];                           /* matching device: a copy of the range may change any number of 32 bits */
};

/* One file of an entry. */
struct I3rLevel {
    void *data;                             /* 0x00 */
    I3rRange range;                         /* 0x04: distances from the camera, probably */

    I3rLevel() {}
    I3rLevel(void *data, f32 start, f32 end) : data(data)
    {
        range.start = start;
        range.end = end;
    }
};

enum { MAX_LEVELS = 3 };

struct I3rEntry {
    Octaword name;                          /* 0x00 */
    s32 count;                              /* 0x20: files */
    s32 priority;                           /* 0x24: "prio" in the archive */
    I3rLevel levels[MAX_LEVELS];            /* 0x28 */
    std::vector<I3rProperty> *properties;   /* 0x4C: made for the first property */

    I3rEntry(const Octaword &name, void *data, f32 start, f32 end);
    ~I3rEntry() { delete properties; }
    static void *operator new(size_t, MemoryPool *pool) { return MemoryPool_allocate(pool); }
};

/* sizeof is 0x50. */

enum { MAX_ENTRIES = 512 };

struct I3rTableState {
    NumberedNameMap<I3rEntry *> entries;    /* 0x00 */
    Pool<I3rEntry> pool;                    /* 0x24 */

    I3rTableState() : entries(MAX_ENTRIES), pool(64, MemoryPool::HEAP_NEW) {}
};

inline I3rEntry::I3rEntry(const Octaword &name, void *data, f32 start, f32 end) : name(name), priority(1000)
{
    count = 1;
    levels[0].range.end = end;
    levels[0].data = data;
    levels[0].range.start = start;
    properties = 0;
}

extern "C" {
/* Appends a property. An older one with the same name stays, and is the one that is found. */
void I3rEntry_addProperty(I3rEntry *self, const Octaword &name, const Octaword &value)
{
    if (self->properties == 0)
        self->properties = new std::vector<I3rProperty>;
    self->properties->push_back(I3rProperty(name, value));
}

/* Looks for the first property with this name and copies its value. */
bool I3rEntry_getProperty(I3rEntry *self, const Octaword &name, Octaword *value)
{
    std::vector<I3rProperty> *properties = self->properties;
    if (properties == 0) {
        /* matching device: both ways out share this one. */
    none:
        return false;
    }
    for (u32 i = 0;; i++) {
        if (i >= properties->size())
            goto none;
        I3rProperty *property = &(*properties)[i];
        if (isSame(property->name, name)) {
            *value = property->value;
            return true;
        }
    }
}

}

I3rTable::I3rTable() : state(new I3rTableState)
{
}

extern "C" {
I3rTable *i3rTable()
{
    static I3rTable table;
    return &table;
}

/*
 * Makes a new entry, or puts the file into the entry with this name, before the first one that begins where this one ends or
 * further away. A second file for the range from 0 is ignored: it is the same file loaded once more. There is no check that an
 * entry has at most three files.
 */
s32 I3rTable_add(I3rTable *self, const Octaword &name, void *data, f32 start, f32 end)
{
    s32 number = I3rTable_find(self, name);
    if (number < 0) {
        I3rEntry *entry = new (&self->state->pool) I3rEntry(name, data, start, end);
        number = self->state->entries.add(name, entry);
    } else {
        I3rEntry *entry = self->state->entries.get(number);
        s32 place = -1;
        if (start == 0.0f && entry->levels[0].range.start == 0.0f)
            return number;
        for (s32 i = 0; i < entry->count; i++) {
            if (end <= entry->levels[i].range.start) {
                place = i;
                break;
            }
        }
        if (place < 0) {
            entry->levels[entry->count] = I3rLevel(data, start, end);
            entry->count++;
        } else {
            s32 count = entry->count;
            for (s32 i = place; i < count; i++)
                entry->levels[i + 1] = entry->levels[i];
            entry->levels[place] = I3rLevel(data, start, end);
            entry->count++;
        }
    }
    return number;
}

/* The number stands at the beginning of the entry. */
s32 I3rTable_find(I3rTable *self, const Octaword &name)
{
    s32 *entry = (s32 *)self->state->entries.find(name);
    return entry ? *entry : -1;
}

/* Deletes the entry and its properties. The files belong to those who loaded them. */
void I3rTable_removeEntry(I3rTable *self, s32 number)
{
    I3rEntry *entry = self->state->entries.get(number);
    self->state->entries.remove(number);
    entry->~I3rEntry();
    MemoryPool_free(&self->state->pool, entry);
}

void I3rTable_remove(I3rTable *self, const Octaword &name, void *data)
{
    NumberedNameMap<I3rEntry *>::Entry *entry = self->state->entries.find(name);
    if (entry) {
        if (data == 0 || data == entry->value->levels[0].data)
            I3rTable_removeEntry(self, entry->number);
    }
}

/* The other functions only read or write one value of an entry; the header says what each of them is. */
void *I3rTable_getData(I3rTable *self, s32 entry, s32 level)
{
    return self->state->entries.get(entry)->levels[level].data;
}

void *I3rTable_findData(I3rTable *self, const Octaword &name, s32 level)
{
    s32 number = self->state->entries.find(name)->number;
    return self->state->entries.get(number)->levels[level].data;
}

s32 I3rTable_getLevelCount(I3rTable *self, u32 entry)
{
    return self->state->entries.get(entry)->count;
}

void I3rTable_getRange(I3rTable *self, s32 entry, s32 level, f32 *start, f32 *end)
{
    *start = self->state->entries.get(entry)->levels[level].range.start;
    *end = self->state->entries.get(entry)->levels[level].range.end;
}

s32 I3rTable_getPriority(I3rTable *self, u32 entry)
{
    return self->state->entries.get(entry)->priority;
}

void I3rTable_setPriority(I3rTable *self, s32 entry, s32 priority)
{
    self->state->entries.get(entry)->priority = priority;
}

s32 I3rTable_getNames(I3rTable *self, Octaword *names, s32 max)
{
    return self->state->entries.getNames(names, max);
}

void I3rTable_addProperty(I3rTable *self, s32 entry, const Octaword &name, const Octaword &value)
{
    I3rEntry_addProperty(self->state->entries.get(entry), name, value);
}

s32 I3rTable_getProperty(I3rTable *self, s32 entry, const Octaword &name, Octaword *value)
{
    return I3rEntry_getProperty(self->state->entries.get(entry), name, value);
}

}
