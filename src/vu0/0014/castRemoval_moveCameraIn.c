#include "cinema_state.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { u128 *vec; s32 index; } Component;

void cameraKeeper_setPosition(void *, s128);
void cameraKeeper_setTarget(void *, s128);
void CinemaState_setNext(CinemaState *, void (*)(void));
void castRemoval_ask(void);
void castRemoval_close(void);
void Layout_visitPictures(void *);
void Layout_setFile(void *, s32);
void Layout_createSprites(void *, s32);
void Layout_setFlags(void *, s32);
void Layout_clearFlags(void *, s32);
void Layout_clearPictureFlags(void *, s32, u32);
void Layout_setOpacity(void *, f32, u8);
s32 Layout_findPictureOrFirst(void **, const char *);
s32 LayoutFinder_find(void *, const char *, const char *, const char *);
u128 simd_Vector_with(u128, s32, f32);
extern void *boss_cutinLoader;
extern void *D_006A5AA0;
extern Vec D_00730DC0, D_00730DD0;
extern s32 D_00730DF8[2], D_00730E00[2];
extern void **D_00730DE0;
extern char D_006CAF68[];
extern char D_006CAF80[];
extern char D_006CAF88[];
extern char D_006CAF98[];
extern char D_006CAFA8[];
extern char D_006CAFB8[];
extern char D_006CAFC8[];
extern char D_006CAFD8[];
extern char D_006CAFE8[];
extern f32 D_00730DE4;
extern f32 D_00730DE8;
extern s32 D_00730DEC;
extern s32 D_00730DF0;
extern u8 D_00730E08;
extern f32 D_00730E1C;
extern f32 D_00730E20;

/* Loads the pictures, lets the camera glide towards the monkey and fades the pictures in; goes on to the question, or
 * closes if the role is empty. */
void castRemoval_moveCameraIn(void)
{
    /* The lane reference occupies the first stack slot beside the vector copy. */
    Component ref;
    u128 pos;
    Vec v;
    if (start(cinema())) {
        void **group = _Znwj(0x1C);
        M2C_FIELD(group, M2C_UNK **, 0) = NULL;
        M2C_FIELD(group, s32 *, 8) = 0;
        M2C_FIELD(group, s32 *, 4) = 0;
        M2C_FIELD(group, s32 *, 0xC) = 0;
        M2C_FIELD(group, s32 *, 0x10) = 0;
        M2C_FIELD(group, s32 *, 0x14) = 0;
        D_00730DE0 = group;
        if (boss_cutinLoader == NULL) {
            boss_cutinLoader = _Znwj(1);
        }
        Layout_setFile(group, LayoutFinder_find(boss_cutinLoader, D_006CAF88, D_006CAF68, D_006CAF80));
        Layout_createSprites(group, 0x10);
        Layout_clearFlags(D_00730DE0, 0xC);
        Layout_visitPictures(D_00730DE0);
        D_00730DEC = Layout_findPictureOrFirst(D_00730DE0, D_006CAF98);
        D_00730DF0 = Layout_findPictureOrFirst(D_00730DE0, D_006CAFA8);
        D_00730DF8[0] = Layout_findPictureOrFirst(D_00730DE0, D_006CAFB8);
        D_00730DF8[1] = Layout_findPictureOrFirst(D_00730DE0, D_006CAFC8);
        D_00730E00[0] = Layout_findPictureOrFirst(D_00730DE0, D_006CAFD8);
        D_00730E00[1] = Layout_findPictureOrFirst(D_00730DE0, D_006CAFE8);
        D_00730DE4 = M2C_FIELD(*D_00730DE0, f32 *, 8) - 1.0f;
        D_00730DE8 = 0.0f;
        Layout_setOpacity(D_00730DE0, D_00730DE8, 0);
        D_00730E1C = 0.0f;
        D_00730E20 = 0.08f;
    }
    if (in_phase(cinema(), 0)) {
        void *owner;
        Vec from = D_00730DC0;
        Vec to = D_00730DD0;
        Vec diff = __builtin_mips5900_vsub(15, to, from, to);
        Vec scaled = __builtin_mips5900_vmulf(15, diff, D_00730E1C, diff);
        v = __builtin_mips5900_vadd(15, from, scaled, from);
        cameraKeeper_setPosition(D_006A5AA0, (s128)v);
        pos = (u128)v;
        ref.vec = &pos;
        ref.index = 2;
        pos = simd_Vector_with(pos, 2, 0.0f);
        owner = D_006A5AA0;
        cameraKeeper_setTarget(owner, pos);
        if (D_00730E1C >= 1.0f) {
            D_00730E1C = 1.0f;
        } else {
            D_00730E1C += D_00730E20;
            D_00730E20 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_00730DE0, 8);
        Layout_setOpacity(D_00730DE0, D_00730DE8, 0);
        Layout_clearPictureFlags(D_00730DE0, D_00730DEC, 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730DF0, 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730DF8[0], 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730DF8[1], 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730E00[0], 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730E00[1], 8);
        if (D_00730E1C >= 0.8f) {
            if (D_00730DE8 >= 0.91999996f) {
                D_00730DE8 = 1.0f;
            } else {
                D_00730DE8 += 0.08f;
            }
        }
    }
    if (in_phase(cinema(), 3)) {
        if (D_00730E1C >= 1.0f) {
            if (D_00730E08) {
                CinemaState_setNext(cinema(), castRemoval_ask);
            } else {
                CinemaState_setNext(cinema(), castRemoval_close);
            }
        }
    }
}
