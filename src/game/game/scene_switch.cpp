/*
 * Runs the scenes of the program one after the other, and the list of processes that most of them are made of.
 * include/game/game/scene.h explains both.
 */
#include "game/game/scene.h"

extern "C" {
Scene *startScene_create();             /* the first scene of the program: the logos, or the start of a demonstration version */
s32 sceGsSyncPath(s32 mode, s32 timeout);   /* waits for the graphics chip */

void *_Znwj(u32);
void _ZdlPv(void *);
void free(void *memory);   /* free, for the C++ library */

void vector_insert_SceneProcess(ProcessVector *self, SceneProcess **place, SceneProcess *const &process);
void vector_construct_SceneProcess(ProcessVector *self, void *allocator);
void vector_destruct_SceneProcess(ProcessVector *self);
void vector_free_SceneProcess(SceneProcess **memory, s32 count);
void game_swapPointers(SceneProcess ***a, SceneProcess ***b);

/*
 * One frame. A new scene begins; the current one works; if it names another scene, it ends at once or in the next frame, as
 * its end says. Without any scene the first one is made.
 */
void SceneSwitch_update(SceneSwitch *self)
{
    if (!self->current)
        self->current = startScene_create();

    if (self->next) {
        sceGsSyncPath(0, 0);
        delete self->current;
        self->current = self->next;
        self->next = 0;
        return;
    }

    Scene *scene = self->current;
    if (!scene->begun) {
        scene->begin();
        scene->begun = true;
    }
    self->next = scene->update();
    if (!self->next)
        return;

    s32 when = self->current->end();
    if (when != SCENE_END_NOW) {
        if (when != SCENE_END_AFTER_DRAWING)
            return;
        sceGsSyncPath(0, 0);
    }
    delete self->current;
    self->current = self->next;
    self->next = 0;
    SceneSwitch_update(self);
}

void SceneSwitch_finish(SceneSwitch *self)
{
    if (self->current) {
        self->current->end();
        sceGsSyncPath(0, 0);
        delete self->current;
        self->current = 0;
    }
}

void ProcessList_construct_base(ProcessList *self)
{
    ProcessVector *processes = (ProcessVector *)_Znwj(sizeof(ProcessVector));
    /* matching device: room for the allocator of the vector. */
    char allocator[16];
    asm("" : "=m"(allocator[0]));
    self->processes = processes;
    processes->last = 0;
    processes->end = 0;
    processes->first = 0;
}

void ProcessList_construct(ProcessList *self)
{
    char allocator[16];
    ProcessVector *processes = (ProcessVector *)_Znwj(sizeof(ProcessVector));
    vector_construct_SceneProcess(processes, allocator);
    self->processes = processes;
}

void ProcessList_destruct_base(ProcessList *self)
{
    ProcessVector *processes = self->processes;
    if (processes) {
        vector_destruct_SceneProcess(processes);
        _ZdlPv(processes);
    }
}

void ProcessList_destruct(ProcessList *self)
{
    ProcessVector *processes = self->processes;
    if (processes) {
        vector_destruct_SceneProcess(processes);
        _ZdlPv(processes);
    }
}

void ProcessList_add(ProcessList *self, SceneProcess *process)
{
    SceneProcess *copy = process;
    ProcessVector *processes = self->processes;
    SceneProcess **place = processes->last;
    if (place != processes->end) {
        if (place)
            *place = copy;
        processes->last = place + 1;
    } else {
        vector_insert_SceneProcess(processes, place, process);
    }
}

}

static inline void swap(SceneProcess **&a, SceneProcess **&b)
{
    SceneProcess **old = a;
    a = b;
    b = old;
}

extern "C" {

/* The list and an empty one change places, and the memory of the old one is given back. */
void ProcessList_clear(ProcessList *self)
{
    /* matching device: the second one is only room on the stack. */
    ProcessVector empty, unused;
    empty.first = 0;
    empty.last = 0;
    empty.end = 0;
    ProcessVector *processes = self->processes;
    swap(empty.first, processes->first);
    swap(empty.last, processes->last);
    game_swapPointers(&empty.end, &processes->end);
    vector_free_SceneProcess(empty.first, empty.end - empty.first);
}

}

/* An iterator of the C++ library. The end is read anew for each process, because a process may add another one. */
struct ProcessIterator {
    SceneProcess **current;

    ProcessIterator(SceneProcess **place) : current(place) {}
    void operator++() { ++current; }
    SceneProcess *operator*() const { return *current; }
    bool operator!=(const ProcessIterator &other) const { return current != other.current; }
};

#define FOR_EACH_PROCESS(i, list) \
    ProcessIterator i = (list)->processes->first; \
    for (; i != (list)->processes->last; ++i)

extern "C" {

void ProcessList_begin(ProcessList *self)
{
    FOR_EACH_PROCESS(i, self)
        (*i)->begin();
}

void ProcessList_end(ProcessList *self)
{
    FOR_EACH_PROCESS(i, self)
        (*i)->end();
}

void ProcessList_update(ProcessList *self)
{
    FOR_EACH_PROCESS(i, self)
        (*i)->update();
}

void ProcessList_draw(ProcessList *self)
{
    FOR_EACH_PROCESS(i, self)
        (*i)->draw();
}

void ProcessList_interact(ProcessList *self)
{
    FOR_EACH_PROCESS(i, self)
        (*i)->interact();
}

void ProcessList_step(ProcessList *self)
{
    FOR_EACH_PROCESS(i, self)
        (*i)->step();
}

/* The initialiser of this file, as the compiler makes it. */
void sceneSwitch_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        sceneSwitch.current = 0;
        sceneSwitch.next = 0;
    }
}

void sceneSwitch_runInitStatics()
{
    sceneSwitch_initStatics(1, 0xFFFF);
}

/* The functions of the vector. The one that lets it grow (vector_insert_SceneProcess) is in src/cpp/0049. */

void vector_construct_SceneProcess(ProcessVector *self, void *)
{
    self->first = 0;
    self->last = 0;
    self->end = 0;
}

void vector_destruct_SceneProcess(ProcessVector *self)
{
    SceneProcess **memory = self->first;
    if (self->end - memory != 0)
        free(memory);
}

void vector_free_SceneProcess(SceneProcess **memory, s32 count)
{
    if (count != 0)
        free(memory);
}

void game_swapPointers(SceneProcess ***a, SceneProcess ***b)
{
    SceneProcess **old = *a;
    *a = *b;
    *b = old;
}

}
