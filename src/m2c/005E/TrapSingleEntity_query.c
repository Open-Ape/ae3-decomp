#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

extern s128 D_007194C0;
extern s128 D_00719500;
extern s128 D_00719510;
extern s128 D_00719520;
extern s128 D_00719530;
extern s128 D_00719540;
extern s128 D_00719550;

s32 TrapSingleEntity_query(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x60;
    if (m2c_ee_eq128(arg1, D_00719500) == 0) {
        var_v0 = arg0 + 0x64;
        if (m2c_ee_eq128(arg1, D_00719510) == 0) {
            var_v0 = arg0 + 0x8A4;
            if (m2c_ee_eq128(arg1, D_00719520) == 0) {
                var_v0 = arg0 + 0x68;
                if (m2c_ee_eq128(arg1, D_007194C0) == 0) {
                    var_v0 = arg0 + 0x6C;
                    if (m2c_ee_eq128(arg1, D_00719530) == 0) {
                        var_v0 = arg0 + 0x74;
                        if (m2c_ee_eq128(arg1, D_00719540) == 0) {
                            var_v0 = (m2c_ee_ne128(arg1, D_00719550) == 0) ? (arg0 + 0x7C) : 0;
                        }
                    }
                }
            }
        }
    }
    return var_v0;
}
