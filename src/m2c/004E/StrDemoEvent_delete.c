#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
void DemoHeroModels_destruct(M2C_UNK **arg0);
extern M2C_UNK ModelEvent_vtable;
extern M2C_UNK StrDemoEvent_vtable;

/* Destroys the event of a real-time demo as the destructor does and frees it. */
void StrDemoEvent_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &StrDemoEvent_vtable;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x40);
    if (temp_s0 != NULL) {
        DemoHeroModels_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &ModelEvent_vtable;
    operator_delete(arg0);
}
