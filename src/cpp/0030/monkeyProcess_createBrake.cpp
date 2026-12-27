typedef float f32;
extern "C" char monkey_BrakeProcess_vtable[];
void *operator new(unsigned);

/* owner is a const member: its store is ordered against the frame restores */
struct State {
    void *table;
    void *const owner;
    char pad[0x28];
    f32 scale;
    char tail[12];
    State(void *o) : owner(o) {
        table = monkey_BrakeProcess_vtable;
        scale = -1.0f;
    }
};

extern "C" State *monkeyProcess_createBrake(void *owner) {
    return new State(owner);
}
