#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 for the horizontal direction. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the one for reciprocal square root. */
register Vec unit asm("vf0");

static inline bool equal(s128 a, s128 b)
{
    s128 mask = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce the comparison mask to one flag. */
    asm("ppach %0,$0,%1" : "=r"(result) : "r"(mask));
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(result));
    return result;
}

struct Name {
    s128 lo, hi;
    bool operator==(const Name &n) const {
        return equal(lo, n.lo) && equal(hi, n.hi);
    }
};

struct Group { Name **first; s32 size; };
struct Manager { s32 pad; s32 count; Group *groups; Name **list; };
struct Object { u8 pad[0x20]; Vec pos, field30, target; };
struct Count { u8 *table; s32 value; };
struct List { u8 *table; Name **items; s32 index; };
struct Lookup { u8 *table; Name key; Name *result; };
struct Find { u8 *table; s128 key; Object *result; };

extern "C" {
extern Manager D_0063DD10;
extern void *D_00649D60;
extern u8 D_006AAA40[], D_006AA9E0[], D_006AA9F8[], D_006AA9C8[], D_006AA9B0[], D_006AA998[];
extern u8 D_006AAA70[], D_006AAA58[];
extern s128 D_006D0870, D_006D0880;
void func_0027242C(void *, void *);
void func_004C28E8(void *);
Name *func_0027219C(Name *);
s32 func_0018A69C(const s128 *);
void ConteLauncherEntity_create(Object *, Vec, Vec, s128);
void *memcpy(void *, const void *, u32);
}

static inline void finish(void *p)
{
    *(u8 **)p = D_006AAA70;
    func_004C28E8(p);
}

static inline Vec direction(Vec target, Vec pos)
{
    s128 diff = (s128)__builtin_mips5900_vsub(15, target, pos, target);
    s128 xy;
    /* matching device: clear Y while retaining X and the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(diff));
    Vec v = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(diff, diff), xy);
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sum, 1));
    return __builtin_mips5900_vmulf(15, v, inv, sum);
}

extern "C" void func_0018A0EC()
{
    Count count, extra;
    List list;
    Lookup lookup;
    /* matching device: reserve a quadword for the request before the object lookup. */
    struct Request { u8 *table; } __attribute__((aligned(16))) request;
    Find find;
    s128 key;
    count.table = D_006AAA40;
    count.value = 0;
    func_0027242C(D_00649D60, &count);
    D_0063DD10.list = 0;
    D_0063DD10.count = 0;
    D_0063DD10.groups = 0;
    if (count.value) {
        extra.table = D_006AA9E0;
        extra.value = 0;
        func_0027242C(D_00649D60, &extra);
        s32 total = extra.value + count.value;
        Name **items = new Name *[total + 1];
        items[total] = 0;
        list.table = D_006AA9F8;
        list.items = items;
        list.index = 0;
        func_0027242C(D_00649D60, &list);

        /* Mark the start of each chain in the high bit. */
        for (s32 i = 0; i < count.value; ++i) {
            s32 j = 0;
            bool found = false;
            if (j < count.value) {
                /* matching device: advance the scan in s0 before the key lookup. */
                register Name **scan asm("s0") = items;
                do {
                    Name *n = (Name *)((u32)*scan++ & 0x7FFFFFFF);
                    asm("" : "+r"(scan));
                    if (*func_0027219C(items[i]) == *n) {
                        found = true;
                        break;
                    }
                } while (++j < count.value);
            }
            if (!found) {
                items[i] = (Name *)((u32)items[i] | 0x80000000);
                ++D_0063DD10.count;
            }
        }

        /* matching device: keep the byte offset and base live across the group allocation. */
        asm("" : : "r"(total * sizeof(*items)), "r"(items));
        D_0063DD10.groups = new Group[D_0063DD10.count];
        Name **pending = new Name *[total + 1];
        memcpy(pending, items, (total + 1) * sizeof(*items));

        /* Follow matching names in the copy and store each chain contiguously. */
        s32 group = 0;
        s32 end = 0;
        for (s32 i = 0; i < count.value; ++i) {
            if (!((u32)pending[i] & 0x80000000))
                continue;
            Name *first = (Name *)((u32)pending[i] & 0x7FFFFFFF);
            Name *key = func_0027219C(first);
            lookup.table = D_006AA9C8;
            lookup.key = *key;
            lookup.result = 0;
            func_0027242C(D_00649D60, &lookup);
            if (lookup.result) {
                items[end] = lookup.result;
                D_0063DD10.groups[group].first = &items[end];
                D_0063DD10.groups[group].size = 2;
                items[++end] = first;
            } else {
                items[end] = first;
                D_0063DD10.groups[group].first = &items[end];
                D_0063DD10.groups[group].size = 1;
            }
            pending[i] = 0;
            bool more;
            do {
                more = false;
                for (s32 j = 0; j < count.value; ++j) {
                    if (!pending[j] || ((u32)pending[j] & 0x80000000))
                        continue;
                    /* matching device: keep the tail address in s8 across the lookup. */
                    asm("");
                    if (*items[end] == *func_0027219C(pending[j])) {
                        items[++end] = pending[j];
                        pending[j] = 0;
                        ++D_0063DD10.groups[group].size;
                        more = true;
                        break;
                    }
                }
            } while (more);
            ++end;
            ++group;
            finish(&lookup);
        }
        D_0063DD10.list = items;
        delete[] pending;
        finish(&list);
        finish(&extra);
    }

    /* matching device: keep the request address in s1 for both calls. */
    register Request *req asm("s1") = &request;
    u8 *base = D_006AAA70;
    request.table = D_006AA9B0;
    func_0027242C(D_00649D60, req);
    key = D_006D0870;
    if (func_0018A69C(&key)) {
        find.table = D_006AA998;
        find.key = D_006D0880;
        find.result = 0;
        func_0027242C(D_00649D60, &find);
        Object *obj = find.result;
        if (obj) {
            Vec pos = obj->pos;
            Vec dir = direction(obj->target, pos);
            s128 pair = m2c_ee_ppacw_bits(1.0f, 1.0f);
            ConteLauncherEntity_create(obj, pos, dir, m2c_ee_ppacw(pair, pair));
        }
        find.table = D_006AAA58;
        func_004C28E8(&find);
    }
    request.table = base;
    func_004C28E8(req);
    /* matching device: share the base table in s0 across both finalizers. */
    register u8 *held asm("s0") = base;
    asm("" : : "r"(held));
    count.table = base;
    func_004C28E8(&count);
}
