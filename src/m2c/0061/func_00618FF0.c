#include "common.h"

typedef struct Entry Entry;
typedef struct Key { s128 a,b; } Pair;
extern Pair D_0071DE70, D_0071DEA0;
extern s128 D_0071DE90;
Entry *entities_find_0020B130(const Pair *);
void MessagePipe_send(void *, Pair *);

void func_00618FF0(void) {
    Pair first = D_0071DE70;
    void **obj = (void **)entities_find_0020B130(&first);
    if (obj) {
        void *p = (*(void *(**)(void *, s128))(*obj + 8))(obj, D_0071DE90);
        if (p) {
            Pair second = D_0071DEA0;
            MessagePipe_send(p, &second);
        }
    }
}
