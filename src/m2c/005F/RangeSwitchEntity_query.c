#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/RangeSwitchEntity.h"

void *_Znwj(M2C_UNK);
typedef struct { s128 a, b; } Name;
void SeEntityHolder_construct(void *, const Name *);
extern s128 D_0071B200; /* "Trigger" */
extern s128 D_0071B210; /* "MessagePipe" */
extern s128 D_0071B220; /* "generator" */
extern s128 D_0071B230; /* "EvInterface" */
extern s128 D_0071B240; /* "SeEntHolder" */

void *RangeSwitchEntity_query(RangeSwitchEntity *self, s128 arg1) {
    Name key;
    void *temp_v0;
    void *var_v0;

    var_v0 = (u8 *)self + 0x5F0;
    if (!sameName(arg1, D_0071B200)) {
        var_v0 = &self->messages[0];
        if (!sameName(arg1, D_0071B210)) {
            if (sameName(arg1, D_0071B220)) {
                var_v0 = self->generator;
            } else {
                var_v0 = &self->events[0];
                if (!sameName(arg1, D_0071B230)) {
                    var_v0 = NULL;
                    if (sameName(arg1, D_0071B240)) {
                        if (self->soundHolder == NULL) {
                            temp_v0 = _Znwj(0x40);
                            key = *(Name *)&self->name;
                            SeEntityHolder_construct(temp_v0, &key);
                            self->soundHolder = temp_v0;
                        }
                        var_v0 = self->soundHolder;
                    }
                }
            }
        }
    }
    return var_v0;
}
