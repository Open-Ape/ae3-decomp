#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;

void func_00281440(void *, s128, s128);
void ***func_00281870(void);
s32 func_0028197C(void ***, const s128 *);
Name Octaword_fromText(const char *);
s128 func_0044BD3C(f32, f32, f32, f32);

extern const char D_0071B078[];
extern s128 D_0071B200;
extern s128 D_0071B250;
extern s128 D_0071B260;

/* matching device: pack the two float pairs in EE register order. */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the upper pair before interleaving the words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

/* The key roles and field types are inferred from the vector updates. */
void State_scene_particle_onUpdate(void *self)
{
    Name names[2];
    void **position;
    int handle;
    f32 target;
    f32 current;
    f32 next;
    s128 positionKey;
    /* matching device: retain the first key in s5 across the two lookups. */
    register s128 valueKey asm("s5");
    s32 frame;
    void **source;

    source = M2C_FIELD(self, void ***, 0x14);
    void *status = M2C_FIELD(*source, void *(**)(void **, s128), 8)(source, D_0071B200);
    if (M2C_FIELD(status, u8 *, 4) != 0) {
        v4si value1 = Vec4(M2C_FIELD(self, f32 *, 0x40), 0, 0, 1);
        void ***manager1 = func_00281870();
        names[0] = Octaword_fromText(D_0071B078);
        handle = func_0028197C(manager1, &names[0].a);
        valueKey = D_0071B250;
        /* matching device: keep the key live in the selected register. */
        __asm__("" : "+r"(valueKey));
        func_00281440((void *)handle, valueKey, (s128)value1);

        position = M2C_FIELD(self, void ***, 0x14);
        s128 point1 = func_0044BD3C(M2C_FIELD(position, f32 *, 0x464),
                                   M2C_FIELD(position, f32 *, 0x468),
                                   M2C_FIELD(position, f32 *, 0x46C), 1.0f);
        void ***manager2 = func_00281870();
        names[1] = Octaword_fromText(D_0071B078);
        handle = func_0028197C(manager2, &names[1].a);
        positionKey = D_0071B260;
        func_00281440((void *)handle, positionKey, point1);

        target = M2C_FIELD(M2C_FIELD(self, void ***, 0x14), f32 *, 0x460);
        M2C_FIELD(self, f32 *, 0x44) = target;
        if (M2C_FIELD(self, u8 *, 0x48) != 0) {
            M2C_FIELD(self, f32 *, 0x40) = target;
            v4si value2 = Vec4(target, 0, 0, 1);
            void ***manager3 = func_00281870();
            names[1] = Octaword_fromText(D_0071B078);
            func_00281440((void *)func_0028197C(manager3, &names[1].a), valueKey, (s128)value2);

            position = M2C_FIELD(self, void ***, 0x14);
            s128 point2 = func_0044BD3C(M2C_FIELD(position, f32 *, 0x464),
                                       M2C_FIELD(position, f32 *, 0x468),
                                       M2C_FIELD(position, f32 *, 0x46C), 1.0f);
            void ***manager4 = func_00281870();
            names[0] = Octaword_fromText(D_0071B078);
            func_00281440((void *)func_0028197C(manager4, &names[0].a), positionKey, point2);
            M2C_FIELD(self, _Bool *, 0x48) = 0U;
        }
    } else {
        M2C_FIELD(self, f32 *, 0x44) = 0.0f;
    }

    frame = M2C_FIELD(self, s32 *, 0xC) + 1;
    M2C_FIELD(self, s32 *, 0xC) = frame;
    if (frame == 0xC) {
        M2C_FIELD(self, _Bool *, 0x48) = 0U;
    }

    current = M2C_FIELD(self, f32 *, 0x40);
    next = current + ((M2C_FIELD(self, f32 *, 0x44) - current) * 0.018867923f);
    M2C_FIELD(self, f32 *, 0x40) = next;
    if (next > 0.1f) {
        v4si value3 = Vec4(next, 0, 0, 1);
        void ***manager5 = func_00281870();
        names[1] = Octaword_fromText(D_0071B078);
        func_00281440((void *)func_0028197C(manager5, &names[1].a), D_0071B250, (s128)value3);

        position = M2C_FIELD(self, void ***, 0x14);
        s128 point3 = func_0044BD3C(M2C_FIELD(position, f32 *, 0x464),
                                   M2C_FIELD(position, f32 *, 0x468),
                                   M2C_FIELD(position, f32 *, 0x46C), 1.0f);
        void ***manager6 = func_00281870();
        names[0] = Octaword_fromText(D_0071B078);
        func_00281440((void *)func_0028197C(manager6, &names[0].a), D_0071B260, point3);
    }
}
