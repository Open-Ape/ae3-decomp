#include "common.h"

typedef struct Node {
    void *data;
    u32 info;
    struct Node *children;
    void *parent;
} Node;

char *func_003A72D8(char *);
s32 func_003A9A08(char *);
s32 func_003A9A10(char *);
char *func_003A9A20(char *);
s32 func_003A9A30(char *);
s32 func_003B42D0(Node *, s32);

s32 func_003AEB90(char *object)
{
    Node *root = (Node *)(object + 0x10);
    s32 current = **(s32 **)func_003A72D8((char *)root);
    Node *top = root->children + 2;
    u32 count = top->info << 8 >> 8;
    if (count) {
        Node *p = top->children;
        Node *end = p + count;
        do {
            if (func_003A9A10((char *)p)) {
                Node *group = ((Node *)func_003A9A08((char *)p))->children;
                Node *it = group->children;
                Node *limit = it + (group->info << 8 >> 8);
                do {
                    Node *parent = it->children;
                    Node *child = parent->children;
                    Node *finish = child + (parent->info << 8 >> 8);
                    do {
                        current = func_003B42D0(child, current);
                        ++child;
                    } while (child != finish);
                    ++it;
                } while (it != limit);
            }
            if (func_003A9A30((char *)p)) {
                Node *group = ((Node *)func_003A9A20((char *)p))->children + 1;
                Node *it = group->children;
                Node *limit = it + (group->info << 8 >> 8);
                do {
                    Node *parent = it->children;
                    Node *child = parent->children;
                    Node *finish = child + (parent->info << 8 >> 8);
                    do {
                        current = func_003B42D0(child, current);
                        ++child;
                    } while (child != finish);
                    ++it;
                } while (it != limit);
            }
            ++p;
        } while (p != end);
    }
    return 0;
}
