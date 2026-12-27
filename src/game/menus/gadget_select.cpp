/*
 * Sets of animated layouts with a cursor, as many screens use them. include/game/menus/gadget_select.h has the classes and
 * tells how they work together.
 */
#include "game/menus/gadget_select.h"
#include "name_compare.h"

/* Constructs an object in memory that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

extern "C" {
extern MenuPad menuKeys[2];

void *_Znwj(u32);
void _ZdlPv(void *);
void *malloc(u32);
void free(void *);
void *malloc_alloc_oom_malloc(u32 size);          /* malloc has failed: calls the handler and tries again */
void *malloc_alloc_allocate(u32 size) throw();  /* malloc, then malloc_alloc_oom_malloc */
void Octaword_fromText(simd::Octaword *, const char *);
s32 MenuKeys_get(MenuPad *, s32 repeat);
void sound_play(const simd::Octaword &);

/* the pointer and layouts, see parts.h */
void MenuPointer_construct(Pointer *);
void MenuPointer_destruct(Pointer *);
#ifdef VERSION_SCPS_15096
void MenuPointer_load(Pointer *, s32 layer);
#else
void MenuPointer_load(Pointer *, s32 layer, const char *file, const char *node);
#endif
void MenuPointer_show(Pointer *, s32 isShown);
void MenuPointer_moveTo(Pointer *, f32 x, f32 y, f32 speed);
void MenuPointer_fadeTo(Pointer *, f32 opacity, f32 speed);
s32 MenuPointer_update(Pointer *);
void MenuPointer_draw(Pointer *);
void Layout_setFile(UiLayout *, void *data);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32 layer);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_setPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_clearPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_setOpacity(UiLayout *, f32 opacity, u8);
void Layout_setColor(UiLayout *, f32 red, f32 green, f32 blue);
void Layout_setPriority(UiLayout *, s32 priority);
s32 Layout_findPicture(UiLayout *, const char *part);
s32 Layout_findPictureOrFirst(UiLayout *, const char *part);
void Layout_setOffset(UiLayout *, f32 x, f32 y);
void Layout_setPlaceFrame(UiLayout *, f32 time);
void Layout_setOpacityFrame(UiLayout *, f32 time);
void Layout_setTextureFrame(UiLayout *, f32 time);
void Layout_setPictureTextureFrame(UiLayout *, s32 part, f32 time);
void Layout_setScaleFrame(UiLayout *, f32 time, f32 x, f32 y);

void AnimatedLayoutList_construct(AnimatedLayoutList *self, void *allocator);
void AnimatedLayoutList_destruct(AnimatedLayoutList *self);
void AnimatedLayoutList_clear(AnimatedLayoutList *self);
void AnimatedLayoutList_deallocate(void *node, u32 count);
}

/* ---- The list, as std::list of GCC 3.2 has it ------------------------------------------------------------------------ */

struct ListNodeBase {
    ListNodeBase *next, *prev;
};

struct ListNode : ListNodeBase {
    AnimatedLayout layout;          /* 0x10 */
};

struct ListIteratorBase {
    ListNodeBase *node;

    ListIteratorBase(ListNodeBase *n) : node(n) {}
    void advance() { node = node->next; }
    bool operator!=(const ListIteratorBase &other) const { return node != other.node; }
};

struct ListIterator : ListIteratorBase {
    ListIterator(ListNodeBase *n) : ListIteratorBase(n) {}
    ListIterator(const ListIterator &other) : ListIteratorBase(other.node) {}
    ListNode *at() const { return (ListNode *)node; }
    AnimatedLayout &operator*() const { return at()->layout; }
    ListIterator operator++(int)
    {
        ListIterator before = *this;
        advance();
        return before;
    }
    ListIterator &operator--()
    {
        node = node->prev;
        return *this;
    }
};

struct AnimatedLayoutList {
    ListNode *head;                 /* the node before the first and after the last one, without a layout */

    ListIterator begin() { return head->next; }
    ListIterator end() { return head; }
    AnimatedLayout &back() { return *--end(); }

    ListIterator insert(ListIterator place, const AnimatedLayout &layout)
    {
        ListNode *node = (ListNode *)malloc_alloc_allocate(sizeof(ListNode));
        new (&node->layout) AnimatedLayout(layout);
        node->next = place.node;
        node->prev = place.node->prev;
        place.node->prev->next = node;
        place.node->prev = node;
        return node;
    }

    void push_back(const AnimatedLayout &layout) { insert(end(), layout); }

    ListIterator erase(ListIterator place)
    {
        ListNodeBase *node = place.node;
        ListNodeBase *next = node->next;
        ListNodeBase *prev = node->prev;
        prev->next = next;
        next->prev = prev;
        AnimatedLayoutList_deallocate(node, 1);
        return next;
    }
};

/* ---- Helpers --------------------------------------------------------------------------------------------------------- */

/* References to the halves, because retail has the address of the second one. */
static inline s32 sameHalf(const u128 &a, const u128 &b)
{
    return sameName(a, b);
}

static inline bool same(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameHalf(a.lo, b.lo) && sameHalf(a.hi, b.hi);
}

/* matching device: three of the four instructions in one asm statement. It is volatile, because retail writes the result
 * of the cursor before it. */
static inline s32 isEmpty(u128 half)
{
    s32 empty;
    __asm__ volatile("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(empty) : "r"(m2c_ee_pceqw(half, 0)));
    return empty;
}

static inline bool hasName(const u128 &lo, const u128 &hi)
{
    bool empty = isEmpty(lo) && isEmpty(hi);
    return !empty;
}

/* matching device: the same as hasName, but `empty` is cleared after the first test. */
static inline bool hasNameLate(const u128 &lo, const u128 &hi)
{
    s32 firstIsEmpty = isEmpty(lo);
    bool empty = false;
    if (firstIsEmpty)
        empty = isEmpty(hi) != 0;
    return !empty;
}

static inline void deletePointer(Pointer *pointer)
{
    if (pointer) {
        MenuPointer_destruct(pointer);
        _ZdlPv(pointer);
    }
}

/* matching device: copying through references keeps the compiler from seeing that two members never overlap. */
template <class T>
static inline void copyMember(T &to, const T &from)
{
    to = from;
}

extern "C" {

/* ---- Tween ----------------------------------------------------------------------------------------------------------- */

/* Moves the value for one frame. */
void MenuTween_update(Tween *self)
{
    if (self->mode == Tween::SMOOTH) {
        self->value += (self->target - self->value) * self->rate;
    } else if (self->value < self->target) {
        self->value += self->step;
        if (self->target <= self->value)
            self->value = self->wraps ? self->value - self->target : self->target;
    } else if (self->target < self->value) {
        self->value = (self->value - self->step) >? self->target;
    }
}

/* ---- PointCursor ----------------------------------------------------------------------------------------------------- */

static inline void constructCursor(PointCursor *self)
{
    Octaword_fromText(&self->moveSound, "COM2_SYS_Gaget_System");
    Octaword_fromText(&self->cancelSound, "COM2_SYS_Camera_Change2");
    Octaword_fromText(&self->acceptSound, "COM2_SYS_OK1");
    PointCursor::Point *point = self->points;
    s32 left = PointCursor::MAX_POINTS - 1;
    do {
        left--;
        point->x = 0.5f;
        point->y = 0.5f;
        point++;
    } while (left != -1);
    self->pointer = 0;
    self->repeat = 3;
    self->index = 0;
    self->count = 0;
    self->columns = 0;
    self->result = PointCursor::CHOOSING;
    self->speed = 0.2f;
}

void PointCursor_construct_base(PointCursor *self)
{
    constructCursor(self);
}

void PointCursor_construct(PointCursor *self)
{
    constructCursor(self);
}

void PointCursor_destruct_base(PointCursor *self)
{
    deletePointer(self->pointer);
}

void PointCursor_destruct(PointCursor *self)
{
    deletePointer(self->pointer);
}

/*
 * Reads the controller once in each frame, until there is a result, and lets the pointer glide to the chosen place. Left
 * and right go through all places and from the last one to the first; up and down go by a row, if there are rows.
 */
void PointCursor_update(PointCursor *self)
{
    if (self->pointer) {
        MenuPad *pad = menuKeys;
        if (!self->result) {
            s32 before = self->index;
            s32 direction = MenuKeys_get(pad, self->repeat);
            s32 button = MenuKeys_get(pad, 0);
            if (direction == MENU_RIGHT)
                self->index++;
            else if (direction == MENU_LEFT)
                self->index--;
            self->index = (self->index + self->count) % self->count;
            if (self->columns > 0) {
                if (direction == MENU_DOWN)
                    self->index += self->columns;
                else if (direction == MENU_UP)
                    self->index -= self->columns;
                s32 cells = (self->count + self->columns - 1) / self->columns * self->columns;
                if (self->index >= cells)
                    self->index -= cells;
                if (self->index < 0)
                    self->index += cells;
                if (self->index >= self->count)     /* the last row is not full */
                    self->index = self->count - 1;
            }
            if (self->index != before && hasName(self->moveSound.lo, self->moveSound.hi))
                sound_play(self->moveSound);
            if (button == MENU_CANCEL) {
                self->result = PointCursor::CANCELLED;
                if (hasNameLate(self->cancelSound.lo, self->cancelSound.hi))
                    sound_play(self->cancelSound);
            } else if (button == MENU_ACCEPT) {
                self->result = PointCursor::ACCEPTED;
                if (hasNameLate(self->acceptSound.lo, self->acceptSound.hi))
                    sound_play(self->acceptSound);
            }
        }
        MenuPointer_moveTo(self->pointer, self->points[self->index].x, self->points[self->index].y, self->speed);
        MenuPointer_update(self->pointer);
    } else if (self->result == PointCursor::WITHOUT_INPUT) {
        /* Never reached: with this result there is a pointer. It would be used although it is null. */
        MenuPointer_moveTo(0, self->points[0].x, self->points[0].y, self->speed);
        MenuPointer_update(self->pointer);
    }
}

void PointCursor_setShown(PointCursor *self, bool isShown)
{
    if (self->pointer)
        MenuPointer_show(self->pointer, isShown);
}

/* After a choice that leads to nothing, or when a window above the screen has closed: the player goes on choosing. */
void PointCursor_clearResult(PointCursor *self)
{
    self->result = PointCursor::CHOOSING;
}

void PointCursor_draw(PointCursor *self)
{
    if (self->pointer)
        MenuPointer_draw(self->pointer);
}

void PointCursor_setPoint(PointCursor *self, s32 index, f32 x, f32 y)
{
    PointCursor::Point *point = &self->points[index];
    point->x = x;
    point->y = y;
}

/* speed is the part of the way for each frame, 0 sets the opacity at once. The cursor must be open. */
void PointCursor_setOpacity(PointCursor *self, f32 opacity, f32 speed)
{
    MenuPointer_fadeTo(self->pointer, opacity, speed);
}

/* Shows the pointer for a screen that moves it by itself: it goes wherever the first point is set. */
void PointCursor_openWithoutInput(PointCursor *self)
{
    PointCursor_open(self, 1, 0);
    self->result = PointCursor::WITHOUT_INPUT;
}

/* Begins a choice between the first `count` points. They can be set before or afterwards. */
void PointCursor_open(PointCursor *self, s32 count, s32 index)
{
    deletePointer(self->pointer);
    self->count = count;
    Pointer *pointer = (Pointer *)_Znwj(sizeof(Pointer));
    MenuPointer_construct(pointer);
    self->pointer = pointer;
#ifdef VERSION_SCPS_15096
    MenuPointer_load(pointer, 1);
#else
    MenuPointer_load(pointer, 1, "/static", "ui_static");
#endif
    self->index = index;
    self->result = PointCursor::CHOOSING;
    MenuPointer_show(self->pointer, true);
    MenuPointer_fadeTo(self->pointer, 1.0f, 0.2f);
    MenuPointer_moveTo(self->pointer, self->points[self->index].x, self->points[self->index].y, 0.5f);
}

/* Chooses a place, without a sound; the pointer is there at once. */
void PointCursor_jumpTo(PointCursor *self, s32 index)
{
    self->index = index;
    MenuPointer_moveTo(self->pointer, self->points[index].x, self->points[index].y, 0.0f);
}

/* Removes the pointer. The points stay. */
void PointCursor_close(PointCursor *self)
{
    deletePointer(self->pointer);
    self->pointer = 0;
    self->result = PointCursor::CHOOSING;
}

/* ---- AnimatedLayout -------------------------------------------------------------------------------------------------- */

/* A macro, because a reference to the Tween would keep its address in a register. */
#define CLEAR_TWEEN(tween)        \
    (tween).value = zero;         \
    (tween).step = zero;          \
    (tween).target = zero;        \
    (tween).mode = Tween::LINEAR; \
    (tween).rate = zero;          \
    (tween).wraps = false

/* matching device: the four Tweens as an array from the time on, so that the compiler does not know that two of them never
 * overlap. */
#define TWEEN(layout, i) (&(layout)->time)[i]
#define COPY_TWEEN(i)                                   \
    TWEEN(self, i).value = TWEEN(from, i).value;        \
    TWEEN(self, i).step = TWEEN(from, i).step;          \
    TWEEN(self, i).target = TWEEN(from, i).target;      \
    TWEEN(self, i).mode = TWEEN(from, i).mode;          \
    TWEEN(self, i).rate = TWEEN(from, i).rate;          \
    TWEEN(self, i).wraps = TWEEN(from, i).wraps

static inline UiLayout *newLayout()
{
    UiLayout *layout = (UiLayout *)_Znwj(sizeof(UiLayout));
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
    return layout;
}

static inline __attribute__((always_inline))
void constructLayout(AnimatedLayout *self, const simd::Octaword *name, void *data, s32 layer)
{
    f32 zero = 0;

    copyMember(self->name.lo, name->lo);
    copyMember(self->name.hi, name->hi);
    self->animatesPlace = true;
    self->animatesOpacity = true;
    self->animatesScale = true;
    self->animatesTexture = true;
    self->hasOpacity = false;
    self->isShown = true;
    CLEAR_TWEEN(self->time);
    CLEAR_TWEEN(self->opacity);
    CLEAR_TWEEN(self->x);
    CLEAR_TWEEN(self->y);
    UiLayout *layout = newLayout();
    self->layout = layout;
    Layout_setFile(layout, data);
    Layout_createSprites(layout, layer);
}

void AnimatedLayout_construct_base(AnimatedLayout *self, const simd::Octaword *name, void *data, s32 layer)
{
    constructLayout(self, name, data, layer);
}

/* A layout that stands still at its first frame. */
void AnimatedLayout_construct(AnimatedLayout *self, const simd::Octaword *name, void *data, s32 layer)
{
    constructLayout(self, name, data, layer);
}

static inline __attribute__((always_inline)) void copyLayout(AnimatedLayout *self, const AnimatedLayout *from)
{
    copyMember(self->name.lo, from->name.lo);
    copyMember(self->name.hi, from->name.hi);
    self->animatesPlace = from->animatesPlace;
    self->animatesOpacity = from->animatesOpacity;
    self->animatesScale = from->animatesScale;
    self->animatesTexture = from->animatesTexture;
    self->hasOpacity = from->hasOpacity;
    self->isShown = from->isShown;
    COPY_TWEEN(0);                  /* time */
    COPY_TWEEN(1);                  /* opacity */
    COPY_TWEEN(2);                  /* x */
    COPY_TWEEN(3);                  /* y */
    self->layout = from->layout;
}

void AnimatedLayout_copy_base(AnimatedLayout *self, const AnimatedLayout *from)
{
    copyLayout(self, from);
}

/* The copy has the same UiLayout, so only one of the two may be freed. */
void AnimatedLayout_copy(AnimatedLayout *self, const AnimatedLayout *from)
{
    copyLayout(self, from);
}

/* Moves the time, the opacity and the place for one frame. */
void AnimatedLayout_update(AnimatedLayout *self)
{
    MenuTween_update(&self->time);
    MenuTween_update(&self->opacity);
    MenuTween_update(&self->x);
    MenuTween_update(&self->y);
}

/* There is no destructor: the copies share the UiLayout, and the LayoutSet calls this before it removes a layout. */
void AnimatedLayout_free(AnimatedLayout *self)
{
    Layout_clear(self->layout);
    UiLayout *layout = self->layout;
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
    self->layout = 0;
}

/* Shows or hides a part by its name. Showing one also shows the layout, with the parts that were not hidden. */
void AnimatedLayout_showPart(AnimatedLayout *self, const char *name, bool isShown)
{
    s32 part = Layout_findPicture(self->layout, name);
    if (part >= 0) {
        if (isShown)
            Layout_setPictureFlags(self->layout, part, SPRITE_ALWAYS);
        else
            Layout_clearPictureFlags(self->layout, part, SPRITE_ALWAYS);
        if (isShown)
            self->isShown = true;
    }
}

/* Shows or hides all parts. */
void AnimatedLayout_show(AnimatedLayout *self, bool isShown)
{
    if (isShown)
        Layout_setFlags(self->layout, SPRITE_ALWAYS);
    else
        Layout_clearFlags(self->layout, SPRITE_ALWAYS);
    self->isShown = isShown;
}

/* 1.0 is the color of the texture. */
void AnimatedLayout_setColor(AnimatedLayout *self, f32 red, f32 green, f32 blue)
{
    Layout_setColor(self->layout, red, green, blue);
}

/* Sets one part to a frame of its texture animation, mostly a digit. From then on no part follows the time in this. */
void AnimatedLayout_setPartFrame(AnimatedLayout *self, const char *part, f32 frame)
{
    Layout_setPictureTextureFrame(self->layout, Layout_findPictureOrFirst(self->layout, part), frame);
    self->animatesTexture = false;
}

void AnimatedLayout_setPriority(AnimatedLayout *self, s32 priority)
{
    Layout_setPriority(self->layout, priority);
}

/* ---- LayoutSet ------------------------------------------------------------------------------------------------------- */

void LayoutSet_construct_base(LayoutSet *self)
{
    u8 allocator[0x10];             /* not used, but retail has the space for it */
    PointCursor *cursor = (PointCursor *)_Znwj(sizeof(PointCursor));
    PointCursor_construct(cursor);
    self->cursor = cursor;
    AnimatedLayoutList *list = (AnimatedLayoutList *)_Znwj(sizeof(AnimatedLayoutList));
    ListNode *head = (ListNode *)malloc(sizeof(ListNode));
    if (!head)
        head = (ListNode *)malloc_alloc_oom_malloc(sizeof(ListNode));
    self->layouts = list;
    list->head = head;
    head->next = head;
    head->prev = head;
}

void LayoutSet_construct(LayoutSet *self)
{
    u8 allocator[0x10];
    PointCursor *cursor = (PointCursor *)_Znwj(sizeof(PointCursor));
    PointCursor_construct(cursor);
    self->cursor = cursor;
    AnimatedLayoutList *list = (AnimatedLayoutList *)_Znwj(sizeof(AnimatedLayoutList));
    AnimatedLayoutList_construct(list, allocator);
    self->layouts = list;
}

static inline __attribute__((always_inline)) void destructSet(LayoutSet *self)
{
    for (ListIterator i = self->layouts->begin(); i != self->layouts->end(); i++)
        AnimatedLayout_free(&*i);
    AnimatedLayoutList *list = self->layouts;
    if (list) {
        AnimatedLayoutList_destruct(list);
        _ZdlPv(list);
    }
    PointCursor *cursor = self->cursor;
    if (cursor) {
        PointCursor_destruct(cursor);
        _ZdlPv(cursor);
    }
}

void LayoutSet_destruct_base(LayoutSet *self)
{
    destructSet(self);
}

void LayoutSet_destruct(LayoutSet *self)
{
    destructSet(self);
}

/* Once in each frame: gives all layouts the state of this frame and hides those that are not shown. Then it moves the
 * cursor, which also reads the controller, and draws it. */
void LayoutSet_draw(LayoutSet *self)
{
    for (ListIterator i = self->layouts->begin(); i != self->layouts->end(); i++) {
        if (i.at()->layout.isShown) {
            UiLayout *layout = i.at()->layout.layout;
            f32 time = i.at()->layout.time.value;
            f32 length = layout->data->length;
            if (time < 0.0f)
                time += length - 1.0f;
            if (i.at()->layout.animatesPlace)
                Layout_setPlaceFrame(layout, time);
            if (i.at()->layout.animatesOpacity)
                Layout_setOpacityFrame(layout, time);
            if (i.at()->layout.animatesScale)
                Layout_setScaleFrame(layout, time, 1.0f, 1.0f);
            if (i.at()->layout.animatesTexture)
                Layout_setTextureFrame(layout, time);
            if (i.at()->layout.hasOpacity)
                Layout_setOpacity(i.at()->layout.layout, i.at()->layout.opacity.value, 0);
            f32 x = i.at()->layout.x.value;
            Layout_setOffset(layout, x, i.at()->layout.y.value);
        } else {
            Layout_clearFlags(i.at()->layout.layout, SPRITE_ALWAYS | SPRITE_ONCE);
        }
    }
    PointCursor_update(self->cursor);
    PointCursor_draw(self->cursor);
}

/* Frees all layouts; the set can be filled again. */
void LayoutSet_clear(LayoutSet *self)
{
    for (ListIterator i = self->layouts->begin(); i != self->layouts->end(); i++)
        AnimatedLayout_free(&*i);
    AnimatedLayoutList_clear(self->layouts);
}

/* Makes a layout at the end of the list and returns it. A name can be there twice; the first one is found then. */
AnimatedLayout *LayoutSet_add(LayoutSet *self, const simd::Octaword *name, void *data, s32 layer)
{
    self->layouts->push_back(AnimatedLayout(name, data, layer));
    return &self->layouts->back();
}

/* Frees the first layout with this name. */
void LayoutSet_remove(LayoutSet *self, const simd::Octaword &name)
{
    for (ListIterator i = self->layouts->begin(); i != self->layouts->end(); i++) {
        AnimatedLayout *layout = &*i;
        if (same(layout->name, name)) {
            AnimatedLayout_free(layout);
            self->layouts->erase(i);
            return;
        }
    }
}

AnimatedLayout *LayoutSet_find(LayoutSet *self, const simd::Octaword &name)
{
    for (ListIterator i = self->layouts->begin(); i != self->layouts->end(); i++) {
        AnimatedLayout *layout = &*i;
        if (same(layout->name, name))
            return layout;
    }
    return 0;
}

AnimatedLayout *LayoutSet_findText(LayoutSet *self, const char *text)
{
    simd::Octaword name;
    Octaword_fromText(&name, text);
    return LayoutSet_find(self, name);
}

void LayoutSet_show(LayoutSet *self, const char *text, bool isShown)
{
    simd::Octaword name;
    Octaword_fromText(&name, text);
    AnimatedLayout *layout = LayoutSet_find(self, name);
    if (layout)
        AnimatedLayout_show(layout, isShown);
}

void LayoutSet_showAll(LayoutSet *self, bool isShown)
{
    for (ListIterator i = self->layouts->begin(); i != self->layouts->end(); i++)
        AnimatedLayout_show(&*i, isShown);
}

/* Sets the opacity of all layouts for the moment. Animations of the opacity change it again in the next draw. */
void LayoutSet_setOpacity(LayoutSet *self, f32 opacity)
{
    for (ListIterator i = self->layouts->begin(); i != self->layouts->end(); i++)
        Layout_setOpacity((*i).layout, opacity, 0);
}

/* Once in each frame. */
void LayoutSet_update(LayoutSet *self)
{
    for (ListIterator i = self->layouts->begin(); i != self->layouts->end(); i++)
        AnimatedLayout_update(&*i);
}

/* Shows a layout and lets its animation run to the last frame, from where it is. Returns the layout, or null. */
AnimatedLayout *LayoutSet_play(LayoutSet *self, const char *name)
{
    AnimatedLayout *layout = LayoutSet_findText(self, name);
    if (layout) {
        AnimatedLayout_show(layout, true);
        f32 step = 1.0f;
        layout->time.target = layout->layout->data->length - step;
        layout->time.step = step;
    }
    return layout;
}

/* ---- The list: functions of std::list that the compiler did not put in their place ----------------------------------- */

void AnimatedLayoutList_clear(AnimatedLayoutList *self)
{
    ListNodeBase *node = self->head->next;
    while (node != self->head) {
        ListNodeBase *old = node;
        node = node->next;
        free(old);
    }
    ListNodeBase *head = self->head;
    head->next = head;
    head->prev = head;
}

void AnimatedLayoutList_construct(AnimatedLayoutList *self, void *)
{
    ListNode *head = (ListNode *)malloc(sizeof(ListNode));
    if (!head)
        head = (ListNode *)malloc_alloc_oom_malloc(sizeof(ListNode));
    self->head = head;
    head->next = head;
    head->prev = head;
}

void AnimatedLayoutList_destruct(AnimatedLayoutList *self)
{
    AnimatedLayoutList_clear(self);
    free(self->head);
}

/* The memory of `count` nodes, always one. */
void AnimatedLayoutList_deallocate(void *node, u32 count)
{
    if (count)
        free(node);
}

}
