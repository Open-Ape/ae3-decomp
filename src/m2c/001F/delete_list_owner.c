typedef struct Node { struct Node *next; } Node;
typedef struct { Node *head; } List;
typedef struct {
    void *vtable;
    List *list;
    int reserved;
    char active;
} Object;

extern char CBox_vtable[];
extern void func_004CF00C(Node **, Node **, int);
extern void func_004CF654(List *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    struct { Node *node; int reserved[3]; } first, end;
    List *list;

    p->vtable = CBox_vtable;
    p->active = 0;
    if ((list = p->list)) {
        Node *head = list->head;
        first.node = head->next;
        end.node = head;
        func_004CF00C(&first.node, &end.node, 0);
        func_004CF654(list);
        _ZdlPv(list);
    }
}

void CBox_delete(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
