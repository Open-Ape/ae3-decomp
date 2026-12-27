/*
 * The area cameras: boxes of a stage in which the camera that follows the player has other settings, and the page of the camera
 * menu in which these settings can be tried. include/game/camera/area_camera.h says how they work together.
 */
#include "game/camera/area_camera.h"
#include "game/camera/pad.h"

typedef int NameWords __attribute__((vector_size(16)));

/* A name as vectors of words. matching device: the compiler orders its copies in another way than those of an Octaword. */
struct NameAsWords {
    NameWords lo, hi;
};

/* A row of MainCameraParam.exdb. The fields have the names of the columns, in alphabetical order as in the table; their
 * meanings stand at CameraSettings. */
struct MainCameraParamRow {
    simd::Octaword name;                                /* 0x00 */
    f32 distance;                                       /* 0x20 */
    f32 dst_hi, eye_hi;                                 /* 0x24 */
    f32 lkdown_ang, lkdown_dist, lkdown_front;          /* 0x2C */
    f32 lkdown_hi, lkdown_time, lkdown_wait;            /* 0x38 */
    f32 orbit_ang_f, orbit_ang_r;                       /* 0x44 */
    f32 orbit_spd_f, orbit_spd_r, orbit_spd_s;          /* 0x4C */
    f32 orbit_stop_wait;                                /* 0x58 */
    f32 widen_side;                                     /* 0x5C */
};

extern "C" {
extern const char D_00709670[];             /* "MainCameraParam.exdb" */
extern const u128 D_00709690;               /* "camparam" */
extern const NameAsWords D_007096A0;         /* "camparam_default" */
extern const char D_007096D0[];             /* "Player" */
/* The texts of the menu are Japanese; this is what they say. */
extern const char D_007096D8[];             /* "now: %s" */
extern const char D_007096E8[];             /* "now: default" */
extern const char D_00709708[];             /* "back" and the picture of the button CIRCLE */
extern const char D_00709718[];             /* "testing" */
extern const char D_00709728[];             /* "height" */
extern const char D_00709738[];             /* "test" and the picture of the button CIRCLE */
extern const char D_00709758[];             /* "distance ----" */
extern const char D_00709778[];             /* "normal distance" */
extern const char D_00709788[];             /* "point it looks at ----" */
extern const char D_007097A8[];             /* "eye ----" */
extern const char D_007097C8[];             /* "turn while running ----" */
extern const char D_007097E8[];             /* "away: angle" */
extern const char D_007097F8[];             /* "away: speed" */
extern const char D_00709808[];             /* "towards the camera: angle" */
extern const char D_00709818[];             /* "towards the camera: speed" */
extern const char D_00709828[];             /* "left and right: speed" */
extern const char D_00709838[];             /* "turn while standing ----" */
extern const char D_00709858[];             /* "waiting time" */
extern const char D_00709868[];             /* "widen the view ----" */
extern const char D_00709888[];             /* "distance to the side" */
extern const char D_00709898[];             /* "looking down a cliff ----" */
extern const char D_007098B8[];             /* "wait" */
extern const char D_007098C8[];             /* "distance that counts" */
extern const char D_007098D8[];             /* "depth that counts" */
extern const char D_007098E8[];             /* "angle of the rise" */
extern const char D_007098F8[];             /* "distance from the subject" */
extern const char D_00709908[];             /* "time until it is there" */
extern const char D_00709918[];             /* "default camera" */
extern const f32 D_00709934;                /* the largest number: no limit */

extern bool D_00635548;                     /* the game stands still */
extern void *stagePlaceholders;                    /* the objects of the stage */
extern s32 areaCameraMenu_page;             /* AreaCameraMenuPage */
extern s32 areaCameraMenu_line;             /* whose settings are shown: 0 the normal ones, otherwise the area index + 1 */
extern bool areaCameraMenu_marksCurrent;    /* the list has just opened: the mark goes to the area of the player */
extern CameraSettings areaCameraMenu_settings;  /* what the sliders change, */
extern f32 areaCameraMenu_lookHeight;       /* except its lookHeight */
extern f32 areaCameraMenu_height;           /* and its height */

extern const void *AreaCameraRequest_vtable[];
extern const void *AreaCameraTestListener_vtable[];
extern const void *AreaCameraSettingsListener_vtable[];
extern const void *AreaCameraEntity_vtable[], *Entity_vtable[];
extern const void *boss_PlaceVisitor_vtable[];            /* the base class of what looks through the objects of a stage */

s32 ExdbMainCameraParam_getTypeName() throw();                                /* the number of the table MainCameraParam among all tables */
void *configPool_findTable(const char *file, s32 table) throw();   /* a table that is loaded */
const MainCameraParamRow *ExdbMainCameraParam_findRow(void *table, simd::Octaword row) throw();   /* a row by its name, or 0 */

Camera *playerCamera_find() throw();                            /* the player's camera, or 0 without one */
void Camera_addRequest(Camera *, AreaCameraRequest *) throw();  /* enters a request into its list, sorted by priority */
void Camera_removeRequest(Camera *, AreaCameraRequest *) throw();  /* takes it out again */
void collision_addBox(u8 uses, u128 center, const simd::Vector *axes, u128 size, void *object, s32 shape);

simd::Octaword Octaword_fromText(const char *text) throw();
s32 isPlayer(Entity *);
int sprintf(char *, const char *, ...);
void *_Znwj(u32);
void free(void *memory);                           /* free */
void _ZdlPv(void *);

void AreaCameraEntity_construct(AreaCameraEntity *self);
void AreaCamera_construct(AreaCamera *self, const simd::Octaword *name, s32 index, s32 kind, u128 position, const Matrix *axes,
                          u128 size);
void areaCameraMenu_readSettings(s32 line) throw();
}

/* ---- The areas ---- */

/* The settings of the player's camera to which it returns in every frame. */
static inline CameraSettings &normalSettings()
{
    return playerCamera_findInterface()->getCamera()->normalSettings;
}

/* The area in which the player is, or 0. */
static inline AreaCamera *currentArea()
{
    return areaCameras_current >= 0 ? &areaCameras.start[areaCameras_current] : 0;
}

/*
 * Reads the settings of a camera from the row with this name: when the areas are made. What has no column (the times of the
 * heights, the roll) comes from the normal settings of the player's camera. False if the table has no such row; out then has
 * the normal settings.
 */
extern "C" s32 CameraSettings_load(CameraSettings *out, const simd::Octaword *name)
{
    *out = normalSettings();
    void *table = configPool_findTable(D_00709670, ExdbMainCameraParam_getTypeName());
    simd::Octaword wanted;
    /* matching device: the second half of the name is copied before the first, which goes through t7. */
    register u128 firstHalf asm("t7");
    wanted.hi = name->hi;
    asm("" : "=m"(wanted.lo) : "m"(wanted.hi));
    firstHalf = name->lo;
    asm("" : "+r"(firstHalf));
    wanted.lo = firstHalf;
    const MainCameraParamRow *row = ExdbMainCameraParam_findRow(table, wanted);
    s32 found = 0;
    if (row) {
        found = 1;
        out->distance = row->distance;
        out->height = row->eye_hi;
        out->lookHeight = row->dst_hi;
        out->distance = row->distance;
        out->stopWait = row->orbit_stop_wait;
        out->turnTimeFront = row->orbit_spd_f;
        out->turnTimeBack = row->orbit_spd_r;
        out->turnTimeSide = row->orbit_spd_s;
        out->frontAngle = row->orbit_ang_f;
        out->backAngle = row->orbit_ang_r;
        out->sideShift = row->widen_side;
        out->lookDownWait = row->lkdown_wait;
        out->lookDownFront = row->lkdown_front;
        out->lookDownDepth = row->lkdown_hi;
        out->lookDownAngle = row->lkdown_ang;
        out->lookDownDistance = row->lkdown_dist;
        out->lookDownTime = row->lkdown_time;
    }
    return found;
}

/* Which bytes are zero: all ones in each of them. */
static inline NameWords zeroBytes(NameWords v)
{
    NameWords r;
    /* matching device: compare the packed bytes with the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* Whether a name begins with these letters: the zeros behind them are not compared. */
static inline s32 beginsWith(NameWords letters, NameWords name)
{
    /* matching device: keep the letters in t7 and the masked name in t5. */
    register NameWords wanted asm("t7") = letters;
    NameWords mask = zeroBytes(zeroBytes(wanted));
    register NameWords masked asm("t5") = (NameWords)__builtin_mips5900_pand((VecPairs)name, (VecPairs)mask);
    NameWords equal;
    asm("pceqw %0,%1,%2" : "=r"(equal) : "r"(masked), "r"(wanted));
    s32 same;
    /* matching device: reduce the four equality masks to a boolean. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(equal));
    return same;
}

static inline Matrix rotationMatrix(u128 quaternion)
{
    Matrix m;
    return Matrix(*Matrix_fromQuaternion(&m, quaternion));
}

/* ---- The list of areas: a std::vector; its functions are at the end of the file, areaCameras_insert is in
 * area_camera/insert/areaCameras_insert.cpp. ---- */

/* The iterator of a vector: a class around the pointer. */
struct AreaCameraIterator {
    AreaCamera *current;

    explicit AreaCameraIterator(AreaCamera *const &p) : current(p) {}
    AreaCamera &operator*() const { return *current; }
    AreaCameraIterator &operator++() { ++current; return *this; }
    AreaCamera *const &base() const { return current; }
};

static inline bool operator!=(const AreaCameraIterator &a, const AreaCameraIterator &b)
{
    return a.base() != b.base();
}

/* An area has no destructor: nothing happens. */
static inline void destroy(AreaCamera *)
{
}

/* Empty objects by which the library chooses a function. */
struct RandomAccess {};
struct NotTrivial {};

extern "C" {
void areaCameras_insert(AreaCameraList *self, AreaCamera *place, const AreaCamera *value);
AreaCamera *areaCameras_copy(AreaCamera *first, AreaCamera *last, AreaCamera *result, RandomAccess) throw();
void areaCameras_destroy(AreaCameraIterator first, AreaCameraIterator last, NotTrivial) throw();
void areaCameras_free(AreaCamera *memory, s32 count);
}

static inline void append(const AreaCamera &area)
{
    if (areaCameras.finish != areaCameras.limit) {
        if (areaCameras.finish)
            *areaCameras.finish = area;
        ++areaCameras.finish;
    } else {
        areaCameras_insert(&areaCameras, areaCameras.finish, &area);
    }
}

/* Is called for each object of the stage when the area cameras are made; appends those that are areas. */
extern "C" void AreaCameraCollector_visit(AreaCameraCollector *self, const StageObject *object)
{
    NameWords letters = (NameWords)D_00709690;
    /* matching device: load the letters before the name of the object. */
    asm volatile("");
    if (beginsWith(letters, (NameWords)object->name.lo) &&
        (object->shape == STAGE_OBJECT_BOX || object->shape == STAGE_OBJECT_CYLINDER)) {
        u128 size = object->size;
        AreaCamera area;
        Matrix axes = rotationMatrix(object->rotation);
        s32 kind = object->shape;
        s32 index = self->owner->link.f10;
        self->owner->link.f10 = index + 1;
        AreaCamera_construct(&area, &object->name, index, kind, object->center, &axes, size);
        append(area);
    }
}

/* ---- The object of the stage ---- */

/*
 * Makes the area cameras of a stage: the normal settings of the player's camera come from the row "camparam_default", the areas
 * from the objects of the stage. Then the player's camera gets the request.
 */
AreaCameraEntity::AreaCameraEntity() : Entity("AreaCamera", 0x70, Octaword_fromText("AreaCamera"), ENTITY_SYSTEM)
{
    link.f10 = 0;
    link.priority = AREA_CAMERA_PRIORITY;
    areaCameras_current = -1;
    link.label = D_007096D0;
    link.methods = AreaCameraRequest_vtable;
    link.owner = this;
    CameraSettings settings;
    NameAsWords name = D_007096A0;
    if (CameraSettings_load(&settings, (const simd::Octaword *)&name))
        normalSettings() = settings;
    AreaCameraCollector collector;
    collector.owner = this;
    PlaceholderTable_visit((StageLayout *)stagePlaceholders, (StageObjectVisitor *)&collector);
    Camera_addRequest(playerCamera_find(), &link);
}

/* The end of the stage: the request leaves the player's camera, if that still exists, and the list of areas becomes empty. Its
 * memory stays for the next stage. */
static inline void beginDestruct(AreaCameraEntity *self)
{
    *(const void ***)self = AreaCameraEntity_vtable;
    if (playerCamera_find())
        Camera_removeRequest(playerCamera_find(), &self->link);
}

/* std::vector::clear, with the functions of the vector called, and what remains of the object: its base class. */
static inline void clearAreas(AreaCameraEntity *self, AreaCameraList *list)
{
    AreaCamera *start = list->start;
    AreaCamera *finish = list->finish;
    AreaCamera *end = areaCameras_copy(finish, finish, start, RandomAccess());
    s32 count = finish - start;
    areaCameras_destroy(AreaCameraIterator(end), AreaCameraIterator(list->finish), NotTrivial());
    AreaCamera *left = list->finish - count;
    *(const void ***)self = Entity_vtable;
    /* matching device: the table is stored before the end of the list. */
    asm("" : "+r"(left));
    list->finish = left;
}

extern "C" void AreaCameraEntity_destruct_base(AreaCameraEntity *self)
{
    beginDestruct(self);
    AreaCameraList *list = &areaCameras;
    AreaCamera *start = list->start;
    AreaCamera *finish = list->finish;
    AreaCameraIterator first(start);
    /* matching device: give the first iterator its own place on the stack, here and after the loop. */
    asm("" : "+m"(first));
    AreaCameraIterator last(list->finish);
    AreaCameraIterator i(start);
    for (; i != last; ++i)
        destroy(&*i);
    asm("" : : "m"(first));
    s32 count = finish - start;
    list->finish -= count;
    *(const void ***)self = Entity_vtable;
}

extern "C" void AreaCameraEntity_destruct(AreaCameraEntity *self)
{
    beginDestruct(self);
    clearAreas(self, &areaCameras);
}

extern "C" void AreaCameraEntity_delete(AreaCameraEntity *self)
{
    beginDestruct(self);
    clearAreas(self, &areaCameras);
    _ZdlPv(self);
    /* matching device: the call is not turned into a jump. */
    asm("");
}

/* Enters the boxes of all areas for the hit tests of this frame. The player is in none of them until onTouch says so; while
 * the game stands still, the area of before stays. */
extern "C" void AreaCameraEntity_preDraw(AreaCameraEntity *self)
{
    AreaCameraIterator i(areaCameras.start);
    if (areaCameras.start != areaCameras.finish) {
        /* matching device: the iterator lies on the stack. */
        asm("" : "+m"(i));
        /* matching device: hold the first area in t7 before the loop. */
        register AreaCamera *area asm("t7") = areaCameras.start;
        asm("" : "+r"(area));
        do {
            u128 position = area->position;
            /* matching device: stage the size in a3. */
            register u128 size asm("a3") = area->size;
            s32 index = area->index;
            s32 uses = 1;
            collision_addBox(uses, position, area->axes, size, self, index);
            area = i.current;
            i.current = ++area;
        } while (area != areaCameras.finish);
    }
    if (!D_00635548)
        areaCameras_current = -1;
}

extern "C" void AreaCameraEntity_interact(AreaCameraEntity *)
{
}

extern "C" void AreaCameraEntity_update(AreaCameraEntity *)
{
}

/* Something is in the box of an area; shape is the index of the area. Only the player counts. */
extern "C" void AreaCameraEntity_onTouch(AreaCameraEntity *, Entity *other, s32, s32 shape, u128)
{
    if (isPlayer(other))
        areaCameras_current = shape;
}

extern "C" AreaCameraEntity *AreaCameraEntity_create()
{
    AreaCameraEntity *self = (AreaCameraEntity *)_Znwj(sizeof(AreaCameraEntity));
    AreaCameraEntity_construct(self);
    return self;
}

/* ---- The menu ---- */

/* Takes the settings of a line of the list into the sliders: 0 the normal ones, otherwise those of an area. */
extern "C" void areaCameraMenu_readSettings(s32 line) throw()
{
    CameraSettings *from;
    if (line)
        /* matching device: the byte offset is calculated by itself. */
        from = (CameraSettings *)((u8 *)areaCameras.start + ((line - 1) << 8));
    else
        from = &normalSettings();
    areaCameraMenu_settings = *from;
    areaCameraMenu_height = areaCameraMenu_settings.height;
    areaCameraMenu_lookHeight = areaCameraMenu_settings.lookHeight;
}

/* Every frame while the sliders are shown: gives their values back to where they came from. Nothing is saved to a file. */
extern "C" void areaCameraMenu_writeSettings()
{
    CameraSettings *settings = &areaCameraMenu_settings;
    settings->height = areaCameraMenu_height;
    /* matching device: the first field as a mere number; it is stored after the line is loaded. */
    *(f32 *)settings = areaCameraMenu_lookHeight;
    if (areaCameraMenu_line == 0) {
        normalSettings() = *settings;
    } else if (areaCameraMenu_line > 0) {
        u32 index = areaCameraMenu_line - 1;
        /* matching device: add the byte offset after the start of the list. */
        *(CameraSettings *)((u32)areaCameras.start + (index << 8)) = *settings;
    }
}

/* Every frame of the list: its title is the area in which the player is. When the list has just opened, that line is marked. */
extern "C" void areaCameraMenu_showCurrent()
{
    char title[0x40] __attribute__((aligned(16)));
    s32 line = 0;
    AreaCamera *area = currentArea();
    if (!area) {
        sprintf(title, D_007096E8);
    } else {
        sprintf(title, D_007096D8, (const char *)&area->name);
        line = area->index + 1;
    }
    title[0x1F] = 0;
    DebugMenu_setTitle(debugMenu_get(), title);
    if (areaCameraMenu_marksCurrent) {
        DebugMenu_select(debugMenu_get(), line);
        areaCameraMenu_marksCurrent = false;
    }
}

/* Lets the game go on with the new settings, under a small page with the line "back". */
extern "C" void areaCameraMenu_startTest()
{
    DebugMenuLines lines;
    DebugMenuItems_add(&lines, DebugMenuChoice(D_00709708));
    DebugMenu_push(debugMenu_get(), 12, 30, 80, 100, &lines);
    DebugMenu_onWindowClose(debugMenu_get(), DebugMenuListener(AreaCameraTestListener_vtable));
    DebugMenu_setTitle(debugMenu_get(), D_00709718);
    areaCameraMenu_page = AREA_CAMERA_MENU_TEST;
    D_00635548 = false;
}

/* One frame of the test: CIRCLE closes the page. */
extern "C" void areaCameraMenu_updateTest()
{
    if (pads_states.first.buttons.pressed & PAD_CIRCLE)
        DebugMenu_closeWindow(debugMenu_get());
}

/* The lines of the page with the sliders: made and destroyed by plain calls, because of the copy of the address below. */
struct DebugMenuLinesMemory {
    void *lines;
};

struct LastSlider : DebugMenuLine {
    f32 *value;
    f32 lowest, highest, step;

    LastSlider(const char *text, f32 *v, f32 low, f32 high, f32 by) : DebugMenuLine(text)
    {
        vtable = DebugMenuItemFloat_vtable;
        /* matching device: store the table before the pointer. */
        asm("" : "+m"(vtable));
        value = v;
        lowest = low;
        highest = high;
        step = by;
    }
};

/* Opens the page with the sliders for the marked line of the list. Angles are degrees, the "speeds" are really seconds. */
extern "C" void areaCameraMenu_openSettings()
{
    /* matching device: zero stays in f23, for the last three sliders that use it. */
    register f32 zero asm("$f23") = 0.0f;
    f32 fine = 0.1f;
    f32 finest = 0.01f;
    f32 longest = 999.0f;
    /* matching device: keep the limit and the step beside zero from the beginning. */
    asm("" : "+f"(longest), "+f"(finest), "+f"(zero));
    f32 most;
    CameraSettings *settings = &areaCameraMenu_settings;
    DebugMenuLinesMemory memory;
    DebugMenuLines *lines = (DebugMenuLines *)&memory;
    DebugMenuLines *sameLines;

    s32 line = DebugMenu_getSelected(debugMenu_get());
    areaCameraMenu_line = line;
    areaCameraMenu_readSettings(line);
    _ZN14DebugMenuItemsC1Ev(lines);
    DebugMenuItems_add(lines, DebugMenuChoice(D_00709738));
    DebugMenuItems_add(lines, DebugMenuText(D_00709758));
    most = D_00709934;
    DebugMenuItems_add(lines, DebugMenuSlider(D_00709778, &settings->distance, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuText(D_00709788));
    DebugMenuItems_add(lines, DebugMenuSlider(D_00709728, &areaCameraMenu_lookHeight, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuText(D_007097A8));
    DebugMenuItems_add(lines, DebugMenuSlider(D_00709728, &areaCameraMenu_height, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuText(D_007097C8));
    DebugMenuItems_add(lines, DebugMenuSlider(D_007097E8, &settings->frontAngle, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuSlider(D_007097F8, &settings->turnTimeFront, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuSlider(D_00709808, &settings->backAngle, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuSlider(D_00709818, &settings->turnTimeBack, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuSlider(D_00709828, &settings->turnTimeSide, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuText(D_00709838));
    DebugMenuItems_add(lines, DebugMenuSlider(D_00709858, &settings->stopWait, zero, 99.0f, finest));
    DebugMenuItems_add(lines, DebugMenuText(D_00709868));
    DebugMenuItems_add(lines, DebugMenuSlider(D_00709888, &settings->sideShift, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuText(D_00709898));
    DebugMenuItems_add(lines, DebugMenuSlider(D_007098B8, &settings->lookDownWait, zero, longest, finest));
    DebugMenuItems_add(lines, DebugMenuSlider(D_007098C8, &settings->lookDownFront, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuSlider(D_007098D8, &settings->lookDownDepth, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuSlider(D_007098E8, &settings->lookDownAngle, -most, most, fine));
    DebugMenuItems_add(lines, DebugMenuSlider(D_007098F8, &settings->lookDownDistance, -most, most, fine));
    DebugMenuItems_add(lines, LastSlider(D_00709908, &settings->lookDownTime, zero, longest, finest));

    DebugMenu_push(debugMenu_get(), 12, 40, 150, 340, lines);
    /* matching device: the destructor gets a second copy of the address, taken here. */
    asm("" : "=r"(sameLines) : "0"(lines));
    DebugMenu *menu = debugMenu_get();
    DebugMenu_onWindowClose(menu, DebugMenuListener(AreaCameraSettingsListener_vtable));
    menu = debugMenu_get();
    const char *title;
    if (areaCameraMenu_line != 0) {
        s32 index = areaCameraMenu_line - 1;
        title = (const char *)&areaCameras.start[index].name;
    } else {
        title = D_00709918;
    }
    DebugMenu_setTitle(menu, title);
    areaCameraMenu_page = AREA_CAMERA_MENU_SETTINGS;
    DebugMenuItems_destruct(sameLines);
}

/* One frame of the page with the sliders. CIRCLE starts the test. */
extern "C" void areaCameraMenu_updateSettings()
{
    areaCameraMenu_writeSettings();
    if (pads_states.first.buttons.pressed & PAD_CIRCLE)
        areaCameraMenu_startTest();
}

/* areaCameraMenu_open, which opens the list, is in area_camera/menu/areaCameraMenu_open.cpp. */

/* Every frame while the camera menu shows the area cameras: runs the page that is open. CIRCLE in the list opens the sliders. */
extern "C" void areaCameraMenu_update()
{
    s32 page = areaCameraMenu_page;
    if (page == AREA_CAMERA_MENU_LIST) {
        areaCameraMenu_showCurrent();
        /* matching device: volatile keeps the address of the controllers apart from the place in them. */
        if (((volatile PadInputs &)pads_states).first.buttons.pressed & PAD_CIRCLE)
            areaCameraMenu_openSettings();
    } else if (page == AREA_CAMERA_MENU_SETTINGS) {
        areaCameraMenu_updateSettings();
    } else if (page == AREA_CAMERA_MENU_TEST) {
        areaCameraMenu_updateTest();
    }
}

/* The allocator of the list. matching device: the empty object keeps its place on the stack, and the call no jump. */
struct AreaCameraAllocator {
    char unused;

    AreaCameraAllocator() {}
    AreaCameraAllocator(const AreaCameraAllocator &) {}
    void deallocate(AreaCamera *memory, s32 count) { areaCameras_free(memory, count); }
};

/* Makes the empty list of the areas when the program starts, and frees it at its end. */
extern "C" void areaCameras_initStatics(s32 construct, s32 priority)
{
    /* matching device: both conditions in one test, as the compiler makes them for its own functions of this kind. */
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        areaCameras.start = 0;
        areaCameras.finish = 0;
        areaCameras.limit = 0;
    }
    if (((priority ^ 0xFFFF) | construct) == 0) {
        AreaCameraList *list = &areaCameras;
        for (AreaCamera *area = list->start, *finish = list->finish; area != finish; ++area) {
        }
        /* matching device: keep the address of the list for what follows. */
        asm("" : "+r"(list));
        AreaCameraAllocator().deallocate(list->start, list->limit - list->start);
    }
}

/* ---- What happens when the pages of the menu close ---- */

/* The test: the game stands still again and the sliders are back. */
extern "C" void AreaCameraTestListener_delete(DebugMenuListener *self)
{
    self->vtable = DebugMenuAction_vtable;
    _ZdlPv(self);
}

extern "C" void AreaCameraTestListener_destruct(DebugMenuListener *self)
{
    self->vtable = DebugMenuAction_vtable;
}

extern "C" DebugMenuListener *AreaCameraTestListener_clone(DebugMenuListener *)
{
    DebugMenuListener *copy = (DebugMenuListener *)_Znwj(sizeof(DebugMenuListener));
    copy->vtable = AreaCameraTestListener_vtable;
    return copy;
}

extern "C" void AreaCameraTestListener_onClose(DebugMenuListener *)
{
    areaCameraMenu_marksCurrent = D_00635548 = true;
    areaCameraMenu_page = AREA_CAMERA_MENU_SETTINGS;
}

/* The sliders: back to the list. */
extern "C" void AreaCameraSettingsListener_delete(DebugMenuListener *self)
{
    self->vtable = DebugMenuAction_vtable;
    _ZdlPv(self);
}

extern "C" void AreaCameraSettingsListener_destruct(DebugMenuListener *self)
{
    self->vtable = DebugMenuAction_vtable;
}

extern "C" DebugMenuListener *AreaCameraSettingsListener_clone(DebugMenuListener *)
{
    DebugMenuListener *copy = (DebugMenuListener *)_Znwj(sizeof(DebugMenuListener));
    copy->vtable = AreaCameraSettingsListener_vtable;
    return copy;
}

extern "C" void AreaCameraSettingsListener_onClose(DebugMenuListener *)
{
    areaCameraMenu_page = AREA_CAMERA_MENU_LIST;
}

extern "C" void areaCameras_constructStatics()
{
    areaCameras_initStatics(1, 0xFFFF);
}

extern "C" void areaCameras_destructStatics()
{
    areaCameras_initStatics(0, 0xFFFF);
}

/* ---- Inline functions of the classes ---- */

/* An area from an object of the stage; its settings are the row with its name, or the normal ones. */
extern "C" void AreaCamera_construct(AreaCamera *self, const simd::Octaword *name, s32 index, s32 kind, u128 position,
                                     const Matrix *axes, u128 size)
{
    self->position = position;
    self->size = size;
    *(Matrix *)self->axes = *axes;
    self->kind = kind;
    self->index = index;
    self->name = *name;
    CameraSettings_load(&self->settings, &self->name);
}

extern "C" void AreaCameraCollector_delete(AreaCameraCollector *self)
{
    *(const void ***)self = boss_PlaceVisitor_vtable;
    _ZdlPv(self);
}

extern "C" void AreaCameraCollector_destruct(AreaCameraCollector *self)
{
    *(const void ***)self = boss_PlaceVisitor_vtable;
}

/* The player's camera asks in every frame whether an area wants to change its settings: is the player in one? */
extern "C" bool AreaCameraRequest_isActive(AreaCameraRequest *)
{
    return currentArea() != 0;
}

/* Gives the player's camera the settings of the area for this frame. */
extern "C" void AreaCameraRequest_apply(AreaCameraRequest *, FollowCamera *camera)
{
    AreaCamera *area = currentArea();
    if (area)
        camera->settings = area->settings;
}

/* ---- The functions of the list: copies of templates of the standard library ---- */

inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

/* std::__uninitialized_copy_aux: copies areas into fresh memory; areaCameras_insert calls it when the list grows. */
extern "C" AreaCamera *areaCameras_copyNew(AreaCameraIterator first, AreaCameraIterator last, AreaCamera *result, NotTrivial)
{
    AreaCamera *next = result;
    for (; first != last; ++first, ++next)
        new (next) AreaCamera(*first);
    return next;
}

/* std::__copy: copies areas over others; returns the end of what it wrote. When the list is cleared there is nothing to copy. */
extern "C" AreaCamera *areaCameras_copy(AreaCamera *first, AreaCamera *last, AreaCamera *result, RandomAccess) throw()
{
    for (s32 left = last - first; left > 0; --left) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

/* std::__destroy_aux: runs over the areas that go away. */
extern "C" void areaCameras_destroy(AreaCameraIterator first, AreaCameraIterator last, NotTrivial) throw()
{
    for (; first != last; ++first)
        destroy(&*first);
}

/* Frees the memory of the list at the end of the program. */
extern "C" void areaCameras_free(AreaCamera *memory, s32 count)
{
    if (count)
        free(memory);
}
