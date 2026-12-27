#include "common.h"
#include "m2c_macros.h"

/* matching device: pack the low 32-bit lanes directly on the EE. */
#define pair(a,b) ({ s128 r; __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })

void TextLabel_setStays();
void TextLabel_setInstant();
void TextLabel_setFadesIn();
void TextLabel_setLook();
M2C_UNK TextLabel_setScale();
s32 text_create();
void CTask_kill();
s32 MonkeyPacks_request();
M2C_UNK MonkeyPacks_release();
M2C_UNK MonkeyPacks_isLoaded();
s32 MonkeyPacks_createPuppet();
M2C_UNK Octaword_fromText();
s32 SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK sprintf();
extern u8 D_006957E0[];
extern s8 D_007023F0;
extern M2C_UNK D_007023F8;
extern M2C_UNK D_00702408;

/* Loads the ape model of one side (0 or 1) and creates the label with the ape's name; waits until the model is there. */
void ApeFistGameMain_loadFighter(void *arg0, s32 arg1) {
    u8 sp[0x50] __attribute__((aligned(16)));
    s32 temp_v0;
    s32 temp_v0_2;
    void *temp_s1;
    void *temp_s2;

    temp_s2 = (void *)((arg1 * 4) + (s32)arg0);
    if (M2C_FIELD(temp_s2, s32 *, 0xCA8) != 0) {
        MonkeyPacks_release(M2C_FIELD(arg0, void **, 0xCC0), M2C_FIELD(temp_s2, s32 *, 0xCA0));
        M2C_FIELD(temp_s2, s32 *, 0xCA8) = 0;
    }
    temp_s1 = temp_s2 + 0xD30;
    temp_v0 = MonkeyPacks_request(M2C_FIELD(arg0, void **, 0xCC0), *(s32 *)(D_006957E0 + M2C_FIELD(temp_s1, s32 *, 4) * 0x88));
    M2C_FIELD(temp_s2, s32 *, 0xCA0) = temp_v0;
    MonkeyPacks_isLoaded(M2C_FIELD(arg0, void **, 0xCC0), temp_v0, 1);
    Octaword_fromText(sp, &D_007023F0);
    M2C_FIELD(temp_s2, s32 *, 0xCA8) = MonkeyPacks_createPuppet(M2C_FIELD(arg0, void **, 0xCC0), M2C_FIELD(temp_s2, s32 *, 0xCA0), sp);
    if (SHandle_isAlive(M2C_FIELD(temp_s2, s32 *, 0xCB8)) & 0xFF) {
        CTask_kill(SHandle_h2p(M2C_FIELD(temp_s2, s32 *, 0xCB8)));
    }
    sprintf(&M2C_FIELD(sp, s8 *, 0x20), &D_007023F8, *(s32 *)(D_006957E0 + M2C_FIELD(temp_s1, s32 *, 4) * 0x88));
    Octaword_fromText(&M2C_FIELD(sp, s128 *, 0x30), &D_007023F0);
    temp_v0_2 = text_create(&D_00702408, &M2C_FIELD(sp, s8 *, 0x20), &M2C_FIELD(sp, s128 *, 0x30));
    M2C_FIELD(temp_s2, s32 *, 0xCB8) = temp_v0_2;
    /* matching device: load 0.6f in t7 before packing the first two lanes. */
    register s32 dim asm("t7") = 0x3F19999A;
    __asm__("" : "+r"(dim));
    /* matching device: keep the lower pair live while building the upper pair. */
    s128 lo = pair(dim, dim);
    __asm__("" : "+r"(lo));
    /* matching device: reuse t7 for 1.0f after the first pair is complete. */
    register s32 one asm("t7") = 0x3F800000;
    __asm__("" : "+r"(one));
    /* matching device: keep the upper pair in a separate register before the final pack. */
    s128 hi = pair(one, one);
    __asm__("" : "+r"(hi));
    s128 size = pair(hi, lo);
    TextLabel_setScale(SHandle_h2p(temp_v0_2), size);
    TextLabel_setLook(SHandle_h2p(M2C_FIELD(temp_s2, s32 *, 0xCB8)), 0x69);
    TextLabel_setStays(SHandle_h2p(M2C_FIELD(temp_s2, s32 *, 0xCB8)), 1);
    TextLabel_setInstant(SHandle_h2p(M2C_FIELD(temp_s2, s32 *, 0xCB8)), 1);
    TextLabel_setFadesIn(SHandle_h2p(M2C_FIELD(temp_s2, s32 *, 0xCB8)), 0);
}
