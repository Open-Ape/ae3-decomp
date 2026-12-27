/*
 * The frame of the graphics library: its start, the render contexts and the camera. See i3d_manager.h.
 */

#include "game/types.h"
#include "game/models/i3d_manager.h"

struct TextureManager;

/* What the 128-bit instructions of the compiler take. */
typedef int Words __attribute__((vector_size(16)));
typedef long long Halves __attribute__((vector_size(16)));

/* A function that is called at the end of each frame. */
struct I3dJob {
    s32 (*function)(void *);
    void *argument;

    I3dJob(s32 (*f)(void *), void *a) : function(f), argument(a) {}
    I3dJob(const I3dJob &other) : function(other.function), argument(other.argument) {}
    ~I3dJob() {}
};

/* The parts of std::vector that this file uses. */
struct JobIterator {
    I3dJob *current;

    explicit JobIterator(I3dJob *const &p) : current(p) {}
    I3dJob *const &base() const { return current; }
    I3dJob &operator*() const { return *current; }
    I3dJob *operator->() const { return current; }
    JobIterator &operator++() { ++current; return *this; }
    JobIterator operator+(s32 n) const { return JobIterator(current + n); }
};
inline bool operator!=(const JobIterator &a, const JobIterator &b) { return a.base() != b.base(); }

struct JobAllocator {
    JobAllocator() {}
    ~JobAllocator() {}
};

struct I3dJobList;
extern "C" void I3dJobList_insert(I3dJobList *, I3dJob *place, const I3dJob &job);
extern "C" void free(void *) throw();

inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

template <class T> static inline T *copyJobs(T *first, T *last, T *to)
{
    for (s32 n = last - first; n > 0; --n) {
        *to = *first;
        ++first;
        ++to;
    }
    return to;
}

static inline JobIterator copyJobRange(JobIterator first, JobIterator last, JobIterator to)
{
    return JobIterator(copyJobs(first.base(), last.base(), to.base()));
}

static inline void destroyJob(I3dJob *job) { job->~I3dJob(); }

template <class T> static inline void destroyJobs(T *first, T *last)
{
    for (; first != last; ++first)
        destroyJob(first);
}

static inline void freeJobs(I3dJob *memory, u32 count)
{
    if (count != 0)
        free(memory);
}

struct I3dJobList {
    I3dJob *start, *finish, *endOfStorage;

    I3dJobList(const JobAllocator & = JobAllocator()) : start(0), finish(0), endOfStorage(0) {}
    ~I3dJobList()
    {
        destroyJobs(start, finish);
        freeJobs(start, endOfStorage - start);
    }
    JobIterator begin() { return JobIterator(start); }
    JobIterator end() { return JobIterator(finish); }
    void push_back(const I3dJob &job)
    {
        if (finish != endOfStorage) {
            new (finish) I3dJob(job);
            ++finish;
        } else {
            I3dJobList_insert(this, finish, job);
        }
    }
    void erase(JobIterator place)
    {
        if (place + 1 != end())
            copyJobRange(place + 1, end(), place);
        --finish;
    }
};

extern "C" {
extern void *i3dTrash;
extern I3dJobList *i3dJobs;
extern s32 renderContexts_count;
extern RenderContext **renderContexts;
extern u8 *renderContexts_isUsed;
extern const char D_006EB500[];
void i3d_checkLibrary();
void CameraLens_construct(CameraLens *);
extern s32 game_tvSystem;          /* 1: the pictures take up more of the graphics memory; the Japanese version does not have that */
extern s32 pictureHeight;          /* height of the picture in pixels */
extern s32 isWideScreen;          /* 1: the player has set a wide screen */

void exit(s32);
void FlushCache(s32);
void sceVu0UnitMatrix(void *);
void *operator_new(u32 size);                          /* operator new of the game */
void *operator_newArray(u32 size);                          /* operator new[] */
void operator_deleteArray(void *);                             /* operator delete[] */
void _ZdlPv(void *);                                    /* operator delete */
TextureManager *getTexDb();
void TexDb_bindModel(TextureManager *, I3dModelData *);   /* puts the textures into the materials of a model */
void screen_waitForDrawing();
f32 fastTan(f32);                                 /* tangent */
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);                 /* a vector of four numbers */
Matrix *Matrix_makeView(Matrix *, u128 position, u128 target, u128 up);

/* The graphics library. */
s32 I3dModelData_offsetsToPointers(I3dModelData *);                      /* prepares the file of a model; not 0 if it is none */
u32 I3dModelData_getNodeCount(I3dModelData *);
void I3dModelData_getSphere(I3dModelData *, void *center, void *radius);
s32 i3d_drawModel(RenderContext *, I3dModelData *, s32, Matrix *, s32);
s32 I3dRender_initialize(I3dRender *, void *memory, s32 size, s32 frames);
s32 I3dRender_setTexturePages(I3dRender *, s32 page, s32 pages);
void I3dRender_setGuardBandBlend(I3dRender *, f32);
void I3dRender_terminate(I3dRender *);
void I3dRender_sendFrame(I3dRender *);
void I3dRender_beginFrame(I3dRender *);
s32 I3dRender_endFrame(I3dRender *);
RenderContext *I3dRender_createContext(I3dRender *, f32);         /* a new context */
u64 *RenderContext_beginLastPacket(RenderContext *);                    /* where its next command goes */
u64 *dmaPacket_addTag(u64 *packet, s32, s32, s64, u32, s64);
s32 RenderContext_endLastPacket(RenderContext *, u64 *packet);        /* the packet ends here */
CameraView *I3dCamera_prepare(I3dRender *, CameraLens *, Matrix *);
s32 i3d_getStructSize(u32 index);                           /* size of a struct as the library knows it */
s32 i3d_print(const char *message);
s32 i3d_initialize();

/* ---- A model at one level of detail ---- */

void I3dModel_construct_base(I3dModel *self)
{
    self->nearDistance = 0.0f;
    self->farDistance = 10000.0f;
    self->unknown_00 = true;
    sceVu0UnitMatrix(&self->unknown_40);
    self->data = 0;
}

void I3dModel_construct(I3dModel *self)
{
    self->nearDistance = 0.0f;
    self->farDistance = 10000.0f;
    self->unknown_00 = true;
    sceVu0UnitMatrix(&self->unknown_40);
    self->data = 0;
}

void I3dModel_destruct_base(I3dModel *)
{
}

void I3dModel_destruct(I3dModel *)
{
}

s32 I3dModel_setData(I3dModel *self, I3dModelData *data, const simd::Octaword *name)
{
    self->data = data;
    self->name = *name;
    if (data == 0 || I3dModelData_offsetsToPointers(data) != 0)
        exit(1);
    TexDb_bindModel(getTexDb(), self->data);
    self->unknown_00 = true;
    return 1;
}

s32 I3dModel_draw(I3dModel *self, RenderContext *context)
{
    i3d_drawModel(context, self->data, 0, &self->unknown_40, 0);
    return 1;
}

s32 I3dModel_getNodeCount(I3dModel *self) throw()
{
    return I3dModelData_getNodeCount(self->data);
}

const char *I3dModel_getNodeName(I3dModel *self, s32 index) throw()
{
    return I3dModelData_getNodeName(self->data, index);
}

/* A lane of a vector. */
struct VectorLane {
    Words *vector;
    s32 index;
};

u128 I3dModel_getSphere(I3dModel *self)
{
    VectorLane last;
    Words sphere;
    s32 radius;
    Words *place = &sphere;
    I3dModelData_getSphere(self->data, place, &radius);

    /* matching device: the last lane is replaced by the radius with the shift instructions of the vector class. */
    register s32 bits asm("t7") = radius;
    register Halves part asm("t5");
    Halves mask;
    asm volatile("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    asm volatile("pand %0,%1,%2" : "=r"(part) : "r"(bits), "r"(mask));
    Words center = sphere;
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(part), "+r"(mask) : "r"(4));
    asm("" : "+r"(place) : "r"(part));
    last.vector = place;
    mask = __builtin_mips5900_pnor(mask, (Halves)(s128)0);
    last.index = 3;
    asm("" : "+m"(last));
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Halves)center, mask), part);
}
}

/* ---- Start and frame ---- */

/* The memory for the drawing commands is for two frames: one is written while the other is drawn. */
enum { TRASH_SIZE = 0x2E0000 };

void I3dManager::initialize()
{
    i3d_checkLibrary();
    i3dRender = (I3dRender *)MemoryManager_allocate(0x70F0, "I3dRender", "static void I3dManager::initialize()");
    i3dTrash = MemoryManager_allocate(TRASH_SIZE, "I3D Trash (0)", "static void I3dManager::initialize()");
    I3dRender_initialize(i3dRender, i3dTrash, TRASH_SIZE, 2);
#ifdef VERSION_SCPS_15096
    I3dRender_setTexturePages(i3dRender, 0x150, 0xB0);
#else
    if (game_tvSystem == 1)
        I3dRender_setTexturePages(i3dRender, 0x180, 0x80);
    else
        I3dRender_setTexturePages(i3dRender, 0x150, 0xB0);
#endif
    I3dRender_setGuardBandBlend(i3dRender, 0.1f);
}

extern "C" {
void i3dManager_terminate()
{
    I3dRender_terminate(i3dRender);
    MemoryManager_free(i3dTrash);
    MemoryManager_free(i3dRender);
    delete i3dJobs;
    i3dJobs = 0;
}

void i3dManager_show()
{
    screen_waitForDrawing();
    FlushCache(0);
    I3dRender_sendFrame(i3dRender);
}

s32 i3dManager_getTrashSize()
{
    return TRASH_SIZE / 2;
}

/* The same numbers as in initialize. */
s32 i3dManager_getTexturePageCount()
{
#ifdef VERSION_SCPS_15096
    return 0xB0;
#else
    return game_tvSystem == 1 ? 0x80 : 0xB0;
#endif
}

s32 i3dManager_getTexturePage()
{
#ifdef VERSION_SCPS_15096
    return 0x150;
#else
    return game_tvSystem == 1 ? 0x180 : 0x150;
#endif
}

void i3dManager_beginFrame()
{
    I3dRender_beginFrame(i3dRender);
}

void i3dManager_endFrame()
{
    I3dRender_endFrame(i3dRender);
    I3dJobList *list = i3dJobs;
    if (list == 0)
        return;
    JobIterator job = list->begin();
    while (job != i3dJobs->end()) {
        if (job->function(job->argument) == 1)
            i3dJobs->erase(job);
        else
            ++job;
    }
}

static inline I3dJob makeJob(s32 (*function)(void *), void *argument)
{
    I3dJob job(function, argument);
    return job;
}

void i3dManager_addJob(s32 (*function)(void *), void *argument)
{
    s32 unused[4];      /* matching device: 16 bytes of the stack that nothing uses */
    if (i3dJobs == 0)
        i3dJobs = new I3dJobList;
    i3dJobs->push_back(makeJob(function, argument));
}

/* ---- Render contexts ---- */

void renderContexts_create(s32 count)
{
    renderContexts_count = count;
    renderContexts = (RenderContext **)operator_newArray(count * sizeof(RenderContext *));
    renderContexts_isUsed = (u8 *)operator_newArray(renderContexts_count);
    renderContexts_clear();
}

void renderContexts_delete()
{
    if (renderContexts != 0)
        operator_deleteArray(renderContexts);
    if (renderContexts_isUsed != 0)
        operator_deleteArray(renderContexts_isUsed);
    renderContexts = 0;
    renderContexts_isUsed = 0;
}

void renderContexts_clear()
{
    s32 i;
    s32 count = renderContexts_count;

    for (i = 0; i < count; i++) {
        renderContexts[i] = 0;
        renderContexts_isUsed[i] = 0;
    }
}

void renderContexts_use(s32 index)
{
    renderContexts_isUsed[index] = 1;
}

/* The last context begins with two empty commands for the graphics chip. */
void renderContexts_open()
{
    RenderContext *last = 0;
    s32 i;
    u64 *packet;

    for (i = 0; i < renderContexts_count; i++) {
        if (renderContexts_isUsed[i] != 0) {
            RenderContext *made = I3dRender_createContext(i3dRender, 0.0f);
            renderContexts[i] = made;
            last = made;
        }
    }
    packet = RenderContext_beginLastPacket(last);
    packet = dmaPacket_addTag(packet, 0, 0x10, 0, 0x11000000, (s32)0x87002000);
    packet = dmaPacket_addTag(packet, 0, 0x10, 0, 0, 0);
    RenderContext_endLastPacket(last, packet);
}

/* ---- The camera ---- */

void CameraLens_update(CameraLens *self)
{
    f32 side = fastTan(self->angle * 0.5f * 0.01745329f);
    f32 height = side * self->heightRatio;
    f32 width = side;
    f32 nearest;

    if (self->isWide && isWideScreen == 1)
        width = height * 1.7777777f;        /* 16 : 9 */
    nearest = self->nearest;
    self->bottom = -nearest * height;
    self->top = nearest * height;
    self->left = -nearest * width;
    self->right = nearest * width;
}

static inline void setUp(SceneCamera *self)
{
    CameraLens *lens = (CameraLens *)operator_new(sizeof(CameraLens));
    s32 height;

    CameraLens_construct(lens);
    self->lens = lens;
    SceneCamera_setLens(self, 60.0f, 0.1f, 6000.0f);
    lens->firstX = 0.0f;
    lens->firstY = 0.0f;
    lens->depthNearest = 16770000.0f;
    lens->depthFarthest = 1.0f;
    lens->lastX = 511.0f;
    height = pictureHeight;
    lens->lastY = height - 1;
    lens->offsetX = 1792.0f;                /* 2048 - 512 / 2 */
    lens->offsetY = 0x800 - height / 2;
}

void SceneCamera_construct_base(SceneCamera *self)
{
    setUp(self);
}

void SceneCamera_construct(SceneCamera *self)
{
    setUp(self);
}

void SceneCamera_destruct_base(SceneCamera *self)
{
    _ZdlPv(self->lens);
}

void SceneCamera_destruct(SceneCamera *self)
{
    _ZdlPv(self->lens);
}

void SceneCamera_setPlaceOnScreen(SceneCamera *self, s32 x, s32 y)
{
    CameraLens *lens = self->lens;
    lens->offsetX = (f32)(x + 0x700);
    s32 top = 0x800 - pictureHeight / 2;
    lens->offsetY = (f32)(top + y);
}

void SceneCamera_centerOnScreen(SceneCamera *self)
{
    CameraLens *lens = self->lens;
    lens->offsetX = 1792.0f;
    lens->offsetY = (f32)(0x800 - pictureHeight / 2);
}

void SceneCamera_setSize(SceneCamera *self, s32 width, s32 height)
{
    CameraLens *lens = self->lens;
    lens->firstX = 0;
    lens->lastX = width - 1;
    lens->firstY = 0;
    lens->lastY = height - 1;
    lens->offsetX = 0x800 - width / 2;
    lens->offsetY = 0x800 - height / 2;
}

void SceneCamera_updateLens(SceneCamera *self)
{
    CameraLens_update(self->lens);
}

void SceneCamera_setLens(SceneCamera *self, f32 angle, f32 nearest, f32 farthest)
{
    CameraLens *lens = self->lens;
    lens->angle = angle;
    lens->nearest = nearest;
    lens->farthest = farthest;
    CameraLens_update(lens);
}

void SceneCamera_setHeightRatio(SceneCamera *self, f32 ratio)
{
    CameraLens *lens = self->lens;
    lens->heightRatio = ratio;
    CameraLens_update(lens);
}

f32 SceneCamera_getHeightRatio(SceneCamera *self)
{
    return self->lens->heightRatio;
}

void SceneCamera_setAngle(SceneCamera *self, f32 angle)
{
    CameraLens *lens = self->lens;
    lens->angle = angle;
    CameraLens_update(lens);
}

f32 SceneCamera_getAngle(SceneCamera *self)
{
    return self->lens->angle;
}

Matrix *SceneCamera_getMatrix(SceneCamera *self)
{
    return &self->lens->used;
}

simd::Vector *SceneCamera_getPosition(SceneCamera *self)
{
    return &self->lens->position;
}

simd::Vector *SceneCamera_getTarget(SceneCamera *self)
{
    return &self->lens->target;
}
}

static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, xy);
}

/* A turn around the z axis. */
static inline Matrix makeRoll(f32 angle)
{
    Matrix roll;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVector(c, s, 0.0f, 0.0f), y = simd_Vector_make(-s, c, 0.0f, 0.0f), z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    roll.row[0].quad = x;
    roll.row[1].quad = y;
    roll.row[2].quad = z;
    roll.row[3].quad = w;
    return Matrix(roll);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    Matrix_multiply(&result, &a, &b);
    return result;
}

extern "C" {
void SceneCamera_lookAt(SceneCamera *self, u128 position, u128 target, u128 up, f32 roll)
{
    Matrix_makeView(&self->lens->wanted, position, target, up);
    self->lens->wanted = makeRoll(roll) * self->lens->wanted;
    self->lens->position.quad = position;
    self->lens->target.quad = target;
    self->lens->up.quad = up;
}

void SceneCamera_update(SceneCamera *self)
{
    CameraLens *lens = self->lens;
    lens->used.row[0].quad = lens->wanted.row[0].quad;
    lens->used.row[1].quad = lens->wanted.row[1].quad;
    lens->used.row[2].quad = lens->wanted.row[2].quad;
    lens->used.row[3].quad = lens->wanted.row[3].quad;
    self->view = I3dCamera_prepare(i3dRender, lens, &lens->used);
}

f32 SceneCamera_getZoom(SceneCamera *self)
{
    return 60.0f / self->lens->angle;
}
}

/* The register of the vector unit that always holds (0, 0, 0, 1). */
register simd::Floats vf0 asm("vf0");

/* Four rows as the vector unit takes them. */
struct FloatMatrix {
    simd::Floats row[4];
};

static inline f32 getX(u128 vector)
{
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"(vector));
    return value;
}

static inline f32 getZ(simd::Floats vector)
{
    return getX((u128)__builtin_mips5900_pcpyud((Halves)vector, (Halves)(s128)0));
}

extern "C" {
/* SceneCamera_isVisible stands in i3d_manager/SceneCamera_isVisible.cpp */

simd::Floats SceneCamera_toScreen(SceneCamera *self, simd::Floats point)
{
    simd::Floats unused;
    const CameraView *view = self->view;
    FloatMatrix m;
    simd::Floats sum, result;
    m.row[0] = view->toScreen.row[0];
    sum = __builtin_mips5900_vmulbc(15, m.row[0], point, 1, sum);
    m.row[1] = view->toScreen.row[1];
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[1], point, 2, sum);
    m.row[2] = view->toScreen.row[2];
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[2], point, 4, sum);
    m.row[3] = view->toScreen.row[3];
    result = __builtin_mips5900_vmaddbc(15, sum, m.row[3], vf0, 8, result);
    unused = __builtin_mips5900_vmul(8, vf0, result, unused);
    return __builtin_mips5900_vmulf(7, result, __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(vf0, 8, result, 8)), unused);
}

f32 SceneCamera_getDepth(SceneCamera *self, simd::Floats point)
{
    const CameraView *view = self->view;
    FloatMatrix m;
    simd::Floats sum, result;
    m.row[0] = view->toCamera.row[0];
    sum = __builtin_mips5900_vmulbc(15, m.row[0], point, 1, sum);
    m.row[1] = view->toCamera.row[1];
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[1], point, 2, sum);
    m.row[2] = view->toCamera.row[2];
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[2], point, 4, sum);
    m.row[3] = view->toCamera.row[3];
    result = __builtin_mips5900_vmaddbc(15, sum, m.row[3], vf0, 8, result);
    return getZ(result);
}

void SceneCamera_setWide(SceneCamera *self, s32 isWide)
{
    CameraLens *lens = self->lens;
    lens->isWide = isWide;
    CameraLens_update(lens);
}

/* ---- The start of the library ---- */

struct StructSizes {
    s32 size[36];
};
extern const StructSizes i3d_structSizes;

/* The program and the library must come from the same version; otherwise a message appears and the program stops here. */
void i3d_checkLibrary()
{
    StructSizes sizes = i3d_structSizes;
    u32 i;

    for (i = 0; i < 36; i++) {
        if (sizes.size[i] != i3d_getStructSize(i)) {
            i3d_print(D_006EB500);
            for (;;)
                ;
        }
    }
    i3d_initialize();
}

/* The matrices and vectors of CameraLens for its constructor. */
/* matching device: the constructor writes each row either as words or as halves, which decides the order of the stores. */
union LensRow {
    Words words;
    Halves halves;
};

struct LensRows {
    u8 before[0x40];
    LensRow used[4], wanted[4], position, target, up;
};

/* Both matrices are unit matrices, and all three points are (0, 0, 0). */
void CameraLens_construct(CameraLens *self)
{
    LensRows *rows = (LensRows *)self;
    Matrix_construct(&self->used);
    Matrix_construct(&self->wanted);
    self->heightRatio = 0.75f;
    Halves zero = (Halves)(s128)0;
    Halves w = __builtin_mips5900_pcpyud(zero, (Halves)__builtin_mips5900_prot3w((Words)vf0));
    Halves y = __builtin_mips5900_pcpyud(w, zero);
    self->angle = 60.0f;
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words origin = (Words)makeVector(0.0f, 0.0f, 0.0f, 1.0f);
    rows->target.words = origin;
    rows->position.words = origin;
    rows->used[3].words = (Words)w;
    rows->used[1].words = (Words)y;
    rows->up.words = origin;
    rows->wanted[1].words = (Words)y;
    rows->used[0].halves = (Halves)x;
    Words z = __builtin_mips5900_prot3w(x);
    rows->wanted[0].halves = (Halves)x;
    rows->wanted[3].words = (Words)w;
    rows->used[2].words = z;
    self->isWide = 1;
    rows->wanted[2].words = z;
}
}

/* The two functions of std::vector for the jobs are made from the templates of the library: src/cpp/0050/I3dJobList_insert.cpp. */
