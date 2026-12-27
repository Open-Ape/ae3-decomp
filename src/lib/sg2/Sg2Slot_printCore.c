#include "common.h"
#include "m2c_macros.h"
s32 Sg2Iop_getVoiceEnvelope();
s32 Sg2SlotHandle_fromIndex();
s32 Sg2SlotHandle_isValid();
typedef struct Sg2Voice Sg2Voice;
Sg2Voice *Sg2SlotHandle_getSlot(s32);
int sprintf(char *, const char *, ...);
unsigned int strlen(const char *);
extern char D_0072C500;
extern char D_0072C508;
extern char D_0072C510;
extern char D_0072C518;
extern char D_0072C520;
extern char D_0072C528;
extern char D_0072C530;
extern char D_0072C538;
extern char D_0072C540;
extern char D_0072C548;

void Sg2Slot_printCore(s32 arg0, char *arg1) {

    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s4;
    s32 var_s5;
    char *var_s0;
    char *var_s3;
    u32 temp_t6;

    var_s2 = arg0 * 0x18;
    var_s0 = arg1 + 1;
    var_s3 = arg1;
    var_s4 = 0;
    *arg1 = 0xA;
    var_s5 = arg0;
    do {
        temp_v0 = Sg2SlotHandle_fromIndex(var_s2);
        var_s1 = temp_v0;
        if (Sg2SlotHandle_isValid(temp_v0) != 0) {
            temp_t6 = M2C_FIELD(Sg2SlotHandle_getSlot(var_s1), u32 *, 4);
            switch (temp_t6) {
            case 6:
                sprintf(var_s0, &D_0072C508);
                break;
            case 0:
                sprintf(var_s0, &D_0072C520);
                break;
            case 1:
                sprintf(var_s0, &D_0072C528);
                break;
            case 2:
                sprintf(var_s0, &D_0072C530);
                break;
            case 3:
                sprintf(var_s0, &D_0072C538);
                break;
            case 4:
                sprintf(var_s0, &D_0072C540);
                break;
            case 5:
                sprintf(var_s0, &D_0072C548);
                break;
            }
        } else {
            sprintf(var_s0, &D_0072C500);
        }
        var_s0 = &var_s3[strlen(var_s3)];
        Sg2SlotHandle_getSlot(var_s1);
        if (Sg2SlotHandle_isValid(var_s1) != 0) {
            sprintf(var_s0, &D_0072C518, Sg2Iop_getVoiceEnvelope(var_s2));
        } else {
            sprintf(var_s0, &D_0072C510);
        }
        var_s0 = &var_s3[strlen(var_s3)];
        if ((var_s4 & 7) == 7) {
            *var_s0 = 0xA;
            var_s0 += 1;
        }
        var_s2 += 1;
        var_s4 += 1;
    } while (var_s2 < ((var_s5 * 0x18) + 0x18));
    *var_s0 = 0;
}
