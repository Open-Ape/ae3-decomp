#include "common.h"

void *func_0044E420();                       /* extern */

typedef struct Node5123 { struct Node5123 *next; struct Node5123 *prev; } Node5123;

void func_005123FC(Node5123 **arg0)
{
  int new_var;
  Node5123 *n = func_0044E420(0x10);
 do { new_var = 0; do { } while (new_var); *arg0 = n; n->next = n; } while (0);
  n->prev = n;
}
