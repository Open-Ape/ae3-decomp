/*
 * Functions for scripts, named places on a model, and the memory card. The header says what each class is for.
 */
#include "game/screen/memory_card.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Floats Floats;
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef int Doublewords __attribute__((mode(V2DI)));
typedef unsigned int size_t;

/* The joints of a model, as far as the locators need it. */
struct Skeleton {
    u8 pad00[0x80];
    Matrix4 world;          /* 0x80: of the whole model */
};

/* The table that finds a script function by its name: a pointer to 128 chains. */
struct FunctionsByName {
    void *chains;

    FunctionsByName();
    ~FunctionsByName();
};

extern "C" {
void *malloc(size_t size);
void free(void *block);
void *malloc_alloc_oom_malloc(size_t size);   /* what the library does when there is no memory */
void *memmove(void *to, const void *from, size_t bytes);
void free(void *block);    /* free, for the vector of locators */
void _ZdlPv(void *block);
void _ZdaPv(void *block);
s32 snprintf(char *text, size_t size, const char *format, ...);
s32 strcmp(const char *a, const char *b);
size_t strlen(const char *text);
f32 fastSin(f32 angle);
simd::Octaword Octaword_fromText(const char *text);

/* The API of Lua 5.0. */
s32 lua_gettop(lua_State *lua);
s32 lua_next(lua_State *lua, s32 index);
void lua_pushnil(lua_State *lua);
void lua_pushstring(lua_State *lua, const char *text);
void lua_pushcclosure(lua_State *lua, s32 (*function)(lua_State *), s32 upvalues);
void lua_settable(lua_State *lua, s32 index);
void lua_settop(lua_State *lua, s32 index);
f32 lua_tonumber(lua_State *lua, s32 index);
s32 lua_toboolean(lua_State *lua, s32 index);
const char *lua_tostring(lua_State *lua, s32 index);
s32 lua_type(lua_State *lua, s32 index);

ScriptFunction *NameMap_find(FunctionsByName *self, const simd::Octaword *name);   /* finds one, or 0 */
void NameMap_add(FunctionsByName *self, const simd::Octaword *name, ScriptFunction *function);    /* adds one */
void NameMap_clear(FunctionsByName *self);      /* empties the chains */

s32 Animator_findNode(Skeleton *skeleton, const simd::Octaword *joint);     /* number of a joint, below 0 if there is none */
Matrix4 *Animator_getModelMtxArray(Skeleton *skeleton);     /* the matrices of all joints, relative to the model */
void Matrix_construct(Matrix4 *out);       /* the matrix that changes nothing */
Floats *Matrix_multiply(Matrix4 *out, const Matrix4 *a, const Matrix4 *b);    /* a * b */

/* The memory card library of the PlayStation 2. */
s32 sceMcInit();
s32 sceMcEnd();
s32 sceMcGetInfo(s32 port, s32 slot, s32 *type, s32 *freeSpace, s32 *formatted);
s32 sceMcSync(s32 mode, s32 *command, s32 *result);
s32 sceMcFormat(s32 port, s32 slot);
s32 sceMcOpen(s32 port, s32 slot, const char *name, s32 mode);
s32 sceMcRead(s32 file, void *buffer, s32 length);
s32 sceMcWrite(s32 file, void *buffer, s32 length);
s32 sceMcClose(s32 file);
s32 sceMcDelete(s32 port, s32 slot, const char *name);
s32 sceMcGetDir(s32 port, s32 slot, const char *name, s32 mode, s32 max, void *entries);
s32 sceMcMkdir(s32 port, s32 slot, const char *name);
}

/* ----------------------------------------------------------------------------------------------- vectors of the C++ library */

template <typename Pointer>
class __normal_iterator;
template <class T>
struct vector;
/* What the vectors of this file need when there is no room, and at their end. */
static inline void insertInto(vector<ScriptFunction *> *self, __normal_iterator<ScriptFunction **> position,
                              ScriptFunction *const &x);
static inline void insertInto(vector<Locator *> *self, __normal_iterator<Locator **> position, Locator *const &x);
static inline void freeStorage(vector<ScriptFunction *> *self);
static inline void freeStorage(vector<Locator *> *self);
#include "game/library_vector.h"

typedef vector<ScriptFunction *> ScriptFunctionVector;
typedef vector<Locator *> LocatorVector;

/* What for_each calls for each element. */
struct DeleteFunction {
    s32 unused;
    void operator()(ScriptFunction *function) const { delete function; }
};
struct DeleteLocator {
    void operator()(Locator *locator) { delete locator; }
};

extern "C" {
DeleteFunction scriptFunctions_deleteEach(ScriptFunctionVector::iterator first, ScriptFunctionVector::iterator last,
                                          DeleteFunction action);
void vector_insert_ScriptFunction(ScriptFunctionVector *self, ScriptFunctionVector::iterator position,
                                  ScriptFunction *const &function);
void vector_destruct_ScriptFunction(ScriptFunctionVector *self);
DeleteLocator locators_deleteEach(LocatorVector::iterator first, LocatorVector::iterator last, DeleteLocator action);
void vector_insert_Locator(LocatorVector *self, LocatorVector::iterator position, Locator *const &locator);
void vector_construct_Locator(LocatorVector *self, const s32 &allocator);
void vector_destruct_Locator(LocatorVector *self);
s32 LocatorList_find(LocatorList *self, const simd::Octaword *name);
u8 LocatorList_getMatrix(LocatorList *self, s32 index, Matrix4 *out);
}

static inline void insertInto(ScriptFunctionVector *self, ScriptFunctionVector::iterator position, ScriptFunction *const &x)
{
    vector_insert_ScriptFunction(self, position, x);
}

static inline void insertInto(LocatorVector *self, LocatorVector::iterator position, Locator *const &x)
{
    vector_insert_Locator(self, position, x);
}

static inline void freeStorage(ScriptFunctionVector *self)
{
    vector_destruct_ScriptFunction(self);
}

static inline void freeStorage(LocatorVector *self)
{
    vector_destruct_Locator(self);
}

static inline bool isSameName(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

/* ------------------------------------------------------------------------------------------------------ functions for scripts */

/* All script functions that are objects. */
struct ScriptFunctions {
    lua_State *lua;                 /* 0x00: the state of the last scriptFunctions_addTo */
    FunctionsByName byName;         /* 0x04 */
    ScriptFunctionVector functions; /* 0x08 */

    ScriptFunctions() : lua(0)
    {
        Allocator unused[16];   /* the vector of the library makes one */
        functions._M_start = 0;
        functions._M_finish = 0;
        functions._M_end_of_storage = 0;
    }
    ~ScriptFunctions()
    {
        scriptFunctions_deleteEach(functions.begin(), functions.end(), DeleteFunction());
        NameMap_clear(&byName);
        /* functions.clear() of the library */
        ScriptFunctionVector::iterator first = functions.begin();
        ScriptFunctionVector::iterator last = functions.end();
        copy(last, functions.end(), first);
        functions._M_finish = functions._M_finish - (last - first);
    }
};

extern "C" {
extern ScriptFunctions *scriptFunctions;
}

ScriptFunction::ScriptFunction(const char *text)
{
    simd::Octaword textAsName = Octaword_fromText(text);
    name = textAsName;
}

ScriptFunction::ScriptFunction(const simd::Octaword &text) : name(text)
{
}

void scriptFunctions_initialize()
{
    scriptFunctions = new ScriptFunctions;
}

void scriptFunctions_finish()
{
    delete scriptFunctions;
    scriptFunctions = 0;
}

/* The table finds the function by its name, the vector is for going through all of them. A second function with the same name is
 * ignored, and never deleted. */
void ScriptFunction_register(ScriptFunction *function)
{
    ScriptFunctions *all = scriptFunctions;
    if (NameMap_find(&all->byName, &function->name) == 0) {
        all->functions.push_back(function);
        NameMap_add(&all->byName, &function->name, function);
    }
}

/* For Lua, all functions of the table are this one. The name of the wanted one is the first value that Lua keeps with the function
 * (index -10002). */
s32 script_bind(lua_State *lua)
{
    ScriptFunctions *all = scriptFunctions;
    simd::Octaword name = Octaword_fromText(lua_tostring(lua, -10002));
    return NameMap_find(&all->byName, &name)->call(lua);
}

void scriptFunctions_addTo(lua_State *lua)
{
    ScriptFunctionVector::iterator i;
    ScriptFunctions *all = scriptFunctions;
    all->lua = lua;
    for (i = all->functions.begin(); i != all->functions.end(); ++i) {
        lua_pushstring(all->lua, (const char *)&(*i)->name);
        lua_pushstring(all->lua, (const char *)&(*i)->name);
        lua_pushcclosure(all->lua, script_bind, 1);
        lua_settable(all->lua, -10001);     /* the table of all globals */
    }
}

/* Index 1: the first argument of the function. */
LuaTable::LuaTable(lua_State *state) : lua(state), index(1)
{
}

LuaTable::~LuaTable()
{
}

enum { LUA_STRING = 4 };    /* what lua_type says of a text */

/* The getters go through the table from the start; lua_next puts the next key and its value on the stack. */
simd::Octaword LuaTable_getName(LuaTable *self, const char *key, simd::Octaword fallback)
{
    s32 index = self->index;
    if (lua_gettop(self->lua) >= index) {
        lua_pushnil(self->lua);
        while (lua_next(self->lua, index)) {
            if (lua_type(self->lua, -2) == LUA_STRING && strcmp(lua_tostring(self->lua, -2), key) == 0)
                return Octaword_fromText(lua_tostring(self->lua, -1));
            lua_settop(self->lua, -2);
        }
    }
    return fallback;
}

f32 LuaTable_getNumber(LuaTable *self, const char *key, f32 fallback)
{
    s32 index = self->index;
    if (lua_gettop(self->lua) >= index) {
        lua_pushnil(self->lua);
        while (lua_next(self->lua, index)) {
            if (lua_type(self->lua, -2) == LUA_STRING && strcmp(lua_tostring(self->lua, -2), key) == 0)
                return lua_tonumber(self->lua, -1);
            lua_settop(self->lua, -2);
        }
    }
    return fallback;
}

s32 LuaTable_getInteger(LuaTable *self, const char *key, s32 fallback)
{
    return (s32)LuaTable_getNumber(self, key, (f32)fallback);
}

s32 LuaTable_getFlag(LuaTable *self, const char *key, u8 fallback)
{
    s32 index = self->index;
    s32 value = fallback;
    if (lua_gettop(self->lua) >= index) {
        lua_pushnil(self->lua);
        while (lua_next(self->lua, index)) {
            if (lua_type(self->lua, -2) == LUA_STRING && strcmp(lua_tostring(self->lua, -2), key) == 0)
                return lua_toboolean(self->lua, -1) != 0;
            lua_settop(self->lua, -2);
        }
    }
    return value;
}

void LuaTable_setIndex(LuaTable *self, s32 index)
{
    self->index = index;
}

/* -------------------------------------------------------------------------------------------------------- places on a model */

/* The two copies of the constructor differ: only this one has the constructor of the vector in it. */
void LocatorSet_construct_base(LocatorSet *self, Skeleton *skeleton)
{
    Allocator unused[16];       /* the constructor of the vector makes one */
    LocatorList *list = new LocatorList;
    list->skeleton = skeleton;
    list->first = 0;
    list->last = 0;
    list->limit = 0;
    self->list = list;
}

void LocatorSet_construct(LocatorSet *self, Skeleton *skeleton)
{
    s32 allocator[4];
    LocatorList *list = new LocatorList;
    list->skeleton = skeleton;
    vector_construct_Locator((LocatorVector *)&list->first, allocator[0]);
    self->list = list;
}

static inline void deleteLocators(LocatorList *list)
{
    if (list) {
        LocatorVector *locators = (LocatorVector *)&list->first;
        LocatorVector::iterator first(list->first);
        LocatorVector::iterator last(list->last);
        locators_deleteEach(first, last, DeleteLocator());
        vector_destruct_Locator(locators);
        _ZdlPv(list);
    }
}

void LocatorSet_destruct_base(LocatorSet *self)
{
    deleteLocators(self->list);
}

void LocatorSet_destruct(LocatorSet *self)
{
    deleteLocators(self->list);
}

/* A skeleton gets its locators when its model is loaded: ShapeFiles_applyNumberTo adds one for each shape of kind 3 of the model file. */
s32 LocatorSet_add(LocatorSet *self, const simd::Octaword *name, const simd::Octaword *joint, const Matrix4 *local)
{
    LocatorList *list = self->list;
    ((LocatorVector *)&list->first)->push_back(new Locator(*name, *joint, *local));
    return list->last - list->first - 1;
}

s32 LocatorSet_find(LocatorSet *self, const simd::Octaword *name)
{
    return LocatorList_find(self->list, name);
}

s32 LocatorSet_findText(LocatorSet *self, const char *text)
{
    simd::Octaword name = Octaword_fromText(text);
    return LocatorList_find(self->list, &name);
}

s32 LocatorSet_getMatrix(LocatorSet *self, s32 index, Matrix4 *out)
{
    return LocatorList_getMatrix(self->list, index, out);
}

s32 LocatorSet_getMatrixByName(LocatorSet *self, const simd::Octaword *name, Matrix4 *out)
{
    s32 index = LocatorSet_find(self, name);
    s32 found;
    if (index >= 0)
        found = LocatorSet_getMatrix(self, index, out);
    else
        found = false;
    return found;
}

static inline Locator *getLocator(LocatorSet *self, s32 index)
{
    Locator **locators = self->list->first;
    locators += index;
    return *locators;
}

s32 LocatorSet_setLocal(LocatorSet *self, s32 index, const Matrix4 *local)
{
    Locator *locator = getLocator(self, index);
    locator->local = *local;
    return true;
}

Matrix4 *LocatorSet_getLocal(LocatorSet *self, s32 index)
{
    return &getLocator(self, index)->local;
}

/* An unknown name gives index -1, and so an address in front of the list. */
Matrix4 *LocatorSet_getLocalByName(LocatorSet *self, const simd::Octaword *name)
{
    s32 index = LocatorSet_find(self, name);
    return &getLocator(self, index)->local;
}

/* ---------------------------------------------------------------------------------------------------------- the memory card */

/* Numbers of the functions of the library, as sceMcSync gives them. */
enum {
    COMMAND_OPEN = 2,
    COMMAND_CLOSE = 3,
    COMMAND_READ = 5,
    COMMAND_WRITE = 6
};

/* Modes of sceMcOpen. */
enum {
    OPEN_READ = 0x001,
    OPEN_WRITE_NEW = 0x202  /* for writing; makes the file if it is not there */
};

/* Errors of the library that say something about the card itself. */
enum {
    ERROR_NOT_FORMATTED = -2,
    ERROR_CARD = -10        /* below it: no card, or another one */
};

extern "C" {
extern s32 memoryCard_port; /* 0: controller port 1 */
extern s32 memoryCard_slot; /* 0; the others are for the multitap */
}

static inline void constructCard(MemoryCard *self)
{
    self->name[0xFF] = 0;
    self->done = true;
    self->listener = 0;
    self->operation = CARD_IDLE;
    self->request = CARD_IDLE;
    self->unknown_14 = 0;
    self->lastResult = 0;
    self->lastLookResult = 0;
    self->lookCount = 0;
    self->lastType = -1;
    self->lastFreeSpace = -1;
    self->folder[0] = 0;
    self->folder[0xFF] = 0;
    self->name[0] = 0;
    self->lastFormatted = -1;
}

void MemoryCard_construct_base(MemoryCard *self)
{
    constructCard(self);
}

void MemoryCard_construct(MemoryCard *self)
{
    constructCard(self);
}

void MemoryCard_forgetCard(MemoryCard *self)
{
    self->lastResult = 0;
    self->lastLookResult = 0;
    self->lookCount = 0;
    self->lastType = -1;
    self->lastFreeSpace = -1;
    self->lastFormatted = -1;
}

/* The library wants the name of a folder without a slash at its end. */
static inline void removeLastSlash(char *path)
{
    size_t length = strlen(path);
    if (length != 0 && path[length - 1] == '/')
        path[length - 1] = 0;
}

/*
 * One step: if nothing is going on, begin what was requested, or look at the card. Then ask the library whether it has finished.
 * Reading and writing take three steps, which follow from the function that has ended: open, read or write, close.
 */
void MemoryCard_update(MemoryCard *self)
{
    char path[0x100];

    if (self->operation == CARD_IDLE) {
        self->operation = self->request;
        switch (self->request) {
        case CARD_IDLE: /* nothing to do: look whether the card was changed */
            sceMcGetInfo(memoryCard_port, memoryCard_slot, &self->type, &self->freeSpace, &self->formatted);
            self->operation = CARD_LOOK;
            break;
        case CARD_LOOK:
            break;
        case CARD_FORMAT:
            sceMcFormat(memoryCard_port, memoryCard_slot);
            self->request = CARD_IDLE;
            break;
        case CARD_READ:
        case CARD_WRITE:
            /* The request stays until the file is closed again. */
            snprintf(path, sizeof(path), "%s%s", self->folder, self->name);
            sceMcOpen(memoryCard_port, memoryCard_slot, path, self->operation == CARD_READ ? OPEN_READ : OPEN_WRITE_NEW);
            break;
        case CARD_MAKE_FOLDER:
            snprintf(path, sizeof(path), "%s%s", self->folder, self->name);
            removeLastSlash(path);
            sceMcMkdir(memoryCard_port, memoryCard_slot, path);
            self->request = CARD_IDLE;
            break;
        case CARD_REMOVE:
            snprintf(path, sizeof(path), "%s%s", self->folder, self->name);
#ifndef VERSION_SCPS_15096
            removeLastSlash(path);
#endif
            sceMcDelete(memoryCard_port, memoryCard_slot, path);
            self->request = CARD_IDLE;
            break;
        case CARD_LIST:
            snprintf(path, sizeof(path), "%s%s", self->folder, self->name);
            sceMcGetDir(memoryCard_port, memoryCard_slot, path, self->listMode, self->listMax, self->listEntries);
            self->request = CARD_IDLE;
            break;
        }
    }

    if (self->operation == CARD_IDLE)
        return;
    /* 1: the function has ended. The mode 1 does not wait for it. */
    if (sceMcSync(1, &self->command, self->operation == CARD_LOOK ? &self->lookResult : &self->result) != 1)
        return;

    if (self->operation != CARD_LOOK) {
        /* After such an error the next look tells the listener that the card has changed. */
        if (self->result == ERROR_NOT_FORMATTED)
            self->lastFormatted = 0;
        else if (self->result < ERROR_CARD)
            self->lastType = 0;
        if (self->listener && self->result < 0)
            self->listener->onError(self, self->operation, self->result);

        switch (self->operation) {
        case CARD_READ:
        case CARD_WRITE:
            switch (self->command) {
            case COMMAND_OPEN:
                if (self->result >= 0) {
                    self->file = self->result;
                    if (self->operation == CARD_READ)
                        sceMcRead(self->file, self->buffer, self->length);
                    else
                        sceMcWrite(self->file, self->buffer, self->length);
                } else {
                    self->operation = CARD_IDLE;
                    self->done = true;
                    self->request = CARD_IDLE;
                }
                break;
            case COMMAND_READ:
            case COMMAND_WRITE:
                if (self->result >= 0) {
                    sceMcClose(self->file);
                    self->request = CARD_IDLE;
                } else {
                    self->operation = CARD_IDLE;
                    self->done = true;
                    self->request = CARD_IDLE;
                }
                break;
            case COMMAND_CLOSE:
                self->operation = CARD_IDLE;
                self->done = true;
                break;
            }
            break;
        default:
            self->operation = CARD_IDLE;
            self->done = true;
            break;
        }
        if (self->done)
            self->lastResult = self->result;
    } else {
        bool changed = self->lastType != self->type;
        self->lastType = self->type;
        self->lastFreeSpace = self->freeSpace;
        self->lastFormatted = self->formatted;
        self->lastLookResult = self->lookResult;
        if (self->listener && (self->lookResult < 0 || changed))
            self->listener->onCardChanged(self, self->lookResult);
        self->operation = CARD_IDLE;
        self->lookCount++;
    }
}

void MemoryCard_setFolder(MemoryCard *self, const char *path)
{
    s32 length = snprintf(self->folder, sizeof(self->folder), "%s", path);
    /* matching device: `end` is self moved by the length, once with 64 bits and once with 32. */
    u64 at = length;
    MemoryCard *end = (MemoryCard *)(at + (u32)self);
    if (end->folder[-1] != '/' && length < 0xFF) {
        end->folder[0] = '/';
        ((MemoryCard *)(length + (u32)self))->folder[1] = 0;
    }
}

s32 MemoryCard_format(MemoryCard *self)
{
    if (self->request != CARD_IDLE)
        return false;
    self->done = false;
    self->request = CARD_FORMAT;
    return true;
}

s32 MemoryCard_read(MemoryCard *self, const char *name, void *buffer, s32 length)
{
    if (self->request != CARD_IDLE)
        return false;
    snprintf(self->name, sizeof(self->name), "%s", name);
    self->buffer = buffer;
    self->length = length;
    self->request = CARD_READ;
    self->done = false;
    return true;
}

s32 MemoryCard_write(MemoryCard *self, const char *name, void *buffer, s32 length)
{
    if (self->request != CARD_IDLE)
        return false;
    snprintf(self->name, sizeof(self->name), "%s", name);
    self->buffer = buffer;
    self->length = length;
    self->request = CARD_WRITE;
    self->done = false;
    return true;
}

s32 MemoryCard_makeFolder(MemoryCard *self, const char *name)
{
    if (self->request != CARD_IDLE)
        return false;
    snprintf(self->name, sizeof(self->name), "%s", name);
    self->done = false;
    self->request = CARD_MAKE_FOLDER;
    return true;
}

s32 MemoryCard_remove(MemoryCard *self, const char *name)
{
    if (self->request != CARD_IDLE)
        return false;
    snprintf(self->name, sizeof(self->name), "%s", name);
    self->done = false;
    self->request = CARD_REMOVE;
    return true;
}

s32 MemoryCard_list(MemoryCard *self, const char *pattern, s32 mode, s32 max, void *entries)
{
    if (self->request != CARD_IDLE)
        return false;
    snprintf(self->name, sizeof(self->name), "%s", pattern);
    self->listMode = mode;
    self->listMax = max;
    self->listEntries = entries;
    self->done = false;
    self->request = CARD_LIST;
    return true;
}

void memoryCard_initialize()
{
    sceMcInit();
}

void memoryCard_finish()
{
    sceMcEnd();
}

/* ------------------------------------------------------- inline functions of the classes and of the library, as separate copies */

DeleteFunction scriptFunctions_deleteEach(ScriptFunctionVector::iterator first, ScriptFunctionVector::iterator last,
                                          DeleteFunction action)
{
    for (; first != last; ++first)
        action(*first);
    return action;
}

void vector_insert_ScriptFunction(ScriptFunctionVector *self, ScriptFunctionVector::iterator position,
                                  ScriptFunction *const &function)
{
    insertAux(self, position, function);
}

void vector_destruct_ScriptFunction(ScriptFunctionVector *self)
{
    self->_M_deallocate(self->_M_start, self->_M_end_of_storage - self->_M_start);
}

DeleteLocator locators_deleteEach(LocatorVector::iterator first, LocatorVector::iterator last, DeleteLocator action)
{
    for (; first != last; ++first)
        action(*first);
    return action;
}

void vector_insert_Locator(LocatorVector *self, LocatorVector::iterator position, Locator *const &locator)
{
    insertAux(self, position, locator);
}

inline Locator::Locator(const simd::Octaword &nameOfLocator, const simd::Octaword &nameOfJoint, const Matrix4 &matrix)
    : name(nameOfLocator), joint(nameOfJoint), jointIndex(JOINT_NOT_SEARCHED), local(matrix)
{
    simd::Octaword empty;
    empty.lo = 0;
    empty.hi = 0;
    if (isSameName(nameOfJoint, empty))
        jointIndex = JOINT_NONE;
}

static inline Locator *&locatorAt(LocatorList *self, u32 i)
{
    return *(self->first + i);
}

s32 LocatorList_find(LocatorList *self, const simd::Octaword *name)
{
    u32 i = 0;
    goto test;              /* matching device: with `for` the compiler tests at the end and reads the list only once */
next:
    if (isSameName(locatorAt(self, i)->name, *name))
        return i;
    i++;
test:
    if (i < u32(self->last - self->first))
        goto next;
    return -1;
}

static inline Matrix4 multiply(const Matrix4 &a, const Matrix4 &b)
{
    Matrix4 product;
    Matrix_construct(&product);
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* The number of the joint is searched at the first call. */
u8 LocatorList_getMatrix(LocatorList *self, s32 index, Matrix4 *out)
{
    Locator **locators = self->first;
    locators += index;
    Locator *locator = *locators;
    if (locator->jointIndex == JOINT_NOT_SEARCHED) {
        s32 joint = Animator_findNode(self->skeleton, &locator->joint);
        if (joint >= 0)
            locator->jointIndex = joint;
        else
            locator->jointIndex = JOINT_NOT_FOUND;
    }
    if (locator->jointIndex < 0) {
        *out = multiply(self->skeleton->world, locator->local);
        return locator->jointIndex == JOINT_NONE;
    }
    Matrix4 *joints = Animator_getModelMtxArray(self->skeleton);
    *out = multiply(multiply(self->skeleton->world, joints[locator->jointIndex]), locator->local);
    return true;
}

void vector_construct_Locator(LocatorVector *self, const s32 &)
{
    self->_M_start = 0;
    self->_M_finish = 0;
    self->_M_end_of_storage = 0;
}

void vector_destruct_Locator(LocatorVector *self)
{
    Locator **start = self->_M_start;
    if (self->_M_end_of_storage - start != 0)
        free(start);
}
