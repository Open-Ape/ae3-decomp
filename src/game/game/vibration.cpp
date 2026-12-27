/*
 * The vibration of the controllers: reads the waves at the start of the program, plays them, and a debug menu to try them.
 * include/game/game/vibration.h explains the file and the parts.
 */
#include "game/game/vibration.h"
#include "game/game/play_status.h"
#include "game/xml_reader.h"
#include "name_compare.h"

typedef simd::Octaword Name;

struct FileChunks;

inline void *operator new(u32, void *place) throw() { return place; }

extern "C" {
void Octaword_fromText(Name *out, const char *text) throw();
s32 strcmp(const char *, const char *) throw();
double atof(const char *) throw();
void *memmove(void *, const void *, u32) throw();
void free(void *);
void *_Znwj(u32) throw();
void _ZdlPv(void *) throw();

/* files that were loaded in one piece */
void *fileReader() throw();                                  /* the owner of the files */
s32 FileReader_listDirectory(void *files, FileChunks *result, const char *folder, const char *kind) throw(); /* loads a folder */
void FileList_construct(FileChunks *self) throw();                   /* constructor */
void FileList_destruct(FileChunks *self) throw();                   /* destructor */
const char *FileList_findData(FileChunks *self, const char *name) throw(); /* contents of a file */
s32 FileList_findSize(FileChunks *self, const char *name) throw();  /* its size */

const char *findAttribute(const char ***attributes, const char *name) throw(); /* the value of an attribute */

/* Sets the motors of a controller for this frame, if they do not run already with more. */
void pads_vibrate(s32 controller, bool light, f32 heavy) throw();

extern VibrationPlayer *vibrationPlayer;                        /* made with the first vibration */
extern VibrationWaves *vibrationWaves;
extern u8 vibrationAdvanced;                                    /* the levels are new and not yet handed on */
extern u8 vibrationTestMenuClosed;

f32 VibrationWave_interpolate(const VibrationWave *self, f32 time, const VibrationKeys *keys) throw();
void Vibration_destruct(Vibration *self) throw();
void Vibration_advance(Vibration *self, f32 seconds) throw();
s32 Vibration_isOver(const Vibration *self) throw();
void Vibration_getLevels(const Vibration *self, f32 *light, f32 *heavy) throw();
void VibrationPlayer_add(VibrationPlayer *self, Vibration *vibration) throw();
void VibrationPlayer_destruct(VibrationPlayer *self) throw();
void VibrationPlayer_advance(VibrationPlayer *self, f32 seconds) throw();
void VibrationPlayer_apply(VibrationPlayer *self) throw();
void VibrationWaves_destruct(VibrationWaves *self) throw();
void Vibration_construct(Vibration *self, VibrationWave *wave, s32 controller, f32 stretch, f32 strength) throw();
void vibration_deletePlayer();

/* The functions of the vectors, at the end of this file and in the sources beside it. */
void destroy_VibrationKeys(VibrationKey *first, VibrationKey *last, s32);
void vectorBase_destruct_VibrationKey(VibrationKeys *self);
void vector_destruct_VibrationKey(VibrationKeys *self);
void vector_construct_Vibration(VibrationPlayer *self, const void *allocator) throw();
void allocator_destruct_Vibration(void *) throw();
void vector_free_Vibration(Vibration **memory, u32 count) throw();
void vector_construct_VibrationWave(VibrationWaves *self, const void *allocator) throw();
void allocator_destruct_VibrationWave(void *) throw();
void vector_free_VibrationWave(VibrationWave **memory, u32 count) throw();
void vector_construct_VibrationKey(VibrationKeys *self, const void *allocator) throw();
void allocator_destruct_VibrationKey(void *) throw();
void vector_insert_VibrationKey(VibrationKeys *self, VibrationKey *place, const VibrationKey &key) throw();
void vector_pushBack_VibrationKey(VibrationKeys *self, const VibrationKey &key) throw();
VibrationWave *VibrationWaves_find(VibrationWaves *self, const Name *name);
}

/* An iterator of the C++ library: a pointer in a class. */
template <class Element>
class Iterator {
protected:
    Element *current;

public:
    explicit Iterator(Element *const &place) : current(place) {}
    Element *const &base() const { return current; }
    Element &operator*() const { return *current; }
    Iterator &operator++() { ++current; return *this; }
    Iterator operator+(const s32 &count) const { return Iterator(current + count); }
};

template <class Element>
inline bool operator!=(const Iterator<Element> &a, const Iterator<Element> &b) { return a.base() != b.base(); }

struct DeleteObject {};              /* an object that says what is to be done with each element */

extern "C" {
DeleteObject deleteVibrations(Iterator<Vibration *> first, Iterator<Vibration *> last, DeleteObject function) throw();
DeleteObject deleteVibrationWaves(Iterator<VibrationWave *> first, Iterator<VibrationWave *> last, DeleteObject function) throw();
}

struct PointerVector;
extern "C" void vector_insert_Vibration(PointerVector *self, Iterator<void *> place, void *const &element);

/* matching device: push_back of a vector of void *, for which the compiler reads the end again after the element is stored. */
struct PointerVector {
    void **first, **last, **end;

    void push_back(void *const &element)
    {
        if (last != end) {
            new (last) void *(element);
            ++last;
        } else {
            vector_insert_Vibration(this, Iterator<void *>(last), element);
        }
    }
};

/* A folder of files in memory. */
struct FileChunks {
    u128 unknown_00;

    FileChunks() { FileList_construct(this); }
    ~FileChunks() { FileList_destruct(this); }
};

/* The value of the file at a time between 0.0 and 1.0: a straight line between two keys, and the value of the first and the
 * last one outside of them. */
extern "C" f32 VibrationWave_interpolate(const VibrationWave *self, f32 time, const VibrationKeys *keys)
{
    const VibrationKey *key = keys->first;
    f32 nextTime, lastTime, lastValue;
    if (time <= (nextTime = key->time))
        return key->value;
    /* matching device: a loop with goto; an ordinary one is turned around by the compiler. */
next:
    lastTime = nextTime;
    lastValue = key->value;
    ++key;
    s32 more = key != keys->last;
    if (!more)
        return keys->last[-1].value;
    nextTime = key->time;
    if (!(time <= nextTime))
        goto next;
    return (lastValue * (nextTime - time) + key->value * (time - lastTime)) / (nextTime - lastTime);
}

/* matching device: the two lists are destructed as the vectors that they are, with a destructor for the memory below the one that
 * deletes the elements. As plain functions the last call would become a jump. */
static inline void freeMemory(Vibration **memory, u32 count) { vector_free_Vibration(memory, count); }
static inline void freeMemory(VibrationWave **memory, u32 count) { vector_free_VibrationWave(memory, count); }
static inline void freeMemory(VibrationWave ***memory, u32 count)
{
    if (count != 0)
        ::free(*memory);
}

static inline void deleteAll(Vibration **first, Vibration **last)
{
    deleteVibrations(Iterator<Vibration *>(first), Iterator<Vibration *>(last), DeleteObject());
}

static inline void deleteAll(VibrationWave **first, VibrationWave **last)
{
    deleteVibrationWaves(Iterator<VibrationWave *>(first), Iterator<VibrationWave *>(last), DeleteObject());
}

template <class Element>
struct VectorMemory {
    Element **first, **last, **end;

    void free(Element **memory, u32 count) { freeMemory(memory, count); }
    ~VectorMemory() { free(first, end - first); }
};

template <class Element>
struct OwningVector : VectorMemory<Element> {
    ~OwningVector() { deleteAll(this->first, this->last); }
};

/* The player of all vibrations is made when it is needed. */
static inline VibrationPlayer *getVibrationPlayer()
{
    if (!vibrationPlayer) {
        char allocator[16];
        VibrationPlayer *player = (VibrationPlayer *)_Znwj(sizeof(VibrationPlayer));
        vector_construct_Vibration(player, allocator);
        allocator_destruct_Vibration(allocator);
        player->heldHeavy = 0;
        player->heldLight = 0;
        player->heldFrames = 0;
        vibrationPlayer = player;
    }
    return vibrationPlayer;
}

extern "C" {

/* A new vibration enters itself into the player, which deletes it when it is over. */
void Vibration_construct_base(Vibration *self, VibrationWave *wave, s32 controller, f32 stretch, f32 strength)
{
    self->wave = wave;
    self->controller = controller;
    self->stretch = stretch;
    self->strength = strength;
    self->elapsed = 0;
    /* matching device: room for the allocator of the vector, as in getVibrationPlayer; it also keeps the last call a call. */
    char allocator[16];
    if (!vibrationPlayer) {
        VibrationPlayer *player = (VibrationPlayer *)_Znwj(sizeof(VibrationPlayer));
        player->first = 0;
        player->last = 0;
        player->end = 0;
        player->heldHeavy = 0;
        player->heldLight = 0;
        player->heldFrames = 0;
        vibrationPlayer = player;
    }
    VibrationPlayer_add(vibrationPlayer, self);
    asm("" : "=m"(allocator[0]));
}

void Vibration_construct(Vibration *self, VibrationWave *wave, s32 controller, f32 stretch, f32 strength)
{
    self->wave = wave;
    self->controller = controller;
    self->stretch = stretch;
    self->strength = strength;
    self->elapsed = 0;
    VibrationPlayer_add(getVibrationPlayer(), self);
}

void Vibration_destruct_base(Vibration *)
{
}

void Vibration_destruct(Vibration *)
{
}

void Vibration_advance(Vibration *self, f32 seconds)
{
    self->elapsed += seconds;
}

s32 Vibration_isOver(const Vibration *self)
{
    return self->wave->time * self->stretch <= self->elapsed;
}

void Vibration_getLevels(const Vibration *self, f32 *light, f32 *heavy)
{
    f32 time = self->elapsed / (self->wave->time * self->stretch);
    *light = self->strength * VibrationWave_interpolate(self->wave, time, &self->wave->light);
    *heavy = self->strength * VibrationWave_interpolate(self->wave, time, &self->wave->heavy);
}

void VibrationPlayer_add(VibrationPlayer *self, Vibration *vibration)
{
    ((PointerVector *)self)->push_back((void *const &)vibration);
}

void vibration_deletePlayer()
{
    VibrationPlayer *player = vibrationPlayer;
    if (player) {
        VibrationPlayer_destruct(player);
        _ZdlPv(player);
    }
    vibrationPlayer = 0;
}

void VibrationPlayer_destruct_base(VibrationPlayer *self)
{
    ((OwningVector<Vibration> *)self)->~OwningVector();
}

void VibrationPlayer_destruct(VibrationPlayer *self)
{
    ((OwningVector<Vibration> *)self)->~OwningVector();
}

}

/* Takes an element out of the vector, as erase does. */
static inline Iterator<Vibration *> erase(VibrationPlayer *self, Iterator<Vibration *> place)
{
    if (place + 1 != Iterator<Vibration *>(self->last)) {
        Iterator<Vibration *> from = place + 1;
        memmove(place.base(), from.base(), sizeof(Vibration *) * (self->last - from.base()));
    }
    --self->last;
    return place;
}

extern "C" {

void VibrationPlayer_advance(VibrationPlayer *self, f32 seconds)
{
    for (Iterator<Vibration *> i(self->first); i != Iterator<Vibration *>(self->last); ++i)
        Vibration_advance(*i, seconds);

    Iterator<Vibration *> i(self->first);
    while (i != Iterator<Vibration *>(self->last)) {
        if (Vibration_isOver(*i)) {
            Vibration *vibration = *i;
            if (vibration) {
                Vibration_destruct(vibration);
                _ZdlPv(vibration);
            }
            i = erase(self, i);
        } else {
            ++i;
        }
    }

    if (self->heldFrames > 0 && --self->heldFrames == 0) {
        self->heldHeavy = 0;
        self->heldLight = 0;
    }
}

/* The light motor runs from a level of 0.5 on. With the option off all levels are 0. */
void VibrationPlayer_apply(VibrationPlayer *self)
{
    Name key;
    ValueTable *values = getGameValues();
    Octaword_fromText(&key, "vibration_flag");
    u8 on = values->getNumber(key);
    for (Iterator<Vibration *> i(self->first); i != Iterator<Vibration *>(self->last); ++i) {
        f32 light, heavy;
        Vibration_getLevels(*i, &light, &heavy);
        if (!on) {
            light = 0.0f;
            heavy = 0.0f;
        }
        s32 controller = (*i)->controller;
        pads_vibrate(controller, 0.5f < light, heavy);
    }
    if (self->heldFrames > 0 && on)
        pads_vibrate(0, 0.5f < self->heldLight, self->heldHeavy);
}


void VibrationWaves_destruct_base(VibrationWaves *self)
{
    deleteAll(self->first, self->last);
    VibrationWave **memory = self->first;
    freeMemory(&memory, self->end - memory);
}

void VibrationWaves_destruct(VibrationWaves *self)
{
    ((OwningVector<VibrationWave> *)self)->~OwningVector();
}

}

static inline VibrationWaves *getVibrationWaves()
{
    if (!vibrationWaves) {
        char allocator[16];
        VibrationWaves *waves = (VibrationWaves *)_Znwj(sizeof(VibrationWaves));
        vector_construct_VibrationWave(waves, allocator);
        allocator_destruct_VibrationWave(allocator);
        vibrationWaves = waves;
    }
    return vibrationWaves;
}

/* An allocator of the C++ library: an empty object that the constructor of a vector gets.
 * matching device: its size gives it its place on the stack. */
struct KeyAllocator {
    s32 pad[4];

    KeyAllocator() {}
    ~KeyAllocator() { allocator_destruct_VibrationKey(this); }
};

static inline void constructKeys(VibrationKeys *keys, const KeyAllocator &allocator = KeyAllocator())
{
    vector_construct_VibrationKey(keys, &allocator);
}

/* A wave with the values of the file: how it is made in VibrationReader::startElement. */
struct NewWave : VibrationWave {
    NewWave(const char *text, f32 seconds) throw()
    {
        Octaword_fromText(&name, text);
        time = seconds;
        light.first = 0;
        light.last = 0;
        light.end = 0;
        constructKeys(&heavy);
    }
};

/* matching device: as a function of its own, so that the first argument is read first. */
static inline void destroyAll(VibrationKey *first, VibrationKey *last) { destroy_VibrationKeys(first, last, 0); }

static inline bool isNamed(const VibrationWave *wave, const Name &name)
{
    return sameName(wave->name.lo, name.lo) && sameName(wave->name.hi, name.hi);
}

/* The attributes of an element: name, value, name, value, ... */
struct AttributeList {
    const char **list;
    s32 index;

    AttributeList(const char **attributes) : list(attributes), index(-1) {}
    const char *get(const char *name) { return findAttribute(&list, name); }
};

/* push_back, but written out where it is called. */
static inline void addLightKey(VibrationWave *wave, const VibrationKey &key)
{
    VibrationKeys *keys = &wave->light;
    if (wave->light.last != wave->light.end) {
        new (wave->light.last) VibrationKey(key.time, key.value);
        ++wave->light.last;
    } else {
        vector_insert_VibrationKey(keys, wave->light.last, key);
    }
}

void VibrationReader::startElement(const char *element, const char **attributes)
{
    if (!strcmp(element, "Wave")) {
        AttributeList list(attributes);
        const char *name = list.get("name");
        const char *time = list.get("time");
        wave = new NewWave(name, atof(time));
    } else if (!strcmp(element, "ActuatorLite")) {
        motor = READ_LIGHT;
    } else if (!strcmp(element, "ActuatorHeavy")) {
        motor = READ_HEAVY;
    } else if (!strcmp(element, "Key")) {
        AttributeList list(attributes);
        f32 time = atof(list.get("time"));
        f32 value = atof(list.get("value"));
        VibrationKey key(time, value);
        switch (motor) {
        case READ_LIGHT:
            addLightKey(wave, key);
            break;
        case READ_HEAVY:
            vector_pushBack_VibrationKey(&wave->heavy, key);
            break;
        }
    }
}

/* VibrationReader::endElement is in src/game/game/vibration/VibrationReader_endElement.cpp. */

extern "C" {

void vibration_load()
{
    void *files = fileReader();
    FileChunks startup;
    FileReader_listDirectory(files, &startup, "/startup", "xml");
    VibrationReader reader;
    const char *text = FileList_findData(&startup, "vibration");
    reader.parse(text, FileList_findSize(&startup, "vibration"), true);
}

void vibration_play(s32 controller, const Name *name, f32 stretch, f32 strength)
{
    VibrationWave *wave = VibrationWaves_find(getVibrationWaves(), name);
    if (wave)
        Vibration_construct((Vibration *)_Znwj(sizeof(Vibration)), wave, controller, stretch, strength);
}

/* Fixed levels for a number of frames. Nobody calls it, and VibrationPlayer_apply knows only the first controller for it. */
void vibration_hold(s32 controller, s32 frames, f32 heavy, f32 light)
{
    getVibrationPlayer();
    vibrationPlayer->heldLight = light;
    vibrationPlayer->heldFrames = frames;
    vibrationPlayer->heldHeavy = heavy;
}

void vibration_advance(f32 seconds)
{
    VibrationPlayer_advance(getVibrationPlayer(), seconds);
    vibrationAdvanced = true;
}

void vibration_apply()
{
    if (vibrationAdvanced) {
        VibrationPlayer_apply(getVibrationPlayer());
        vibrationAdvanced = false;
    }
}

void vibration_stopAll()
{
    vibration_deletePlayer();
}

void vibration_unload()
{
    vibration_deletePlayer();
    VibrationWaves *waves = vibrationWaves;
    if (waves) {
        VibrationWaves_destruct(waves);
        _ZdlPv(waves);
    }
    vibrationWaves = 0;
}

/* vibration_openTestMenu is in src/game/game/vibration/force_addr/vibration_openTestMenu.cpp. */

/* Probably what the test menu does in every frame. Nobody calls it. */
void vibration_doNothing()
{
}

s32 vibration_isTestMenuOpen()
{
    return vibrationTestMenuClosed ^ 1;
}

/* What the original had inside the classes. The functions that let the vectors grow are in src/cpp/0052/vector_insert_*.cpp and
 * src/cpp/0050/record_iterator_ranges.cpp. */

/* for_each of the C++ library with an object that deletes, as the lists use it. */
DeleteObject deleteVibrations(Iterator<Vibration *> first, Iterator<Vibration *> last, DeleteObject function)
{
    for (; first != last; ++first) {
        Vibration *vibration = *first;
        if (vibration) {
            Vibration_destruct(vibration);
            _ZdlPv(vibration);
        }
    }
    return function;
}

DeleteObject deleteVibrationWaves(Iterator<VibrationWave *> first, Iterator<VibrationWave *> last, DeleteObject function)
{
    for (; first != last; ++first) {
        VibrationWave *wave = *first;
        if (wave) {
            VibrationKeys *light = &wave->light;
            vector_destruct_VibrationKey(&wave->heavy);
            destroyAll(wave->light.first, wave->light.last);
            vectorBase_destruct_VibrationKey(light);
            _ZdlPv(wave);
        }
    }
    return function;
}

void allocator_destruct_Vibration(void *)
{
}

void vector_construct_Vibration(VibrationPlayer *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->end = 0;
}

void vector_free_Vibration(Vibration **memory, u32 count)
{
    if (count != 0)
        free(memory);
}

VibrationWave *VibrationWaves_find(VibrationWaves *self, const Name *name)
{
    u32 i = 0;
    VibrationWave *wave;
    /* matching device: the test stands at the end; an ordinary loop reads the length only once. */
    goto test;
next:
    wave = (*self)[i++];
    if (isNamed(wave, *name))
        return wave;
test:
    if (i < self->size())
        goto next;
    return 0;
}

void vector_free_VibrationWave(VibrationWave **memory, u32 count)
{
    if (count != 0)
        free(memory);
}

void vector_construct_VibrationKey(VibrationKeys *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->end = 0;
}

void allocator_destruct_VibrationKey(void *)
{
}

/* The memory of the keys. */
void vectorBase_destruct_VibrationKey(VibrationKeys *self)
{
    VibrationKey *memory = self->first;
    if (self->end - memory != 0)
        free(memory);
}

/* A key has no destructor: the loop over all keys does nothing. */
void vector_destruct_VibrationKey(VibrationKeys *self)
{
    VibrationKey *last = self->last;
    for (VibrationKey *key = self->first; key != last; ++key) {
    }
    vectorBase_destruct_VibrationKey(self);
    /* matching device: keeps the call from becoming a jump, as for a base class that the compiler destructs. */
    asm("");
}

void destroy_VibrationKeys(VibrationKey *first, VibrationKey *last, s32)
{
    for (; first != last; ++first) {
    }
}

void allocator_destruct_VibrationWave(void *)
{
}

void vector_construct_VibrationWave(VibrationWaves *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->end = 0;
}

/* An item of the test menu, as the debug menus have them: choosing it plays the wave at the first controller. */
struct VibrationTestItem {
    const void **methods;
    const char *text;           /* the name of the wave */
};

/* What the test menu calls when it is closed. */
struct VibrationTestClosed {
    const void **methods;
    s32 unknown_04;
};

extern const void *DebugMenuAction_vtable[];                /* the table of the base class of VibrationTestClosed */
extern const void *VibrationTestClosed_vtable[];
extern const void *DebugMenuItem_vtable[];                /* the table of the base class of VibrationTestItem */
extern const void *D_006BA018[];                /* the table of a class between the two */
extern const void *VibrationTestItem_vtable[];

void VibrationTestClosed_delete(VibrationTestClosed *self)
{
    self->methods = DebugMenuAction_vtable;
    _ZdlPv(self);
}

void VibrationTestClosed_destruct(VibrationTestClosed *self)
{
    self->methods = DebugMenuAction_vtable;
}

VibrationTestClosed *VibrationTestClosed_clone(const VibrationTestClosed *)
{
    VibrationTestClosed *copy = (VibrationTestClosed *)_Znwj(sizeof(VibrationTestClosed));
    copy->methods = VibrationTestClosed_vtable;
    return copy;
}

void VibrationTestClosed_run(VibrationTestClosed *)
{
    vibrationTestMenuClosed = true;
}

void VibrationTestItem_delete(VibrationTestItem *self)
{
    self->methods = DebugMenuItem_vtable;
    _ZdlPv(self);
}

void VibrationTestItem_destruct(VibrationTestItem *self)
{
    self->methods = DebugMenuItem_vtable;
}

VibrationTestItem *VibrationTestItem_clone(const VibrationTestItem *self)
{
    VibrationTestItem *copy = (VibrationTestItem *)_Znwj(sizeof(VibrationTestItem));
    copy->methods = D_006BA018;
    copy->text = self->text;
    copy->methods = VibrationTestItem_vtable;
    return copy;
}

void VibrationTestItem_choose(const VibrationTestItem *self)
{
    Name name;
    Octaword_fromText(&name, self->text);
    vibration_play(0, &name, 1.0f, 1.0f);
}

}
