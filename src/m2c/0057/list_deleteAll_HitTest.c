#include "common.h"
#include "m2c_macros.h"

void list_clear_HitTest(void *);
void _ZdlPv(void *);

typedef struct Node { struct Node *next; } Node;

/* Frees all attacks in the list together with their places in it. */
void list_deleteAll_HitTest(Node **arg0) {
    struct {
        Node *current;
        u8 pad04[12];
        Node *end;
        u8 pad14[12];
    } frame;

    Node *temp_t6;
    Node *temp_t6_2;
    Node *temp_t7;
    Node *temp_t7_2;

    temp_t7 = *arg0;
    temp_t6 = temp_t7->next;
    frame.end = temp_t7;
    frame.current = temp_t6;
    if (temp_t6 != temp_t7) {
        do {
            _ZdlPv(M2C_FIELD(frame.current, void **, 8));
            temp_t6_2 = *arg0;
            frame.end = frame.current;
            temp_t7_2 = frame.current->next;
            frame.end = temp_t6_2;
            frame.current = temp_t7_2;
        } while (temp_t7_2 != temp_t6_2);
    }
    list_clear_HitTest(arg0);
}
