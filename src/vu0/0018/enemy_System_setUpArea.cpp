#include "m2c_ee_packed.h"
#include "name_compare.h"

/* matching device: -mvu0-use-vf1-vf31 for the horizontal direction. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the one for reciprocal square root. */
register Vec unit asm("vf0");

struct Name {
    s128 lo, hi;
    bool operator==(const Name &n) const {
        return sameNameAsm2(lo, n.lo) && sameNameAsm2(hi, n.hi);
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
extern void *stagePlaceholders;
extern u8 enemy_LinkedPlaceCounter_vtable[], enemy_LinkEndCounter_vtable[], enemy_LinkedPlaceCollector_vtable[], enemy_PlaceByNameFinder_vtable[], enemy_EnemySpawner_vtable[], enemy_ConteCameraFinder_vtable[];
extern u8 enemy_EnemyPlaceVisitor_vtable[], enemy_PlaceVisitor_vtable[];
extern s128 D_006D0870, D_006D0880;
void PlaceholderTable_visit(void *, void *);
void boss_PlaceVisitor_destruct_base(void *);
Name *Placeholder_getLink(Name *);
s32 enemy_System_countPlaces(const s128 *);
void ConteLauncherEntity_create(Object *, Vec, Vec, s128);
void *memcpy(void *, const void *, u32);
}

static inline void finish(void *p)
{
    *(u8 **)p = enemy_EnemyPlaceVisitor_vtable;
    boss_PlaceVisitor_destruct_base(p);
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

/* Called while an area is set up: chains linked enemy places into groups, creates the placed enemies and a conte
 * launcher if the stage has a conte camera. */
extern "C" void enemy_System_setUpArea()
{
    Count count, extra;
    List list;
    Lookup lookup;
    /* matching device: reserve a quadword for the request before the object lookup. */
    struct Request { u8 *table; } __attribute__((aligned(16))) request;
    Find find;
    s128 key;
    count.table = enemy_LinkedPlaceCounter_vtable;
    count.value = 0;
    PlaceholderTable_visit(stagePlaceholders, &count);
    D_0063DD10.list = 0;
    D_0063DD10.count = 0;
    D_0063DD10.groups = 0;
    if (count.value) {
        extra.table = enemy_LinkEndCounter_vtable;
        extra.value = 0;
        PlaceholderTable_visit(stagePlaceholders, &extra);
        s32 total = extra.value + count.value;
        Name **items = new Name *[total + 1];
        items[total] = 0;
        list.table = enemy_LinkedPlaceCollector_vtable;
        list.items = items;
        list.index = 0;
        PlaceholderTable_visit(stagePlaceholders, &list);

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
                    if (*Placeholder_getLink(items[i]) == *n) {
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
            Name *key = Placeholder_getLink(first);
            lookup.table = enemy_PlaceByNameFinder_vtable;
            lookup.key = *key;
            lookup.result = 0;
            PlaceholderTable_visit(stagePlaceholders, &lookup);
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
                    if (*items[end] == *Placeholder_getLink(pending[j])) {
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
    u8 *base = enemy_EnemyPlaceVisitor_vtable;
    request.table = enemy_EnemySpawner_vtable;
    PlaceholderTable_visit(stagePlaceholders, req);
    key = D_006D0870;
    if (enemy_System_countPlaces(&key)) {
        find.table = enemy_ConteCameraFinder_vtable;
        find.key = D_006D0880;
        find.result = 0;
        PlaceholderTable_visit(stagePlaceholders, &find);
        Object *obj = find.result;
        if (obj) {
            Vec pos = obj->pos;
            Vec dir = direction(obj->target, pos);
            s128 pair = m2c_ee_ppacw_bits(1.0f, 1.0f);
            ConteLauncherEntity_create(obj, pos, dir, m2c_ee_ppacw(pair, pair));
        }
        find.table = enemy_PlaceVisitor_vtable;
        boss_PlaceVisitor_destruct_base(&find);
    }
    request.table = base;
    boss_PlaceVisitor_destruct_base(req);
    /* matching device: share the base table in s0 across both finalizers. */
    register u8 *held asm("s0") = base;
    asm("" : : "r"(held));
    count.table = base;
    boss_PlaceVisitor_destruct_base(&count);
}
