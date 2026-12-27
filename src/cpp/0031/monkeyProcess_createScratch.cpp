typedef float f32;
extern "C" char monkey_ScratchProcess_vtable[];
void *operator new(unsigned);

/* owner is a const member: its store is ordered against the frame restores */
struct State {
    void *table;
    void *const owner;
    f32 scale;
    char tail[4];
    State(void *o) : owner(o) {
        table = monkey_ScratchProcess_vtable;
        scale = -1.0f;
    }
};

/* Creates the process in which a monkey scratches itself after its madness; nobody is known to call it. */
extern "C" State *monkeyProcess_createScratch(void *owner) {
    return new State(owner);
}
