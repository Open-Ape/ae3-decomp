#include "common.h"
#include "m2c_macros.h"

/* Field names are inferred from the group calls and their float arguments. */
typedef struct Node Node;
struct Node {
    Node *next;
    u8 pad[0x2C];
    u8 flag[5];
    u8 active;
    f32 time;
    u8 pad3C[0x14];
    f32 value;
    u8 pad54[0x14];
    f32 x;
    u8 pad6C[0x14];
    f32 y;
    u8 pad84[0x14];
    void **group;
};
typedef struct { Node **head; void *owner; } List;
/* matching device: the two iterator slots are 16 bytes apart. */
typedef struct { Node *node; u8 pad[12]; } Iterator;

void func_002A7F4C(void *);
void func_002A820C(void *);
void func_0038DA5C(void *, s32);
void func_0038DBF8(void *, f32, u8);
void func_0038EBB8(void **, f32, f32);
void func_0038F10C(void **, f32);
void func_0038F3CC(void **, f32);
void func_0038F560(void **, f32);
void func_0038F858(void **, f32, f32, f32);

void func_002A8C18(List *list)
{
    Iterator current;
    /* matching device: keep both writes to the temporary iterator. */
    volatile Iterator end;
    Node *head = *list->head;
    Node *next = head->next;

    end.node = head;
    current.node = next;
    if (next != head) {
        do {
            Node *node = current.node;
            if (node->active) {
                void **group = node->group;
                f32 time = node->time;
                f32 duration = M2C_FIELD(*group, f32 *, 8);
                if (time < 0.0f)
                    time += duration - 1.0f;
                if (node->flag[0])
                    func_0038F10C(group, time);
                if (current.node->flag[1])
                    func_0038F3CC(group, time);
                if (current.node->flag[2])
                    func_0038F858(group, time, 1.0f, 1.0f);
                if (current.node->flag[3])
                    func_0038F560(group, time);
                if (current.node->flag[4])
                    func_0038DBF8(current.node->group, current.node->value, 0);
                f32 x = current.node->x;
                func_0038EBB8(group, x, current.node->y);
            } else {
                func_0038DA5C(node->group, 12);
            }
            end.node = current.node;
            head = *list->head;
            next = current.node->next;
            end.node = head;
            current.node = next;
        } while (next != head);
    }
    func_002A7F4C(list->owner);
    func_002A820C(list->owner);
}
