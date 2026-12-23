#include "common.h"
#include "m2c_macros.h"

void entities_setRunningKinds();
void entities_clearRunsAlways();
typedef struct Entry Entry;
typedef struct { s128 a, b; } Name;
Entry *entities_find_0020B130(const Name *);
int getPlayer();
void func_00367960();
extern s32 D_006981A8;
extern s128 D_0071A2D0;
extern const Name D_0071A440;

s32 func_005EF9BC(void *arg0) {
    Name key;
    s32 var_v0;
    void **temp_v0_2;
    void **temp_v0_3;
    void *temp_v0;

    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x90), u8 *, 5) != 0) {
        key = D_0071A440;
        temp_v0 = entities_find_0020B130(&key);
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, _Bool *, 0x50) = 1;
        }
        func_00367960(D_006981A8);
        var_v0 = 1;
    } else {
        entities_setRunningKinds(-1);
        entities_clearRunsAlways();
        temp_v0_2 = (void **)getPlayer();
        temp_v0_3 = M2C_FIELD(*temp_v0_2, void **(**)(void **, s128), 8)(temp_v0_2, D_0071A2D0);
        M2C_FIELD(*temp_v0_3, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_3, 0, 0);
        var_v0 = 0;
    }
    return var_v0;
}
