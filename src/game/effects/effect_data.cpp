/*
 * The descriptions of the effects: starts and ends the effect system, reads the XML files with the settings of effects, and
 * keeps all descriptions in the library, where the rest of the game finds them by name. The classes of the parameters, through
 * which the settings are read, stand at the end.
 */
#include "game/effects/effect_data.h"
#include "game/effects/emitter.h"

extern "C" {
char *strncpy(char *, const char *, u32);
void effectErrors_add(const char *format, ...);    /* puts a message for the developers into a list */

void Matrix_splitScale(Matrix *axes, simd::Vector *scale, const Matrix *from); /* takes a matrix apart */
void *malloc_alloc_allocate(u32 size);  /* MallocMemory::allocate */
void _ZN10SearchPathC1Ev(SearchPath *);   /* makes and destroys an empty search path */
void _ZN10SearchPathD1Ev(SearchPath *);
s32 XmlReader_parse(struct XmlParser *, const char *text, s32 size, s32 isLast);
}

/* The constructors of three kinds of parameters (parameter.h); other files call them. */

/* matching device: the fields are copied through the object that holds the array, so they are addressed from it. */
template <int number> inline void CurveParameter::setSwitch(const ByteParameter &from)
{
    switches[number].name = from.name;
    switches[number].unknown_30 = from.unknown_30;
    switches[number].unknown_34 = from.unknown_34;
    switches[number].value = from.value;
    switches[number].min = from.min;
    switches[number].max = from.max;
    switches[number].step = from.step;
    switches[number].initial = from.initial;
}

inline CurveParameter::CurveParameter(const simd::Octaword &text, EffectCurve *target)
    : Parameter(text), function(EffectName("func"))
{
    function.curve = target;
    setSwitch<0>(ByteParameter(EffectName("rev T"), &target->reverseTime.on, 0, 1, 1, false));
    setSwitch<1>(ByteParameter(EffectName("rev T'"), &target->reverseValue.on, 0, 1, 1, false));
    setSwitch<2>(ByteParameter(EffectName("offset"), &target->offset.on, 0, 1, 1, false));
}

inline void TimeFloatParameter::setFirstLimit(const FloatParameter &from)
{
    limits[0].name.lo = from.name.lo;
    limits[0].name.hi = from.name.hi;
    limits[0].unknown_30 = from.unknown_30;
    limits[0].unknown_34 = from.unknown_34;
    limits[0].value = from.value;
    limits[0].min = from.min;
    limits[0].max = from.max;
    limits[0].step = from.step;
    limits[0].initial = from.initial;
}

/* matching device: each limit is written as the first one of an object that is moved by i limits. */
inline TimeFloatParameter::TimeFloatParameter(const simd::Octaword &text, TimeFloat *target, f32 min, f32 max, f32 step,
                                              f32 standard)
    : TimeParameter(text), value(target)
{
    for (s32 i = 0; i < 4; i++) {
        u32 shifted = (u32)this + i * sizeof(FloatParameter);
        const LimitName *names = TimeFloatParameter_limits;
        const char *limit = (&TimeFloatParameter_limits->name)[i * 2];
        ((TimeFloatParameter *)shifted)->setFirstLimit(
            LimitParameter(EffectName(limit), target, names[i].number, min, max, step, standard));
    }
    curve[0] = CurveParameter(EffectName("func"), &target->curve);
}

inline void TimeVectorParameter::setFirstLimit(const FloatParameter &from)
{
    limits[0].name.lo = from.name.lo;
    limits[0].name.hi = from.name.hi;
    limits[0].unknown_30 = from.unknown_30;
    limits[0].unknown_34 = from.unknown_34;
    limits[0].value = from.value;
    limits[0].min = from.min;
    limits[0].max = from.max;
    limits[0].step = from.step;
    limits[0].initial = from.initial;
}

inline TimeVectorParameter::TimeVectorParameter(const simd::Octaword &text, TimeVector *target, f32 min, f32 max, f32 step,
                                                f32 standard)
    : TimeParameter(text), value(target)
{
    for (s32 i = 0; i < 16; i++) {
        f32 lowest = min, highest = max, stepSize = step;
        if (TimeVectorParameter_limits[i].isW) {
            lowest = 0.0f;
            highest = 1.0f;
            stepSize = 0.01f;
        }
        u32 shifted = (u32)this + i * sizeof(FloatParameter);
        const char *limit = (&TimeVectorParameter_limits->name)[i * 3];
        ((TimeVectorParameter *)shifted)->setFirstLimit(
            LimitParameter(EffectName(limit), target, TimeVectorParameter_limits[i].number, lowest, highest, stepSize, standard));
    }
    for (s32 i = 0; i < 4; i++)
        curve[i] = CurveParameter(EffectName("func"), &target->curves.lane[i]);
}

/* Functions of the two lists. They do what the functions of List (list.h) do; the compiler had kept them as functions of their
 * own. They stand at the end of this file. */
extern "C" {
void EffObjectList_construct(EffObjectList *self, const ListAllocator &allocator);
void EffObjectList_destruct(EffObjectList *self);
EffObjectList::Node *EffObjectList_makeNode(EffObjectList *self, EffObject *const &effect);
void EffObjectList_freeNode(EffObjectList::Node *node, u32 count);
EffObjectList::iterator EffObjectList_erase(EffObjectList *self, EffObjectList::iterator position);
void ListAllocator_destruct(ListAllocator *self);
void ElementList_clear(ElementList *self);
ElementList::Node *ElementList_makeNode(List<Element *> *self, Element *const &element);
void ElementList_freeNode(ElementList::Node *node, u32 count);
}

/* matching device: where List::insertFrom and List::eraseWith get their nodes from. CalledNodes calls the function that gets the
 * memory, MadeNodes the one that makes the whole node; the original does either, depending on the size of the caller. */
struct CalledNodes {
    static EffObjectList::Node *make(EffObjectList *, EffObject *const &effect)
    {
        EffObjectList::Node *added = (EffObjectList::Node *)malloc_alloc_allocate(sizeof(EffObjectList::Node));
        constructValue(&added->value, effect);
        return added;
    }
    static void release(EffObjectList *, EffObjectList::Node *old) { EffObjectList_freeNode(old, 1); }
};

struct MadeNodes {
    static ElementList::Node *make(List<Element *> *self, Element *const &added) { return ElementList_makeNode(self, added); }
    static EffObjectList::Node *make(EffObjectList *self, EffObject *const &added) { return EffObjectList_makeNode(self, added); }
};

/* The vector with 0 in some of its lanes. The bits are those of the vector unit's instructions in this compiler. */
enum { X_LANE = 1, Y_LANE = 2, Z_LANE = 4, W_LANE = 8 };
#define withoutLanes(v, lanes) __builtin_mips5900_vsub(lanes, v, v, v)

/*
 * Reads an XML text and calls a virtual function for each tag and each piece of text (XmlReader_construct_base and following, on top of
 * the library expat). The functions of this base do nothing.
 */
struct XmlParser {
    void *parser;               /* 0x04 */

    XmlParser();
    virtual ~XmlParser();
    virtual void onStartTag(const char *tag, const char **attributes);
    virtual void onEndTag(const char *tag);
    virtual void onText(const char *text, s32 length);
    virtual void onComment();
    virtual void onInstruction();       /* probably: <? ... ?> */
};

/*
 * Fills an EffObject from an .efx file:
 *
 *   <Efx version="1.04">
 *     <EffObject name="...">                          the effect
 *       <DevInfo> <BgColorR>0.5</BgColorR> ...        settings of the editor: each value is the text in a tag of its own
 *       <Common> <TotalTime>1.0</TotalTime> ...       settings of the whole effect
 *       <Element name="..." class="SpriteEmitter">    one part of the effect; its settings are tags in it
 *
 * (The names of the attributes are guesses: the reader goes by their order.)
 */
struct EfxReader : XmlParser {
    EffObject *effect;          /* 0x08 */
    Element *element;           /* 0x0C: whose settings are being read, or 0 */
    simd::Octaword tag;         /* 0x10: the tag that was opened last */
    s32 *errors;                /* 0x30: where failures would be noted; nothing does it */
    bool inCommon;              /* 0x34 */
    bool inDevInfo;             /* 0x35 */

    EfxReader(EffObject *into, s32 *failures) : effect(into), element(0), tag(Octaword_fromText(""))
    {
        errors = failures;
        inCommon = false;
        inDevInfo = false;
        *failures = 0;
    }
    virtual ~EfxReader() {}
    virtual void onStartTag(const char *tag, const char **attributes);
    virtual void onEndTag(const char *tag);
    virtual void onText(const char *text, s32 length);
};

/*
 * Makes the heap, the textures, the library of descriptions and the slots for running effects. Called once by effects_initialize,
 * when the game starts.
 */
s32 effects_start(EffectHost *host)
{
    effects_enabled = true;
    effects_hidden = false;
    effects_paused = false;
    effects_playingCount = 0;
    effects_elementCount = 0;
    effects_particleCount = 0;
    if (!host)
        return EFFECT_FAILED;

    effects_host = host;
    effectHeap_create(host->heapSize());
    EffectGraphics *graphics = host->graphics();
    effects_graphics = graphics;
    if (!graphics)
        return EFFECT_FAILED;
    EffectGraphics_start(graphics);
    effects_library = new EfxLibrary;
    effects_slots = new RunningEffects;
    effects_running = true;
    return 0;
}

/* Takes everything back in the opposite order. Called when all systems of the game end (game_unloadStaticData). */
s32 effects_stop()
{
    if (effects_slots) {
        delete effects_slots;
        effects_slots = 0;
    }
    if (effects_library) {
        delete effects_library;
        effects_library = 0;
    }
    if (effects_graphics) {
        EffectGraphics_stop(effects_graphics);
        delete effects_graphics;
        effects_graphics = 0;
    }
    effectHeap_destroy();
    effects_running = false;
    return 0;
}

EffectPlacement::EffectPlacement(const Matrix &from)
{
    Matrix_splitScale(&matrix, &scale, &from);
    matrix.row[3] = withW(matrix.row[3], 1.0f);
}

void EffectPlacement_setMatrix(EffectPlacement *self, const Matrix *from)
{
    Matrix_splitScale(&self->matrix, &self->scale, from);
    self->matrix.row[3] = withW(self->matrix.row[3], 1.0f);
}

EffectPlacement::EffectPlacement(u128 position, simd::Vector direction, u128 size)
{
    scale = size;
    Matrix_fromYAxis(&matrix, direction, position);
}

/* The matrix with the size in it: for drawing. */
void EffectPlacement_getMatrix(const EffectPlacement *self, Matrix *out)
{
    Matrix size;
    /* matching device: read as an integer, so that the vector unit gets it from a register of the processor. */
    Vec scale = (Vec)*(volatile const u128 *)&self->scale;
    Vec z = withoutLanes(scale, X_LANE | Y_LANE | W_LANE);
    Vec x = withoutLanes(scale, Y_LANE | Z_LANE | W_LANE);
    Vec y = withoutLanes(scale, X_LANE | Z_LANE | W_LANE);
    size.row[0] = x;
    size.row[1] = y;
    size.row[2] = z;
    size.row[3] = vecUnit;
    *out = self->matrix * size;
}

/*
 * Registers the seven values and sets them to their defaults.
 * matching device, in all constructors of settings: the calls are one expression with commas, so that each name keeps a place of
 * its own on the stack until the end.
 */
EfxDevInfo::EfxDevInfo()
{
    f32 colorStep = 1.0f / 255.0f;
    EfxDevInfo_setDefaults(this);

    ParameterSet_add(this, new FloatParameter(EffectName("BgColorR"), &backgroundRed, 0.0f, 1.0f, colorStep, 0.5f)),
    ParameterSet_add(this, new FloatParameter(EffectName("BgColorG"), &backgroundGreen, 0.0f, 1.0f, colorStep, 0.5f)),
    ParameterSet_add(this, new FloatParameter(EffectName("BgColorB"), &backgroundBlue, 0.0f, 1.0f, colorStep, 0.5f)),
    ParameterSet_add(this, new ByteParameter(EffectName("DispBG"), &showBackground, 0, 1, 1, true)),
    ParameterSet_add(this, new ByteParameter(EffectName("DispGrid"), &showGrid, 0, 1, 1, true)),
    ParameterSet_add(this, new ByteParameter(EffectName("DispCenter"), &showCenter, 0, 1, 1, true)),
    ParameterSet_add(this, new ByteParameter(EffectName("DispBound"), &showBounds, 0, 1, 1, false));
}

void EfxDevInfo_setDefaults(EfxDevInfo *self)
{
    self->backgroundRed = 0.5f;
    self->backgroundGreen = 0.5f;
    self->backgroundBlue = 0.5f;
    self->showBackground = true;
    self->showGrid = true;
    self->showCenter = true;
    self->showBounds = false;
}

/* Registers all settings of the tag "Common" with their ranges and defaults. */
EfxCommon::EfxCommon() : boundingRadius(10.0f), boundingHeight(0.0f)
{
    f32 field = effects_secondsPerField;
    f32 longest = field * 999.0f;
    f32 step = field * 1.0f;
    f32 standard = field * 60.0f;

    ParameterSet_add(this, new FloatParameter(EffectName("TotalTime"), &totalTime, field, longest, step, standard)),
    ParameterSet_add(this, new FloatParameter(EffectName("Loop"), &loops, 0.0f, 999.0f, 1.0f, 1.0f)),
    ParameterSet_add(this, new ByteParameter(EffectName("LoopBehav"), &loopBehavior, 0, 3, 1, LOOP_OVERLAPS)),
    ParameterSet_add(this, new ByteParameter(EffectName("Dynamic"), &dynamic, 0, 1, 1, false)),
    ParameterSet_add(this, new ByteParameter(EffectName("ForceFront"), &forceFront, 0, 1, 1, false)),
    ParameterSet_add(this, new TimeFloatParameter(EffectName("Tracker"), &tracker, 0.0f, 5.0f, 0.01f, 1.0f)),
    ParameterSet_add(this, new FloatParameter(EffectName("Quantize"), &quantize, 0.0f, 10.0f, 0.01f, 0.0f)),
    ParameterSet_add(this, new TimeVectorParameter(EffectName("Scale"), &scale, 0.0f, 10.0f, 0.01f, 1.0f)),
    ParameterSet_add(this, new FloatParameter(EffectName("LodThre"), &lodThreshold, 0.0f, 1.0f, 0.001f, 0.0f)),
    ParameterSet_add(this, new FloatParameter(EffectName("BndSphere"), &boundingRadius.value, 0.0f, 300.0f, 1.0f, 10.0f)),
    ParameterSet_add(this, new FloatParameter(EffectName("BndOffsY"), &boundingHeight.value, -100.0f, 100.0f, 1.0f, 0.0f)),
    ParameterSet_add(this, new ByteParameter(EffectName("ForceTerm"), &loopBehavior, 0, 1, 1, LOOP_OVERLAPS));
}

/* An empty description; the reader fills it. */
EffObject::EffObject(s32 owner) : name(Octaword_fromText(""))
{
    version = efx_parseVersion("1.04");
    group = owner;
    elements = new ElementList;
}

/* Also deletes the elements. */
EffObject::~EffObject()
{
    ElementList *old = elements;
    if (old) {
        ElementList_destruct(old);
        operator delete(old);
    }
}

u32 EffObject_elementCount(EffObject *self)
{
    return self->elements->size();
}

/* Called with each element whose settings have been read. */
void EffObject_addElement(EffObject *self, Element *element)
{
    self->elements->add(element);
}

Element *EffObject_getElement(EffObject *self, s32 number)
{
    ElementList::iterator it = self->elements->begin();
    while (number > 0) {
        it++;
        number--;
    }
    return *it;
}

Element *EffObject_findElement(EffObject *self, const simd::Octaword *name)
{
    return self->elements->find(*name);
}

/* Called in each field for the elements of a playing effect whose birth time has come (RunningEffect_startElements). */
RunningElement *EffObject_startElement(EffObject *self, RunningEffect *effect, s32 number)
{
    Element *element = EffObject_getElement(self, number);
    if (!element)
        return 0;
    if (element->settings.mask.on || (bool)(element->hidden & 1))
        return 0;
    return element->start(effect);
}

/*
 * Reads an .efx file that lies in memory. The reader fills the object and adds the elements; then the parameters of the common
 * settings are not needed any more, and each element gets its texture.
 */
s32 EffObject_parse(EffObject *self, const char *text, s32 size)
{
    s32 errors;
    EfxReader reader(self, &errors);
    XmlReader_parse(&reader, text, size, true);
    if (errors & EFFECT_FAILED)
        return EFFECT_FAILED;
    ParameterSet_clear(&self->common);
    return self->elements->load();
}

s32 EffObject_readCommon(EffObject *self, const simd::Octaword *name, ParameterText *text)
{
    s32 found = ParameterSet_read(&self->common, name, text);
    s32 failure;
    /* matching device: failure = found ? 0 : EFFECT_FAILED, chosen by movz. */
    asm("move %0,$0\n\tmovz %0,%1,%2" : "=&r"(failure) : "r"(EFFECT_FAILED), "r"(found));
    return failure ? EFFECT_FAILED : 0;
}

/*
 * The constructor of EfxLibrary: empty search paths, an empty list and the empty description.
 * matching device: the compiler makes two copies of each constructor. In the first one it had put the list together in place, in
 * the second it had called the constructor of the list. From one source it does the same in both, so they are written out here.
 */
extern "C" void EfxLibrary_construct_base(EfxLibrary *self)
{
    EfxLibrary::Contents *contents = (EfxLibrary::Contents *)operator new(sizeof(EfxLibrary::Contents));
    _ZN10SearchPathC1Ev(&contents->effectPath);
    _ZN10SearchPathC1Ev(&contents->texturePath);
    ListAllocator allocator;
    EffObjectList::Node *end = (EffObjectList::Node *)malloc_alloc_allocate(sizeof(EffObjectList::Node));
    self->contents = contents;
    contents->effects.node = end;
    end->next = end;
    end->previous = end;
    effects_empty = new EffObject(EFFECTS_STATIC);
}

void EfxLibrary_construct(EfxLibrary *self)
{
    EfxLibrary::Contents *contents = (EfxLibrary::Contents *)operator new(sizeof(EfxLibrary::Contents));
    _ZN10SearchPathC1Ev(&contents->effectPath);
    _ZN10SearchPathC1Ev(&contents->texturePath);
    {
        ListAllocator allocator;
        EffObjectList_construct(&contents->effects, allocator);
        ListAllocator_destruct(&allocator);
    }
    self->contents = contents;
    effects_empty = new EffObject(EFFECTS_STATIC);
}

EfxLibrary::~EfxLibrary()
{
    if (effects_empty) {
        delete effects_empty;
        effects_empty = 0;
    }
    EfxLibrary_clear(this);
    Contents *old = contents;
    if (old) {
        EffObjectList_destruct(&old->effects);
        _ZN10SearchPathD1Ev(&old->texturePath);
        _ZN10SearchPathD1Ev(&old->effectPath);
        operator delete(old);
    }
}

EffObject *EfxLibrary_getEmpty(EfxLibrary *)
{
    return effects_empty;
}

/* Adds an empty description. Not used by the game: probably the command "new" of the effects editor. */
EffObject *EfxLibrary_addUnnamed(EfxLibrary *self)
{
    EffObject *effect = new EffObject(EFFECTS_STATIC);
    effect->name = Octaword_fromText("unnamed");
    EffObjectList &effects = self->contents->effects;
    effects.insertFrom<CalledNodes>(effects.end(), effect);
    /* matching device: the answer is read from the variable that push_back took by reference. */
    return *(EffObject *volatile *)&effect;
}

/* Called for each .efx file of a pack (effects_readPack) and for single files (effects_loadFile). */
EffObject *EfxLibrary_add(EfxLibrary *self, const char *text, s32 size, s32 group)
{
    EffObject *effect = new EffObject(group);
    if (EffObject_parse(effect, text, size) & EFFECT_FAILED) {
        effectErrors_add("Error: failed to analyze EFX.");
        delete effect;
        return 0;
    }
    EffObjectList &effects = self->contents->effects;
    effects.insertFrom<MadeNodes>(effects.end(), effect);
    return effect;
}

/* Deletes one description; EFFECT_FAILED if it is not in the library. Not used by the game. */
s32 EfxLibrary_remove(EfxLibrary *self, EffObject *effect)
{
    for (EffObjectList::iterator it = self->contents->effects.begin(); it != self->contents->effects.end(); it++) {
        EffObject *found = *it;
        if (found == effect) {
            delete found;
            self->contents->effects.eraseWith<CalledNodes>(it);
            return 0;
        }
    }
    return EFFECT_FAILED;
}

s32 EfxLibrary_clear(EfxLibrary *self)
{
    EfxLibrary_removeGroup(self, EFFECTS_ALL);
    self->contents->effects.clear();
    return 0;
}

/* Called when a pack of files is given back (effects_unloadPacks), after the effects of its group have been ended. */
s32 EfxLibrary_removeGroup(EfxLibrary *self, s32 group)
{
    for (EffObjectList::iterator it = self->contents->effects.begin(); it != self->contents->effects.end(); it++) {
        EffObject *&effect = *it;
        if (effect && (group == EFFECTS_ALL || effect->group == group)) {
            delete effect;
            effect = 0;
            it = EffObjectList_erase(&self->contents->effects, it);
            it--;
        }
    }
    return 0;
}

/* Called for each effect that starts (RunningEffects_play). */
EffObject *EfxLibrary_find(EfxLibrary *self, const simd::Octaword *name)
{
    EfxLibrary::Contents *contents = self->contents;
    EffObjectList::iterator it;
    for (it = contents->effects.begin(); it != contents->effects.end(); it++) {
        EffObject *effect = *it;
        if (effect && sameNames(effect->name, *name))
            return effect;
        /* matching device: the end of the list is read again for each step. */
        asm volatile("" : "+r"(contents));
    }
    return 0;
}

/* Not used by the game. */
u32 EfxLibrary_count(EfxLibrary *self)
{
    return self->contents->effects.size();
}

SearchPath *EfxLibrary_effectPath(EfxLibrary *self)
{
    return &self->contents->effectPath;
}

SearchPath *EfxLibrary_texturePath(EfxLibrary *self)
{
    return &self->contents->texturePath;
}

/* A version has the form "1.04". */
s32 efx_parseVersion(const char *text)
{
    return (text[0] - '0') * 100 + (text[2] - '0') * 10 + (text[3] - '0');
}

/* The names of the tags and classes in the files, as constants of the function in which they stand. */
struct TagName {
    char text[32];
} __attribute__((aligned(16)));

#define TAG(type, text) (*({ static const TagName name = { text }; (const type *)&name; }))

/*
 * The tag that closes, for onEndTag. The comparison does the same as sameNames.
 * matching device: the empty statements use each answer after its test, so the compiler does not merge test and branch.
 */
struct ClosedTag : simd::Octaword {
    ClosedTag(const ClosedTag &other) { *this = other; }

    static s32 sameHalf(u128 a, u128 b)
    {
        VecWords equal = __builtin_mips5900_pceqw((VecWords)a, (VecWords)b);
        u128 packed = (u128)__builtin_mips5900_ppach((VecHalves)(u128)0, (VecHalves)equal);
        u64 bits = packed;
        s32 answer;
        asm("nor %0,$0,%1" : "=r"(answer) : "r"(bits));
        answer = (u32)answer < 1;
        return answer;
    }
    int operator==(ClosedTag name) const
    {
        s32 low;
        return (low = sameHalf(lo, name.lo)) != 0 && ({
            u128 half = name.hi;
            asm("" : "+r"(half) : "r"(low));
            s32 high = sameHalf(hi, half);
            s32 same = high != 0;
            asm("" : "+r"(same) : "r"(high));
            same;
        });
    }
};
static inline const ClosedTag &same(const ClosedTag &name) { return name; }
extern "C" ClosedTag closedTag(const char *text) asm("Octaword_fromText");
#define CLOSED(text) same(ClosedTag(TAG(ClosedTag, text)))

/* A name in onStartTag. The comparison does the same as sameNames. */
struct OpenedTag {
    s128 lo, hi;

    static s64 sameLow(s128 a, s128 b)
    {
        VecWords equal = __builtin_mips5900_pceqw((VecWords)a, (VecWords)b);
        u128 packed = (u128)__builtin_mips5900_ppach((VecHalves)(u128)0, (VecHalves)equal);
        u64 bits = packed;
        u64 different;
        asm("nor %0,$0,%1" : "=r"(different) : "r"(bits));
        s64 same = 0;
        if (different == 0) {
            same = 1;
            bits = 0;   /* matching device: defers the test for zero */
        }
        return same;
    }
    s32 operator==(const OpenedTag &name) const { return sameLow(lo, name.lo) && sameHalf(hi, name.hi); }
};
extern "C" void nameInto(OpenedTag *place, const char *text) asm("Octaword_fromText");
static inline s32 isTag(s128 low, s128 high, const OpenedTag &name)
{
    return OpenedTag::sameLow(low, name.lo) && sameHalf(high, name.hi);
}

/*
 * Called by expat for each tag that opens. attributes is the usual list of expat: name, value, name, value ... The reader does
 * not look at the names: the value of the first one is the name of the element or effect or the version, that of the second
 * one the class of the element.
 */
void EfxReader::onStartTag(const char *text, const char **attributes)
{
    /* matching device: the places of all names on the stack. Several names use the same place one after the other. NAME_AT makes
     * a name from a text in a place; COPY_AT puts a constant into place j and from there into place i. */
    OpenedTag at[10];
#define NAME_AT(i, text) (nameInto(&at[i], text), *(const simd::Octaword *)&at[i])
#define COPY_AT(i, j, text) (at[j] = TAG(OpenedTag, text), at[i] = at[j], at[i])

    NAME_AT(0, text);
    *(OpenedTag *)&tag = at[0];
    s128 high = at[0].hi;
    if (isTag(tag.lo, tag.hi, COPY_AT(0, 1, "Element"))) {
        NAME_AT(2, attributes[3]);
        if (at[2] == COPY_AT(3, 4, "SpriteEmitter"))
            element = new SpriteEmitter(NAME_AT(5, attributes[1]));
        NAME_AT(5, attributes[3]);
        if (at[5] == COPY_AT(4, 3, "PolylineEmitter")) {
            element = new PolylineEmitter(NAME_AT(2, attributes[1]));
        } else {
            NAME_AT(2, attributes[3]);
            if (at[2] == COPY_AT(6, 7, "CylinderEmitter"))
                element = new CylinderEmitter(NAME_AT(8, attributes[1]));
        }
        return;
    }
    if (isTag(tag.lo, high, COPY_AT(8, 7, "EffObject"))) {
        EffObject *target = effect;
        target->name = NAME_AT(6, attributes[1]);
        element = 0;
        return;
    }
    if (isTag(tag.lo, high, COPY_AT(6, 5, "Efx"))) {
        EffObject *target = effect;
        target->version = efx_parseVersion(attributes[1]);
        return;
    }
    s128 low = tag.lo;
    if (isTag(low, high, COPY_AT(4, 3, "Common")))
        inCommon = true;
    else if (isTag(low, high, COPY_AT(2, 9, "DevInfo")))
        inDevInfo = true;
}

/*
 * Called for the text inside a tag: the value of the setting that has the name of the tag. It goes to the settings of the
 * editor, of the effect or of the element, whichever is open; everything after the first 255 letters is ignored, and so is a
 * text that only consists of spaces and line ends.
 */
void EfxReader::onText(const char *text, s32 length)
{
    bool found = false;
    for (s32 i = 0; i < length; ++i) {
        char c = text[i];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            found = true;
            break;
        }
    }
    if (!found)
        return;

    struct {
        char text[256];
        ParameterText value;
    } copy;
    if (length > 255)
        length = 255;
    strncpy(copy.text, text, length);
    copy.text[length] = 0;
    ParameterText *value = &copy.value;
    value->name = tag;
    value->version = effect->version;
    value->text = copy.text;
    value->lastCurve = 0;
    value->curvesRead = 0;
    const simd::Octaword *name = &tag;
    if (inDevInfo)
        ParameterSet_read(&effect->devInfo, name, value);
    else if (inCommon || !element)
        EffObject_readCommon(effect, name, value);
    else
        element->read(name, value);
}

/* Called for each tag that closes. The parameters of the group that is complete are deleted at once. */
void EfxReader::onEndTag(const char *text)
{
    ClosedTag closed = closedTag(text);
    if (closed == CLOSED("Element") && element) {
        element->finish();
        effect->elements->add(element);
        element = 0;
    } else if (closed == CLOSED("Common")) {
        inCommon = false;
    } else if (closed == CLOSED("DevInfo")) {
        ParameterSet_clear(&effect->devInfo);
        inDevInfo = false;
    }
}

/* The lists. */

/* Deletes the elements and then the list. */
void ElementList_destruct(ElementList *self)
{
    for (ElementList::iterator it = self->begin(); it != self->end(); it++) {
        if (*it) {
            delete *it;
            *it = 0;
        }
    }
    ElementList_clear(self);
    ElementList_freeNode(self->node, 1);
}

/* Puts an element behind all that begin earlier or at the same time. */
void ElementList::add(Element *element)
{
    f32 birthTime = element->settings.birthTime;
    iterator position = end();
    for (iterator it = begin(); it != end(); it++) {
        if (birthTime < (*it)->settings.birthTime) {
            position = it;
            break;
        }
    }
    insertFrom<MadeNodes>(position, element);
}

/* matching device: an iterator without a constructor for copies; the usual one takes another place on the stack. */
struct ElementCursor {
    ListLinks *node;

    ElementCursor(ListLinks *n) : node(n) {}
    bool operator!=(const ElementCursor &other) const { return node != other.node; }
    ElementCursor &operator++() { node = node->next; return *this; }
    Element *&operator*() const { return ((ElementList::Node *)node)->value; }

    static ElementCursor first(ElementList *list) { return ElementCursor(list->node->next); }
    static ElementCursor end(ElementList *list) { return ElementCursor(list->node); }
};

static inline s32 hasName(const Element *element, const simd::Octaword &name)
{
    return sameHalf(element->name.lo, name.lo) && sameHalf(element->name.hi, name.hi);
}

/* 0 if there is no such element. */
Element *ElementList::find(const simd::Octaword &name)
{
    for (ElementCursor it = ElementCursor::first(this); it != ElementCursor::end(this); ++it) {
        if (hasName(*it, name))
            return *it;
    }
    return 0;
}

/* Gets the textures; stops at the first one that is missing. */
s32 ElementList::load()
{
    for (iterator it = begin(); it != end(); it++) {
        if ((*it)->load() & EFFECT_FAILED)
            return EFFECT_FAILED;
    }
    return 0;
}

/* Frees the nodes, not the elements. */
void ElementList_clear(ElementList *self)
{
    ElementList::Node *current = (ElementList::Node *)self->node->next;
    while (current != self->node) {
        ElementList::Node *old = current;
        current = (ElementList::Node *)current->next;
        ElementList_freeNode(old, 1);
    }
    self->node->next = self->node;
    self->node->previous = self->node;
}

ElementList::Node *ElementList_makeNode(List<Element *> *self, Element *const &element)
{
    return ElementList::Nodes::make(self, element);
}

void ElementList_freeNode(ElementList::Node *node, u32 count)
{
    NodeMemory<ElementList::Node>::deallocate(node, count);
}

void EffObjectList_construct(EffObjectList *self, const ListAllocator &)
{
    EffObjectList::Node *end = self->getNode();
    self->node = end;
    end->next = end;
    end->previous = end;
}

void ListAllocator_destruct(ListAllocator *)
{
}

void EffObjectList_destruct(EffObjectList *self)
{
    self->clear();
    free(self->node);
}

void EffObjectList_freeNode(EffObjectList::Node *node, u32 count)
{
    NodeMemory<EffObjectList::Node>::deallocate(node, count);
}

EffObjectList::Node *EffObjectList_makeNode(EffObjectList *self, EffObject *const &effect)
{
    return EffObjectList::Nodes::make(self, effect);
}

EffObjectList::iterator EffObjectList_erase(EffObjectList *self, EffObjectList::iterator position)
{
    ListLinks *old = position.node;
    ListLinks *next = old->next;
    ListLinks *previous = old->previous;
    previous->next = next;
    next->previous = previous;
    EffObjectList_freeNode((EffObjectList::Node *)old, 1);
    return (EffObjectList::Node *)next;
}

/* Those functions of the parameters (parameter.h) that the compiler may not put into their callers. */

/* The function of a curve that has none, and of those with the name "cnst": the value stays at its start. */
f32 EffectCurve_constant()
{
    return 0.0f;
}

EffectCurves::EffectCurves()
{
}

Parameter::Parameter(const simd::Octaword &text) : name(Octaword_fromText("")), unknown_30(false), unknown_34(0)
{
    name = text;
}

CurveParameter::CurveParameter() : function(ONLY_NAME)
{
    /* matching device: set here, these two are addressed from the whole object. */
    function.unknown_34 = 0;
    function.unknown_30 = false;
}

/* matching device: the switches are copied by the operator that the compiler makes for a class with only them. */
CurveParameter &CurveParameter::operator=(const CurveParameter &other)
{
    struct Switches : Parameter {
        ByteParameter all[3];
        Switches &assign(const Switches &from) { return *this = from; }
    };
    ((Switches *)this)->assign((const Switches &)other);
    function.name = other.function.name;
    function.unknown_30 = other.function.unknown_30;
    function.unknown_34 = other.function.unknown_34;
    function.curve = other.function.curve;
    return *this;
}

inline FunctionParameter::~FunctionParameter()
{
}
