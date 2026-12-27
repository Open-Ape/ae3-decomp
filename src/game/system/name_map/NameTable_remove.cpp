/*
 * Takes an entry out of a map of names. It stands alone because its comparisons need more tricks than the rest of name_map.cpp.
 */
#include "game/system/name_map.h"
#include "m2c_ee_packed.h"

typedef HashTable<simd::Octaword> NameTable;
typedef HashNode<simd::Octaword> NameNode;

extern "C" {
u8 sumOfBytes(u128 value);
void *NameTable_remove(NameTable *self, simd::Octaword key);
}

/* matching device: a second type for the same name. The compiler gives copies of both types different places on the stack, so the
 * second look at the list does not reuse those of the first one. */
struct OtherName {
    u128 lo, hi;
};

/* 0 if both are the same.
 * matching device: the bits of the comparison and the answer below are made by two statements. */
static inline u64 difference(u128 a, u128 b)
{
    s128 equal = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 mask = equal;
    u64 result;
    asm("nor %0,$0,%1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool same(u128 a, u128 b)
{
    s32 answer;
    asm("sltiu %0,%1,1" : "=r"(answer) : "r"(difference(a, b)));
    return answer;
}

/* The same with an answer of 64 bits. */
static inline s64 sameLong(u128 a, u128 b)
{
    s64 answer;
    asm("sltiu %0,%1,1" : "=r"(answer) : "r"(difference(a, b)));
    return answer;
}

/* matching device: the store that nobody reads keeps the compiler from joining the test with the branch before the last moment. */
static inline s64 sameFirstHalf(u128 a, u128 b)
{
    s128 equal = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 mask = equal;
    u64 bits;
    asm("nor %0,$0,%1" : "=r"(bits) : "r"(mask));
    s64 answer = 0;
    if (bits == 0) {
        answer = 1;
        mask = 0;
    }
    return answer;
}

static inline s64 operator==(simd::Octaword a, simd::Octaword b)
{
    return sameFirstHalf(a.lo, b.lo) && sameLong(a.hi, b.hi);
}

static inline s32 operator==(OtherName a, OtherName b)
{
    return same(a.lo, b.lo) && same(a.hi, b.hi);
}

template <class Name> static inline u32 bothSums(Name key)
{
    return sumOfBytes(key.lo) + sumOfBytes(key.hi);
}

template <class Name> static inline u32 listOf(Name key)
{
    return bothSums(key) & (HASH_LISTS - 1);
}

/* Returns the value of the entry, or 0 if there is none with this name. If its list is empty, it reads address 0. */
void *NameTable_remove(NameTable *self, simd::Octaword key)
{
    NameNode **list = (NameNode **)((u8 *)(listOf(key) * 4) + (u32)self->lists);
    NameNode *node = *list;

    if (node->key == key) {
        *list = node->next;
    } else {
        NameNode *previous = self->lists[listOf(*(OtherName *)&key)];
        for (;;) {
            node = previous->next;
            if (node == 0)
                return 0;
            if (*(OtherName *)&node->key == *(OtherName *)&key)
                break;
            previous = node;
        }
        previous->next = node->next;
    }
    void *value = node->value;
    MemoryPool_free(&self->nodes, node);
    return value;
}
