#include "common.h"
#include "m2c_macros.h"

M2C_UNK OrderMessage_removeFromList();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK Order_vtable;
extern M2C_UNK OrderMessage_vtable;

/* Takes the order "message" out of the list of living orders and frees its memory. */
void OrderMessage_delete(M2C_UNK **arg0) {
    *arg0 = &OrderMessage_vtable;
    OrderMessage_removeFromList(arg0);
    *arg0 = &Order_vtable;
    operator_delete(arg0);
}
