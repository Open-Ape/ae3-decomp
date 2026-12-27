#include "common.h"
#include "m2c_macros.h"

void (**operator_new(M2C_UNK))(void *);
s32 strcmp();
void (**mgsTasks_add(void (***arg0)(void *), void (**arg1)(void *), s32 arg2, void (*arg3)(void *)))(void *);
extern void (**D_00692718)(void *);
extern void (**D_0069271C)(void *);
extern void (**D_006931D0)(void *);
extern void (**D_006939C8)(void *);
extern void (**D_00693A18)(void *);
extern void (**D_00693A1C)(void *);
extern void (**D_00693A58)(void *);
extern void (**D_00693CCC)(void *);
extern void (**D_00693CDC)(void *);
extern void (**D_00693D20)(void *);
extern void (**boss_cutinLoader)(void *);
extern M2C_UNK D_006F8E38;
extern void (**D_0072C798)(void *);

/* Tells whether a text cell of an exdb file was left empty, which a fixed word marks. */
s32 exdb_isEmptyText(s32 arg0) {
    return strcmp(arg0, &D_006F8E38) == 0;
}
