/*
 * The texts of a stage, and a stack of states; include/game/text/stage_text.h describes both.
 *
 * The texts of a stage are in the package "/stage/" + its name. The file in it is called "text"; where a version has
 * several languages, the language follows ("text_" and a short name).
 */

#include "game/text/stage_text.h"

/* A package of files in memory (files/file_read), and what reads it. */
struct Package {
    void *entries;
    u8 unknown_04[12];
};
struct FileTable;

extern "C" {
FileTable **fileReader();                                    /* the table of all files */
void FileReader_listDirectory(FileTable **, Package *, const char *path, const char *kind); /* reads a package */
void FileList_construct(Package *);                                  /* constructor */
void FileList_destruct(Package *);                                  /* destructor */
const void *FileList_findData(Package *, const char *name);         /* the file with this name, or 0 */
s32 FileList_findSize(Package *, const char *name);                 /* its size */

void text_addFile(const void *file, s32 size, const char *name, s32 owner); /* adds a file of texts (fntpkt) */

extern bool language_isEuropean;                                         /* the texts exist in several languages */
const char *language_getCode();                                    /* the short name of the language */

extern const char *stageText_name;
/* matching device: D_0072BFB4 without const, so that it is read again after a call. */
extern char stringEnd __asm__("D_0072BFB4");
void text_removeFile(const char *name);                           /* removes it */

void StateDeque_initializeMap(StateDeque *, u32 count);
void StateDeque_pushBackInNewNode(StateDeque *, State *const &state);
void StateDeque_popBackFromNode(StateDeque *);
void StateDeque_createNodes(StateDeque *, State ***first, State ***last);
void StateDeque_reallocateMap(StateDeque *, u32 added, bool isAtFront);
void StateDeque_destruct(StateDeque *);
void StateAllocator_destruct(void *allocator);                            /* ~allocator, empty */
void StateDeque_construct_base(StateDeque *, const void *allocator, u32 count);
void StatePlace_construct(StatePlace *);
void StatePlace_copy(StatePlace *, const StatePlace *);
void StateDeque_popBack(StateDeque *);
void StateDeque_destruct_base(StateDeque *);
void StateDeque_destroyNodes(StateDeque *, State ***first, State ***last);
}

/* A string on the stack, whose constructor and destructor are called by hand. */
struct PlainString {
    char *letters;

    void construct(const char *text, void *a) { string_constructWithCString(get(), text, a); }
    void construct(PlainString &other) { string_constructCopy(get(), *other.get()); }
    void append(const char *text) { string_appendCharsN(get(), text, strlen(text)); }
    const char *c_str() { letters[get()->size()] = stringEnd; return letters; }
    void destruct(void *a)
    {
        string_Rep_M_dispose(get()->memory(), a);
        allocator_destruct_Char(a);
        allocator_destruct_base_Char(this);
    }
    void destructInPlace(void *a)
    {
        get()->memory()->release(a);
        allocator_destruct_Char(a);
        allocator_destruct_base_Char(this);
    }
    String *get() { return (String *)this; }
} __attribute__((aligned(16)));

/* matching device: an Allocator without a constructor, which would change the order of the instructions. */
struct AllocatorPlace {
    u8 unused[16];
};

/* matching device: one struct for the local variables gives them their order on the stack. */
struct Locals {
    PlainString path, file;
    AllocatorPlace unused, allocator;
#ifndef VERSION_SCPS_15096
    PlainString withLanguage, withSeparator;
#endif
    Package package;
};

extern "C" {

void stageText_load(const char *name)
{
    Locals local;
    FileTable **files = fileReader();
    FileList_construct(&local.package);

    local.file.construct("/stage/", &local.unused);
    local.path.construct(local.file);
    local.path.append(name);
    local.file.destructInPlace(&local.allocator);
    FileReader_listDirectory(files, &local.package, local.path.c_str(), "bin");

    local.file.construct("text", &local.allocator);
#ifndef VERSION_SCPS_15096
    if (language_isEuropean) {
        local.withSeparator.construct(local.file);
        local.withSeparator.append("_");
        const char *language = language_getCode();
        local.withLanguage.construct(local.withSeparator);
        local.withLanguage.append(language);
        string_assign(local.file.get(), *local.withLanguage.get());
        local.withLanguage.destruct(&local.allocator);
        local.withSeparator.destruct(&local.allocator);
    }
#endif
    if (FileList_findData(&local.package, local.file.c_str())) {
        const void *texts = FileList_findData(&local.package, local.file.c_str());
        text_addFile(texts, FileList_findSize(&local.package, local.file.c_str()), stageText_name, 2);
    }
    local.file.destruct(&local.allocator);
    local.path.destruct(&local.allocator);
    FileList_destruct(&local.package);
}

void stageText_remove() { text_removeFile(stageText_name); }

void State_set(State *self, s32 number)
{
    self->number = number;
    self->count = 0;
}

void State_construct_base(State *self) { State_set(self, STATE_FIRST); }
void State_construct(State *self) { State_set(self, STATE_FIRST); }
void State_count(State *self) { self->count++; }

s32 State_step(State *self)
{
    State_count(self);
    return self->number;
}

/* The constructor of the deque is expanded here, and is a call in the second copy. */
void StateStack_construct_base(StateStack *self)
{
    Allocator unused;
    StateDeque *states = (StateDeque *)_Znwj(sizeof(StateDeque));
    states->map = 0;
    states->mapSize = 0;
    states->start.current = 0;
    states->start.first = 0;
    states->start.last = 0;
    states->start.node = 0;
    StatePlace_construct(&states->finish);
    StateDeque_initializeMap(states, 0);
    self->states = states;
    StateStack_push(self, STATE_FIRST);
}

void StateStack_construct(StateStack *self)
{
    Allocator a;
    StateDeque *states = (StateDeque *)_Znwj(sizeof(StateDeque));
    StateDeque_construct_base(states, &a, 0);
    StateAllocator_destruct(&a);
    self->states = states;
    StateStack_push(self, STATE_FIRST);
}

void StateStack_destruct_base(StateStack *self)
{
    StateStack_pop(self, 1);
    StateDeque *states = self->states;
    if (states) {
        StateDeque_destruct(states);
        _ZdlPv(states);
    }
}

void StateStack_destruct(StateStack *self)
{
    StateStack_pop(self, 1);
    StateDeque *states = self->states;
    if (states) {
        StateDeque_destruct(states);
        _ZdlPv(states);
    }
}

}

/* The parts of the deque that the compiler expands. */
struct PlaceInDeque : StatePlace {
    PlaceInDeque() {}
    PlaceInDeque(State **c, State **f, State **l, State ***n) { current = c; first = f; last = l; node = n; }
    void setNode(State ***place) { node = place; first = *place; last = first + NODE_LENGTH; }
    State *&operator*() const { return *current; }
    PlaceInDeque &operator--()
    {
        if (current == first) {
            setNode(node - 1);
            current = last;
        }
        --current;
        return *this;
    }
};

struct StatesInDeque : StateDeque {
    void pushBack(State *const &state)
    {
        if (finish.current != finish.last - 1) {
            makeCopy(finish.current, state);
            ++finish.current;
        } else
            StateDeque_pushBackInNewNode(this, state);
    }
    State *&back()
    {
        PlaceInDeque place(finish.current, finish.first, finish.last, finish.node);
        --place;
        return *place;
    }
};

/* std::stack. */
struct StatesInStack {
    StatesInDeque states;
    void push(State *const &state) { states.pushBack(state); }
    State *&top() { return states.back(); }
};

static inline void *allocate(u32 size)
{
    void *memory = malloc(size);
    if (memory == 0)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}
static inline State ***allocateMap(u32 count) { return count == 0 ? 0 : (State ***)allocate(count * sizeof(State **)); }
static inline void freeMap(State ***map, u32 count) { if (count != 0) free(map); }
static inline State **allocateNode() { return (State **)malloc_alloc_allocate(StatePlace::NODE_LENGTH * sizeof(State *)); }
static inline const u32 &greater(const u32 &a, const u32 &b) { if (a < b) return b; return a; }

extern "C" {

void StateStack_push(StateStack *self, s32 number)
{
    State *state = new State;
    ((StatesInStack *)self->states)->push(state);
    State_set(((StatesInStack *)self->states)->top(), number);
}

void StateStack_pop(StateStack *self, s32)
{
    StatePlace place;
    place.current = self->states->finish.current;
    place.first = self->states->finish.first;
    place.last = self->states->finish.last;
    place.node = self->states->finish.node;
    StatePlace_decrement(&place);
    _ZdlPv(*place.current);
    StateDeque *states = self->states;
    if (states->finish.current != states->finish.first)
        states->finish.current--;
    else
        StateDeque_popBackFromNode(states);
}

/* The functions of the deque. The compiler made them where they were needed first. */
void StateDeque_initializeMap(StateDeque *self, u32 count)
{
    u32 nodes = count / StatePlace::NODE_LENGTH + 1;
    self->mapSize = greater(8, nodes + 2);
    self->map = allocateMap(self->mapSize);
    State ***first = self->map + (self->mapSize - nodes) / 2;
    State ***last = first + nodes;
    StateDeque_createNodes(self, first, last);
    self->start.node = first;
    self->start.first = *first;
    self->start.last = self->start.first + StatePlace::NODE_LENGTH;
    self->finish.node = last - 1;
    self->finish.first = *(last - 1);
    self->finish.last = self->finish.first + StatePlace::NODE_LENGTH;
    self->start.current = self->start.first;
    self->finish.current = self->finish.first + count % StatePlace::NODE_LENGTH;
}

static inline void reserveMapAtBack(StateDeque *self, u32 added = 1)
{
    if (added + 1 > self->mapSize - (self->finish.node - self->map))
        StateDeque_reallocateMap(self, added, false);
}

void StateDeque_pushBackInNewNode(StateDeque *self, State *const &state)
{
    State *copy = state;
    reserveMapAtBack(self);
    *(self->finish.node + 1) = allocateNode();
    makeCopy(self->finish.current, copy);
    State ***node = self->finish.node + 1;
    self->finish.node = node;
    self->finish.first = *node;
    self->finish.last = self->finish.first + StatePlace::NODE_LENGTH;
    self->finish.current = self->finish.first;
}

void StateDeque_popBackFromNode(StateDeque *self)
{
    free(self->finish.first);
    State ***node = self->finish.node - 1;
    State **first = *node;
    self->finish.first = first;
    self->finish.node = node;
    self->finish.last = first + StatePlace::NODE_LENGTH;
    self->finish.current = first + StatePlace::NODE_LENGTH - 1;
}

}

/* A place in a string. */
struct LetterPlace {
    char *place;
    LetterPlace(char *place) : place(place) {}
    char &operator*() const { return *place; }
    LetterPlace &operator--() { --place; return *this; }
    LetterPlace operator++(int) { return LetterPlace(place++); }
};
inline bool operator<(const LetterPlace &a, const LetterPlace &b) { return a.place < b.place; }
inline void exchange(LetterPlace a, LetterPlace b)
{
    char letter = *a;
    *a = *b;
    *b = letter;
}

extern "C" {

void reverseLetters(char *firstLetter, char *lastLetter, s32)
{
    LetterPlace first(firstLetter), last(lastLetter);
    while (first < last)
        exchange(first++, --last);
}

void StateDeque_createNodes(StateDeque *, State ***first, State ***last)
{
    for (; first < last; first++)
        *first = allocateNode();
}

static inline void moveUp(State ***first, State ***last, State ***to) { memmove(to, first, (last - first) * sizeof(State **)); }
static inline void moveDown(State ***first, State ***last, State ***end)
{
    const s32 count = last - first;
    memmove(end - count, first, count * sizeof(State **));
}

void StateDeque_reallocateMap(StateDeque *const self, u32 added, bool isAtFront)
{
    const u32 &mapSize = self->mapSize;
    u32 oldNodes = self->finish.node - self->start.node + 1;
    u32 newNodes = oldNodes + added;
    State ***first;
    if (mapSize > 2 * newNodes) {
        first = self->map + (self->mapSize - newNodes) / 2 + (isAtFront ? added : 0);
        if (first < self->start.node)
            moveUp(self->start.node, self->finish.node + 1, first);
        else
            moveDown(self->start.node, self->finish.node + 1, first + oldNodes);
    } else {
        const u32 *more = &mapSize;
        if (*more < added)
            more = &added;
        u32 newSize = self->mapSize + *more + 2;
        State ***map = allocateMap(newSize);
        first = map + (newSize - newNodes) / 2 + (isAtFront ? added : 0);
        moveUp(self->start.node, self->finish.node + 1, first);
        freeMap(self->map, self->mapSize);
        self->map = map;
        self->mapSize = newSize;
    }
    self->start.node = first;
    self->start.first = *first;
    self->start.last = self->start.first + StatePlace::NODE_LENGTH;
    self->finish.node = first + oldNodes - 1;
    self->finish.first = *self->finish.node;
    self->finish.last = self->finish.first + StatePlace::NODE_LENGTH;
}

void StateDeque_destruct(StateDeque *self)
{
    StatePlace places[4];
    StatePlace *finish = &self->finish;
    for (State **current = self->finish.current; current != self->start.current; current = self->finish.current) {
        places[0].current = current;
        places[0].first = self->finish.first;
        places[0].last = self->finish.last;
        places[0].node = self->finish.node;
        StatePlace_decrement(&places[0]);
        _ZdlPv(*places[0].current);
        StateDeque_popBack(self);
    }
    /* The states need no destructor: the copies of the first and the last place are not used. */
    StatePlace_copy(&places[0], &self->start);
    StatePlace_copy(&places[1], finish);
    StatePlace_copy(&places[2], &places[0]);
    StatePlace_copy(&places[3], &places[1]);
    StateDeque_destruct_base(self);
}

/* Ends the temporary allocator that was needed to make the deque of states; does nothing. */
void StateAllocator_destruct(void *) {}

void StateDeque_construct_base(StateDeque *self, const void *, u32 count)
{
    self->map = 0;
    self->mapSize = 0;
    self->start.current = 0;
    self->start.first = 0;
    self->start.last = 0;
    self->start.node = 0;
    self->finish.current = 0;
    self->finish.first = 0;
    self->finish.last = 0;
    self->finish.node = 0;
    StateDeque_initializeMap(self, count);
}

void StatePlace_construct(StatePlace *self)
{
    self->current = 0;
    self->first = 0;
    self->last = 0;
    self->node = 0;
}

void StatePlace_copy(StatePlace *__restrict self, const StatePlace *__restrict other)
{
    self->current = other->current;
    self->first = other->first;
    self->last = other->last;
    self->node = other->node;
}

StatePlace *StatePlace_decrement(StatePlace *self)
{
    if (self->current == self->first) {
        self->node--;
        self->first = *self->node;
        self->last = self->first + StatePlace::NODE_LENGTH;
        self->current = self->last;
    }
    self->current--;
    return self;
}

void StateDeque_popBack(StateDeque *self)
{
    if (self->finish.current != self->finish.first)
        self->finish.current--;
    else
        StateDeque_popBackFromNode(self);
}

void StateDeque_destruct_base(StateDeque *self)
{
    if (self->map) {
        StateDeque_destroyNodes(self, self->start.node, self->finish.node + 1);
        State ***map = self->map;
        if (self->mapSize)
            free(map);
    }
}

void StateDeque_destroyNodes(StateDeque *, State ***first, State ***last)
{
    for (; first < last; first++)
        free(*first);
}

}
