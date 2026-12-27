/* The constructor of TravelDemoManagerEntity. It stands beside trap_functions.cpp because it matches only when the members are
 * filled in directly, without the constructors of their classes. */
#include "game/scripts/travel_station.h"

typedef int Words __attribute__((vector_size(16)));

extern "C" {
void Entity_construct_base(Entity *self, const char *className, s32 size, const simd::Octaword &name, s32 kind);
void LayoutSet_construct(PictureList *pictures);
void TagHandler_construct_base(TagHandler *tag);
extern const void *const TravelDemoManagerEntity_vtable[];
extern const void *const TravelDemoPart_vtable[];
extern const void *const AkieTagHandler_vtable[];
}

/* matching device: as a plain number a vector conflicts with all other loads and stores, which keeps their order. */
#define PLAIN(vector) (*(s128 *)&(vector))

/* The low pair is packed first here, unlike in m2c_ee_vec4_bits. */
static inline u128 vectorOf(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack pairs of floats without a conversion. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* The compiler writes a constructor twice, as a base and as a complete object. */
__attribute__((always_inline)) static inline void construct(TravelDemoManagerEntity *self, const simd::Octaword &name, const TravelDemoOrder &order)
{
    TagHandler *tag = &self->tag;
    Entity_construct_base(self, "TravelDemoManager", sizeof(TravelDemoManagerEntity), name, ENTITY_GIMMICK);
    f32 zero = 0.0f;
    /* matching device: one register has the zero for all floats. */
    asm("" : "+f"(zero));
    *(const void **)self = TravelDemoManagerEntity_vtable;
    LayoutSet_construct(&self->parts);
    self->wait = -1;
    PLAIN(self->order.f10) = PLAIN(order.f10);
    self->motion.mode = 0;
    self->comment = 0;
    PLAIN(self->order.f20) = PLAIN(order.f20);
    /* matching device: the two numbers are loaded together and stored in this order. */
    register s32 number asm("t5") = order.item.number;
    register s32 type asm("t6") = order.item.type;
    asm("" : "+r"(number), "+r"(type));
    asm("" : "+r"(type));
    self->order.item.number = number;
    self->order.item.type = type;
    *(const void **)&self->part = TravelDemoPart_vtable;
    self->motion.value = zero;
    self->motion.step = zero;
    self->motion.target = zero;
    self->motion.rate = zero;
    self->motion.wraps = false;
    self->dialog = 0;
    self->step = 0;
    self->frames = 0;
    self->active = false;
    self->closing = false;
    self->answer = 0;
    self->voice = 0;
    self->part.owner = self;
    TagHandler_construct_base(tag);
    self->tag.owner = self;
    *(const void **)tag = AkieTagHandler_vtable;
    TagHandler_setTag(tag, "akie");
    if (order.item.type == TRAVEL_BY_NAME) {
        const TravelItemRow *row = travelDemo_findItem(&order.item);
        s32 rowType = row->type;
        s32 rowNumber = row->number;
        self->order.item.number = rowNumber;
        self->order.item.type = rowType;
    }
    self->yaw = zero;
    self->pitch = zero;
    self->model = 0;
    self->secondModel = 0;
    (u128 &)self->modelPosition = vectorOf(4.2f, 2.5f, 100.0f, zero);
    tags_addHandler(tag);
    self->commented = false;
}

extern "C" {
void TravelDemoManagerEntity_construct_base(TravelDemoManagerEntity *self, const simd::Octaword &name, const TravelDemoOrder &order)
{
    construct(self, name, order);
}

void TravelDemoManagerEntity_construct(TravelDemoManagerEntity *self, const simd::Octaword &name, const TravelDemoOrder &order)
{
    construct(self, name, order);
}
}
