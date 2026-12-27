#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/CollidableEntity.h"

void *_Znwj(M2C_UNK);
typedef struct { s128 a, b; } Name;
void SeEntityHolder_construct(void *, const Name *);
extern s128 D_00717540; /* "MessagePipe" */
extern s128 D_00717550; /* "SeEntHolder" */

void *CollidableEntity_query(CollidableEntity *self, s128 arg1) {
    Name key;
    void *temp_v0;
    void *var_v0;

    var_v0 = &self->messages[0];
    if (!sameName(arg1, D_00717540)) {
        var_v0 = NULL;
        if (sameName(arg1, D_00717550)) {
            if (self->soundHolder == NULL) {
                temp_v0 = _Znwj(0x40);
                key = *(Name *)&self->name;
                SeEntityHolder_construct(temp_v0, &key);
                self->soundHolder = temp_v0;
            }
            var_v0 = self->soundHolder;
        }
    }
    return var_v0;
}
