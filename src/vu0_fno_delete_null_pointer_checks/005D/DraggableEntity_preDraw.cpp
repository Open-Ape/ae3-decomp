/* matching device: -fno-delete-null-pointer-checks retains both guarded deletes. */
/* matching device: -mvu0-use-vf1-vf31 for the world position. */
#include "game/entity/DraggableEntity.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

/* Virtual slots and frame fields are inferred from sampling and releasing the track. */
typedef float Vec __attribute__((vector_size(16)));
struct Frame { s128 pos; f32 x, y, z, w; s128 scale; };
struct Track {
    virtual void slot0() = 0;
    virtual void release() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual f32 duration() = 0;
    virtual void sample(Frame *, f32, s32) = 0;
};
struct Handle {
    Track *track;
    ~Handle() {
        if (track)
            track->release();
    }
};

/* matching device: VU hardware origin. */
register Vec unit asm("vf0");
struct Matrix { s128 row[4]; };

extern s128 D_00717ED0; /* "main_player" */
extern "C" {
void EntityStateMachine_preDraw(void *);
void I3dMotionHandle_construct(Handle *, s32);
void Matrix_construct(Matrix *);
Matrix *Matrix_makeTranslation(Matrix *, Vec);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void Timer_set(f32 *, f32);
/* matching device: the definition returns the same register as a quadword. */
Vec DraggableEntity_placeOnPath(DraggableEntity *, f32);
/* matching device: the definition returns the same register as a quadword. */
Vec simd_Vector_make(f32, f32, f32, f32);
Matrix *EntityTransform_makeMatrix(void *);
s32 Model_setMatrix(void *, const Matrix *);
void DraggableEntity_addCollision(DraggableEntity *);
void *Model_getCollision(void *);
s32 ModelCollision_submit(void *, DraggableEntity *);
Entity *getPlayer();

/* matching device: the two branches hold the rows of the world matrix in fixed VU registers. */
static inline Vec sampledOrigin(const DraggableEntity *p)
{
    register Vec x asm("vf4") = p->world[0];
    register Vec y asm("vf5") = p->world[1];
    register Vec z asm("vf2") = p->world[2];
    register Vec w asm("vf3") = p->world[3];
    /* matching device: load three rows before starting the accumulator. */
    __asm__("" : "+j"(x), "+j"(y), "+j"(z));
    Vec a = __builtin_mips5900_vmulbc(15, x, unit, 1, x);
    /* matching device: load the last row before the second product. */
    __asm__("" : "+j"(y), "+j"(w));
    a = __builtin_mips5900_vmaddbc(15, a, y, unit, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, unit, 4, z);
    return __builtin_mips5900_vmaddbc(15, a, w, unit, 8, w);
}

static inline Vec storedOrigin(const DraggableEntity *p)
{
    register Vec x asm("vf3") = p->world[0];
    register Vec y asm("vf4") = p->world[1];
    register Vec z asm("vf5") = p->world[2];
    register Vec w asm("vf2") = p->world[3];
    /* matching device: load three rows before starting the accumulator. */
    __asm__("" : "+j"(x), "+j"(y), "+j"(z));
    Vec a = __builtin_mips5900_vmulbc(15, x, unit, 1, x);
    /* matching device: load the last row before the second product. */
    __asm__("" : "+j"(y), "+j"(w));
    a = __builtin_mips5900_vmaddbc(15, a, y, unit, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, unit, 4, z);
    return __builtin_mips5900_vmaddbc(15, a, w, unit, 8, w);
}

static inline void assign(Matrix &out, const Matrix &m)
{
    s128 x = m.row[0], y = m.row[1], z = m.row[2], w = m.row[3];
    out.row[0] = x;
    out.row[1] = y;
    out.row[2] = z;
    out.row[3] = w;
}

static inline Matrix *multiply(Matrix *out, const Matrix *a, const Matrix *b)
{
    Matrix_construct(out);
    return Matrix_multiply(out, a, b);
}

static inline void identity(DraggableEntity *p, Matrix &out, Matrix &m)
{
    Matrix_construct(&m);
    s128 r3 = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 r1 = m2c_ee_pcpyud(r3, 0);
    s128 r0 = m2c_ee_prot3w(r1);
    s128 r2 = m2c_ee_prot3w(r0);
    m.row[1] = r1;
    m.row[3] = r3;
    m.row[0] = r0;
    m.row[2] = r2;
    out.row[1] = r1;
    out.row[3] = r3;
    out.row[0] = r0;
    out.row[2] = r2;
    p->change[1] = r1;
    p->change[3] = r3;
    p->change[0] = r0;
    p->change[2] = r2;
}

void DraggableEntity_preDraw(DraggableEntity *p)
{
    Matrix product, translation, local;
    Frame frame;
    Matrix scratch;
    f32 time;

    Matrix *world = (Matrix *)p->world;
    Matrix *delta = (Matrix *)p->change;
    ++p->frames;
    EntityStateMachine_preDraw(p->states);
    multiply(&product, delta, world);
    {
        s128 r0 = product.row[0], r1 = product.row[1], r2 = product.row[2], r3 = product.row[3];
        p->world[0] = r0;
        p->world[1] = r1;
        p->world[2] = r2;
        p->world[3] = r3;
    }
    if (p->fixed) {
        f32 *clock = &time;
        Timer_set(clock, 0);
        Handle *h = (Handle *)::operator new(sizeof(Handle));
        I3dMotionHandle_construct(h, p->pathId);
        f32 t = h->track->duration();
        delete h;
        *clock = t;
        Vec pos = DraggableEntity_placeOnPath(p, time);
        Matrix_construct(&local);
        translation = *Matrix_makeTranslation(&local, pos);
        h = (Handle *)::operator new(sizeof(Handle));
        I3dMotionHandle_construct(h, p->pathId);
        h->track->sample(&frame, 0, 0x111);
        delete h;
        Vec quat = simd_Vector_make(frame.x, frame.y, frame.z, frame.w);
        Matrix_construct(&scratch);
        local = *Matrix_fromQuaternion(&scratch, quat);
        multiply(&product, &translation, &local);
        assign(*world, product);
        Model_setMatrix(p->model, world);
        p->position = sampledOrigin(p);
        identity(p, scratch, local);
    } else {
        Matrix *m = EntityTransform_makeMatrix(&p->transform);
        multiply(&scratch, world, m);
        Model_setMatrix(p->model, &scratch);
        p->position = storedOrigin(p);
        identity(p, scratch, local);
    }
    DraggableEntity_addCollision(p);
    ModelCollision_submit(Model_getCollision(p->model), p);
    p->trigger.on = p->trigger.next;
    if (p->touched) {
        Entity *player = getPlayer();
        if (player) {
            MainPlayerPart *mainPlayer = (MainPlayerPart *)player->query(D_00717ED0);
            if (mainPlayer)
                mainPlayer->virtual_18((u128)p->position);
        }
    }
    p->touched = 0;
}
}
