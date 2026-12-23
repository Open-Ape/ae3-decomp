typedef struct Node {
    int pad0[3];
    struct Node *key;
    long long flags;
    struct Node *next;
} Node;

extern int DIntr(void);
extern int EIntr(void);
extern void func_00428B28(void) __attribute__((noreturn));
extern void free(void *);

extern int D_00769784;
extern Node *D_00769788;
extern Node *D_0076978C;

Node *__deregister_frame_info_bases(void **arg0)
{
    Node **pp;
    Node *ret;

    if (*arg0 == 0)
        return 0;
    D_00769784 = DIntr();
    for (pp = &D_00769788; *pp != 0; pp = &(*pp)->next) {
        if ((void *)(*pp)->key == arg0) {
            ret = *pp;
            goto unlink;
        }
    }
    for (pp = &D_0076978C; *pp != 0; pp = &(*pp)->next) {
        Node *n = *pp;
        if ((int)(n->flags & 1)) {
            if (*(void **)n->key == arg0) {
                ret = n;
                *pp = n->next;
                free(n->key);
                goto done;
            }
        } else if ((void *)n->key == arg0) {
            ret = n;
            goto unlink;
        }
    }
    if (D_00769784)
        EIntr();
    func_00428B28();
unlink:
    *pp = ret->next;
done:
    if (D_00769784)
        EIntr();
    return ret;
}
