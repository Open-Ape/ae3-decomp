#include "common.h"
typedef struct { u8 data[0xD0]; } Row;
typedef struct { Row *items; int count; } List;
int func_001651E4(Row *);
Row *func_0025EBA4(List *list) {
    int i;
    for (i = 0; i < list->count; ++i) {
        if (!func_001651E4(list->items + i)) return list->items + i;
    }
    return 0;
}
