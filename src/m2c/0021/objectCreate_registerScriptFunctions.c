#include "common.h"

extern s32 D_006E3120, D_006E3130, D_006E3148, D_006E3160, D_006E3178, D_006E3190;
extern s32 script_BindTester_vtable, script_createFeatureLauncher_vtable, script_createWarpGateLauncher_vtable, script_createTutorialExit_vtable, script_createMGSGenerator_vtable, script_LocaleInfo_getID_vtable;
void **operator_new(s32);
void ScriptFunction_construct_base(void *, void *);
void ScriptFunction_register(void *);

/* Registers six functions for the area scripts, mostly those that create launchers and exits; called once at the start
 * of the game. */
void objectCreate_registerScriptFunctions(void) {
    void **p;

    p = operator_new(0x30);
    ScriptFunction_construct_base(p, &D_006E3120);
    *p = &script_BindTester_vtable;
    ScriptFunction_register(p);
    p = operator_new(0x30);
    ScriptFunction_construct_base(p, &D_006E3130);
    *p = &script_createFeatureLauncher_vtable;
    ScriptFunction_register(p);
    p = operator_new(0x30);
    ScriptFunction_construct_base(p, &D_006E3148);
    *p = &script_createWarpGateLauncher_vtable;
    ScriptFunction_register(p);
    p = operator_new(0x30);
    ScriptFunction_construct_base(p, &D_006E3160);
    *p = &script_createTutorialExit_vtable;
    ScriptFunction_register(p);
    p = operator_new(0x30);
    ScriptFunction_construct_base(p, &D_006E3178);
    *p = &script_createMGSGenerator_vtable;
    ScriptFunction_register(p);
    p = operator_new(0x30);
    ScriptFunction_construct_base(p, &D_006E3190);
    *p = &script_LocaleInfo_getID_vtable;
    ScriptFunction_register(p);
}
