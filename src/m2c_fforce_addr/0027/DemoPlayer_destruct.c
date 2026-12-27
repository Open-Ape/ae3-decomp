#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void music_start();
_Bool cameras_remove();
void cameras_change(s32, s32, f32);
void DemoStream_destruct();
s32 DemoStream_close();
s32 FileReader_free();
void **fileReader(void);
M2C_UNK pads_stopVibration();
void screen_setOptions();
void Subtitles_destruct();
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_Rep_M_dispose();
extern u8 D_0072BFB4;

/* Ends a demo: goes back to the camera from before, frees camera, stream, data file and subtitles, restores the screen
 * options and starts the stage music if it still waits. */
/* matching device: -fforce-addr keeps the two allocator addresses live. */
void DemoPlayer_destruct(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    void **temp_a0;
    void *temp_s0;
    s32 temp_t7_2;
    s32 temp_t7_3;
    void *temp_t7_4;

    s32 temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != 0) {
        cameras_change(temp_t7, 0, 0.0f);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_t7_2 != 0) {
        cameras_remove(temp_t7_2);
    }
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_t7_3 != 0) {
        DemoStream_close(temp_t7_3);
        temp_s0 = M2C_FIELD(arg0, void **, 0);
        if (temp_s0 != 0) {
            DemoStream_destruct(temp_s0);
            _ZdlPv(temp_s0);
        }
    }
    if (M2C_FIELD(arg0, u8 *, 0x19) == 0) {
        music_start();
    }
    temp_a0 = fileReader();
    temp_t7_4 = M2C_FIELD(arg0, void **, 0x24);
    *(u8 *)(temp_t7_4 + M2C_FIELD(temp_t7_4, s32 *, -0xC)) = D_0072BFB4;
    FileReader_free(temp_a0, M2C_FIELD(arg0, void **, 0x24));
    screen_setOptions(arg0 + 0x80);
    pads_stopVibration();
    Subtitles_destruct(arg0 + 0x30);
    string_Rep_M_dispose(M2C_FIELD(arg0, void **, 0x24) - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(arg0 + 0x24);
    string_Rep_M_dispose(M2C_FIELD(arg0, s32 *, 0x20) - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(arg0 + 0x20);
}
