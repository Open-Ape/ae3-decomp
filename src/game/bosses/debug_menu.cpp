/*
 * The debug menus of the boss fights: a list of all boss objects, for each object its state, its motions, its ambient light
 * and its parameters, and tests of effects and of the camera. Also slow motion. The header explains the classes.
 *
 * boss_Manager_update opens the first menu while the debug functions are switched on; boss_Manager_preDraw calls
 * boss_debugMenu_updateSpeed.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/camera.h"
#include "game/bosses/debug_menu.h"
#include "game/bosses/debug_targets.h"
#include "game/bosses/puppet.h"
#include "game/bosses/boss_vector.h"

extern "C" {
extern bool D_00635548;                 /* the bosses and their cameras stand still in this frame */
extern s32 boss_debugFrameCount;
extern s32 boss_debugSpeed;             /* 0: normal, 1: frame by frame, 2 to 6: one of 2, 4, 8, 16, 32 frames */
extern const char *boss_debugSpeedNames[];
extern bool boss_debugStepAsked;        /* at speed 1: the next frame runs */
extern const char **boss_debugEffects;
extern s32 boss_debugEffectCount;
extern const char *boss_debugBossName;
extern f32 boss_debugAmbient[5];        /* red, green, blue, alpha, power */
extern boss_DebugTargetList *boss_debugTargets;
extern void (*malloc_alloc_oomHandler)(void);

void *malloc(u32 size);
void free(void *);             /* free */
void *_Znwj(u32) throw();
void _ZdlPv(void *) throw();
void *malloc_alloc_allocate(u32 size);
void *malloc_alloc_oom_malloc(u32 size);
s32 sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
f64 fptodp(f32);
simd::Octaword Octaword_fromText(const char *text);
Entity *getPlayer(void);

/* the menus on the screen */
struct DebugMenus {
    u8 unused;
};
DebugMenus *debugMenu_get(void) throw();
s32 DebugMenu_open(DebugMenus *menus, s32 x, s32 y, s32 width, s32 height, DebugMenuBody *menu) throw(); /* opens the first one */
void DebugMenu_push(DebugMenus *menus, s32 x, s32 y, s32 width, s32 height, DebugMenuBody *menu) throw(); /* opens one above it */
void DebugMenu_setTitle(DebugMenus *menus, const char *title) throw();
void DebugMenu_close(DebugMenus *menus);        /* closes all */
s32 DebugMenu_select(DebugMenus *menus, s32 line) throw(); /* puts the cursor on a line */

/* the ambient light of a model */
void Model_setTintColor(SceneryModel *model, s128 color);
void Model_setTintShare(SceneryModel *model, f32 power);
void Model_enableTint(SceneryModel *model, u8 on);

struct ShownEffect {
    u128 unknown;
    ShownEffect(const ShownEffect &other) : unknown(other.unknown) {}
};
ShownEffect effects_playAt(simd::Octaword effect, VuFloats position); /* shows an effect */

void boss_DebugTargetList_remove(boss_DebugTargetList *self, const simd::Octaword &name);
void boss_DebugTargetList_destruct(boss_DebugTargetList *self);
void boss_DebugTargetList_freeNode(boss_DebugTargetNode *node, s32 count);
void boss_DebugTargetList_clear(boss_DebugTargetList *self);

bool boss_DebugItem_hasMotions(boss_DebugItem *self) throw();
bool boss_DebugItem_hasModel(boss_DebugItem *self) throw();
SceneryModel *boss_DebugItem_getModel(boss_DebugItem *self);


/* All destructors of the lines end with the table of the base class. */
static inline void destroyItem(void *self)
{
    *(const void ***)self = DebugMenuItem_vtable;
}

/* The debug menu asks for the name of a state by its number, although the function takes no number in boss_base.h. */
static inline const char *getStateName(boss_bossBase *object, s32 state)
{
    typedef const char *(*GetStateName)(boss_bossBase *, s32);
    return (*(GetStateName **)object)[15](object, state);
}

static inline const char *stateNameOf(const simd::Octaword *name, s32 state)
{
    return getStateName(entities_find(name), state);
}

/* Gives the model the ambient light of the menu. */
static inline void applyAmbient(boss_DebugItem *item, f32 *values)
{
    if (boss_DebugItem_hasModel(item)) {
        s128 color = (s128)vector(values[0], values[1], values[2], values[3]);
        /* matching device: passes the model before the color. */
        register SceneryModel *model asm("a0") = boss_DebugItem_getModel(item);
        asm("" : "+r"(color) : "r"(model));
        Model_setTintColor(model, color);
        Model_setTintShare(boss_DebugItem_getModel(item), values[4]);
        /* matching device: keeps the last call from becoming a jump. */
        asm("");
    }
}

/* ---- the list of all boss objects ---- */

void boss_debugTargets_create(void)
{
    char allocator[16];
    boss_DebugTargetList *list = (boss_DebugTargetList *)_Znwj(sizeof(boss_DebugTargetList));
    boss_DebugTargetNode *head = (boss_DebugTargetNode *)malloc(sizeof(boss_DebugTargetNode));
    if (head == 0)
        head = (boss_DebugTargetNode *)malloc_alloc_oom_malloc(sizeof(boss_DebugTargetNode));
    list->head = head;
    boss_debugTargets = list;
    head->next = head;
    head->previous = head;
}

void boss_debugTargets_destroy(void)
{
    boss_DebugTargetList *list = boss_debugTargets;
    if (list) {
        boss_DebugTargetList_destruct(list);
        _ZdlPv(list);
    }
    boss_debugTargets = 0;
}

static inline boss_DebugTargetNode *newNode(const simd::Octaword &name)
{
    boss_DebugTargetNode *node = (boss_DebugTargetNode *)malloc_alloc_allocate(sizeof(boss_DebugTargetNode));
    simd::Octaword *place = &node->name;
    /* matching device: keep the check of the place separate from the two stores. */
    asm("" : "+r"(place) : : "memory");
    if (place)
        node->name = name;
    return node;
}

static inline boss_DebugTargetIterator insert(boss_DebugTargetIterator place, const simd::Octaword &name)
{
    boss_DebugTargetNode *node = newNode(name);
    node->next = place.node;
    node->previous = place.node->previous;
    place.node->previous->next = node;
    place.node->previous = node;
    return node;
}

void boss_debugTargets_add(boss_bossBase *object)
{
    insert(boss_DebugTargetIterator(boss_debugTargets->head), object->name);
}

void boss_debugTargets_remove(boss_bossBase *object)
{
    if (boss_debugTargets != 0)
        boss_DebugTargetList_remove(boss_debugTargets, object->name);
}

/* ---- the first menu ---- */

void boss_debugMenu_setEffects(const char **names, s32 count)
{
    boss_debugEffects = names;
    boss_debugEffectCount = count;
}

/* The managers of the blue, pink, yellow and white boss give a name ("boss_yellow"); nothing reads it. */
void boss_debugMenu_setBossName(const char *name)
{
    boss_debugBossName = name;
}
}

extern "C" {

/* Opens the menu with all boss objects ("choose target"); below them stand the tests of the camera and of the effects. */
void boss_debugMenu_open(void)
{
    boss_DebugTargetIterator it, begin, end;
    DebugMenuBody menu;
    /* matching device: the address of the menu stands in s0 at first and in s1 during the loop. */
    register DebugMenuBody *start asm("s0") = &menu;
    asm("" : "+r"(start));
    _ZN14DebugMenuItemsC1Ev(start);
    boss_DebugTargetNode *head = boss_debugTargets->head;
    boss_DebugTargetNode *first = head->next;
    end.node = head;
    begin.node = first;
    it.node = begin.node;
    if (it.node != end.node) {
        register DebugMenuBody *targets asm("s1") = start;
        asm("" : "+r"(targets));
        do {
            targets->add(boss_DebugItemTarget(it.node->name));
            it++;
        } while (it.node != end.node);
    }
    menu.add(boss_DebugItemCamera());
    menu.add(boss_DebugItemEffects());
    DebugMenus menus = *debugMenu_get();
    DebugMenus *copy = &menus;
    DebugMenu_open(copy, 10, 20, 160, 380, &menu);
    DebugMenu_setTitle(copy, "対象選択");
    DebugMenuItems_destruct(&menu);
}
}

extern "C" {

/* Slow motion: decides for each frame whether the bosses stand still in it. */
void boss_debugMenu_updateSpeed(void)
{
    s32 phase;

    boss_debugFrameCount += 1;
    if ((u32)boss_debugSpeed != 0)
        D_00635548 = true;
    switch ((u32)boss_debugSpeed) {
    case 0:
    case 1:
        if (boss_debugStepAsked == 1) {
run:
            D_00635548 = false;
        }
        break;
    case 2:
        phase = boss_debugFrameCount & 1;
check:
        if (phase == 0)
            goto run;
        break;
    case 3:
        phase = boss_debugFrameCount & 3;
        goto check;
    case 4:
        phase = boss_debugFrameCount & 7;
        goto check;
    case 5:
        phase = boss_debugFrameCount & 0xF;
        goto check;
    case 6:
        phase = boss_debugFrameCount & 0x1F;
        goto check;
    case 7:
    default:
        break;
    }
    boss_debugStepAsked = false;
}

/* The end of a fight. */
void boss_debugMenu_close(void)
{
    boss_debugSpeed = 0;
    DebugMenu_close(debugMenu_get());
}

/* ---- inline functions: the list, then the lines of the menus ---- */

/* boss_DebugTargetList_remove stands here in the game: src/game/bosses/debug_menu/ */

void DebugMenuItem_select(DebugMenuItem *)
{
}

void DebugMenuItem_decrease(DebugMenuItem *)
{
}

void DebugMenuItem_increase(DebugMenuItem *)
{
}

void DebugMenuItem_whileMarked(DebugMenuItem *)
{
}

const char *DebugMenuItem_getLabel(DebugMenuItem *self)
{
    return self->label;
}

const char *DebugMenuItem_getValue(DebugMenuItem *, char *)
{
    return "";
}

bool DebugMenuItem_isEnabled(DebugMenuItem *)
{
    return true;
}

void DebugMenuItem_destruct_base(DebugMenuItem *self) throw()
{
    destroyItem(self);
}

void DebugMenuItem_destruct(DebugMenuItem *self)
{
    destroyItem(self);
}

void DebugMenuItem_delete(DebugMenuItem *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugTargetList_destruct(boss_DebugTargetList *self)
{
    boss_DebugTargetList_clear(self);
    free(self->head);
}

void boss_DebugTargetList_freeNode(boss_DebugTargetNode *node, s32 count)
{
    if (count)
        free(node);
}

void boss_DebugItem_delete(boss_DebugItem *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItem_destruct(boss_DebugItem *self)
{
    destroyItem(self);
}

bool boss_DebugItem_isEnabled(boss_DebugItem *self)
{
    return self->enabled;
}

/* ---- boss_DebugItemCamera ---- */

DebugMenuPlainItem *boss_DebugItemCamera_clone(const boss_DebugItemCamera *)
{
    return new boss_DebugItemCamera;
}

/* Puts a menu on the screen, on top of the one before it. All menus of the bosses have the same place and size. */
static inline void showMenu(DebugMenuBody *menu, const char *title)
{
    DebugMenu_push(debugMenu_get(), 10, 20, 160, 380, menu);
    DebugMenu_setTitle(debugMenu_get(), title);
}

/* A DebugMenuItemFloat without constructor and destructor. */
struct FloatLine {
    const void **table;
    const char *label;
    f32 *value;
    f32 least, greatest, step;
    u8 padding[8];
};

static inline void setLine(FloatLine &line, const char *label, f32 *value, f32 least, f32 greatest, f32 step)
{
    line.value = value;
    line.label = label;
    line.table = DebugMenuItemFloat_vtable;
    line.least = least;
    line.greatest = greatest;
    line.step = step;
}

/* "Camera distance", "eye height", "target height" in units of length, and five factors. */
void boss_DebugItemCamera_select(boss_DebugItemCamera *)
{
    /* matching device: the lines stand in an array of plain records, because each one has a place of its own on the stack. */
    struct {
        FloatLine lines[8];
        u32 menu;
    } frame;
    FloatLine *line = frame.lines;
    DebugMenu *menu = (DebugMenu *)&frame.menu;
    _ZN14DebugMenuItemsC1Ev(menu);
    register boss_FightCameraSettings *settings asm("s1") = boss_FightCamera_getSettings();
    /* matching device: never runs; gives the largest float of this processor its place before the other numbers in the data. */
    if (0)
        settings->distance = 6.80564694e+38f;
    f32 zero = 0.0f;
    f32 upper = 1000.0f;
    f32 step = 1.0f;
    setLine(line[0], "カメラ距離", &settings->distance, zero, upper, step);
    DebugMenuItems_add(menu, (DebugMenuItem &)line[0]);
    /* matching device: keeps the address of the table of the base class in s2. */
    register const void **base asm("s2") = DebugMenuItem_vtable;
    asm("" : "+r"(base));
    line[0].table = base;
    setLine(line[1], "始点高さ", &settings->eyeHeight, zero, upper, step);
    DebugMenuItems_add(menu, (DebugMenuItem &)line[1]);
    line[1].table = base;
    setLine(line[2], "参照点高さ", &settings->targetHeight, zero, upper, step);
    DebugMenuItems_add(menu, (DebugMenuItem &)line[2]);
    line[2].table = base;
    f32 largest = 6.80564694e+38f;
    setLine(line[3], "距離補正", &settings->distanceFactor, -largest, largest, 0.1f);
    DebugMenuItems_add(menu, (DebugMenuItem &)line[3]);
    line[3].table = base;
    setLine(line[4], "参照点縦補正", &settings->targetForward, -largest, largest, 0.1f);
    DebugMenuItems_add(menu, (DebugMenuItem &)line[4]);
    line[4].table = base;
    setLine(line[5], "参照点横補正", &settings->targetSide, -largest, largest, 0.1f);
    DebugMenuItems_add(menu, (DebugMenuItem &)line[5]);
    line[5].table = base;
    setLine(line[6], "始点横補正", &settings->eyeSide, -largest, largest, 0.1f);
    DebugMenuItems_add(menu, (DebugMenuItem &)line[6]);
    line[6].table = base;
    line[7].label = "始点縦補正";
    line[7].table = DebugMenuItemFloat_vtable;
    line[7].value = &settings->eyeForward;
    line[7].least = -largest;
    line[7].greatest = largest;
    line[7].step = 0.1f;
    DebugMenuItems_add(menu, (DebugMenuItem &)line[7]);
    line[7].table = base;
    showMenu(menu, "カメラテスト");
    boss_FightCamera_apply();
    DebugMenuItems_destruct(menu);
}

void boss_DebugItemCamera_destruct(boss_DebugItemCamera *self)
{
    destroyItem(self);
}

void boss_DebugItemCamera_delete(boss_DebugItemCamera *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

/* ---- boss_DebugItemEffects ---- */

void boss_DebugItemEffects_delete(boss_DebugItemEffects *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemEffects_destruct(boss_DebugItemEffects *self)
{
    destroyItem(self);
}

DebugMenuPlainItem *boss_DebugItemEffects_clone(const boss_DebugItemEffects *)
{
    return new boss_DebugItemEffects;
}

/* "Effects not registered!" if the manager gave none. The title is "effect menu". */
void boss_DebugItemEffects_select(boss_DebugItemEffects *)
{
    DebugMenu menu;
    if (boss_debugEffectCount == 0)
        menu.add(DebugMenuItemTitle("エフェクト未登録!"));
    for (s32 i = 0; i < boss_debugEffectCount; ++i)
        menu.add(boss_DebugItemEffect(boss_debugEffects[i]));
    showMenu(&menu, "エフェクトメニュー");
}

/* ---- boss_DebugItemTarget ---- */

void boss_DebugItemTarget_delete(boss_DebugItemTarget *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemTarget_destruct(boss_DebugItemTarget *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemTarget_clone(const boss_DebugItemTarget *self)
{
    return new boss_DebugItemTarget(self->name);
}

/* The menu of one object ("boss menu"). The cursor starts on the first line that can be chosen. */
void boss_DebugItemTarget_select(boss_DebugItemTarget *self)
{
    if (entities_find(&self->name)) {
        DebugMenu menu;
        menu.add(DebugMenuItemTitle((const char *)&self->name));
        menu.add(boss_DebugItemProgress(self->name, BOSS_STATE));
        menu.add(boss_DebugItemTime(self->name, BOSS_STATE));
        menu.add(boss_DebugItemProgress(self->name, BOSS_STEP));
        menu.add(boss_DebugItemTime(self->name, BOSS_STEP));
        menu.add(boss_DebugItemSelectState(self->name));
        menu.add(boss_DebugItemStates(self->name));
        menu.add(boss_DebugItemMotions(self->name));
        menu.add(boss_DebugItemSpeed());
        menu.add(boss_DebugItemAmbients(self->name));
        menu.add(boss_DebugItemDetails(self->name));
        menu.add(boss_DebugItemParameters(self->name));
        showMenu(&menu, "ボスメニュー");
        DebugMenu_select(debugMenu_get(), 5);
    }
}

const char *boss_DebugItemTarget_getLabel(boss_DebugItemTarget *self)
{
    return (const char *)&self->name;
}

bool boss_DebugItemTarget_isEnabled(boss_DebugItemTarget *self)
{
    return entities_find(&self->name) != 0;
}

const char *boss_DebugItemTarget_getValue(boss_DebugItemTarget *self, char *)
{
    return entities_find(&self->name) ? "" : "無効";
}

void boss_DebugTargetList_clear(boss_DebugTargetList *self)
{
    boss_DebugTargetNode *link = self->head->next;
    while (link != self->head) {
        boss_DebugTargetNode *node = link;
        link = link->next;
        boss_DebugTargetList_freeNode(node, 1);
    }
    boss_DebugTargetNode *head = self->head;
    head->next = head;
    head->previous = head;
}

/* ---- DebugMenuItemTitle ---- */

void DebugMenuItemTitle_delete(DebugMenuItemTitle *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void DebugMenuItemTitle_destruct(DebugMenuItemTitle *self) throw()
{
    destroyItem(self);
}

DebugMenuPlainItem *DebugMenuItemTitle_clone(const DebugMenuItemTitle *self)
{
    return new DebugMenuItemTitle(self->label);
}

bool DebugMenuItemTitle_isEnabled(DebugMenuItemTitle *)
{
    return false;
}

/* ---- DebugMenuItemFloat ---- */

void DebugMenuItemFloat_delete(DebugMenuItemFloat *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void DebugMenuItemFloat_destruct(DebugMenuItemFloat *self)
{
    destroyItem(self);
}

DebugMenuPlainItem *DebugMenuItemFloat_clone(const DebugMenuItemFloat *self)
{
    DebugMenuItemFloat *item = (DebugMenuItemFloat *)_Znwj(sizeof(DebugMenuItemFloat));
    item->label = self->label;
    *(const void ***)item = DebugMenuItemFloat_vtable;
    item->least = self->least;
    item->greatest = self->greatest;
    item->value = self->value;
    item->step = self->step;
    /* matching device: keeps t5 free for the order of the copies. */
    asm volatile("" ::: "$13");
    return item;
}

const char *DebugMenuItemFloat_getValue(DebugMenuItemFloat *self, char *buffer)
{
    sprintf(buffer, "%4.3f", fptodp(*self->value));
    return buffer;
}

void DebugMenuItemFloat_decrease(DebugMenuItemFloat *self)
{
    f32 *value = self->value;
    *value -= self->step;
    if (*value < self->least)
        *value = self->least;
}

void DebugMenuItemFloat_increase(DebugMenuItemFloat *self)
{
    f32 *value = self->value;
    *value += self->step;
    if (self->greatest < *value)
        *value = self->greatest;
}

/* ---- boss_DebugItemSpeed ---- */

void boss_DebugItemSpeed_delete(boss_DebugItemSpeed *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemSpeed_destruct(boss_DebugItemSpeed *self) throw()
{
    destroyItem(self);
}

DebugMenuPlainItem *boss_DebugItemSpeed_clone(const boss_DebugItemSpeed *)
{
    return new boss_DebugItemSpeed;
}

/* One frame at the speed "frame by frame". */
void boss_DebugItemSpeed_select(boss_DebugItemSpeed *)
{
    boss_debugStepAsked = true;
}

void boss_DebugItemSpeed_decrease(boss_DebugItemSpeed *)
{
    s32 speed = boss_debugSpeed - 1;
    boss_debugSpeed = speed < 0 ? 0 : speed;
}

void boss_DebugItemSpeed_increase(boss_DebugItemSpeed *)
{
    s32 speed = boss_debugSpeed + 1;
    speed = speed >= 7 ? 6 : speed;
    boss_debugSpeed = speed;
}

/* "normal", "frame by frame", "slow 2" to "slow 32" */
const char *boss_DebugItemSpeed_getValue(boss_DebugItemSpeed *, char *)
{
    return boss_debugSpeedNames[boss_debugSpeed];
}

/* ---- boss_DebugItemProgress ---- */

void boss_DebugItemProgress_delete(boss_DebugItemProgress *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemProgress_destruct(boss_DebugItemProgress *self) throw()
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemProgress_clone(const boss_DebugItemProgress *self)
{
    return new boss_DebugItemProgress(self->name, self->clock);
}

const char *boss_DebugItemProgress_getLabel(boss_DebugItemProgress *self)
{
    switch (self->clock) {
    case BOSS_STATE:
        return "Main";
    case BOSS_STEP:
        return "Sub";
    }
    return "";
}

/* The name and number of the state; or the number of the step, with "(sleep)" while the object waits. */
const char *boss_DebugItemProgress_getValue(boss_DebugItemProgress *self, char *buffer)
{
    if (!entities_find(&self->name))
        return "";
    boss_bossBase *object = entities_find(&self->name);
    switch (self->clock) {
    case BOSS_STATE: {
        s32 state = object->bossState;
        const char *name = getStateName(object, state);
        if (name)
            sprintf(buffer, "%s(%d)", name, state);
        else
            sprintf(buffer, "%d", state);
        break;
    }
    case BOSS_STEP: {
        s32 step = object->activeStep();
        if (step == -1) {
            /* matching device: puts the step that waits into s0 before the call. */
            register s32 waiting asm("s0") = object->step;
            sprintf(buffer, "%d(sleep)", waiting);
        } else {
            sprintf(buffer, "%d", step);
        }
        break;
    }
    }
    return buffer;
}

bool boss_DebugItemProgress_isEnabled(boss_DebugItemProgress *)
{
    return false;
}

/* ---- boss_DebugItemTime ---- */

void boss_DebugItemTime_delete(boss_DebugItemTime *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemTime_destruct(boss_DebugItemTime *self) throw()
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemTime_clone(const boss_DebugItemTime *self)
{
    return new boss_DebugItemTime(self->name, self->clock);
}

const char *boss_DebugItemTime_getValue(boss_DebugItemTime *self, char *buffer)
{
    if (entities_find(&self->name) == 0)
        return "";
    sprintf(buffer, "%3.3f", boss_bossBase_getTime(entities_find(&self->name), self->clock));
    return buffer;
}

/* ---- boss_DebugItemSelectState ---- */

void boss_DebugItemSelectState_delete(boss_DebugItemSelectState *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemSelectState_destruct(boss_DebugItemSelectState *self) throw()
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemSelectState_clone(const boss_DebugItemSelectState *self)
{
    return new boss_DebugItemSelectState(self->name);
}

void boss_DebugItemSelectState_select(boss_DebugItemSelectState *self)
{
    simd::Octaword *name = &self->name;
    if (entities_find(name))
        boss_bossBase_setState(entities_find(name), self->state, true);
}

/* The name of the chosen state, or its number if it has none. */
const char *boss_DebugItemSelectState_getValue(boss_DebugItemSelectState *self, char *buffer)
{
    /* matching device: reads self before the address of the name is taken. */
    asm("" : "+r"(self));
    simd::Octaword *key = &self->name;
    strcpy(buffer, "");
    if (entities_find(key)) {
        boss_bossBase *object = entities_find(key);
        const char *name = getStateName(object, self->state);
        if (!name)
            sprintf(buffer, "%d", self->state);
        else
            sprintf(buffer, "%s", name);
    }
    return buffer;
}

void boss_DebugItemSelectState_decrease(boss_DebugItemSelectState *self)
{
    s32 state = self->state - 1;
    self->state = state < 0 ? 0 : state;
}

void boss_DebugItemSelectState_increase(boss_DebugItemSelectState *self)
{
    self->state++;
    if (self->state > 50)
        self->state = 50;
}

/* ---- boss_DebugItemAmbients ---- */

void boss_DebugItemAmbients_delete(boss_DebugItemAmbients *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemAmbients_destruct(boss_DebugItemAmbients *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemAmbients_clone(const boss_DebugItemAmbients *self)
{
    return new boss_DebugItemAmbients(self->name);
}

void boss_DebugItemAmbients_select(boss_DebugItemAmbients *self)
{
    if (boss_DebugItem_hasModel(self) && boss_DebugItem_hasMotions(self)) {
        DebugMenu menu;
        menu.add(boss_DebugItemForceAmbient(self->name));
        menu.add(boss_DebugItemAmbientValue(self->name, 0));
        menu.add(boss_DebugItemAmbientValue(self->name, 1));
        menu.add(boss_DebugItemAmbientValue(self->name, 2));
        menu.add(boss_DebugItemAmbientValue(self->name, 3));
        menu.add(boss_DebugItemAmbientValue(self->name, 4));
        DebugMenu_push(debugMenu_get(), 10, 20, 160, 380, &menu);
        DebugMenu_setTitle(debugMenu_get(), "アンビエントメニュー");
    }
}

/* ---- boss_DebugItemEffect ---- */

void boss_DebugItemEffect_delete(boss_DebugItemEffect *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemEffect_destruct(boss_DebugItemEffect *self)
{
    destroyItem(self);
}

DebugMenuPlainItem *boss_DebugItemEffect_clone(const boss_DebugItemEffect *self)
{
    return new boss_DebugItemEffect(self->label);
}

/* matching device: a reference to the temporary name makes the call copy it. */
static inline const simd::Octaword &sameValue(const simd::Octaword &name) { return name; }

/* 20 units above the player and 20 units further along z. */
void boss_DebugItemEffect_select(boss_DebugItemEffect *self)
{
    VuFloats position = __builtin_mips5900_vadd(15, getPlayer()->position, (VuFloats)vector3(0.0f, 20.0f, 20.0f), position);
    effects_playAt(sameValue(Octaword_fromText(self->label)), position);
}

/* ---- boss_DebugItemDetails ---- */

void boss_DebugItemDetails_delete(boss_DebugItemDetails *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemDetails_destruct(boss_DebugItemDetails *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemDetails_clone(const boss_DebugItemDetails *self)
{
    return new boss_DebugItemDetails(self->name);
}

void boss_DebugItemDetails_select(boss_DebugItemDetails *self)
{
    if (entities_find(&self->name)) {
        DebugMenuBody menu;
        DebugMenuBody *lines = &menu;
        /* matching device: the compiler must not know that this is the address of menu. */
        asm("" : "+r"(lines));
        _ZN14DebugMenuItemsC1Ev(lines);
        lines->add(CalledItem<DebugMenuItemTitle>((const char *)&self->name));
        lines->add(CalledItem<boss_DebugItemProgress>(self, BOSS_STATE));
        lines->add(CalledItem<boss_DebugItemTime>(self, BOSS_STATE));
        lines->add(CalledItem<boss_DebugItemProgress>(self, BOSS_STEP));
        lines->add(CalledItem<boss_DebugItemTime>(self, BOSS_STEP));
        if (boss_DebugItem_hasMotions(self)) {
            lines->add(boss_DebugItemCurrentMotion(self->name));
            for (s32 i = 0; i < 3; i++) {
                lines->add(boss_DebugItemSlotMotion(self->name, i));
                lines->add(boss_DebugItemSlotTime(self->name, i));
                if (i != 0)
                    lines->add(boss_DebugItemSlotWeight(self->name, i));
            }
        }
        /* matching device: from here the address stands in s2. */
        register DebugMenuBody *last asm("s2");
        {
            CalledItem<boss_DebugItemSelectState> select(self);
            last = &menu;
            asm("" : "+r"(last));
            last->add(select);
        }
        if (boss_DebugItem_hasMotions(self)) {
            s32 count = puppetOf(entities_find(&self->name))->motionCount;
            last->add(boss_DebugItemSelectMotion(self->name, count));
        }
        last->add(CalledItem<boss_DebugItemSpeed>());
        DebugMenu_push(debugMenu_get(), 10, 20, 160, 380, last);
        DebugMenu_setTitle(debugMenu_get(), "詳細メニュー");
        DebugMenu_select(debugMenu_get(), 14);
        DebugMenuItems_destruct(last);
    }
}

/* ---- boss_DebugItemParameters ---- */

void boss_DebugItemParameters_delete(boss_DebugItemParameters *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemParameters_destruct(boss_DebugItemParameters *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemParameters_clone(const boss_DebugItemParameters *self)
{
    return new boss_DebugItemParameters(self->name);
}

/* Lists the pages that have lines; opens nothing if there is none. */
void boss_DebugItemParameters_select(boss_DebugItemParameters *self)
{
    if (!entities_find(&self->name))
        return;
    DebugMenu menu;
    boss_DebugMenus *pages = &entities_find(&self->name)->debugMenus;
    s32 count = boss_DebugMenus_getCount(pages);
    for (s32 i = 0; i < count; ++i) {
        if (boss_DebugMenus_getSize(pages, i))
            menu.add(boss_DebugItemPage(self->name, boss_DebugMenus_getTitle(pages, i), i));
    }
    if (menu.size()) {
        DebugMenu_push(debugMenu_get(), 10, 20, 160, 380, &menu);
        DebugMenus *menus = debugMenu_get();
        DebugMenu_setTitle(menus, self->label);
    }
}

/* ---- boss_DebugItemStates ---- */

void boss_DebugItemStates_delete(boss_DebugItemStates *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemStates_destruct(boss_DebugItemStates *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemStates_clone(const boss_DebugItemStates *self)
{
    return new boss_DebugItemStates(self->name);
}

/* All states up to the first one without a name. The title is "status menu". */
void boss_DebugItemStates_select(boss_DebugItemStates *self)
{
    if (entities_find(&self->name)) {
        DebugMenuStarted menu;
        menu.add(CalledItem<DebugMenuItemTitle>((const char *)&self->name));
        menu.add(CalledItem<boss_DebugItemProgress>(self, BOSS_STATE));
        menu.add(CalledItem<boss_DebugItemTime>(self, BOSS_STATE));
        menu.add(CalledItem<boss_DebugItemProgress>(self, BOSS_STEP));
        menu.add(CalledItem<boss_DebugItemTime>(self, BOSS_STEP));
        s32 i = 0;
        while (stateNameOf(&self->name, i)) {
            menu.add(boss_DebugItemState(self->name, stateNameOf(&self->name, i), i));
            i++;
        }
        DebugMenuBody *last;
        {
            CalledItem<boss_DebugItemSelectState> select(self);
            last = &menu;
            last->add(select);
        }
        DebugMenu_push(debugMenu_get(), 10, 20, 160, 380, last);
        DebugMenu_setTitle(debugMenu_get(), "ステータスメニュー");
        DebugMenuItems_destruct(last);
    }
}

/* ---- boss_DebugItemMotions ---- */

void boss_DebugItemMotions_delete(boss_DebugItemMotions *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemMotions_destruct(boss_DebugItemMotions *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemMotions_clone(const boss_DebugItemMotions *self)
{
    return new boss_DebugItemMotions(self->name);
}

void boss_DebugItemMotions_select(boss_DebugItemMotions *self)
{
    if (boss_DebugItem_hasMotions(self)) {
        boss_Puppet *puppet = puppetOf(entities_find(&self->name));
        DebugMenu menu;
        menu.add(boss_DebugItemCurrentMotion(self->name));
        for (s32 i = 0; i < 2; i++) {
            menu.add(boss_DebugItemSlotTime(self->name, i));
            menu.add(boss_DebugItemSlotMotion(self->name, i));
        }
        s32 count = puppet->motionCount;
        for (s32 i = 0; i < count; i++)
            menu.add(boss_DebugItemMotion(self->name, boss_Puppet_getRowName(puppet, i)));
        menu.add(boss_DebugItemSelectMotion(self->name, count));
        DebugMenu_push(debugMenu_get(), 10, 20, 160, 380, &menu);
        DebugMenu_setTitle(debugMenu_get(), "モーションメニュー");
    }
}

/* ---- boss_DebugItem: what the object has ---- */

/* Whether the object exists and has a model with motions. */
bool boss_DebugItem_hasMotions(boss_DebugItem *self) throw()
{
    if (!entities_find(&self->name))
        return false;
    boss_bossBase *object = entities_find(&self->name);
    return object && object->model;
}

/* The same for scenery or a model. */
bool boss_DebugItem_hasModel(boss_DebugItem *self) throw()
{
    if (!entities_find(&self->name))
        return false;
    boss_bossBase *object = entities_find(&self->name);
    if (object->scenery)
        return true;
    return object->model != 0;
}

/* ---- boss_DebugItemState ---- */

void boss_DebugItemState_delete(boss_DebugItemState *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemState_destruct(boss_DebugItemState *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemState_clone(const boss_DebugItemState *self)
{
    return new boss_DebugItemState(self->name, self->label, self->state);
}

void boss_DebugItemState_select(boss_DebugItemState *self)
{
    simd::Octaword *name = &self->name;
    if (entities_find(name))
        boss_bossBase_setState(entities_find(name), self->state, true);
}

/* ---- boss_DebugItemCurrentMotion ---- */

void boss_DebugItemCurrentMotion_delete(boss_DebugItemCurrentMotion *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemCurrentMotion_destruct(boss_DebugItemCurrentMotion *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemCurrentMotion_clone(const boss_DebugItemCurrentMotion *self)
{
    return new boss_DebugItemCurrentMotion(self->name);
}

const char *boss_DebugItemCurrentMotion_getValue(boss_DebugItemCurrentMotion *self, char *buffer)
{
    if (!boss_DebugItem_hasMotions(self))
        return "";
    strcpy(buffer, boss_Puppet_getCurrentMotion(puppetOf(entities_find(&self->name))));
    return buffer;
}

/* ---- boss_DebugItemSlotTime ---- */

void boss_DebugItemSlotTime_delete(boss_DebugItemSlotTime *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemSlotTime_destruct(boss_DebugItemSlotTime *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemSlotTime_clone(const boss_DebugItemSlotTime *self)
{
    return new boss_DebugItemSlotTime(self->name, self->slot);
}

const char *boss_DebugItemSlotTime_getValue(boss_DebugItemSlotTime *self, char *buffer)
{
    if (!boss_DebugItem_hasMotions(self))
        return "";
    boss_Puppet *puppet = puppetOf(entities_find(&self->name));
    if (boss_Puppet_getMotion(puppet, self->slot) != -1)
        sprintf(buffer, "%3.3f/%3.3f", boss_Puppet_getTime(puppet, self->slot), boss_Puppet_getLength(puppet, self->slot));
    else
        sprintf(buffer, "---/---");
    return buffer;
}

/* ---- boss_DebugItemForceAmbient ---- */

void boss_DebugItemForceAmbient_delete(boss_DebugItemForceAmbient *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemForceAmbient_destruct(boss_DebugItemForceAmbient *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemForceAmbient_clone(const boss_DebugItemForceAmbient *self)
{
    return new boss_DebugItemForceAmbient(self->name);
}

const char *boss_DebugItemForceAmbient_getValue(boss_DebugItemForceAmbient *self, char *)
{
    if (!boss_DebugItem_hasModel(self))
        return "無効";
    return self->on ? "true" : "false";
}

void boss_DebugItemForceAmbient_decrease(boss_DebugItemForceAmbient *self)
{
    self->on = false;
    if (boss_DebugItem_hasModel(self))
        Model_enableTint(boss_DebugItem_getModel(self), self->on);
}

void boss_DebugItemForceAmbient_increase(boss_DebugItemForceAmbient *self)
{
    self->on = true;
    if (boss_DebugItem_hasModel(self)) {
        SceneryModel *model = boss_DebugItem_getModel(self);
        Model_enableTint(model, self->on);
        Model_setTintShare(model, 0.5f);
    }
}

/* ---- boss_DebugItemAmbientValue ---- */

void boss_DebugItemAmbientValue_delete(boss_DebugItemAmbientValue *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemAmbientValue_destruct(boss_DebugItemAmbientValue *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemAmbientValue_clone(const boss_DebugItemAmbientValue *self)
{
    return new boss_DebugItemAmbientValue(self->name, self->channel);
}

/* "FA" for ForceAmbient: red, green, blue, alpha, power */
const char *boss_DebugItemAmbientValue_getLabel(boss_DebugItemAmbientValue *self)
{
    const char *names[5] = { "FA-赤", "FA-緑", "FA-青", "FA-アルファ", "FA-power" };
    return names[self->channel];
}

const char *boss_DebugItemAmbientValue_getValue(boss_DebugItemAmbientValue *self, char *buffer)
{
    sprintf(buffer, "%2.3f", boss_debugAmbient[self->channel]);
    return buffer;
}

void boss_DebugItemAmbientValue_decrease(boss_DebugItemAmbientValue *self)
{
    f32 *values = boss_debugAmbient;
    f32 *value = values + self->channel;
    *value -= 0.01f;
    if (*value < 0.0f)
        *value = 0.0f;
    applyAmbient(self, values);
}

void boss_DebugItemAmbientValue_increase(boss_DebugItemAmbientValue *self)
{
    f32 *values = boss_debugAmbient;
    f32 *value = values + self->channel;
    *value += 0.01f;
    if (*value > 1.0f)
        *value = 1.0f;
    applyAmbient(self, values);
}

/* ---- boss_DebugItemSlotWeight ---- */

void boss_DebugItemSlotWeight_delete(boss_DebugItemSlotWeight *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemSlotWeight_destruct(boss_DebugItemSlotWeight *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemSlotWeight_clone(const boss_DebugItemSlotWeight *self)
{
    return new boss_DebugItemSlotWeight(self->name, self->slot);
}

const char *boss_DebugItemSlotWeight_getValue(boss_DebugItemSlotWeight *self, char *buffer)
{
    if (!boss_DebugItem_hasMotions(self))
        return "";
    boss_Puppet *puppet = puppetOf(entities_find(&self->name));
    if (boss_Puppet_getMotion(puppet, self->slot) != -1)
        sprintf(buffer, "%1.3f", boss_Puppet_getWeight(puppet, self->slot));
    else
        sprintf(buffer, "-----");
    return buffer;
}

/* ---- boss_DebugItemSlotMotion ---- */

void boss_DebugItemSlotMotion_delete(boss_DebugItemSlotMotion *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemSlotMotion_destruct(boss_DebugItemSlotMotion *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemSlotMotion_clone(const boss_DebugItemSlotMotion *self)
{
    return new boss_DebugItemSlotMotion(self->name, self->slot);
}

const char *boss_DebugItemSlotMotion_getLabel(boss_DebugItemSlotMotion *self)
{
    if (!boss_DebugItem_hasMotions(self))
        return "";
    boss_Puppet *puppet = puppetOf(entities_find(&self->name));
    if (boss_Puppet_getMotion(puppet, self->slot) != -1)
        strcpy(self->text, boss_Puppet_getMotionText(puppet, self->slot));
    else
        strcpy(self->text, "-----");
    return self->text;
}

/* ---- boss_DebugItemMotion ---- */

void boss_DebugItemMotion_delete(boss_DebugItemMotion *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemMotion_destruct(boss_DebugItemMotion *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemMotion_clone(const boss_DebugItemMotion *self)
{
    return new boss_DebugItemMotion(self->name, self->label);
}

void boss_DebugItemMotion_select(boss_DebugItemMotion *self)
{
    if (boss_DebugItem_hasMotions(self))
        boss_Puppet_play(puppetOf(entities_find(&self->name)), self->label);
}

bool boss_DebugItemMotion_isEnabled(boss_DebugItemMotion *self)
{
    return boss_DebugItem_hasMotions(self);
}

/* ---- boss_DebugItemSelectMotion ---- */

void boss_DebugItemSelectMotion_delete(boss_DebugItemSelectMotion *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemSelectMotion_destruct(boss_DebugItemSelectMotion *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemSelectMotion_clone(const boss_DebugItemSelectMotion *self)
{
    return new boss_DebugItemSelectMotion(self->name, self->count);
}

const char *boss_DebugItemSelectMotion_getValue(boss_DebugItemSelectMotion *self, char *buffer)
{
    sprintf(buffer, "%02d", self->row);
    return buffer;
}

void boss_DebugItemSelectMotion_decrease(boss_DebugItemSelectMotion *self)
{
    s32 row = self->row - 1;
    self->row = row < 0 ? 0 : row;
}

void boss_DebugItemSelectMotion_increase(boss_DebugItemSelectMotion *self)
{
    self->row++;
    if (self->row >= self->count)
        self->row = self->count - 1;
}

void boss_DebugItemSelectMotion_select(boss_DebugItemSelectMotion *self)
{
    if (boss_DebugItem_hasMotions(self))
        boss_Puppet_playRow(puppetOf(entities_find(&self->name)), self->row);
}

/* ---- boss_DebugItemPage ---- */

void boss_DebugItemPage_delete(boss_DebugItemPage *self)
{
    destroyItem(self);
    _ZdlPv(self);
}

void boss_DebugItemPage_destruct(boss_DebugItemPage *self)
{
    destroyItem(self);
}

DebugMenuItem *boss_DebugItemPage_clone(const boss_DebugItemPage *self)
{
    return new boss_DebugItemPage(self->name, self->label, self->page);
}

/* The common part of the lines, and of those about an object, as plain records. */
struct PlainLine {
    const void **table;
    const char *label;
    u8 padding[8];
};

struct ObjectLine : PlainLine {
    simd::Octaword name;    /* 0x10 */
    bool enabled;           /* 0x30 */
    s32 number;             /* 0x34 */
    u8 padding[8];
};

/* The state, slow motion and the choice of a state stand above the parameters. */
void boss_DebugItemPage_select(boss_DebugItemPage *self)
{
    const simd::Octaword *key = &self->name;
    if (entities_find(key) == 0)
        return;
    /* matching device: the lines are plain records that are filled here, because each has a fixed place on the stack. */
    struct {
        PlainLine title;
        ObjectLine progress;
        simd::Octaword copy, secondCopy;
        PlainLine speed;
        ObjectLine select;
        DebugMenuBody menu;
    } frame;
    _ZN14DebugMenuItemsC1Ev(&frame.menu);
    frame.title.table = DebugMenuItemTitle_vtable;
    frame.title.label = (const char *)key;
    ObjectLine *select = &frame.select;
    DebugMenuItems_add(&frame.menu, (DebugMenuItem &)frame.title);
    DebugMenuItemTitle_destruct((DebugMenuItemTitle *)&frame.title);

    u128 low = self->name.lo;
    u128 high = self->name.hi;
    frame.progress.label = "";
    frame.copy.lo = low;
    frame.copy.hi = high;
    frame.secondCopy.lo = low;
    frame.secondCopy.hi = high;
    frame.progress.name.lo = low;
    frame.progress.name.hi = high;
    frame.progress.table = boss_DebugItemProgress_vtable;
    frame.progress.enabled = false;
    frame.progress.number = BOSS_STATE;
    DebugMenuItems_add(&frame.menu, (DebugMenuItem &)frame.progress);
    boss_DebugItemProgress_destruct((boss_DebugItemProgress *)&frame.progress);

    frame.speed.label = "フレーム制御";
    frame.speed.table = boss_DebugItemSpeed_vtable;
    DebugMenuItems_add(&frame.menu, (DebugMenuItem &)frame.speed);
    boss_DebugItemSpeed_destruct((boss_DebugItemSpeed *)&frame.speed);

    u128 low2 = self->name.lo;
    u128 high2 = self->name.hi;
    frame.select.label = "select";
    frame.secondCopy.lo = low2;
    frame.secondCopy.hi = high2;
    frame.select.enabled = true;
    frame.copy.lo = low2;
    frame.copy.hi = high2;
    frame.select.name.lo = low2;
    frame.select.table = boss_DebugItemSelectState_vtable;
    frame.select.name.hi = high2;
    frame.select.number = 0;
    if (entities_find(&frame.select.name))
        frame.select.number = entities_find(&frame.select.name)->bossState;
    DebugMenuItems_add(&frame.menu, *(DebugMenuItem *)select);
    boss_DebugItemSelectState_destruct((boss_DebugItemSelectState *)select);

    boss_DebugMenus *pages = &entities_find(key)->debugMenus;
    boss_DebugMenus_copyPage(&entities_find(key)->debugMenus, self->page, (DebugMenu *)&frame.menu);
    DebugMenu_push(debugMenu_get(), 10, 20, 160, 380, &frame.menu);
    DebugMenu_setTitle(debugMenu_get(), boss_DebugMenus_getTitle(pages, self->page));
    DebugMenu_select(debugMenu_get(), 3);
    DebugMenuItems_destruct(&frame.menu);
}

/* The model whose ambient light the menu changes: the scenery, or the model of the puppet; 0 without either. */
SceneryModel *boss_DebugItem_getModel(boss_DebugItem *self)
{
    if (entities_find(&self->name) == 0)
        return 0;
    boss_bossBase *object = entities_find(&self->name);
    if (object->scenery)
        return object->scenery;
    if (object->model)
        return boss_Puppet_getModel(puppetOf(object));
    return 0;
}

}
