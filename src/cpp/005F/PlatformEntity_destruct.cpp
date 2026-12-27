// PlatformEntity_destruct (D2/D1), PlatformEntity_delete (D0).
#include "game/entity/PlatformEntity.h"

struct Name { s128 a, b; };
struct Iterator { int *cur, *first, *last, **node; };
struct Deque {
    int **map;
    unsigned int capacity;
    Iterator begin, end;
};
struct Object {
    virtual ~Object() throw();
    virtual void slot2();
    virtual void release() throw();
};
struct Holder {
    Object *p;
    ~Holder() { delete p; }
};

extern "C" {
extern Name D_0071AD20;
extern char Entity_vtable[], PlatformEntity_vtable[];
void SnapPlayer_destruct(void *) throw();
void TrapShadow_destruct(void *) throw();
void ***getSceneManager() throw();
s32 SceneManager_find(void ***, const Name &) throw();
void Scene_deleteModel(s32, s32) throw();
void deque_copyIterator_PlatformMatrix(Iterator *, const Iterator *) throw();
void deque_destroyRange_PlatformMatrix(Iterator *, Iterator *, int) throw();
void deque_destruct_base_PlatformMatrix(Deque *) throw();
void MotionEventSlots_destruct(void *) throw();
void MessagePipe_destruct(void *) throw();
void PathMotion_destruct(void *) throw();
void PlatformTrigger_destruct(void *) throw();
}

/* matching device: inline cleanup into both destructor variants for the stack layout. */
static inline void cleanup(PlatformEntity *self, bool deleting) throw() __attribute__((always_inline));
static inline void cleanup(PlatformEntity *self, bool deleting) throw()
{
    *(void **)self = PlatformEntity_vtable;
    if (self->snap) {
        void *old = self->snap;
        SnapPlayer_destruct(old);
        ::operator delete(old);
        self->snap = 0;
    }
    delete (Object *)self->soundHolder;
    if (self->shapes) {
        void *old = self->shapes;
        TrapShadow_destruct(old);
        ::operator delete(old);
    }
    if (self->plugin)
        ((Object *)self->plugin)->release();
    void ***context = getSceneManager();
    Name name = D_0071AD20;
    Scene_deleteModel(SceneManager_find(context, name), (s32)self->model);
    if (self->settings.listener)
        ((Object *)self->settings.listener)->release();
    delete (Holder *)self->pathMotion;
    Deque *q = (Deque *)&self->history;
    Iterator first;
    /* matching device: the beginning cursor is carried in t5. */
    register int *cursor asm("t5") = (int *)self->history.begin.cur;
    /* matching device: keep the lower block bound in t4. */
    register int *lower asm("t4") = (int *)self->history.begin.first;
    /* matching device: keep the upper block bound in t7. */
    register int *upper asm("t7");
    /* matching device: retain the deque node pointer in t6. */
    register int **node asm("t6");
    /* matching device: the deleting destructor reads the node before the upper bound. */
    if (deleting) {
        node = (int **)self->history.begin.node;
        upper = (int *)self->history.begin.last;
    } else {
        upper = (int *)self->history.begin.last;
        node = (int **)self->history.begin.node;
    }
    /* matching device: keep all four words live through the iterator copy. */
    __asm__("" : "+r"(cursor), "+r"(lower), "+r"(upper), "+r"(node));
    first.cur = cursor;
    first.first = lower;
    first.last = upper;
    first.node = node;
    Iterator last, a, b;
    deque_copyIterator_PlatformMatrix(&last, (Iterator *)&self->history.end);
    {
        /* matching device: keep the a0 argument live during call setup. */
        register __typeof__(&a) arg asm("a0") = &a;
        /* matching device: preserve the address through call setup. */
        __asm__("" : "+r"(arg));
        deque_copyIterator_PlatformMatrix(arg, &first);
    }
    deque_copyIterator_PlatformMatrix(&b, &last);
    deque_destroyRange_PlatformMatrix(&a, &b, 0);
    deque_destruct_base_PlatformMatrix(q);
    MotionEventSlots_destruct(self->motionEvents);
    MessagePipe_destruct(self->messages);
    PathMotion_destruct(self->mover);
    PlatformTrigger_destruct(&self->trigger);
    *(void **)self = Entity_vtable;
}

extern "C" void PlatformEntity_destruct(PlatformEntity *self)
{
    cleanup(self, false);
}

extern "C" void PlatformEntity_delete(PlatformEntity *self)
{
    cleanup(self, true);
    ::operator delete(self);
    /* matching device: the deleting destructor returns after operator delete. */
    __asm__ volatile("");
}
