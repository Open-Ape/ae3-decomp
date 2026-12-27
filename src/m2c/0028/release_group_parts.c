#include <stddef.h>

typedef struct {
    void *vtable;
#ifdef VERSION_SCPS_15096
    char pad[0x240];
#else
    char pad[0x268];
#endif
    int ids[2];
    char reserved[0x14];
    void *parts[5], *last;
#ifdef VERSION_SCPS_15096
    char space[0xC4];
    char state[0x230];
#else
    char space[0xE0];
    char state[0x330];
#endif
    void *handles[2];
#ifdef VERSION_SCPS_15096
    char gap[12], group[1];
#else
    char gap[8], group[1];
#endif
} Object;

extern char TextEditor_vtable[];
extern int SHandle_isAlive(void *);
extern void *SHandle_h2p(void *);
extern void CTask_kill(void *);
extern void YesNoMenu_close(void *);
extern void Layout_clear(void *);
extern void spriteLayers_delete(int);
extern void YesNoMenu_destruct(void *);
extern void CursorGrid_destruct(void *);
extern void TaskList_destruct_base(Object *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    /* Preserve the EE register allocation for the part cleanup loop. */
    register int i __asm__("s3");
    int j;
    register void **next __asm__("s2");
    register void *part __asm__("s0");
    char *cursor;

    p->vtable = TextEditor_vtable;
    if ((unsigned char)SHandle_isAlive(p->handles[0]))
        CTask_kill(SHandle_h2p(p->handles[0]));
    if ((unsigned char)SHandle_isAlive(p->handles[1]))
        CTask_kill(SHandle_h2p(p->handles[1]));
    next = p->parts;
    YesNoMenu_close(p->group);
    i = 4;
    for (; i >= 0; --i) {
        if ((part = *next++)) {
            Layout_clear(part);
            _ZdlPv(part);
        }
    }
    if ((part = p->last)) {
        Layout_clear(part);
        _ZdlPv(part);
    }
    cursor = (char *)p;
    for (j = 0; j < 2; j++) {
        int *id = (int *)(cursor + offsetof(Object, ids));
        if (*id != 34) {
            spriteLayers_delete(*id);
            *id = 34;
        }
        cursor += sizeof(int);
    }
    YesNoMenu_destruct(p->group);
    CursorGrid_destruct(p->state);
    TaskList_destruct_base(p);
    /* Keep the destructor epilogue after the last call. */
    __asm__ volatile ("" ::: "memory");
}

/* Removes the texts, layouts and sprite layers of the on-screen keyboard; copy for derived classes, which nothing calls. */
void TextEditor_destruct_base(Object *p)
{
    destroy(p);
}

/* Removes the texts, layouts, sprite layers and tasks of the on-screen keyboard. */
void TextEditor_destruct(Object *p)
{
    destroy(p);
}

/* Removes the on-screen keyboard with everything it has loaded and gives back its memory. */
void TextEditor_delete(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
