#ifndef GAME_SCREEN_MEMORY_CARD_H
#define GAME_SCREEN_MEMORY_CARD_H

#include "game/types.h"

/*
 * Three helpers that have nothing to do with each other:
 *
 *   ScriptFunction, LuaTable     functions of the game that the Lua scripts can call, and how they read their arguments
 *   LocatorSet                   named places on a model: where an effect starts, where something is held
 *   MemoryCard                   one request at a time to the memory card
 */

struct lua_State;
struct Skeleton;        /* the joints of a model: the class behind Animator_findNode and Animator_getModelMtxArray */

/* ------------------------------------------------------------------------------------------------ functions for scripts */

/*
 * A function that scripts can call by its name. A class below it says what call does; one object of it is made at the start and
 * handed to ScriptFunction_register.
 */
struct ScriptFunction {
    simd::Octaword name;    /* 0x10: the name in the scripts */

    ScriptFunction(const char *name);
    ScriptFunction(const simd::Octaword &name);
    /* Reads the arguments from the Lua stack and returns how many results it has put there. */
    virtual s32 call(lua_State *lua) = 0;
    virtual ~ScriptFunction();
};

/* sizeof is 0x30. */

/* A table that a script has passed to a function: LuaTable(lua) takes the first argument. The getters search the whole table for
 * the key and leave key and value on the stack when they find it. */
struct LuaTable {
    lua_State *lua;         /* 0x00 */
    s32 index;              /* 0x04: place of the table on the Lua stack */

    LuaTable(lua_State *lua);
    ~LuaTable();
};

/* ------------------------------------------------------------------------------------------------------ places on a model */

struct Matrix4 {
    u128 rows[4];
};

/* What Locator::jointIndex says before and in place of the number of a joint. */
enum {
    JOINT_NOT_SEARCHED = -1,
    JOINT_NONE = -2,        /* the locator has no joint: its matrix is relative to the model */
    JOINT_NOT_FOUND = -3    /* the model has no joint of that name */
};

/* A named place on a model, fixed to one of its joints. */
struct Locator {
    simd::Octaword name;    /* 0x00 */
    simd::Octaword joint;   /* 0x20: name of the joint, empty for none */
    s32 jointIndex;         /* 0x40 */
    Matrix4 local;          /* 0x50: relative to the joint */

    Locator(const simd::Octaword &name, const simd::Octaword &joint, const Matrix4 &local);
};

/* sizeof is 0x90. */

struct LocatorList {
    Skeleton *skeleton;     /* 0x00 */
    Locator **first;        /* 0x04: a vector of the C++ library */
    Locator **last;
    Locator **limit;
};

/* All locators of a model. Model_getMarks gives the one of a model and makes it when it is asked for the first time. */
struct LocatorSet {
    LocatorList *list;      /* 0x00 */
};

/* -------------------------------------------------------------------------------------------------------- the memory card */

struct MemoryCard;

/* Is told what happens to the card. */
struct MemoryCardListener {
    /* A look has found something new. result is the answer of sceMcGetInfo: -1 for another card, -2 for another one that is not
     * formatted, below -10 for no card. It can be 0 when only the type differs from that of the last look. */
    virtual void onCardChanged(MemoryCard *card, s32 result);
    /* A request has failed: the operation (MemoryCardOperation) and the error of the library, below 0. */
    virtual void onError(MemoryCard *card, s32 operation, s32 result);
};

enum MemoryCardOperation {
    CARD_IDLE,
    CARD_LOOK,              /* is a card there, and which? Done over and over while nothing is requested */
    CARD_FORMAT,
    CARD_READ,
    CARD_WRITE,
    CARD_MAKE_FOLDER,
    CARD_REMOVE,
    CARD_LIST
};

/*
 * The memory card in slot 1 of port 1. A request (MemoryCard_read and so on) only notes what to do; MemoryCard_update, called every
 * frame, starts it and waits for the library. When it has ended, `done` is true and `lastResult` holds the answer of the library:
 * a number of bytes or files, or an error below 0. A request is refused while another one waits.
 */
struct MemoryCard {
    s32 unknown_00;
    MemoryCardListener *listener;   /* 0x04 */
    s32 operation;          /* 0x08: what the library is doing (MemoryCardOperation) */
    s32 request;            /* 0x0C: what it shall do next */
    b8 done;                /* 0x10: the last request has ended */
    s32 unknown_14;
    s32 command;            /* 0x18: number of the function that has ended, from sceMcSync */
    s32 result;             /* 0x1C: what that function has answered, below 0 an error */
    s32 lastResult;         /* 0x20: result of the last request as a whole */
    s32 lookResult;         /* 0x24: the answer of the look that goes on */
    s32 lastLookResult;     /* 0x28: of the last one that has ended */
    s32 lookCount;          /* 0x2C: how often it has looked */
    s32 type, lastType;     /* 0x30: 2 for a card of the PlayStation 2, 0 for none */
    s32 freeSpace, lastFreeSpace;   /* 0x38: in clusters of 1024 bytes */
    s32 formatted, lastFormatted;   /* 0x40 */
    s32 file;               /* 0x48: number of the open file */
    void *buffer;           /* 0x4C */
    s32 length;             /* 0x50: bytes to read or write */
    s32 unknown_54;
    s32 listMode;           /* 0x58: for sceMcGetDir: 0 from the start, 1 goes on */
    s32 listMax;            /* 0x5C */
    void *listEntries;      /* 0x60: sceMcTblGetDir[listMax] */
    char folder[0x100];     /* 0x64: put in front of each name, ends with a slash */
    char name[0x100];       /* 0x164 */
};

extern "C" {

/* ---- functions for scripts */

/* Makes and removes the table of all script functions, at the start and at the end of the program. */
void scriptFunctions_initialize();
void scriptFunctions_finish();
/* Adds a function to the table, unless there is one with its name. The table deletes it at the end. */
void ScriptFunction_register(ScriptFunction *function);
/* Makes all of them known to a Lua state. */
void scriptFunctions_addTo(lua_State *lua);
/* What Lua really calls for each of them. */
s32 script_bind(lua_State *lua);

/* The value for a key, or the fallback if the table does not have it. */
simd::Octaword LuaTable_getName(LuaTable *self, const char *key, simd::Octaword fallback);
f32 LuaTable_getNumber(LuaTable *self, const char *key, f32 fallback);
s32 LuaTable_getInteger(LuaTable *self, const char *key, s32 fallback);
s32 LuaTable_getFlag(LuaTable *self, const char *key, u8 fallback);
void LuaTable_setIndex(LuaTable *self, s32 index);

/* ---- places on a model */

void LocatorSet_construct_base(LocatorSet *self, Skeleton *skeleton);
void LocatorSet_construct(LocatorSet *self, Skeleton *skeleton);
void LocatorSet_destruct_base(LocatorSet *self);
void LocatorSet_destruct(LocatorSet *self);
/* Returns the index of the new locator. */
s32 LocatorSet_add(LocatorSet *self, const simd::Octaword *name, const simd::Octaword *joint, const Matrix4 *local);
/* The index of a locator, -1 if there is none. */
s32 LocatorSet_find(LocatorSet *self, const simd::Octaword *name);
s32 LocatorSet_findText(LocatorSet *self, const char *name);
/* The matrix of a locator in the world, for the present pose. False if its joint is missing: then it is placed from the model. */
s32 LocatorSet_getMatrix(LocatorSet *self, s32 index, Matrix4 *out);
/* The same for a name; false as well, and out unchanged, if there is no such locator. */
s32 LocatorSet_getMatrixByName(LocatorSet *self, const simd::Octaword *name, Matrix4 *out);
/* The matrix relative to the joint. The last one does not look whether the name was found. */
s32 LocatorSet_setLocal(LocatorSet *self, s32 index, const Matrix4 *local);
Matrix4 *LocatorSet_getLocal(LocatorSet *self, s32 index);
Matrix4 *LocatorSet_getLocalByName(LocatorSet *self, const simd::Octaword *name);

/* ---- the memory card */

/* Start and end the library of the card. */
void memoryCard_initialize();
void memoryCard_finish();
void MemoryCard_construct_base(MemoryCard *self);
void MemoryCard_construct(MemoryCard *self);
/* Forgets what is known of the card, so that the next look counts as another card. */
void MemoryCard_forgetCard(MemoryCard *self);
/* Every frame: starts what was requested and looks whether it has ended. */
void MemoryCard_update(MemoryCard *self);
/* The folder for all names from now on. */
void MemoryCard_setFolder(MemoryCard *self, const char *path);
/* Requests; they return false if one is waiting already. */
s32 MemoryCard_format(MemoryCard *self);
s32 MemoryCard_read(MemoryCard *self, const char *name, void *buffer, s32 length);
s32 MemoryCard_write(MemoryCard *self, const char *name, void *buffer, s32 length);
s32 MemoryCard_makeFolder(MemoryCard *self, const char *name);
s32 MemoryCard_remove(MemoryCard *self, const char *name);
/* The entries that match a name with wildcards; mode 0 begins, 1 goes on with the last list. */
s32 MemoryCard_list(MemoryCard *self, const char *pattern, s32 mode, s32 max, void *entries);

}

#endif
