#include "common.h"

/* Layouts inferred from the vector and deque operations; field names are guesses. */
struct Machine;
struct Name { u128 lo, hi; };
struct State {
    u8 pad0[4];
    Machine *machine;
    u8 pad8[2];
    bool left;
    u8 padB[9];
    void *context;
    s32 pad18[2];
    Name name;
};

struct StateList;
struct History;

inline void *operator new(unsigned int, void *p) throw() { return p; }

template <class T, class V>
inline void construct(T *p, const V &value) { new (p) T(value); }

extern "C" {
void vector_insert_EntityState(StateList *, State **, State *const &);
void deque_pushBackAux_Octaword(History *, const Name &);
void deque_popFrontAux_StateName(History *);
}

/* std::vector<State *> */
struct StateList {
    State **first, **last, **limit;

    void push_back(State *const &x)
    {
        if (last != limit) {
            construct(last, x);
            ++last;
        } else
            vector_insert_EntityState(this, last, x);
    }
};

/* std::deque<Name> with 16 names per block */
inline u32 blockSizeOf(u32 size) { return size < 512 ? 512 / size : 1; }

struct HistoryIter {
    Name *cur, *first, *last, **node;

    static s32 blockSize() { return blockSizeOf(sizeof(Name)); }
};

inline s32 operator-(const HistoryIter &x, const HistoryIter &y)
{
    return HistoryIter::blockSize() * (x.node - y.node - 1) + (x.cur - x.first) + (y.last - y.cur);
}

struct History {
    Name **map;
    u32 capacity;
    HistoryIter start, finish;

    u32 size() const { return finish - start; }
    void push_back(const Name &x)
    {
        if (finish.cur != finish.last - 1) {
            construct(finish.cur, x);
            ++finish.cur;
        } else
            deque_pushBackAux_Octaword(this, x);
    }
    void pop_front()
    {
        if (start.cur != start.last - 1)
            ++start.cur;
        else
            deque_popFrontAux_StateName(this);
    }
};

struct MachineData {
    void *context;
    s32 pad4;
    StateList retired;
    State *current;
    History history;
};
struct Machine { MachineData *data; };

/* Switches to a new state and keeps the names of the last five states. */
extern "C" void EntityStateMachine_change(Machine *self, State *state)
{
    if (self->data->current->left)
        return;
    self->data->current->left = true;
    self->data->retired.push_back(self->data->current);
    state->machine = self;
    state->context = self->data->context;
    self->data->current = state;
    self->data->history.push_back(state->name);
    if (self->data->history.size() > 5)
        self->data->history.pop_front();
}
