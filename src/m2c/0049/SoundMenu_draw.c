#include "m2c_ee_packed.h"
#include "m2c_macros.h"
#include "screen_layout.h"
s32 SHandle_h2p();
s32 SHandle_isAlive();
void Layout_setFlags();
void Layout_clearPictureFlags();
s32 Layout_findPictureOrFirst();
void Layout_setOffset(void *, f32, f32);
void Layout_setPictureOffset(s32, s32, f32, f32);
void Layout_setPictureFrame(s32, s32, f32);
void Layout_setPictureTextureFrame(s32, s32, f32);
void Layout_setPictureScaleFrame(s32, s32, f32, f32, f32);
extern M2C_UNK D_006CBB60;
extern M2C_UNK D_006CBB70;
extern M2C_UNK D_006CBB88;
extern M2C_UNK D_006CBB90;
extern M2C_UNK D_006CBB98;
extern M2C_UNK D_006CBBA0;
extern M2C_UNK D_006CBBB0;

/* Draws the list of sound effects; the second value shifts it to the left, from 0 for in place to 1 for outside the
 * picture. */
void SoundMenu_draw(void *arg0, f32 progress) {
    f32 offset;
    s128 position;
    s32 i;
    void *entry;

    Layout_setFlags(M2C_FIELD(arg0, s32 *, 0), 8);
    Layout_setPictureScaleFrame(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBB88), M2C_FIELD(arg0, f32 *, 4), 1.0f, 1.0f);
    Layout_setPictureScaleFrame(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBB90), M2C_FIELD(arg0, f32 *, 4), 1.0f, 1.0f);
    Layout_setPictureScaleFrame(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBB98), M2C_FIELD(arg0, f32 *, 4), 1.0f, 1.0f);
    Layout_setPictureFrame(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBBA0), 1.0f);
    Layout_setPictureTextureFrame(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBBB0), (f32) M2C_FIELD(arg0, s32 *, 8));
    if (M2C_FIELD(arg0, s32 *, 8) == 1) {
        Layout_clearPictureFlags(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBB60), 8);
    }
    if (M2C_FIELD(arg0, s32 *, 8) == 3) {
        Layout_clearPictureFlags(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBB70), 8);
    }
    entry = arg0;
    i = 0;
    offset = progress * -0.5f;
    Layout_setOffset(M2C_FIELD(arg0, void **, 0), offset, 0);
    Layout_setPictureOffset(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBBA0), offset, ((f32) M2C_FIELD(arg0, s32 *, 0x10) * 0.062499996f) + -0.12f);
    do {
        if (SHandle_isAlive(M2C_FIELD(entry, s32 *, 0x18)) & 0xFF) {
            f32 x = 48.0f - (progress * 256.0f);
            f32 y = (f32)((i * 28) + 164);
            /* matching device: assemble the screen position in four lanes. */
            position = m2c_ee_vec4_bits(x, y, 1.0f, 1.0f);
            PLACE_LABEL(SHandle_h2p(M2C_FIELD(entry, s32 *, 0x18)), position);
        }
        i += 1;
        /* matching device: separate the index and pointer increments. */
        while (0) {}
        entry += 4;
    } while (i < 8);
}
