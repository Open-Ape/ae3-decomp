#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbTable_MonkeyProfile_load();
M2C_UNK ExdbTable_MainCameraParam_load();
M2C_UNK ExdbTable_b_white_DragonParam_load();
M2C_UNK ExdbTable_b_YellowParam_load();
M2C_UNK ExdbTable_b_BlueParam_load();
M2C_UNK ExdbTable_b_PinkParam_load();
M2C_UNK ExdbTable_b_RedParam_load();
M2C_UNK ExdbTable_b_TomoukiParam_load();
M2C_UNK ExdbTable_b_GoliacParam_load();
M2C_UNK ExdbTable_b_SpecterParam_load();
M2C_UNK ExdbTable_boss_attack_damage_load();
M2C_UNK ExdbTable_boss_int_tbl_load();
M2C_UNK ExdbTable_boss_float_tbl_load();
extern M2C_UNK D_006EAB08;
extern M2C_UNK D_006EAB20;
extern M2C_UNK D_006EAB38;
extern M2C_UNK D_006EAB58;
extern M2C_UNK D_006EAB70;
extern M2C_UNK D_006EAB88;
extern M2C_UNK D_006EABA0;
extern M2C_UNK D_006EABB0;
extern M2C_UNK D_006EABC8;
extern M2C_UNK D_006EABE0;
extern M2C_UNK D_006EABF8;
extern M2C_UNK D_006EAC10;
extern M2C_UNK D_006EAC28;
extern M2C_UNK D_006EAC40;
extern M2C_UNK D_006EAC58;
extern M2C_UNK D_006EAC68;
extern M2C_UNK D_006EAC88;
extern M2C_UNK D_006EACA8;
extern M2C_UNK D_006EACC8;
extern M2C_UNK D_006EACE8;
extern M2C_UNK D_006EAD08;
extern M2C_UNK D_006EAD20;
extern M2C_UNK D_006EAD38;
extern M2C_UNK D_006EAD50;
extern M2C_UNK D_006EAD68;
extern M2C_UNK D_006EAD88;

/* Makes the settings tables that belong to a stage: monkey profiles, main camera and everything for the bosses. */
void configPool_readStageTables(void) {
    ExdbTable_MonkeyProfile_load(&D_006EAB08);
    ExdbTable_MainCameraParam_load(&D_006EAB20);
    ExdbTable_b_white_DragonParam_load(&D_006EAB38);
    ExdbTable_b_YellowParam_load(&D_006EAB58);
    ExdbTable_b_BlueParam_load(&D_006EAB70);
    ExdbTable_b_PinkParam_load(&D_006EAB88);
    ExdbTable_b_RedParam_load(&D_006EABA0);
    ExdbTable_b_TomoukiParam_load(&D_006EABB0);
    ExdbTable_b_GoliacParam_load(&D_006EABC8);
    ExdbTable_b_SpecterParam_load(&D_006EABE0);
    ExdbTable_boss_attack_damage_load(&D_006EABF8);
    ExdbTable_boss_int_tbl_load(&D_006EAC10);
    ExdbTable_boss_float_tbl_load(&D_006EAC28);
    ExdbTable_boss_float_tbl_load(&D_006EAC40);
    ExdbTable_boss_float_tbl_load(&D_006EAC58);
    ExdbTable_boss_float_tbl_load(&D_006EAC68);
    ExdbTable_boss_float_tbl_load(&D_006EAC88);
    ExdbTable_boss_float_tbl_load(&D_006EACA8);
    ExdbTable_boss_float_tbl_load(&D_006EACC8);
    ExdbTable_boss_float_tbl_load(&D_006EACE8);
    ExdbTable_boss_float_tbl_load(&D_006EAD08);
    ExdbTable_boss_float_tbl_load(&D_006EAD20);
    ExdbTable_boss_int_tbl_load(&D_006EAD38);
    ExdbTable_boss_int_tbl_load(&D_006EAD50);
    ExdbTable_boss_int_tbl_load(&D_006EAD68);
    ExdbTable_boss_int_tbl_load(&D_006EAD88);
}
