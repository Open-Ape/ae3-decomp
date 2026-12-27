typedef float f32;
extern "C" char monkey_NoticeProcess_vtable[];
void *operator new(unsigned);

/* owner is a const member: its store is ordered against the frame restores */
struct State {
    void *table;
    void *const owner;
    f32 scale;
    char tail[4];
    State(void *o) : owner(o) {
        table = monkey_NoticeProcess_vtable;
        scale = -1.0f;
    }
};

/* Creates the process in which a monkey is startled and shows an exclamation mark. */
extern "C" State *monkeyProcess_createNotice(void *owner) {
    return new State(owner);
}
