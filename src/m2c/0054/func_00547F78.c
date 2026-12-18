#include "common.h"

typedef struct Node Node;
struct Node {
    u8 pad[0x20];
    Node *next;
    s32 id;
};
typedef struct { u8 pad[0x5C]; Node *head; } List;
typedef struct { s128 first, second; } Name;
extern const Name D_006FA820;
void ***func_00281870(void);
s32 func_0028197C(void ***, const s128 *);
void func_002801EC(void *, s32);
void _ZdlPv(void *);

static inline void release(Node *p)
{
    if (p) {
        if (p->id) {
            Name key = D_006FA820;
            func_002801EC((void *)func_0028197C(func_00281870(), &key.first), p->id);
        }
        _ZdlPv(p);
    }
}

void func_00547F78(List *list, Node *target)
{
    Node *p = list->head;
    if (p) {
        if (p == target) {
            list->head = p->next;
            release(p);
        } else {
            while (p->next) {
                Node *next = p->next;
                if (next == target) {
                    p->next = next->next;
                    release(next);
                    break;
                }
                p = next;
            }
        }
    }
}
