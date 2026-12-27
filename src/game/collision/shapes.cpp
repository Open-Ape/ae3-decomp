/*
 * The files with the shapes of the models: how they are read and given to a model. include/game/collision/shapes.h shows what
 * is in them. The first two functions belong to the box around a model.
 */
#include "game/collision/shapes.h"
#include "game/collision/object_shapes.h"
#include "game/collision/xml_parser.h"

inline void *operator new(unsigned int, void *place) throw() { return place; }

/* The part of a model that a shape file fills. */
struct BoundedModel {
    u8 unknown_00[0x32];
    u8 hasBounds;               /* 0x32 */
    u8 unknown_33[0x8D];
    ModelBounds bounds;         /* 0xC0 */
};

extern "C" {
void *_Znwj(u32);
void MemoryPool_construct(BlockPool *self, s32 size, s32 count, s32);
void *MemoryPool_allocate(BlockPool *self);
void MemoryPool_free(BlockPool *self, void *block);
extern BlockPool *shapeFilePool;        /* the memory of the files; made when the first one is read */

int strcmp(const char *, const char *);
char *strrchr(const char *, int);
u32 strlen(const char *);
void *memcpy(void *, const void *, u32);
void Octaword_fromText(simd::Octaword *, const char *);
void Matrix_fromText(Matrix *out, const char *text);  /* reads the 16 numbers of a matrix */

/* tables by names */
void NameMap_construct(void *table);
void NameMap_add(void *table, const simd::Octaword *name, void *value);
void *NameMap_find(void *table, const simd::Octaword *name);
void NameMap_remove(void *table, const simd::Octaword *name);

/* the model */
ShapeSet *Model_getShapes(BoundedModel *model);   /* its shapes; made at the first call */
void *Model_getMarks(BoundedModel *model);       /* its marks */
s32 LocatorSet_add(void *marks, const simd::Octaword *name, const simd::Octaword *bone, const Matrix *place);

const char *findAttribute(const char **const *attributes, const char *name);
void ChxNodeList_reserve(ChxNodeList *self, u32 count);
void ChxNodeList_insert(ChxNodeList *self, ChxNode *place, const ChxNode &node);
void ChxNodeList_append(ChxNodeList *self, const ChxNode &node);
void ChxNodeList_free(ChxNodeList *self);
void ChxNodeList_destroy(ChxNode *first, ChxNode *last, s32);
void ShapeFileTable_construct(ShapeFileTable *self, s32 capacity);
s32 ShapeFileTable_add(ShapeFileTable *self, const simd::Octaword *name, ShapeFile *file);
ShapeFileEntry *ShapeFileTable_find(ShapeFileTable *self, const simd::Octaword *name);
s32 ShapeFileTable_remove(ShapeFileTable *self, s32 number);
}

/* --- The box around a model --- */

extern "C" void ModelBounds_clear(ModelBounds *self)
{
    s128 zero = 0;
    *(s128 *)&self->sphere = zero;
    *(s128 *)&self->low = zero;
    *(s128 *)&self->high = zero;
}

/* A sphere and a way to set its radius. */
struct SphereMaker {
    simd::Vector sphere;
    simd::Vector *vector;
    s32 lane;

    SphereMaker(Vec middle) : vector(&sphere), lane(3) { sphere.quad = (u128)middle; }

    /* As Lane::set. matching device: the mask is made first, and the center is stored before the number of the lane. */
    void setRadius(f32 radius) const
    {
        u128 old = vector->quad;
        VecPairs mask, word;
        s32 shift = 16 - lane * 4;
        asm("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask) : "r"(shift));
        asm("pand %0,%1,%2" : "=r"(word) : "r"(radius), "r"(mask), "m"(vector->quad));
        asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
        mask = __builtin_mips5900_pnor(mask, (VecPairs)(u128)0);
        vector->quad = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((VecPairs)old, mask), word);
    }
};

extern "C" void ModelBounds_updateSphere(ModelBounds *self)
{
    Vec low = (Vec)self->low.quad, high = (Vec)self->high.quad;
    Vec sum = __builtin_mips5900_vadd(15, high, low, high);
    Vec diagonal = __builtin_mips5900_vsub(15, high, low, high);
    VecWords middle = (VecWords)__builtin_mips5900_vmulf(15, sum, 0.5f, sum);
    f32 length = __builtin_sqrtf(Vector_dot(diagonal, diagonal));
    /* matching device: the radius has a fixed register, and the center is a vector of integers. */
    register f32 radius asm("t4") = length * 0.5f;
    asm("" : "+r"(radius));
    SphereMaker made((Vec)middle);
    made.setRadius(radius);
    self->sphere = made.sphere;
}

/* --- Reading a file --- */

/* Fills a ShapeFile from a chx file. */
struct ShapeFileReader : XmlParser {
    ShapeFile *file;            /* 0x08 */
    bool inTransform;           /* 0x0C: between <transform> and </transform> */
    char text[0x203];           /* 0x0D: what stands there: the 16 numbers of a matrix */

    ShapeFileReader(ShapeFile *to) : file(to)
    {
        inTransform = false;
        text[0] = 0;
    }
    virtual ~ShapeFileReader() {}
    virtual void onStartTag(const char *tag, const char **attributes);
    virtual void onEndTag(const char *tag);
    virtual void onText(const char *text, s32 length);
};

/* Empty function that nothing calls; its purpose is no longer visible. */
/* Nobody calls it. */
extern "C" void shapes_unusedEmpty()
{
}

/* A long text comes in pieces. Nothing checks the room. */
void ShapeFileReader::onText(const char *piece, s32 length)
{
    if (inTransform) {
        char *end = (char *)this + strlen(text);
        memcpy(end + 0x0D, piece, length);
        (end + length)[0x0D] = 0;
    }
}

void ShapeFileReader::onEndTag(const char *tag)
{
    /* matching device: the address of the text stays in s1. */
    register char *numbers asm("s1") = text;
    asm("" : "+r"(numbers));
    if (strcmp(tag, "transform") == 0) {
        Matrix place;
        Matrix_fromText(&place, numbers);
        ShapeFile *to = file;
        inTransform = false;
        ChxNode *node = to->nodes.last - 1;
        *(Matrix *)node->place = place;
    }
}

/* The attributes of a tag. */
struct AttributeList {
    const char **list;
    s32 index;                  /* not used */

    AttributeList(const char **attributes) : list(attributes), index(-1) {}
    const char *get(const char *name) { return findAttribute(&list, name); }
};

struct NewChxNode : ChxNode {
    NewChxNode(const char *text)
    {
        Octaword_fromText(&name, text);
        Matrix_construct(place);
    }
};

/* The parent without what stands in front of the last colon: the namespace of the 3D program. */
static inline simd::Octaword getParent(AttributeList &attributes)
{
    const char *colon = strrchr(attributes.get("parent"), ':');
    simd::Octaword name;
    const char *text = colon + 1;
    if (!colon)
        text = attributes.get("parent");
    Octaword_fromText(&name, text);
    return name;
}

/* ChxNodeList_append in place. */
static inline void append(ShapeFileReader *self, const ChxNode &node)
{
    /* matching device: the node is complete before the list is read. */
    asm volatile("");
    ShapeFile *file = self->file;
    ChxNode *limit = file->nodes.limit;
    ChxNode *last = file->nodes.last;
    ChxNodeList *nodes = &file->nodes;
    if (last != limit) {
        new (last) ChxNode(node);
        /* matching device: the end is read again after the copy. */
        (*(ChxNode *volatile *)&nodes->last)++;
    } else
        ChxNodeList_insert(nodes, last, node);
}

void ShapeFileReader::onStartTag(const char *tag, const char **list)
{
    AttributeList attributes(list);
    if (!strcmp(tag, "sensor")) {
        const char *prim = attributes.get("prim");
        s32 uses = 0;
        NewChxNode node(attributes.get("name"));
        node.kind = CHX_BOX;
        if (!strcmp(prim, "sphere"))
            node.kind = CHX_SPHERE;
        else if (!strcmp(prim, "cylinder"))
            node.kind = CHX_CYLINDER;
        if (const char *value = attributes.get("damage"))
            if (!strcmp(value, "true"))
                uses |= SHAPE_DAMAGE;
        if (const char *value = attributes.get("touch"))
            if (!strcmp(value, "true"))
                uses |= SHAPE_TOUCH;
        if (const char *value = attributes.get("drag"))
            if (!strcmp(value, "true"))
                uses |= SHAPE_DRAG;
        if (const char *value = attributes.get("getyou"))
            if (!strcmp(value, "true"))
                uses |= SHAPE_GETYOU;
        if (const char *value = attributes.get("solid"))
            if (!strcmp(value, "true"))
                uses |= SHAPE_SOLID;
        node.parent = getParent(attributes);
        node.uses = uses;
        append(this, node);
    } else if (!strcmp(tag, "mark")) {
        NewChxNode node(attributes.get("name"));
        node.parent = getParent(attributes);
        node.kind = CHX_MARK;
        ChxNodeList_append(&file->nodes, node);
    } else if (!strcmp(tag, "transform")) {
        text[0] = 0;
        inTransform = true;
    }
}

extern "C" {

/* size is not looked at: it was an operator new. */
ShapeFile *ShapeFile_allocate(u32)
{
    if (shapeFilePool == 0) {
        BlockPool *pool = (BlockPool *)_Znwj(sizeof(BlockPool));
        MemoryPool_construct(pool, sizeof(ShapeFile), 32, 0);
        shapeFilePool = pool;
    }
    return (ShapeFile *)MemoryPool_allocate(shapeFilePool);
}

void ShapeFile_free(ShapeFile *self)
{
    MemoryPool_free(shapeFilePool, self);
}

}

/* The binary form: "CHB", from 0x10 on the nodes, closed by one with a negative kind. */
struct NamePair {
    f32 words[4][4];
} __attribute__((aligned(16)));

struct MatrixBits {
    u128 row[4];
};

struct BinaryNode {
    s32 kind, uses;
    s32 unused_08[2];
    NamePair names;             /* name and parent */
    MatrixBits place;
};

struct CopiedNode {
    NamePair names;
    MatrixBits place;
    s32 kind, uses;
};

/* 0: it is no binary file. */
extern "C" s32 ShapeFile_readBinary(ShapeFile *self)
{
    const char *data = self->data;
    if (data[0] != 'C' || data[1] != 'H' || data[2] != 'B')
        return 0;
    for (const BinaryNode *from = (const BinaryNode *)(data + 16); from->kind >= 0; from++) {
        CopiedNode node;
        s32 kind = from->kind;
        s32 uses = from->uses;
        node.names = from->names;
        node.place = from->place;
        node.kind = kind;
        node.uses = uses;
        ChxNodeList_append(&self->nodes, *(const ChxNode *)&node);
    }
    return 1;
}

/* --- All read files --- */

ShapeFiles::ShapeFiles()
{
    ShapeFileTable *made = (ShapeFileTable *)_Znwj(sizeof(ShapeFileTable));
    ShapeFileTable_construct(made, 64);
    table = made;
}

extern "C" {

ShapeFiles *getShapeFiles()
{
    static ShapeFiles files;
    return &files;
}

s32 ShapeFiles_add(ShapeFiles *self, const simd::Octaword *name, const char *data, s32 size)
{
    s32 number = ShapeFiles_find(self, name);
    if (number < 0) {
        ShapeFile *file = ShapeFile_allocate(sizeof(ShapeFile));
        file->name = *name;
        file->data = data;
        file->nodes.first = 0;
        file->nodes.last = 0;
        file->nodes.limit = 0;
        ChxNodeList_reserve(&file->nodes, 1);
        number = ShapeFileTable_add(self->table, name, file);
        if (ShapeFile_readBinary(file) == 0) {
            ShapeFileReader reader(file);
            XmlReader_parse(&reader, data, size, 1);
        }
    }
    return number;
}

s32 ShapeFiles_find(ShapeFiles *self, const simd::Octaword *name)
{
    ShapeFileEntry *entry = ShapeFileTable_find(self->table, name);
    s32 number = -1;
    if (entry)
        number = entry->number;
    return number;
}

/* Always returns 1. */
s32 ShapeFiles_removeNumber(ShapeFiles *self, s32 number)
{
    ShapeFileTable *table = self->table;
    ShapeFile *file = table->numbers.entries[number]->file;
    ShapeFileTable_remove(table, number);
    ChxNodeList *nodes = &file->nodes;
    if (file) {
        ChxNode *first = file->nodes.first;
        ChxNode *last = file->nodes.last;
        ChxNodeList_destroy(first, last, 0);
        ChxNodeList_free(nodes);
        ShapeFile_free(file);
    }
    return 1;
}

s32 ShapeFiles_remove(ShapeFiles *self, const simd::Octaword *name)
{
    s32 number = ShapeFiles_find(self, name);
    s32 removed;
    if (number >= 0)
        removed = ShapeFiles_removeNumber(self, number);
    else
        removed = 0;
    return removed;
}

s32 ShapeFiles_applyTo(ShapeFiles *self, const simd::Octaword *name, BoundedModel *model)
{
    return ShapeFiles_applyNumberTo(self, ShapeFiles_find(self, name), model);
}

}

/* --- Giving the shapes to a model --- */

/* matching device: the 128 bits of a vector go through a general register on their way to the vector unit. */
static inline Vec fromBits(u128 bits) { return (Vec)bits; }

static inline Vec transformBits(Vec x, Vec y, Vec z, Vec position, Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmulbc(15, x, v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, y, v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, z, v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, position, v, 8, r);
}

static inline f32 lengthOf(Vec v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(getX((u128)d));
}

static inline void addBox(BoundedModel *model, const ChxNode *node)
{
    ShapeSet *shapes = Model_getShapes(model);
    const Matrix *place = (const Matrix *)node->place;
    const simd::Octaword *parent = &node->parent;
    SensorSet_addBox(shapes, node->uses, &node->name, parent, place);
}

static inline void addCylinder(BoundedModel *model, const ChxNode *node)
{
    ShapeSet *shapes = Model_getShapes(model);
    const Matrix *place = (const Matrix *)node->place;
    const simd::Octaword *parent = &node->parent;
    SensorSet_addCylinder(shapes, node->uses, &node->name, parent, place);
}

static inline void addMark(BoundedModel *model, const ChxNode *node)
{
    void *marks = Model_getMarks(model);
    const Matrix *place = (const Matrix *)node->place;
    const simd::Octaword *parent = &node->parent;
    LocatorSet_add(marks, &node->name, parent, place);
}

extern "C" u8 ShapeFiles_applyNumberTo(ShapeFiles *self, s32 number, BoundedModel *model)
{
    if (number < 0)
        return 0;
    ShapeFile *file = self->table->numbers.entries[number]->file;
    ChxNode *node = file->nodes.first;
    s32 value;      /* matching device: one variable for the end of the list and the kind. */
    ShapeSet *shapes;
    for (;;) {
        value = (s32)file->nodes.last;
        if ((s32)node == value)
            return 1;
        value = node->kind;
        switch (value) {
        case CHX_BOX:
            addBox(model, node);
            break;
        case CHX_SPHERE:
            shapes = Model_getShapes(model);
            SensorSet_addSphere(shapes, node->uses, &node->name, &node->parent,
                               withW(node->place[3].quad, lengthOf(fromBits(node->place[0].quad))));
            break;
        case CHX_CYLINDER:
            addCylinder(model, node);
            break;
        case CHX_MARK:
            addMark(model, node);
            break;
        case CHX_BOUNDS: {
            /* the matrix makes the box of a cube with edges of 1 */
            struct { simd::Vector low, high; } box;
            u128 a = makeVec(-0.5f, -0.5f, -0.5f, 1.0f);
            u128 b = makeVec(0.5f, 0.5f, 0.5f, 1.0f);
            Vec low = transformBits(fromBits(node->place[0].quad), fromBits(node->place[1].quad), fromBits(node->place[2].quad),
                                    fromBits(node->place[3].quad), fromBits(a));
            Vec high = transformBits(fromBits(node->place[0].quad), fromBits(node->place[1].quad), fromBits(node->place[2].quad),
                                     fromBits(node->place[3].quad), fromBits(b));
            box.high.quad = (u128)high;
            box.low.quad = (u128)low;
            model->bounds.high = box.high;
            model->bounds.low = box.low;
            ModelBounds_updateSphere(&model->bounds);
            model->hasBounds = 1;
            break;
        }
        }
        ++node;
    }
}

/* ====== Inline functions of the file ====== */

extern "C" {

/* --- The table of the files --- */

void ShapeFileTable_construct(ShapeFileTable *self, s32 capacity)
{
    s32 size = capacity * 4;
    NameMap_construct(&self->byName);
    ShapeFileNumbers *numbers = &self->numbers;
    MemoryPool_construct(&self->pool, sizeof(ShapeFileEntry), 64, 0);
    self->numbers.entries = (ShapeFileEntry **)_Znwj(size);
    self->numbers.freeNumbers = (s32 *)_Znwj(size);
    self->numbers.capacity = capacity;
    self->numbers.count = 0;
    for (s32 i = 0; i < capacity; i++)
        numbers->freeNumbers[i] = i;
    for (s32 i = 0; i < capacity; i++)
        numbers->entries[i] = 0;
}

/* Returns the number of the file. */
s32 ShapeFileTable_add(ShapeFileTable *self, const simd::Octaword *name, ShapeFile *file)
{
    ShapeFileEntry *entry = (ShapeFileEntry *)MemoryPool_allocate(&self->pool);
    entry->file = file;
    s32 number = self->numbers.freeNumbers[self->numbers.count++];
    self->numbers.entries[number] = entry;
    entry->number = number;
    entry->name = *name;
    NameMap_add(&self->byName, name, entry);
    return entry->number;
}

ShapeFileEntry *ShapeFileTable_find(ShapeFileTable *self, const simd::Octaword *name)
{
    return (ShapeFileEntry *)NameMap_find(&self->byName, name);
}

/* 0: there is no file with this number. */
s32 ShapeFileTable_remove(ShapeFileTable *self, s32 number)
{
    ShapeFileNumbers *numbers = &self->numbers;
    ShapeFileEntry *entry = numbers->entries[number];
    if (entry != 0) {
        s32 freed = entry->number;
        self->numbers.count--;
        numbers->entries[freed] = 0;
        numbers->freeNumbers[numbers->count] = freed;
        NameMap_remove(&self->byName, &entry->name);
        MemoryPool_free(&self->pool, entry);
        return 1;
    }
    return 0;
}

/* --- The list of nodes, as the library has it --- */

/* The value of the attribute with this name; 0: the tag has none. The list: name, value, name, value, ... 0. */
const char *findAttribute(const char **const *attributes, const char *name)
{
    struct Attribute { const char *name, *value; };
    const Attribute *attribute = (const Attribute *)*attributes;
    for (; attribute->name; ++attribute) {
        if (!strcmp(attribute->name, name))
            return attribute->value;
    }
    return 0;
}

void MemoryManager_free(void *memory);

/* matching device: the end is an argument by reference, which keeps the last call from becoming a jump. */
static inline void appendAt(ChxNodeList *self, ChxNode *const &last, const ChxNode &node)
{
    if (last != self->limit) {
        new (last) ChxNode(node);
        ++self->last;
    } else
        ChxNodeList_insert(self, last, node);
}

void ChxNodeList_append(ChxNodeList *self, const ChxNode &node)
{
    ChxNode *last = self->last;
    appendAt(self, last, node);
}

void ChxNodeList_free(ChxNodeList *self)
{
    if (self->first)
        MemoryManager_free(self->first);
}

/* The destructor of a node does nothing. */
void ChxNodeList_destroy(ChxNode *first, ChxNode *last, s32)
{
    while (first != last)
        first++;
}

}
