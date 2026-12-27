/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for instruction scheduling and register allocation. */
#include "cinema_state.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
} GroupData;

typedef struct {
    GroupData *data;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Group;

typedef struct {
    u128 *value;
    s32 axis;
} Component;

typedef union {
    f32 value;
    s32 bits;
} Value;

extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void cameraKeeper_setPosition(void *, u128);
extern void cameraKeeper_setTarget(void *, u128);
extern s32 audition_getNextStage(s32);
extern void Layout_visitPictures(Group *);
extern void Layout_setFile(Group *, void *);
extern void Layout_createSprites(Group *, s32);
extern void Layout_setFlags(Group *, s32);
extern void Layout_clearFlags(Group *, s32);
extern void Layout_clearPictureFlags(Group *, s32, u32);
extern void Layout_setOpacity(Group *, f32, u8);
extern s32 Layout_findPictureOrFirst(Group *, char *);
extern void Layout_setPictureTextureFrame(Group *, s32, f32);
extern void *LayoutFinder_find(void *, char *, char *, char *);
extern u128 simd_Vector_with(u128, s32, f32);
extern void audition_showIntroMessage(void);

extern s8 D_00633428[];
extern void *boss_cutinLoader;
extern void *D_006A5AA0;
extern char D_006CA848[], D_006CA860[], D_006CA868[], D_006CA878[], D_006CA888[], D_006CA898[], D_006CA8A8[],
    D_006CA8B8[], D_006CA8C8[];
extern u128 D_00730990;
extern u128 D_007309A0;
extern Group *D_007309B0;
extern f32 D_007309B4;
extern Value D_007309B8;
extern f32 D_007309BC;
extern s32 D_007309C0;
extern s32 D_007309C4;
extern s32 D_007309C8[2];
extern s32 D_007309D0[2];
extern s32 D_007309F8;
extern s32 D_007309FC;
extern f32 D_00730A00;
extern f32 D_00730A04;

static inline v4sf Lerp(v4sf from, v4sf to, f32 t) {
    v4sf d = __builtin_mips5900_vsub(15, to, from, from);
    d = __builtin_mips5900_vmulf(15, d, t, d);
    return __builtin_mips5900_vadd(15, from, d, d);
}

static inline Group *NewGroup(void) {
    Group *g = _Znwj(sizeof(Group));
    g->data = 0;
    g->unk8 = 0;
    g->unk4 = 0;
    g->unkC = 0;
    g->unk10 = 0;
    g->unk14 = 0;
    return g;
}

static inline void *Loader(void) {
    if (!boss_cutinLoader) {
        boss_cutinLoader = _Znwj(1);
    }
    return boss_cutinLoader;
}

/* Loads the pictures of the audition screen, lets the camera glide forward and fades the pictures in when the glide is
 * almost done. */
void audition_moveCameraIn(void) {
    if (start(cinema())) {
        Group *g = NewGroup();
        f32 zero;
        f32 width;

        D_007309B0 = g;
        Layout_setFile(g, LayoutFinder_find(Loader(), D_006CA868, D_006CA848, D_006CA860));
        Layout_createSprites(g, 0x10);
        Layout_clearFlags(D_007309B0, 0xC);
        Layout_visitPictures(D_007309B0);
        D_007309C0 = Layout_findPictureOrFirst(D_007309B0, D_006CA878);
        D_007309C4 = Layout_findPictureOrFirst(D_007309B0, D_006CA888);
        D_007309C8[0] = Layout_findPictureOrFirst(D_007309B0, D_006CA898);
        D_007309C8[1] = Layout_findPictureOrFirst(D_007309B0, D_006CA8A8);
        D_007309D0[0] = Layout_findPictureOrFirst(D_007309B0, D_006CA8B8);
        D_007309D0[1] = Layout_findPictureOrFirst(D_007309B0, D_006CA8C8);
        D_007309B8.bits = 0;
        zero = D_007309B8.value;
        Layout_setPictureTextureFrame(D_007309B0, D_007309C0, zero);
        width = D_007309B0->data->unk8;
        D_007309BC = zero;
        D_007309B4 = width - 1.0f;
        Layout_setOpacity(D_007309B0, zero, 0);
        D_00730A00 = zero;
        D_00730A04 = 0.08f;
        D_007309F8 = 0;
        D_007309FC = 0;
    }
    if (in_phase(cinema(), 0)) {
        u128 tmp;
        Component c;
        v4sf v = Lerp((v4sf) D_00730990, (v4sf) D_007309A0, D_00730A00);

        cameraKeeper_setPosition(D_006A5AA0, (u128) v);
        tmp = (u128) v;
        c.value = (u128 *)&tmp;
        c.axis = 2;
        u128 updated = simd_Vector_with(tmp, c.axis, 0.0f);
        /* matching device: order the camera pointer and the modified vector copy. */
        void *cam = D_006A5AA0;
        /* matching device: separate the pointer load from the camera vector store. */
        while (0) {}
        tmp = (u128)updated;
        cameraKeeper_setTarget(cam, tmp);
        if (D_00730A00 >= 1.0f) {
            D_00730A00 = 1.0f;
        } else {
            D_00730A00 = D_00730A00 + D_00730A04;
            D_00730A04 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_007309B0, 8);
        if (D_007309FC >= 0x15) {
            Layout_clearPictureFlags(D_007309B0, D_007309C4, 8);
        } else {
            Layout_setPictureTextureFrame(D_007309B0, D_007309C4, (f32) D_00633428[D_007309FC]);
        }
        if (D_007309FC == 0) {
            Layout_clearPictureFlags(D_007309B0, D_007309D0[0], 8);
            Layout_clearPictureFlags(D_007309B0, D_007309D0[1], 8);
        }
        if (audition_getNextStage(D_007309FC) == -1) {
            Layout_clearPictureFlags(D_007309B0, D_007309C8[0], 8);
            Layout_clearPictureFlags(D_007309B0, D_007309C8[1], 8);
        }
        Layout_setOpacity(D_007309B0, D_007309BC, 0);
        Layout_clearPictureFlags(D_007309B0, D_007309D0[0], 8);
        Layout_clearPictureFlags(D_007309B0, D_007309D0[1], 8);
        if (D_00730A00 >= 0.8f) {
            if (D_007309BC >= 0.91999996f) {
                D_007309BC = 1.0f;
            } else {
                D_007309BC = D_007309BC + 0.08f;
            }
        }
    }
    if (in_phase(cinema(), 3) && D_00730A00 >= 1.0f) {
        CinemaState_setNext(cinema(), audition_showIntroMessage);
    }
}
