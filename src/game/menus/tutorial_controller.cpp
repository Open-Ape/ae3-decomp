/*
 * The controller of the tutorial, and the tags of the texts that run it. See the header for the tags.
 *
 * The poses are in a std::map of GCC 3.2 and the tracks in a std::vector; the functions of both stand at the end of the file.
 * They are written out here, because the compiler expands other parts of them in place than retail does when it makes them
 * from the headers. Four functions of the entity need another option of the compiler and are in
 * tutorial_controller/TutoControllerEntity.cpp.
 */
#include "game/menus/tutorial_controller.h"
#include "m2c_ee_packed.h"

typedef simd::Octaword Name;
typedef ControllerPoses::Node Node;
typedef ControllerPoses::Entry Pose;

/* ---- std::string of GCC 3.2, as far as it is used here --------------------------------------------------------------- */

struct StringAllocator { StringAllocator() {} char pad; } __attribute__((aligned(16)));
struct StringStart { u32 length, capacity; s32 references; };       /* stands in front of the letters */
struct String;

/* An iterator of the map; also what its functions return. */
struct Iterator {
    Node *node;
    Iterator() {}
    Iterator(Node *node_) { node = node_; }
    Iterator(const Iterator &other) { node = other.node; }
};

/* What insert returns: where the entry is, and whether it is new. */
struct InsertResult {
    Iterator place;
    bool isNew;
    InsertResult(const Iterator &place_, const bool &isNew_) : place(place_), isNew(isNew_) {}
};

/* An iterator of the vector. */
struct TrackPlace {
    Track **place;
    explicit TrackPlace(Track **const &place_) : place(place_) {}
    Track *&operator*() const { return *place; }
    TrackPlace &operator++() { ++place; return *this; }
};
inline bool operator!=(const TrackPlace &a, const TrackPlace &b) { return a.place != b.place; }

struct NoFunction {};                   /* stands for the function that a loop calls; it has no data */

extern "C" {
extern const void *TutoControllerEntity_vtable[], *Entity_vtable[], *TextTagHandler_vtable[];
extern TutoControllerEntity *tutoController_instance;
extern u8 tutoController_isClosed;
extern Name tutoController_wantedMotion, tutoController_wantedPose;
extern simd::Vector tutoController_startPlace, tutoController_place, tutoController_basicAngles;
extern const char D_0072BFB4;           /* the zero at the end of a string */

void TutoControllerEntity_construct(TutoControllerEntity *, Name *name, u8 *isClosed);
void Entity_kill(Entity *);
void *_Znwj(u32);
void _ZdlPv(void *);
void operator_delete(void *);             /* delete */
s32 screenModels_delete(ControllerModel *);   /* deletes a model */
void phone_setSpeaker(Name speaker);

void ValueInterface_update(Track *);            /* moves it on by a frame */
void ValueInterface_drawDebug(Track *);            /* does nothing */
void ValueInterface_reqDst(Track *, u128 target, f32 seconds);
void ValueInterface_destruct(Track *);            /* destructor */

u32 strlen(const char *) throw();
s32 memcmp(const void *, const void *, u32);
void *memmove(void *, const void *, u32);
Name Octaword_fromText(const char *) throw();
void string_constructWithCString(String *, const char *text, const StringAllocator *) throw();    /* constructor */
void string_constructCopy(void *, const void *) throw();           /* copy */
void string_destruct(String *);                               /* destructor */
String &string_appendCharsN(String *, const char *, u32) throw(); /* append */
u32 string_findCharsN(const String *, const char *, u32 from, u32 length) throw();      /* find */
s32 string_compare(const Pose &, const Pose &) throw();      /* compares, like strcmp */
void string_Rep_M_dispose(StringStart *, StringAllocator *) throw();   /* frees the letters if nobody else has them */
void allocator_destruct_Char(StringAllocator *) throw();
void allocator_destruct_base_Char(void *) throw();

void *malloc(u32 size);          /* malloc; the second is for the case that it fails */
void *malloc_alloc_oom_malloc(u32 size);
void free(void *);             /* free */
void _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(Iterator *);         /* back to the node before */
void tree_rebalance(Node *added, Node *&root);               /* puts the tree in balance again */

/* the map */
Iterator ControllerPoses_find(ControllerPoses *, const Pose &name);
simd::Vector &ControllerPoses_at(ControllerPoses *, const Pose &name);
Iterator ControllerPoses_lowerBound(ControllerPoses *, const Pose &name) throw();
Iterator ControllerPoses_insertAt(ControllerPoses *, Iterator place, const Pose &) throw();
Iterator ControllerPoses_insertNode(ControllerPoses *, Node *child, Node *parent, const Pose &);
InsertResult ControllerPoses_insert(ControllerPoses *, const Pose &);
Node *ControllerPoses_createNode(ControllerPoses *, const Pose &);
void ControllerPose_copy(Pose *, const Pose &);
void ControllerPose_destruct(Pose *) throw();
void ControllerPoses_iterator(Iterator *, Node *);
void ControllerPoses_copyIterator(Iterator *, const Iterator *);
void ControllerPoses_clear(ControllerPoses *);
void ControllerPoses_freeHeader(ControllerPoses *);
void ControllerPoses_erase(ControllerPoses *, Node *);
void ControllerPoses_freeNode(Node *, s32 count);

/* the vector */
NoFunction TrackList_delete(TrackPlace first, TrackPlace last, NoFunction);
void TrackList_insert(TrackList *, TrackPlace, Track *const &);
Track **TrackList_moveUp(Track **first, Track **last, Track **end);
void TrackList_free(Track **, s32 count);
}

/* A string that ends by itself. */
struct String {
    char *letters;

    String(const char *text, const StringAllocator &allocator = StringAllocator()) { string_constructWithCString(this, text, &allocator); }
    String(const String &other) { string_constructCopy(this, &other); }
    ~String()
    {
        StringAllocator allocator;
        string_Rep_M_dispose((StringStart *)letters - 1, &allocator);
        allocator_destruct_Char(&allocator);
        allocator_destruct_base_Char(this);
    }
    u32 find(const char *text) const { return string_findCharsN(this, text, 0, strlen(text)); }
    String &append(const char *text) { return string_appendCharsN(this, text, strlen(text)); }
    const char *text() const
    {
        letters[((StringStart *)letters - 1)->length] = D_0072BFB4;
        return letters;
    }
} __attribute__((aligned(16)));

/* The same, but it ends with a call. */
struct OwnString {
    char *letters;
    OwnString(const char *text, const StringAllocator &allocator = StringAllocator()) { string_constructWithCString((String *)this, text, &allocator); }
    ~OwnString() { string_destruct((String *)this); }
} __attribute__((aligned(16)));

static inline String operator+(const String &a, const char *b)
{
    String sum(a);
    sum.append(b);
    return sum;
}

static inline bool operator<(const Pose &a, const Pose &b) { return string_compare(a, b) < 0; }

/* matching device: the comparison of the map as an object, as in the original header. */
struct Less { bool operator()(const Pose &a, const Pose &b) const { return a < b; } };

inline void *operator new(unsigned int, void *place) throw() { return place; }

/* ---- Small helpers --------------------------------------------------------------------------------------------------- */

/* A name seen as characters or as two halves. */
union NameData {
    char text[32];
    u128 halves[2];
};

static inline void clear(Name *name)
{
    name->lo = 0;
    /* matching device: the character view makes this store alias the others, which keeps the retail store order. */
    ((NameData *)name)->halves[1] = 0;
}

/* 1 if the four words are the same. */
static inline s32 equalHalf(u128 a, u128 b)
{
    u64 bits = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

/* The same, but the test of the inverted mask stays a real comparison. */
static inline s64 equalFirst(u128 a, u128 b)
{
    u64 bits = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inverted;
    /* matching device: keep the inversion separate so the comparison can pair with a stack store. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(bits));
    s64 result = 0;
    if (inverted == 0) {
        result = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

static inline bool isSame(const Name &a, const Name &b) { return equalFirst(a.lo, b.lo) && equalHalf(a.hi, b.hi); }

inline TextTagHandler::TextTagHandler() { vtable = TextTagHandler_vtable; }

static inline simd::Vector makeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    simd::Vector vector;
    vector.quad = m2c_ee_ppacw(zw, xy);
    return vector;
}

/* The angles as the map keeps them: a new entry gets no value. */
struct Angles {
    u128 bits;
    Angles() {}
};

static inline Angles noTurn()
{
    Angles angles;
    u128 zero;
    /* matching device: read the constant zero vector register, in place in the instruction order. */
    asm volatile("qmfc2 %0,$vf0" : "=r"(zero));
    angles.bits = zero;
    return angles;
}

template <class T> inline const T &smaller(const T &a, const T &b)
{
    if (b < a)
        return b;
    return a;
}

/* matching device: the comparison of two strings expanded in place, as retail has it only in this function. */
static inline bool isBefore(const Pose &a, const Pose &b)
{
    u32 length = ((StringStart *)a.name - 1)->length, other = ((StringStart *)b.name - 1)->length;
    s32 order = memcmp(a.name, b.name, smaller(length, other));
    if (order == 0)
        order = length - other;
    return order < 0;
}

/* A pose for insert, with a copy of the name. */
struct NewPose : Pose {
    NewPose(const Pose &pose, const Angles &angles_) { string_constructCopy(this, &pose); (Angles &)angles = angles_; }
    ~NewPose() { ControllerPose_destruct(this); }
};

/* matching device: iterators that are made by the functions of the map instead of in place. */
struct LastPlace {
    Node *node;
    LastPlace(Node *node_) { ControllerPoses_iterator((Iterator *)this, node_); }
    LastPlace(const LastPlace &other) { node = other.node; }
};

static inline LastPlace lastPlace(ControllerPoses *poses) { return LastPlace(poses->header); }

struct NextPlace {
    Node *node;
    NextPlace(const Iterator &other) { ControllerPoses_copyIterator((Iterator *)this, &other); }
    NextPlace(const NextPlace &other) { node = other.node; }
};

extern "C" Iterator ControllerPoses_insertAtNext(ControllerPoses *, NextPlace, const Pose &) asm("ControllerPoses_insertAt");

static inline Iterator insertAt(ControllerPoses *poses, Iterator place, const Pose &pose)
{
    return ControllerPoses_insertAtNext(poses, place, pose);
}

/* matching device: a method of the map that passes the place on, which copies it once more. */
static inline Iterator insertAtPlace(ControllerPoses *poses, Iterator place, const Pose &pose)
{
    return ControllerPoses_insertAt(poses, place, pose);
}

/* The angles of a pose. */
static inline Angles anglesOf(TutoControllerEntity *self, Name name)
{
    OwnString key((const char *)&name);
    const Pose &asPose = (const Pose &)key;
    if (ControllerPoses_find(&self->poses, asPose).node != Iterator(self->poses.header).node) {
        /* the index operator, expanded in place */
        Iterator i = ControllerPoses_lowerBound(&self->poses, asPose);
        if (i.node == lastPlace(&self->poses).node || isBefore(asPose, i.node->entry))
            i = insertAt(&self->poses, i, NewPose(asPose, Angles()));
        return (Angles &)i.node->entry.angles;
    }
    return noTurn();
}

static const f32 turnSeconds = 0.4f;

static inline const f32 &held(const f32 &value)
{
    const f32 *address = &value;
    /* matching device: keep the address of the constant in a register. */
    asm("" : "+r"(address));
    return *address;
}

static inline void turnTo(TutoControllerEntity *self, Name pose)
{
    if (self->turn) {
        Angles angles = anglesOf(self, pose);
        ValueInterface_reqDst(self->turn, angles.bits, held(turnSeconds));
    }
}

/* ---- Parts of std::vector that are expanded in place ----------------------------------------------------------------- */

static inline void *allocateBytes(u32 size)
{
    void *memory = malloc(size);
    if (0 == memory)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}

static inline Track **allocateTracks(u32 count)
{
    return 0 == count ? 0 : (Track **)allocateBytes(count * sizeof(Track *));
}

static inline void release(Track **first, u32 count)
{
    if (count != 0)
        free(first);
}

static inline Track **copyPointers(Track *const *first, Track *const *last, Track **to)
{
    memmove(to, first, sizeof(Track *) * (last - first));
    return to + (last - first);
}

static inline TrackPlace copy(TrackPlace first, TrackPlace last, TrackPlace to)
{
    return TrackPlace(copyPointers(first.place, last.place, to.place));
}

/* matching device: a struct as an argument is passed by its address; these declarations save the copy that C++ would make. */
extern "C" void tutoController_setMotionAt(const Name &) throw() asm("tutoController_setMotion");
extern "C" void tutoController_turnToAt(const Name &) throw() asm("tutoController_turnTo");

extern "C" {

/* ---- The controller -------------------------------------------------------------------------------------------------- */

/* There is at most one. */
TutoControllerEntity *TutoControllerEntity_create()
{
    if (tutoController_instance == NULL) {
        u128 empty[4];                  /* only the first two are the name */
        u8 *isClosed = &tutoController_isClosed;
        empty[2] = 0;
        empty[3] = 0;
        empty[0] = 0;
        empty[1] = 0;
        *isClosed = false;
        TutoControllerEntity_construct((TutoControllerEntity *)_Znwj(sizeof(TutoControllerEntity)), (Name *)empty, isClosed);
    }
    return tutoController_instance;
}

/* The update of the controller starts it. */
void tutoController_setMotion(Name motion)
{
    tutoController_wantedMotion = motion;
}

/* Takes the controller away at once. The flag would let it move back to its start first (TutoControllerEntity_update), but it is
 * set only after Entity_kill. */
void tutoController_close()
{
    TutoControllerEntity *self = tutoController_instance;
    if (self != NULL) {
        u128 unused[2];
        screenModels_delete(self->model);
        self->model = NULL;
        Entity_kill(self);
        tutoController_instance = NULL;
        tutoController_isClosed = true;
        u128 *motion = (u128 *)&tutoController_wantedMotion;
        motion[0] = 0;
        motion[1] = 0;
        unused[0] = 0;
        unused[1] = 0;
    }
}

/* Turns the controller to a pose. An unknown name gives the pose without a turn. */
void tutoController_turnTo(Name pose)
{
    tutoController_wantedPose = pose;
    TutoControllerEntity *self = tutoController_instance;
    if (self)
        turnTo(self, pose);
}

static inline void deleteTracks(Track **first, Track **last)
{
    TrackList_delete(TrackPlace(first), TrackPlace(last), NoFunction());
}

/* matching device: one body for both, always expanded, because retail has two copies of it. */
static inline __attribute__((always_inline)) void destroy(TutoControllerEntity *self, bool release)
{
    *(const void ***)self = TutoControllerEntity_vtable;
    deleteTracks(self->tracks.first, self->tracks.last);
    if (self->model)
        screenModels_delete(self->model);
    tutoController_instance = 0;
    ControllerPoses_clear(&self->poses);
    ControllerPoses_freeHeader(&self->poses);
    TrackList_free(self->tracks.first, self->tracks.limit - self->tracks.first);
    *(const void ***)self = Entity_vtable;
    if (release)
        _ZdlPv(self);
}

void TutoControllerEntity_destruct(TutoControllerEntity *self)
{
    destroy(self, false);
}

void TutoControllerEntity_delete(TutoControllerEntity *self)
{
    destroy(self, true);
}

/* Made by the compiler in retail: the constructors of the static objects of the file. */
void tutoController_initStatics(s32 isStart, s32 priority)
{
    if (((priority ^ 0xFFFF) | (isStart ^ 1)) == 0) {
        clear(&tutoController_wantedMotion);
        tutoController_startPlace = makeVector(0.0f, 30.0f, 200.0f, 0.0f);
        tutoController_place = makeVector(0.0f, 5.0f, 200.0f, 0.0f);
        tutoController_basicAngles = makeVector(0.0f, 3.14159274f, 0.0f, 0.0f);
        clear(&tutoController_wantedPose);
        textTagHandler = new TextTagHandler;
    }
}

void tutoController_runInitStatics()
{
    tutoController_initStatics(1, 0xFFFF);
}

void tutoController_runExitStatics()
{
    tutoController_initStatics(0, 0xFFFF);
}

/* ---- The tags of the texts ------------------------------------------------------------------------------------------- */

void TextTagHandler_onController(TextTagHandler *, Name tag)
{
    Name open, close;
    if (isSame(tag, open = *(const Name *)"open\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0")) {
        TutoControllerEntity_create();
    } else if (isSame(tag, close = *(const Name *)"close\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0")) {
        tutoController_close();
    } else {
        String text((const char *)&tag);
        if (text.find("rot") == 0) {
            tutoController_turnToAt(tag);
        } else {
            String motion = String("ui_3dpad_") + (const char *)&tag;
            tutoController_setMotionAt(Octaword_fromText(motion.text()));
        }
    }
}

void TextTagHandler_onSpeaker(TextTagHandler *, const Name *speaker)
{
    phone_setSpeaker(*speaker);
}

/* ---- std::vector<Track *>. Other entities with tracks use the same functions. ---------------------------------------- */

NoFunction TrackList_preDraw(TrackPlace first, TrackPlace last, NoFunction function)
{
    for (; first != last; ++first)
        ValueInterface_drawDebug(*first);
    return function;
}

NoFunction TrackList_update(TrackPlace first, TrackPlace last, NoFunction function)
{
    for (; first != last; ++first)
        ValueInterface_update(*first);
    return function;
}

/* Only the tracks. The list itself is freed by TrackList_free. */
NoFunction TrackList_delete(TrackPlace first, TrackPlace last, NoFunction function)
{
    for (; first != last; ++first) {
        Track *track = *first;
        if (track) {
            ValueInterface_destruct(track);
            operator_delete(track);
        }
    }
    return function;
}

void TrackList_free(Track **first, s32 count)
{
    if (count)
        free(first);
}

/* push_back. */
void TrackList_add(TrackList *self, Track *const &track)
{
    if (self->last != self->limit) {
        new (self->last) Track *(track);
        ++self->last;
    } else {
        TrackList_insert(self, TrackPlace(self->last), track);
    }
}

/* _M_insert_aux: puts a track before `place`. A full list gets twice the space. */
void TrackList_insert(TrackList *self, TrackPlace place, Track *const &track)
{
    if (self->last != self->limit) {
        new (self->last) Track *(self->last[-1]);
        ++self->last;
        Track *added = track;
        TrackList_moveUp(place.place, self->last - 2, self->last - 1);
        *place = added;
    } else {
        const u32 count = self->last - self->first;
        const u32 newCount = count != 0 ? 2 * count : 1;
        TrackPlace first(allocateTracks(newCount));
        TrackPlace last(first);
        last = copy(TrackPlace(self->first), place, first);
        new (last.place) Track *(track);
        ++last;
        last = copy(place, TrackPlace(self->last), last);
        release(self->first, self->limit - self->first);
        self->first = first.place;
        self->last = last.place;
        self->limit = first.place + newCount;
    }
}

/* copy_backward: moves the pointers so that they end at `end`. */
Track **TrackList_moveUp(Track **first, Track **last, Track **end)
{
    s32 count = last - first;
    Track **to = end - count;
    memmove(to, first, count * sizeof(Track *));
    return to;
}

/* ---- std::map<std::string, simd::Vector> ----------------------------------------------------------------------------- */

/* The node that is no pose: its parent is the root. */
void ControllerPoses_createHeader(ControllerPoses *self)
{
    self->header = 0;
    void *node = malloc(sizeof(Node));
    if (!node)
        node = malloc_alloc_oom_malloc(sizeof(Node));
    self->header = (Node *)node;
}

/* An empty tree. */
void ControllerPoses_initHeader(ControllerPoses *self)
{
    Node *header = self->header;
    header->color = 0;
    header->parent = 0;
    self->header->left = self->header;
    self->header->right = self->header;
}

void ControllerPoses_freeHeader(ControllerPoses *self)
{
    free(self->header);
}

void ControllerPoses_clear(ControllerPoses *self)
{
    if (self->count != 0) {
        ControllerPoses_erase(self, self->header->parent);
        self->count = 0;
        self->header->left = self->header;
        self->header->parent = 0;
        self->header->right = self->header;
    }
}

/* Frees a node and all below it. */
void ControllerPoses_erase(ControllerPoses *self, Node *node)
{
    while (node) {
        ControllerPoses_erase(self, node->right);
        Node *left = node->left;
        ControllerPose_destruct(&node->entry);
        ControllerPoses_freeNode(node, 1);
        node = left;
    }
}

void ControllerPoses_freeNode(Node *node, s32 count)
{
    if (count)
        free(node);
}

void ControllerPose_copy(Pose *self, const Pose &other)
{
    string_constructCopy(self, &other);
    self->angles = other.angles;
}

void ControllerPose_destruct(Pose *self)
{
    StringAllocator allocator;
    string_Rep_M_dispose((StringStart *)self->name - 1, &allocator);
    allocator_destruct_Char(&allocator);
    allocator_destruct_base_Char(self);
}

void ControllerPoses_iterator(Iterator *self, Node *node)
{
    self->node = node;
}

void ControllerPoses_copyIterator(Iterator *self, const Iterator *other)
{
    self->node = other->node;
}

/* The index operator: a name that is not there yet gets an entry whose angles have no value. */
simd::Vector &ControllerPoses_at(ControllerPoses *self, const Pose &name)
{
    Less less;
    Iterator i = ControllerPoses_lowerBound(self, name);
    if (i.node == Iterator(self->header).node || less(name, i.node->entry))
        i = insertAtPlace(self, i, NewPose(name, Angles()));
    return i.node->entry.angles;
}

/* The end if there is none. */
Iterator ControllerPoses_find(ControllerPoses *self, const Pose &name)
{
    Less less;
    Node *place = self->header;
    Node *node = self->header->parent;
    while (node) {
        if (!less(node->entry, name)) {
            place = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    Iterator i = Iterator(place);
    return (i.node == Iterator(self->header).node || less(name, i.node->entry)) ? Iterator(self->header) : i;
}

/* The first pose whose name is not before this one. */
Iterator ControllerPoses_lowerBound(ControllerPoses *self, const Pose &name)
{
    Node *place = self->header;
    Node *node = place->parent;
    while (node) {
        if (string_compare(node->entry, name) >= 0) {
            place = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return Iterator(place);
}

/* Inserts a pose in front of a place, if it belongs there, or else where it belongs. */
Iterator ControllerPoses_insertAt(ControllerPoses *self, Iterator place, const Pose &pose)
{
    Less less;
    if (place.node == self->header->left) {
        if (self->count > 0 && less(pose, place.node->entry))
            return ControllerPoses_insertNode(self, place.node, place.node, pose);
        else
            return ControllerPoses_insert(self, pose).place;
    } else if (place.node == self->header) {
        if (less(self->header->right->entry, pose))
            return ControllerPoses_insertNode(self, 0, self->header->right, pose);
        else
            return ControllerPoses_insert(self, pose).place;
    } else {
        Iterator before = place;
        _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(&before);
        bool isBetween;
        /* matching device: the assignment inside of the condition keeps the result as a byte. */
        if ((isBetween = (less(before.node->entry, pose) && less(pose, place.node->entry)))) {
            if (before.node->right == 0)
                return ControllerPoses_insertNode(self, 0, before.node, pose);
            else
                return ControllerPoses_insertNode(self, place.node, place.node, pose);
        } else
            return ControllerPoses_insert(self, pose).place;
    }
}

/* Inserts a pose if its name is not there yet. */
InsertResult ControllerPoses_insert(ControllerPoses *self, const Pose &pose)
{
    Less less;
    Node *parent = self->header;
    Node *node = self->header->parent;
    bool isBefore = true;
    while (node) {
        parent = node;
        isBefore = less(pose, node->entry);
        node = isBefore ? node->left : node->right;
    }
    Iterator i = Iterator(parent);
    if (isBefore) {
        if (i.node == Iterator(self->header->left).node)
            return InsertResult(ControllerPoses_insertNode(self, node, parent, pose), true);
        else
            _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(&i);
    }
    if (less(i.node->entry, pose))
        return InsertResult(ControllerPoses_insertNode(self, node, parent, pose), true);
    return InsertResult(i, false);
}

/* A new node with a copy of the pose. */
static inline Node *createNode(const Pose &pose)
{
    void *memory = malloc(sizeof(Node));
    if (0 == memory)
        memory = malloc_alloc_oom_malloc(sizeof(Node));
    Node *node = (Node *)memory;
    Pose *to = &node->entry;
    if (to)
        ControllerPose_copy(to, pose);
    return node;
}

Node *ControllerPoses_createNode(ControllerPoses *, const Pose &pose)
{
    return createNode(pose);
}

/* Puts a new node below `parent`: on the left if `child` is given or the pose is before it, otherwise on the right. */
Iterator ControllerPoses_insertNode(ControllerPoses *self, Node *child, Node *parent, const Pose &pose)
{
    Node *node;
    if (parent == self->header || child != 0 || pose < parent->entry) {
        node = createNode(pose);
        parent->left = node;
        if (parent == self->header) {
            self->header->parent = node;
            self->header->right = node;
        } else if (parent == self->header->left)
            self->header->left = node;
    } else {
        node = ControllerPoses_createNode(self, pose);
        parent->right = node;
        if (parent == self->header->right)
            self->header->right = node;
    }
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    tree_rebalance(node, self->header->parent);
    ++self->count;
    return Iterator(node);
}

}
