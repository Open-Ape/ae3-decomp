#include "common.h"
#include "m2c_macros.h"

M2C_UNK OrderMessage_removeFromList();
extern M2C_UNK Order_vtable;
extern M2C_UNK OrderMessage_vtable;

/* Takes a message order out of the list of living ones and ends it. */
void OrderMessage_destruct(M2C_UNK **arg0) {
    *arg0 = &OrderMessage_vtable;
    OrderMessage_removeFromList(arg0);
    *arg0 = &Order_vtable;
}
