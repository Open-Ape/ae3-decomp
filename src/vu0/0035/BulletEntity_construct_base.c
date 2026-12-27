/* matching device: enable VU0 for the two direction calculations. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;
/* The query writes the normal at 0x10 and the hit byte at 0x2C. */
typedef struct { Vec point, normal; u8 pad[12]; u8 hit; } Hit;

/* matching device: vf0 supplies the unit numerator. */
register Vec unit asm("vf0");

/* matching device: accumulate XYZ squares before waiting on the reciprocal length. */
static inline Vec Normalize(Vec v)
{
    Vec squares = __builtin_mips5900_vmul(15, v, v, v);
    squares = __builtin_mips5900_vaddbc(11, squares, squares, 2, squares);
    squares = __builtin_mips5900_vaddbc(15, squares, squares, 4, squares);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, squares, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* matching device: form the XYZ cross product using the VU accumulator. */
static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

extern const char D_00713770[];
extern char BulletEntity_vtable[];
extern const s128 D_00713760; /* "weapon" */
Name Octaword_fromText(const char *);
void Entity_construct_base(void *, const char *, s32, Name *, s32);
s32 AimList_choose(void *, s32);
void LineHit_construct(Hit *, s128, s128, s32, s32, s32);
void *slingshot_getName(void);
s32 getPlayer(void);
void *Bullet_create(void *, const char *, s128, s128, s32);
void EntityHandle_assign(void *, void *);
void *EntityHandle_get(void *);
void *weapon_getBulletParams(void *);

/* Makes a special shot of the player: fires the real bullet towards the first target of the list, along the ground, or
 * straight on. */
void BulletEntity_construct_base(u8 *self, const char *text, void *list, s128 position, s128 direction)
{
    struct { Name name; Hit hit; } local;
    local.name = Octaword_fromText(text);
    Entity_construct_base(self, D_00713770, 0x80, &local.name, 2);
    M2C_FIELD(self, s32 *, 0x58) = 0;
    self[0x64] = 0;
    *(void **)self = BulletEntity_vtable;
    M2C_FIELD(self, s128 *, 0x70) = direction;
    if (list) {
        /* matching device: merge both direction calculations in vf2. */
        register Vec delta asm("vf2");
        if (M2C_FIELD(list, s32 *, 8) > 0) {
            void *entry = (void *)AimList_choose(list, 0);
            if (!entry)
                goto create;
            Vec pos = M2C_FIELD(entry, Vec *, 0x20);
            Vec up = (Vec)m2c_ee_vec4_bits(0, 3.0f, 0, 0);
            Vec target = __builtin_mips5900_vadd(15, pos, up, pos);
            delta = __builtin_mips5900_vsub(15, target, (Vec)position, target);
        } else {
            Vec offset = __builtin_mips5900_vmulf(15, (Vec)direction, 5.0f, (Vec)direction);
            Vec start = __builtin_mips5900_vadd(15, (Vec)position, offset, offset);
            Vec down = (Vec)m2c_ee_vec4_bits(0, -20.0f, 0, 0);
            Vec end = __builtin_mips5900_vadd(15, start, down, down);
            LineHit_construct(&local.hit, (s128)start, (s128)end, 0, 0, 0);
            if (!local.hit.hit)
                goto create;
            Vec normal = local.hit.normal;
            Vec cross = Cross(normal, (Vec)direction);
            /* matching device: keep the squared length in vf3 alongside the normal. */
            register Vec sq asm("vf3") = __builtin_mips5900_vmul(15, cross, cross, cross);
            sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
            sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
            f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
            Vec side = __builtin_mips5900_vmulf(15, cross, inv, sq);
            /* matching device: retain the cross product until its scale is applied. */
            asm("" : : "j"(cross));
            delta = Cross(side, normal);
        }
        M2C_FIELD(self, Vec *, 0x70) = Normalize(delta);
    }
create:
    {
        void *manager = slingshot_getName();
        s32 id = getPlayer();
        void *entry = Bullet_create(manager, text, position, M2C_FIELD(self, s128 *, 0x70), id);
        EntityHandle_assign(self + 0x58, entry);
        Entity *object = EntityHandle_get(self + 0x58);
        WeaponPart *weapon = object->vtable->query(object, D_00713760);
        M2C_FIELD(self, void **, 0x60) = weapon_getBulletParams(weapon);
    }
}
