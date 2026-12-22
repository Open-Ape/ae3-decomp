#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(M2C_UNK *);                            /* extern */
M2C_UNK (***func_0028A31C())(M2C_UNK **);           /* extern */
M2C_UNK (***func_0049D1F0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK **)))(M2C_UNK); /* static */
extern M2C_UNK (**D_0063D5B0)(M2C_UNK *);
extern M2C_UNK (*D_0063D690)(M2C_UNK **);
extern M2C_UNK (*D_006A5CA0)(M2C_UNK **);
extern M2C_UNK (*D_006A5CD8)(M2C_UNK **);
extern M2C_UNK (*D_006A5D10)(M2C_UNK **);
extern M2C_UNK (*D_006A5D38)(M2C_UNK **);
extern M2C_UNK (*D_006A5D98)(M2C_UNK **);
extern M2C_UNK (*D_006A5E90)(M2C_UNK **);
extern M2C_UNK (*D_006A5EC8)(M2C_UNK **);
extern M2C_UNK (*D_006A6018)(M2C_UNK **);
extern M2C_UNK (*D_006A6030)(M2C_UNK **);

typedef struct Node { struct Node *next; struct Node *prev; } Node;
Node **func_0049E9E4(Node **arg0, s32 arg1, Node **arg2) {
    Node *n = *arg2;
    Node *next = n->next;
    Node *prev;
    prev = n->prev;
    prev->next = next;
    next->prev = prev;
    free((M2C_UNK *)n);
    *arg0 = next;
    return arg0;
}
