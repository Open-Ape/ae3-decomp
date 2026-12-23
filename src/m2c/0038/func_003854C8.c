#include "common.h"
#include "m2c_macros.h"

void ScriptFunction_construct(void *, void *);
void ScriptFunction_register(void *);
void **func_0041B800(s32);
extern M2C_UNK script_get_costume_possess_ninja_vtable;
extern M2C_UNK script_get_costume_possess_vtable;
extern M2C_UNK script_is_survival_mode_vtable;
extern M2C_UNK script_area_get_flag_vtable;
extern M2C_UNK script_area_set_flag_vtable;
extern M2C_UNK script_lw_get_flag_vtable;
extern M2C_UNK script_lw_set_flag_vtable;
extern M2C_UNK script_stage_var_get_int_vtable;
extern M2C_UNK script_gw_get_string_vtable;
extern M2C_UNK script_gw_get_flag_vtable;
extern M2C_UNK script_gw_set_flag_vtable;
extern M2C_UNK D_0071CEB8;
extern M2C_UNK D_0071CEC8;
extern M2C_UNK D_0071CED8;
extern M2C_UNK D_0071CEE8;
extern M2C_UNK D_0071CEF8;
extern M2C_UNK D_0071CF08;
extern M2C_UNK D_0071CF18;
extern M2C_UNK D_0071CF28;
extern M2C_UNK D_0071CF40;
extern M2C_UNK D_0071CF60;
extern M2C_UNK D_0071CF78;

void func_003854C8(void) {
    void **p;

    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CEB8);
    *p = &script_gw_set_flag_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CEC8);
    *p = &script_gw_get_flag_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CED8);
    *p = &script_gw_get_string_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CEE8);
    *p = &script_lw_set_flag_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CEF8);
    *p = &script_lw_get_flag_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CF08);
    *p = &script_area_set_flag_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CF18);
    *p = &script_area_get_flag_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CF28);
    *p = &script_get_costume_possess_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CF40);
    *p = &script_get_costume_possess_ninja_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CF60);
    *p = &script_stage_var_get_int_vtable;
    ScriptFunction_register(p);
    p = func_0041B800(0x30);
    ScriptFunction_construct(p, &D_0071CF78);
    *p = &script_is_survival_mode_vtable;
    ScriptFunction_register(p);
}
