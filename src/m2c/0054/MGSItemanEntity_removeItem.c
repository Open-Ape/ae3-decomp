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
void ***getSceneManager(void);
s32 SceneManager_find(void ***, const s128 *);
void Scene_deleteModel(void *, s32);
void _ZdlPv(void *);

static inline void release(Node *p)
{
    if (p) {
        if (p->id) {
            Name key = D_006FA820;
            Scene_deleteModel((void *)SceneManager_find(getSceneManager(), &key.first), p->id);
        }
        _ZdlPv(p);
    }
}

/* Deletes an item that was taken for good. */
void MGSItemanEntity_removeItem(List *list, Node *target)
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
