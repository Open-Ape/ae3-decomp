#include "record_state.h"
#include "m2c_macros.h"

extern void *D_006A3320;
void *func_0038FCC4(void *, const void *, const void *, const void *);
void func_0038D2DC(RecordState *, void *);
s32 func_0038D610(RecordState *, s32);
void func_0038DA5C(RecordState *, s32);
void func_0038E0F4(RecordState *, s32);
void func_0038D280(RecordState *);
s32 func_0038E4BC(RecordState *, const char *);
extern const char D_006F8650[], D_006F8660[], D_006F86E8[];
extern const char D_006F86F8[], D_006F8708[], D_006F8718[], D_006F8728[];
extern const char D_006F8738[], D_006F8748[], D_006F8758[], D_006F8768[];
extern const char D_006F8778[], D_006F8788[], D_006F8798[], D_006F87A8[];
extern const char D_006F87B8[], D_006F87C8[], D_006F87D8[], D_006F87E8[];
extern const char D_006F87F8[], D_006F8808[], D_006F8818[], D_006F8828[];
extern const char D_006F8838[], D_006F8848[], D_006F8858[], D_006F8868[];
extern const char D_006F8878[], D_006F8888[], D_006F8898[], D_006F88B0[];
extern const char D_006F88C0[], D_006F88D0[], D_006F88E0[], D_006F88F0[];
extern const char D_006F8900[], D_006F8910[], D_006F8920[], D_006F8930[];
extern const char D_006F8940[], D_006F8950[], D_006F8960[], D_006F8970[];
extern const char D_006F8980[], D_006F8998[], D_006F89A8[], D_006F89B8[];
extern const char D_006F89C8[], D_006F89D8[], D_006F89E8[], D_006F89F8[];
extern const char D_006F8A08[], D_006F8A18[], D_006F8A28[], D_006F8A38[];
extern const char D_006F8A48[], D_006F8A58[], D_006F8A68[], D_006F8A80[];
extern const char D_006F8A90[], D_006F8AA0[], D_006F8AB0[], D_006F8AC0[];
extern const char D_006F8AD0[], D_006F8AE0[], D_006F8AF0[], D_006F8B00[];
extern const char D_006F8B10[], D_006F8B20[], D_006F8B30[], D_006F8B40[];
extern const char D_006F8B50[], D_006F8B60[], D_006F8B70[], D_006F8B80[];
extern const char D_006F8B90[], D_006F8BA0[], D_006F8BB0[], D_006F8BC0[];
extern const char D_006F8BD0[], D_006F8BE0[], D_006F8BF0[], D_006F8C00[];
extern const char D_006F8C10[], D_006F8C20[], D_006F8C30[], D_006F8C40[];

typedef struct {
    s32 word0, word4;
    s16 ids[84];
    f32 position[28], scale[28];
    s32 word190;
} Entries;

typedef struct {
    RecordState *state;
    f32 duration;
    Entries entries;
} Panel;

void func_005404E8(Panel *panel)
{
    s32 i;
    f32 offset = 0.0f;
    RecordState *state = allocate_record_state();
    panel->state = state;
    if (D_006A3320 == NULL)
        D_006A3320 = _Znwj(1);
    func_0038D2DC(state, func_0038FCC4(D_006A3320, D_006F86E8, D_006F8650, D_006F8660));
    func_0038D610(state, 15);
    func_0038DA5C(panel->state, 12);
    func_0038E0F4(panel->state, 5);
    func_0038D280(panel->state);
    panel->duration = M2C_FIELD(panel->state->resource, f32 *, 8) - 1.0f;
    for (i = 0; i < 28; i++) {
        f32 duration = panel->duration;
        Entries *entries = &panel->entries;
        entries->position[i] = offset;
        if (duration <= offset)
            offset -= duration;
        else
            offset += 6.0f;
        entries->scale[i] = 1.0f;
    }
    panel->entries.word190 = 0;
    panel->entries.ids[0] = func_0038E4BC(panel->state, D_006F86F8);
    panel->entries.ids[1] = func_0038E4BC(panel->state, D_006F8708);
    panel->entries.ids[2] = func_0038E4BC(panel->state, D_006F8718);
    panel->entries.ids[3] = func_0038E4BC(panel->state, D_006F8728);
    panel->entries.ids[4] = func_0038E4BC(panel->state, D_006F8738);
    panel->entries.ids[5] = func_0038E4BC(panel->state, D_006F8748);
    panel->entries.ids[6] = func_0038E4BC(panel->state, D_006F8758);
    panel->entries.ids[7] = func_0038E4BC(panel->state, D_006F8768);
    panel->entries.ids[8] = func_0038E4BC(panel->state, D_006F8778);
    panel->entries.ids[9] = func_0038E4BC(panel->state, D_006F8788);
    panel->entries.ids[10] = func_0038E4BC(panel->state, D_006F8798);
    panel->entries.ids[11] = func_0038E4BC(panel->state, D_006F87A8);
    panel->entries.ids[12] = func_0038E4BC(panel->state, D_006F87B8);
    panel->entries.ids[13] = func_0038E4BC(panel->state, D_006F87C8);
    panel->entries.ids[14] = func_0038E4BC(panel->state, D_006F87D8);
    panel->entries.ids[15] = func_0038E4BC(panel->state, D_006F87E8);
    panel->entries.ids[16] = func_0038E4BC(panel->state, D_006F87F8);
    panel->entries.ids[17] = func_0038E4BC(panel->state, D_006F8808);
    panel->entries.ids[18] = func_0038E4BC(panel->state, D_006F8818);
    panel->entries.ids[19] = func_0038E4BC(panel->state, D_006F8828);
    panel->entries.ids[20] = func_0038E4BC(panel->state, D_006F8838);
    panel->entries.ids[21] = func_0038E4BC(panel->state, D_006F8848);
    panel->entries.ids[22] = func_0038E4BC(panel->state, D_006F8858);
    panel->entries.ids[23] = func_0038E4BC(panel->state, D_006F8868);
    panel->entries.ids[24] = func_0038E4BC(panel->state, D_006F8878);
    panel->entries.ids[25] = func_0038E4BC(panel->state, D_006F8888);
    panel->entries.ids[26] = func_0038E4BC(panel->state, D_006F8898);
    panel->entries.ids[27] = func_0038E4BC(panel->state, D_006F88B0);
    panel->entries.ids[28] = func_0038E4BC(panel->state, D_006F88C0);
    panel->entries.ids[29] = func_0038E4BC(panel->state, D_006F88D0);
    panel->entries.ids[30] = func_0038E4BC(panel->state, D_006F88E0);
    panel->entries.ids[31] = func_0038E4BC(panel->state, D_006F88F0);
    panel->entries.ids[32] = func_0038E4BC(panel->state, D_006F8900);
    panel->entries.ids[33] = func_0038E4BC(panel->state, D_006F8910);
    panel->entries.ids[34] = func_0038E4BC(panel->state, D_006F8920);
    panel->entries.ids[35] = func_0038E4BC(panel->state, D_006F8930);
    panel->entries.ids[36] = func_0038E4BC(panel->state, D_006F8940);
    panel->entries.ids[37] = func_0038E4BC(panel->state, D_006F8950);
    panel->entries.ids[38] = func_0038E4BC(panel->state, D_006F8960);
    panel->entries.ids[39] = func_0038E4BC(panel->state, D_006F8970);
    panel->entries.ids[40] = func_0038E4BC(panel->state, D_006F8980);
    panel->entries.ids[41] = func_0038E4BC(panel->state, D_006F8998);
    panel->entries.ids[42] = func_0038E4BC(panel->state, D_006F89A8);
    panel->entries.ids[43] = func_0038E4BC(panel->state, D_006F89B8);
    panel->entries.ids[44] = func_0038E4BC(panel->state, D_006F89C8);
    panel->entries.ids[45] = func_0038E4BC(panel->state, D_006F89D8);
    panel->entries.ids[46] = func_0038E4BC(panel->state, D_006F89E8);
    panel->entries.ids[47] = func_0038E4BC(panel->state, D_006F89F8);
    panel->entries.ids[48] = func_0038E4BC(panel->state, D_006F8A08);
    panel->entries.ids[49] = func_0038E4BC(panel->state, D_006F8A18);
    panel->entries.ids[50] = func_0038E4BC(panel->state, D_006F8A28);
    panel->entries.ids[51] = func_0038E4BC(panel->state, D_006F8A38);
    panel->entries.ids[52] = func_0038E4BC(panel->state, D_006F8A48);
    panel->entries.ids[53] = func_0038E4BC(panel->state, D_006F8A58);
    panel->entries.ids[54] = func_0038E4BC(panel->state, D_006F8A68);
    panel->entries.ids[55] = func_0038E4BC(panel->state, D_006F8A80);
    panel->entries.ids[56] = func_0038E4BC(panel->state, D_006F8A90);
    panel->entries.ids[57] = func_0038E4BC(panel->state, D_006F8AA0);
    panel->entries.ids[58] = func_0038E4BC(panel->state, D_006F8AB0);
    panel->entries.ids[59] = func_0038E4BC(panel->state, D_006F8AC0);
    panel->entries.ids[60] = func_0038E4BC(panel->state, D_006F8AD0);
    panel->entries.ids[61] = func_0038E4BC(panel->state, D_006F8AE0);
    panel->entries.ids[62] = func_0038E4BC(panel->state, D_006F8AF0);
    panel->entries.ids[63] = func_0038E4BC(panel->state, D_006F8B00);
    panel->entries.ids[64] = func_0038E4BC(panel->state, D_006F8B10);
    panel->entries.ids[65] = func_0038E4BC(panel->state, D_006F8B20);
    panel->entries.ids[66] = func_0038E4BC(panel->state, D_006F8B30);
    panel->entries.ids[67] = func_0038E4BC(panel->state, D_006F8B40);
    panel->entries.ids[68] = func_0038E4BC(panel->state, D_006F8B50);
    panel->entries.ids[69] = func_0038E4BC(panel->state, D_006F8B60);
    panel->entries.ids[70] = func_0038E4BC(panel->state, D_006F8B70);
    panel->entries.ids[71] = func_0038E4BC(panel->state, D_006F8B80);
    panel->entries.ids[72] = func_0038E4BC(panel->state, D_006F8B90);
    panel->entries.ids[73] = func_0038E4BC(panel->state, D_006F8BA0);
    panel->entries.ids[74] = func_0038E4BC(panel->state, D_006F8BB0);
    panel->entries.ids[75] = func_0038E4BC(panel->state, D_006F8BC0);
    panel->entries.ids[76] = func_0038E4BC(panel->state, D_006F8BD0);
    panel->entries.ids[77] = func_0038E4BC(panel->state, D_006F8BE0);
    panel->entries.ids[78] = func_0038E4BC(panel->state, D_006F8BF0);
    panel->entries.ids[79] = func_0038E4BC(panel->state, D_006F8C00);
    panel->entries.ids[80] = func_0038E4BC(panel->state, D_006F8C10);
    panel->entries.ids[81] = func_0038E4BC(panel->state, D_006F8C20);
    panel->entries.ids[82] = func_0038E4BC(panel->state, D_006F8C30);
    panel->entries.ids[83] = func_0038E4BC(panel->state, D_006F8C40);
    panel->entries.word4 = 0;
    panel->entries.word0 = 0;
}
