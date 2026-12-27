// ImplSpuCache::ImplSpuCache() (name from the game's own debug text at 0x007150E8) and the constructor of the class
// that owns it, SpuCache::SpuCache(). The name of the latter is inferred: SpuCache is the class of
// SpuCache::readGenieToIopCache, and its only member is this pointer. Member names are guesses from the functions
// SpuCache_updateLoad and SpuCache_updateExchange, which work with them.
//
// The cache holds sound data in IOP memory that takes turns with a part of the SPU's own memory. The two are exchanged
// line by line through two small buffers, one in main memory and one in IOP memory.
#include "common.h"

extern "C" {
extern const char D_007150E8[]; /* "ImplSpuCache::ImplSpuCache()" */
extern const char D_00715108[]; /* "ee_linebuff" */
void *MemoryManager_allocate(u32 size, const char *name, const char *function) throw();
void *sceSifAllocSysMemory(int type, unsigned size, void *address) throw();
}

struct ImplSpuCache {
    s32 size;
    s32 unknown04;
    s32 lineSize;
    void *eeLine, *iopLine;
    void *iopData;
    s32 unknown18;

    s32 exchangeState; /* 100 while no exchange runs */
    s32 exchangeRequests;
    s32 exchanged; /* bytes */
    s32 exchangeTransfer;
    s32 idleFrames;
    s32 exchangeCount;
    bool active;

    s32 loadState; /* 200 while nothing is loaded */
    bool loadRequested, loadDone;
    s32 loadSource, loadSize;
    s32 loadStep;
    s32 loadRemaining;
    s32 loadPosition;
    s32 loadBuffer;
    s32 loadTarget;
    s32 loadTransfer;
    s32 loadChunk;

    ImplSpuCache() throw();
    ~ImplSpuCache() throw(); /* ImplSpuCache_destruct */
};

class SpuCache {
public:
    SpuCache();
    ~SpuCache();

    ImplSpuCache *impl;
};

ImplSpuCache::ImplSpuCache() throw()
{
    exchangeState = 100;
    loadState = 200;
    size = 0x2D000;
    iopData = 0;
    lineSize = 0x7800;
    unknown18 = 0;
    exchangeRequests = 0;
    idleFrames = 0;
    exchangeCount = 0;
    active = false;
    loadRequested = false;
    loadDone = false;
    loadSource = 0;
    loadSize = 0;
    loadStep = 0;
    loadRemaining = 0;
    loadPosition = 0;
    loadBuffer = 0;
    loadTarget = 0;
    loadTransfer = 0;
    loadChunk = 0;
    iopData = sceSifAllocSysMemory(0, size, 0);
    eeLine = MemoryManager_allocate(lineSize, D_00715108, D_007150E8);
    iopLine = sceSifAllocSysMemory(0, lineSize, 0);
}

SpuCache::SpuCache() : impl(new ImplSpuCache) {}

SpuCache::~SpuCache() { delete impl; }
