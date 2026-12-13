#include "common.h"
#include "m2c_macros.h"

s32 func_0038DBF8(s32, s32, f32);

typedef struct Node { struct Node *next; } Node;

void func_002A90FC(Node ***arg0, f32 fparg0) {
    struct {
        Node *current;
        u8 pad04[12];
        Node *end;
        u8 pad14[12];
    } frame;

    Node *temp_t5;
    Node *temp_t6;
    Node *temp_t7;
    Node *temp_t7_2;

    temp_t7 = **arg0;
    temp_t6 = temp_t7->next;
    frame.end = temp_t7;
    frame.current = temp_t6;
    if (temp_t6 != temp_t7) {
        do {
            func_0038DBF8(M2C_FIELD(frame.current, s32 *, 0x98), 0, fparg0);
            frame.end = frame.current;
            temp_t5 = **arg0;
            temp_t7_2 = frame.current->next;
            frame.end = temp_t5;
            frame.current = temp_t7_2;
        } while (temp_t7_2 != temp_t5);
    }
}
