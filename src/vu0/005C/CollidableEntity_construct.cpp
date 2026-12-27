/* Constructor of a placed model with an optional listener: loads the model by name, applies
 * its start clip and registers it under that name.
 * Built with -mvu0-use-vf1-vf31 for the identity matrices from vf0. */
#include "game/entity/CollidableEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the basis vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

typedef m2c_ee_v2di V2;
typedef m2c_ee_v4si V4;

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };
/* matching device: the vector members order the zero stores behind the first comparison. */
struct EmptyName {
    mutable V4 q[2];
    enum FirstHalf { kFirstHalf };
    EmptyName(FirstHalf) { q[0] = (V4)(s128)0; }
    EmptyName() { q[0] = (V4)(s128)0; q[1] = (V4)(s128)0; }
};

struct Matrix;
extern "C" void Matrix_construct(Matrix *) throw();

enum Raw { kRaw };
struct Matrix {
    s128 row[4];
    Matrix() { Matrix_construct(this); }
    Matrix(Raw) {}
};

/* Layouts inferred from the parameter copy and the callees. Names are guesses. */
struct Listener { void (**vt)(Listener *, void *); };
struct Skeleton;
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };

static inline bool HasNoModel(const CollidableEntity *self, const EmptyName &k)
{
    return sameName(self->settings.model.lo, (s128)k.q[0]) && sameName(self->settings.model.hi, (s128)k.q[1]);
}
/* Lets it collide, takes over the start placement and tells whether an animation is named.
 * matching device: the memory operands and the tied zero fix the order of the stores
 * around the first half of the empty-name test. */
static inline bool Start(CollidableEntity *self, const EmptyName &none)
{
    s128 &position = (s128 &)self->settings.transform.position;
    s128 &rotation = (s128 &)self->settings.transform.rotation;
    u64 mask = equalWords(self->settings.animation.lo, 0);
    s128 low = self->settings.startPosition;
    __asm__("nor %0,$0,%1" : "=r"(mask) : "r"(mask), "m"(none.q[0]));
    none.q[1] = (V4)(s128)0;
    s32 first;
    __asm__("sltiu %0,%1,1" : "=r"(first)
            : "r"(mask), "m"(none.q[1]), "m"(self->collides), "m"(self->soundHolder), "m"(position), "m"(rotation));
    self->collides = true;
    s128 high = self->settings.startRotation;
    position = low;
    rotation = high;
    s32 same;
    __asm__("daddu %0,$0,$0" : "=r"(same)
            : "m"(position), "m"(rotation), "m"(self->soundHolder), "m"(self->collides));
    self->soundHolder = 0;
    if (first)
        same = emptyName(self->settings.animation.hi) != 0;
    return (same ^ 1) != 0;
}

extern "C" {
extern const char D_00717470[], D_00717480[], CollidableEntity_vtable[];
void Entity_construct_base(CollidableEntity *, const char *, u32, const Name *, s32) throw();
void Timer_set(f32 *, f32) throw();
void *getSceneManager() throw();
Name Octaword_fromText(const char *) throw();
s32 SceneManager_find(void *, const Name &) throw();
Model *Scene_createModel(s32, const Name *, const Matrix *, s32) throw();
void MessagePipe_construct(void *) throw();
void Animator_setMotionByName(Skeleton *, const Name *) throw();
void *getShapeFiles() throw();
void ShapeFiles_applyTo(void *, const Name *, Model *) throw();
void *getCollisionMeshes() throw();
void CollisionMeshes_attachTo(void *, const Name *, Model *) throw();
void CollidableEntity_construct(CollidableEntity *self, const CollidableEntitySettings *p);
}

void CollidableEntity_construct(CollidableEntity *self, const CollidableEntitySettings *p)
{
    Entity_construct_base(self, D_00717470, sizeof(CollidableEntity), (const Name *)&p->name, 5);
    *(const void **)self = CollidableEntity_vtable;
    Timer_set(&self->time, 0.0f);
    self->settings = *p;
    /* One zero is shared by the three identity matrices below. Each is built in a scratch copy too. */
    V2 zero = (V2)(s128)0;
    {
        Matrix place(kRaw);
        {
            Matrix scratch;
            V2 w = __builtin_mips5900_pcpyud(zero, (V2)__builtin_mips5900_prot3w((V4)unit));
            V2 y = __builtin_mips5900_pcpyud(w, zero);
            V4 x = __builtin_mips5900_prot3w((V4)y);
            V4 z = __builtin_mips5900_prot3w(x);
            scratch.row[1] = (s128)y;
            scratch.row[3] = (s128)w;
            scratch.row[0] = (s128)x;
            scratch.row[2] = (s128)z;
            place.row[3] = (s128)w;
            place.row[1] = (s128)y;
            place.row[0] = (s128)x;
            place.row[2] = (s128)z;
        }
        void *registry = getSceneManager();
        Model *model = Scene_createModel(SceneManager_find(registry, Octaword_fromText(D_00717480)), (const Name *)&self->settings.model, &place, 0);
        self->model = model;
        s128 low = p->startPosition;
        s128 high = p->startRotation;
        self->event.rotation = high;
        self->event.position = low;
        self->event.model = model;
    }
    {
        Matrix scratch;
        V2 w = __builtin_mips5900_pcpyud(zero, (V2)__builtin_mips5900_prot3w((V4)unit));
        V2 y = __builtin_mips5900_pcpyud(w, zero);
        V4 x;
        V4 z;
        /* matching device: the row operands keep the remaining stores behind the last move. */
        __asm__("prot3w %0,%1" : "=r"(x) : "r"(y));
        self->drag[1].quad = (s128)y;
        __asm__("prot3w %0,%1" : "=r"(z) : "r"(x), "m"(self->drag[1]), "m"(self->drag[3]), "m"(scratch.row[3]));
        scratch.row[3] = (s128)w;
        scratch.row[0] = (s128)x;
        scratch.row[1] = (s128)y;
        scratch.row[2] = (s128)z;
        self->drag[3].quad = (s128)w;
        self->drag[0].quad = (s128)x;
        self->drag[2].quad = (s128)z;
    }
    {
        Matrix scratch;
        V2 w = __builtin_mips5900_pcpyud(zero, (V2)__builtin_mips5900_prot3w((V4)unit));
        s128 y = (s128)__builtin_mips5900_pcpyud(w, zero);
        s128 x = m2c_ee_prot3w(y);
        s128 z;
        /* matching device: same store order as above. */
        self->world[1] = y;
        __asm__("prot3w %0,%1" : "=&r"(z) : "r"(x), "m"(self->world[1]), "m"(self->world[3]), "m"(scratch.row[3]), "m"(scratch.row[1]));
        scratch.row[3] = (s128)w;
        scratch.row[0] = (s128)x;
        scratch.row[1] = (s128)y;
        scratch.row[2] = (s128)z;
        self->world[2] = z;
        self->world[3].quad = (s128)w;
        self->world[0] = x;
    }
    self->frames = 0;
    MessagePipe_construct(self->messages);
    const Name *clip = (const Name *)&self->settings.animation;
    if (Start(self, EmptyName(EmptyName::kFirstHalf)))
        Animator_setMotionByName(((Model *)self->model)->skeleton, clip);
    if (self->model) {
        if (!HasNoModel(self, EmptyName())) {
            ShapeFiles_applyTo(getShapeFiles(), (const Name *)&self->settings.model, (Model *)self->model);
            CollisionMeshes_attachTo(getCollisionMeshes(), (const Name *)&self->settings.model, (Model *)self->model);
        }
    }
    Listener *listener = (Listener *)self->settings.listener;
    if (listener)
        listener->vt[0](listener, &self->event);
}
