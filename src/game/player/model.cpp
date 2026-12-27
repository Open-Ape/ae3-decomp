/*
 * Models in the stage: the model with its motions and joints (ModelNode), chains of joints that swing (ModelChain), and joints that turn
 * towards a point. The player, his gadgets, the genie and the radio-controlled car are made of these.
 *
 * In a frame: ModelHolder_runUpdate moves the motions on; ModelHolder_runPreDraw calculates the joints of this moment, calls the ModelPoser, which turns the
 * head and swings the chains, and hands the result to the engine.
 */
#include "game/player/player.h"
#include "random_range.h"

extern "C" {
void *_Znwj(u32 size);
void _ZdlPv(void *);
void _ZdaPv(void *);
s32 sprintf(char *text, const char *format, ...);
void Octaword_fromText(simd::Octaword *name, const char *text);

/* The engine: the objects that have the joints of a model, its motions and its materials */
s32 Animator_findNode(void *joints, const simd::Octaword *name);        /* the number of a joint */
AxisMatrix *Animator_getLocalMtxArray(void *joints);                            /* all matrices against the parents */
AxisMatrix *Animator_getModelMtxArray(void *joints);                            /* all matrices against the model */
void Animator_onLocalMtxChanged(void *joints);                                   /* calculates the second from the first */
void Model_setMatrix(SceneModel *model, const AxisMatrix *matrix);    /* places it */
void Model_setTextureOffset(s32 model, s32 texture, s32, u128 offset);       /* moves a texture */
void Model_setContext(SceneModel *model, s32 material);
void Model_clearContext(SceneModel *model);
void *Model_getShapes(SceneModel *model);                             /* its light */
void SensorSet_submit(void *light, void *owner, s32, s32);
void shadow_addAlongRay(u128 from, u128 to, s32, f32, f32);              /* a round shadow */
void boss_ColorFlash_apply(ModelColor *color);
void boss_ColorFlash_update(ModelColor *color);                              /* moves glows and flashes on */
void MotionLayers_apply(ModelMotion *motion);                            /* the joints of this moment */
void MotionLayers_update(ModelMotion *motion);                            /* moves the motions on */
void MotionLayers_destruct(ModelMotion *motion);                            /* the destructor */
void *getSceneManager();                                              /* the scene */
void *SceneManager_find(void *scene, const simd::Octaword *layer);
void Scene_deleteModel(void *layer, SceneModel *model);                 /* takes it out */

/* Movers of gadgets */
void FallingBody_construct(void *mover);                                    /* the constructor */
void FallingBody_destruct(void *mover);                                    /* the destructor */
void FallingBody_getMatrix(void *mover, AxisMatrix *matrix);                /* where it is */
void FallingBody_update(void *mover);                                    /* one frame */

AxisMatrix *Matrix_multiply(AxisMatrix *product, const AxisMatrix *a, const AxisMatrix *b);
AxisMatrix *Matrix_invert(AxisMatrix *inverse, const AxisMatrix *matrix);

void ModelNode_destruct(ModelNode *self);
u8 playerDebug_areClothesStopped();                                 /* a switch for testing */
void ModelChain_construct(ModelChain *self, ModelChains *owner, const ChainSetup *setup, ChainVisitor *visitor);
void ModelChain_destruct(ModelChain *self);
}

/*
 * Blinking, and textures that move
 */

static inline f32 whole(f32 value)
{
    /* matching device: the fraction is cut off inside of the floating-point unit. */
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(value));
    return value;
}

extern "C" {

/* The model is drawn in the first `length` frames of each `period`, until `time` is over; then always. */
void ModelBlink_update(ModelBlink *self)
{
    f32 time = self->time;
    s32 shown;
    if (time != 0.0f) {
        s32 frames = (s32)(time * game_pictureRate);
        f32 left = time - game_pictureTime;
        self->time = left;
        if (left <= 0.0f) {
            self->time = 0.0f;
            shown = 1;
        } else {
            f32 frame = frames;
            f32 period = self->period;
            shown = 1;
            if (!(frame - whole(frame / period) * period < self->length))
                shown = 0;
        }
    } else {
        shown = 1;
    }
    self->shown = shown;
}

/* A texture that runs over a model. It moves by `speed` in each frame, but only in whole steps. */
struct TextureScroll {
    u8 pad00[0x20];
    s32 model;                  /* 0x20 */
    f32 offset[2];              /* 0x24: along both sides, 0.0 to 1.0 */
    f32 speed[2];
    f32 step[2];                /* 0x34: 0.0: no steps */
};

static inline f32 wholeOf(f32 x)
{
    f32 r;
    /* matching device: the same with another register for the result. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

void TextureScroll_update(TextureScroll *self)
{
    if (self->model) {
        f32 now[2] = { 0, 0 };
        for (s32 i = 0; i < 2; ++i) {
            /* matching device: this register for the speed. */
            register f32 speed asm("$f0") = self->speed[i];
            s32 moves = speed != 0.0f;
            if ((u8)moves) {
                f32 offset = self->offset[i] + speed;
                f32 step = self->step[i];
                offset -= wholeOf(offset);
                self->offset[i] = offset;
                offset = step != 0.0f ? offset - wholeOf(offset / step) * step : 0.0f;
                now[i] = self->offset[i] - offset;
            }
        }
        Model_setTextureOffset(self->model, (s32)self, 0, makeVec(now[0], now[1], 0.0f, 0.0f));
    }
}

}

/*
 * ModelNode. (The constructor is in model/construct/ModelNode_construct.cpp.)
 */

/* The color, the motions, and the model itself out of the scene. */
ModelNode::~ModelNode()
{
    if (color)
        ((void (*)(ModelColor *))color->methods[1])(color);
    ModelMotion *motion = this->motion;
    if (motion) {
        MotionLayers_destruct(motion);
        _ZdlPv(motion);
    }
    if (model) {
        void *scene = getSceneManager();
        simd::Octaword layer;
        Octaword_fromText(&layer, "default");
        Scene_deleteModel(SceneManager_find(scene, &layer), model);
    }
}

/* An AxisMatrix whose rows are vectors of words. */
struct WordRows {
    VecWords x, y, z, position;
};

/* Finds the model of a name in the files, with its motions, and puts it into the scene. */
union LoadText {
    char text[32];
    simd::Octaword name;
};

extern "C" {
extern const simd::Octaword D_0070FB30;                             /* "default" */
SceneModel *Scene_createModel(void *layer, const simd::Octaword *name, const AxisMatrix &matrix, s32);
void *getShapeFiles();                                              /* the shapes of attacks */
s32 ShapeFiles_applyTo(void *shapes, const simd::Octaword *name, SceneModel *model);
void MotionLayers_construct(ModelMotion *motion, s32 layers);                /* the constructor */

/* layers: how many motions can play at once, 0: the model does not move. The shapes for attacks have the name of the model, or of
 * `fallback`, and the same with "_atk" behind it. */
void ModelNode_load(ModelNode *self, const simd::Octaword *name, const simd::Octaword *fallback, s32 layers)
{
    LoadText text;
    text.name = D_0070FB30;
    void *layer = SceneManager_find(getSceneManager(), &text.name);
    WordRows place, m;
    Matrix_construct(&m);
    VecPairs zero = (VecPairs)(u128)0;
    VecPairs position = __builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    VecPairs y = __builtin_mips5900_pcpyud(position, zero);
    VecWords x = __builtin_mips5900_prot3w((VecWords)y);
    VecWords z = __builtin_mips5900_prot3w(x);
    m.y = (VecWords)y;
    m.position = (VecWords)position;
    m.x = x;
    m.z = z;
    place.y = m.y;
    place.z = m.z;
    /* matching device: the last two rows are stored in this order. */
    *(volatile VecWords *)&place.position = m.position;
    *(volatile VecWords *)&place.x = m.x;
    self->model = Scene_createModel(layer, name, (const AxisMatrix &)place, 0);
    self->model->flags = 4;
    if (!ShapeFiles_applyTo(getShapeFiles(), name, self->model))
        ShapeFiles_applyTo(getShapeFiles(), fallback, self->model);
    sprintf(text.text, "%s_atk", (const char *)name);
    void *shapes = getShapeFiles();
    simd::Octaword attack;
    Octaword_fromText(&attack, text.text);
    ShapeFiles_applyTo(shapes, &attack, self->model);
    ModelNode_setShown(self, false);
    if (layers > 0) {
        ModelMotion *motion = (ModelMotion *)_Znwj(sizeof(ModelMotion));
        MotionLayers_construct(motion, layers);
        self->motion = motion;
        motion->model = self->model->joints;
    }
    self->color->model = self->model;
}

}

extern "C" {

void ModelNode_setMatrix(ModelNode *self, const AxisMatrix *matrix)
{
    if (self->model)
        Model_setMatrix(self->model, matrix);
}

s32 ModelNode_findJoint(ModelNode *self, const char *name)
{
    void *joints = (void *)self->model->joints;
    simd::Octaword key;
    Octaword_fromText(&key, name);
    return Animator_findNode(joints, &key);
}

s32 ModelNode_getParentJoint(ModelNode *self, s32 joint)
{
    const u8 *joints = (const u8 *)self->model->joints;
    s32 parent = joint;
    if (joint >= 0)
        parent = *(const s32 *)(joint * 0x30 + *(const s32 *)(joints + 0xD0) + 0x20);
    return parent;
}

AxisMatrix *ModelNode_getPose(ModelNode *self)
{
    return Animator_getLocalMtxArray((void *)self->model->joints);
}

void ModelNode_setJointPose(ModelNode *self, s32 joint, const AxisMatrix *matrix)
{
    if (joint >= 0)
        *ModelNode_getJointPose(self, joint) = *matrix;
}

AxisMatrix *ModelNode_getJoints(ModelNode *self)
{
    return Animator_getModelMtxArray((void *)self->model->joints);
}

void ModelNode_setJoint(ModelNode *self, s32 joint, const AxisMatrix *matrix)
{
    if (self->model && joint >= 0)
        *ModelNode_getJoint(self, joint) = *matrix;
}

/* The matrix of a joint in the stage. */
AxisMatrix ModelNode_getWorldJoint(ModelNode *self, s32 joint)
{
    const AxisMatrix *world = ModelNode_getMatrix(self);
    const AxisMatrix *local = ModelNode_getJoint(self, joint);
    AxisMatrix product;
    Matrix_construct(&product);
    Matrix_multiply(&product, world, local);
    return product;
}

AxisMatrix ModelNode_getInverseMatrix(ModelNode *self)
{
    s32 model = self->motion->model;
    AxisMatrix inverse;
    const AxisMatrix *matrix = (const AxisMatrix *)(model + 0x80);
    Matrix_construct(&inverse);
    return *Matrix_invert(&inverse, matrix);
}

void ModelNode_setShown(ModelNode *self, u8 on)
{
    SceneModel *model = self->model;
    if (model) {
        *(u8 *)&self->wanted = on;
        model->shown = (on & self->blink.shown) != 0;
    }
}

bool ModelNode_isShown(ModelNode *self)
{
    return self->wanted;
}

void ModelNode_setMaterial(ModelNode *self, s32 material)
{
    SceneModel *model = self->model;
    if (model) {
        if (material < 0)
            Model_clearContext(model);
        else
            Model_setContext(model, material);
        self->material = material;
    }
}

/* Calculates the joints of this moment, lets the poser change them, takes the light, and draws a round shadow. */
void ModelNode_preDraw(ModelNode *self)
{
    if (self->model) {
        if (self->motion)
            MotionLayers_apply(self->motion);
        if (self->poser)
            self->poser->methods->pose(self->poser);
        if (self->shadowOwner)
            SensorSet_submit(Model_getShapes(self->model), self->shadowOwner, -1, 0);
        boss_ColorFlash_apply(self->color);
        f32 width = self->shadowWidth;
        if (width > 0.0f) {
            Frame frame;
            f32 depth = -self->shadowDepth;
            u128 from = ModelNode_getMatrix(self)->position;
            Vec down = (Vec)withY((u128)0, depth);
            Vec to = __builtin_mips5900_vadd(15, (Vec)from, down, down);
            shadow_addAlongRay(withW(from, width), withW((u128)to, width), 0, 1.0f, 1.0f);
        }
    }
}

void ModelNode_update(ModelNode *self)
{
    if (self->model) {
        if (self->motion)
            MotionLayers_update(self->motion);
        if (self->poser)
            self->poser->methods->update(self->poser);
        ModelBlink_update(&self->blink);
        if (self->color->unknown_20)
            self->blink.shown = true;
        boss_ColorFlash_update(self->color);
    }
}

}

/*
 * The same for several at once: an object with one method goes through an array. The array of six models is not used by anything.
 */

struct NodeVisitor {
    void (*const *methods)(NodeVisitor *, ModelNode *);
};
struct NodeShower : NodeVisitor {
    u8 on;                      /* 0x04 */
};
struct NodeMaterial : NodeVisitor {
    s32 material;               /* 0x04 */
};
struct ChainArrayVisitor {
    void (*const *methods)(ChainArrayVisitor *, ModelChain *);
};

extern "C" {
extern void (*const D_006B3310[])(NodeVisitor *, ModelNode *);     /* NodeShower_visit */
extern void (*const D_006B3300[])(NodeVisitor *, ModelNode *);     /* NodeMaterial_visit */
extern void (*const D_006B32F0[])(NodeVisitor *, ModelNode *);     /* NodePreDraw_visit */
extern void (*const D_006B32E0[])(NodeVisitor *, ModelNode *);     /* NodeUpdate_visit */
extern void (*const D_006B32D0[])(ChainArrayVisitor *, ModelChain *);  /* ChainApply_visit */
extern void (*const D_006B32C0[])(ChainArrayVisitor *, ModelChain *);  /* ChainUpdate_visit */
void ModelNodeArray_visit(ModelNode **nodes, NodeVisitor *visitor);
void ModelChainArray_visit(ModelChainArray *chains, ChainArrayVisitor *visitor);

static inline void visitAll(ModelNode **nodes, NodeVisitor *visitor)
{
    for (u32 i = 0; i < 6; i++) {
        ModelNode *node = nodes[i];
        if (node)
            (*visitor->methods)(visitor, node);
    }
}

void ModelNodeArray_setShown(ModelNode **nodes, s32 on)
{
    NodeShower visitor;
    visitor.methods = D_006B3310;
    visitor.on = on;
    visitAll(nodes, &visitor);
}

void ModelNodeArray_setMaterial(ModelNode **nodes, s32 material)
{
    NodeMaterial visitor;
    visitor.methods = D_006B3300;
    visitor.material = material;
    ModelNodeArray_visit(nodes, &visitor);
}

void ModelNodeArray_preDraw(ModelNode **nodes)
{
    NodeVisitor visitor;
    visitor.methods = D_006B32F0;
    ModelNodeArray_visit(nodes, &visitor);
}

void ModelNodeArray_update(ModelNode **nodes)
{
    NodeVisitor visitor;
    visitor.methods = D_006B32E0;
    ModelNodeArray_visit(nodes, &visitor);
}

}

/*
 * ModelChain. (Its constructor is in model/ModelChain_construct.cpp, one step of swinging in model/ModelChain_swing.cpp.)
 */

extern "C" {

void ModelChain_destruct_base(ModelChain *self)
{
    if (self->links)
        _ZdaPv(self->links);
}

void ModelChain_destruct(ModelChain *self)
{
    if (self->links)
        _ZdaPv(self->links);
}

/* Swings the chain, once in each update of the game, and writes the places of its links into the joints of the model. */
void ModelChain_apply(ModelChain *self)
{
    if (!playerDebug_areClothesStopped()) {
        if (self->owner->swings)
            ModelChain_swing(self);
        if (!self->held) {
            AxisMatrix *joints = Animator_getModelMtxArray((void *)self->owner->node->motion->model);
            AxisMatrix inverse = ModelNode_getInverseMatrix(self->owner->node);
            AxisMatrix joint;
            for (s32 i = 0; i < self->setup.count;) {
                ChainJoint *link = &self->links[i];
                ++i;
                Matrix_construct(&joint);
                /* matching device: this register. */
                register const AxisMatrix *world asm("s1") = &link->world;
                Matrix_multiply(&joint, &inverse, world);
                /* matching device: the address stays in its register across the call. */
                asm volatile("" : "+r"(world));
                if (!self->shown) {
                    joint.z = 0;
                    joint.y = 0;
                    joint.x = 0;
                }
                joints[link->joint] = joint;
            }
        }
    }
}

void ModelChain_update(ModelChain *)
{
}

/*
 * ModelChains
 */

void ModelChains_construct_base(ModelChains *self, ModelNode *node)
{
    self->node = node;
    self->swings = true;
    self->chains[1] = 0;
    self->chains[0] = 0;
    *(u128 *)&self->push = 0;
}

void ModelChainArray_construct(ModelChainArray *chains);

void ModelChains_construct(ModelChains *self, ModelNode *node)
{
    self->node = node;
    self->swings = true;
    *(u128 *)&self->push = 0;
    ModelChainArray_construct(&self->chains);
}

/* Makes a chain in place 0 or 1; the one that was there is deleted. */
void ModelChains_add(ModelChains *self, s32 slot, const ChainSetup &setup, ChainVisitor *visitor)
{
    if (self->node->motion == 0)
        return;
    /* matching device: the number is added to the address, not the other way round. */
    ModelChain **place = (ModelChain **)(slot * 4 + (u32)&self->chains);
    ModelChain *chain = *place;
    if (chain) {
        ModelChain_destruct(chain);
        _ZdlPv(chain);
        *place = 0;
    }
    chain = (ModelChain *)_Znwj(sizeof(ModelChain));
    ModelChain_construct(chain, self, &setup, visitor);
    *place = chain;
}

static inline void visitBoth(ModelChainArray *chains, ChainArrayVisitor *visitor)
{
    for (u32 i = 0; i < 2; ++i) {
        ModelChain *chain = chains->items[i];
        if (chain)
            (*visitor->methods)(visitor, chain);
    }
}

void ModelChains_apply(ModelChains *self)
{
    if (self->node->motion) {
        ChainArrayVisitor visitor;
        visitor.methods = D_006B32D0;
        visitBoth(&self->chains, &visitor);
        if (self->swings) {
            Vec factor = (Vec)makeVecHighFirst(0.93f, 0.93f, 0.93f, 0.0f);
            self->push = __builtin_mips5900_vmul(15, self->push, factor, self->push);
        }
        self->swings = false;
    }
}

/* From now on they can swing again. */
void ModelChains_update(ModelChains *self)
{
    if (self->node->motion) {
        ChainArrayVisitor visitor;
        visitor.methods = D_006B32C0;
            ModelChainArray_visit(&self->chains, &visitor);
        self->swings = true;
    }
}

void NodeShower_visit(NodeShower *self, ModelNode *node)
{
    ModelNode_setShown(node, self->on);
}

void NodeMaterial_visit(NodeMaterial *self, ModelNode *node)
{
    ModelNode_setMaterial(node, self->material);
}

void NodePreDraw_visit(NodeVisitor *, ModelNode *node)
{
    ModelNode_preDraw(node);
}

void NodeUpdate_visit(NodeVisitor *, ModelNode *node)
{
    ModelNode_update(node);
}

void ChainApply_visit(ChainArrayVisitor *, ModelChain *chain)
{
    ModelChain_apply(chain);
}

void ChainUpdate_visit(ChainArrayVisitor *, ModelChain *chain)
{
    ModelChain_update(chain);
}

}

/*
 * PlayerModel
 */

static inline s32 isEmpty(VecWords words)
{
    VecWords equal = __builtin_mips5900_pceqw(words, (VecWords)(u128)0);
    s32 r;
    /* matching device: 1 if all four words are 0. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(equal));
    return r;
}

/* A name as eight words. */
struct NameWords {
    VecWords lo, hi;

    bool isEmpty() const { return ::isEmpty(lo) && ::isEmpty(hi); }
};

extern "C" {
extern const ModelPoser::Methods ModelPoser_vtable;            /* ModelPoser_pose, ModelPoser_update */
void ModelChains_construct(ModelChains *self, ModelNode *node);
}

struct NewModelChains : ModelChains {
    NewModelChains(ModelNode *node);
};

struct NewModelPoser : ModelPoser {
    NewModelPoser(PlayerModel *model)
    {
        methods = &ModelPoser_vtable;
        owner = model;
    }
};

/* Loads nothing if the name is empty. */
PlayerModel::PlayerModel(const simd::Octaword &name, const simd::Octaword &fallback, s32 layers)
{
    node = new ModelNode;
    mover = 0;
    aims = false;
    if (!((const NameWords &)name).isEmpty())
        ModelNode_load(node, &name, &fallback, layers);
    chains = new NewModelChains(node);
    for (s32 i = 0; i < 3; i++) {
        joints[i].clear();
    }
    poser = new NewModelPoser(this);
    node->poser = poser;
}

extern "C" {

extern void *const ModelHolder_vtable[];                        /* the methods of PlayerModel */
void ModelChainArray_destruct(ModelChainArray *chains);

static inline __attribute__((always_inline)) void destroy(PlayerModel *self, s32 release)
{
    *(void *const **)self = ModelHolder_vtable;
    _ZdlPv(self->poser);
    ModelChains *chains = self->chains;
    if (chains) {
        ModelChainArray_destruct(&chains->chains);
        _ZdlPv(chains);
    }
    ModelHolder_removeMover(self);
    ModelNode *node = self->node;
    if (node) {
        ModelNode_destruct(node);
        _ZdlPv(node);
    }
    if (release)
        _ZdlPv(self);
}

void ModelHolder_destruct(PlayerModel *self)
{
    destroy(self, false);
}

void ModelHolder_delete(PlayerModel *self)
{
    destroy(self, true);
}

/* The model leaves the hand: from now on it has a place and a speed of its own. */
void ModelHolder_addMover(PlayerModel *self)
{
    if (self->mover)
        ModelHolder_removeMover(self);
    void *mover = _Znwj(4);
    FallingBody_construct(mover);
    self->mover = mover;
    self->startMoving();
}

void ModelHolder_removeMover(PlayerModel *self)
{
    void *mover = self->mover;
    if (mover) {
        FallingBody_destruct(mover);
        _ZdlPv(mover);
    }
    self->mover = 0;
}

void ModelHolder_setShown(void *model, s32 shown)
{
    PlayerModel *self = (PlayerModel *)model;
    u8 on = shown;
    ModelNode *node = self->node;
    if (node)
        ModelNode_setShown(node, on);
    self->setShown(on);
}

bool ModelHolder_isShown(PlayerModel *self)
{
    bool shown = false;
    ModelNode *node = self->node;
    if (node)
        shown = ModelNode_isShown(node);
    return shown;
}

/* With a mover the model is placed here and gets a small shadow. */
void ModelHolder_runPreDraw(PlayerModel *self)
{
    if (self->mover) {
        AxisMatrix matrix;
        Matrix_construct(&matrix);
        FallingBody_getMatrix(self->mover, &matrix);
        ModelNode_setMatrix(self->node, &matrix);
        ModelNode *node = self->node;
        node->shadowWidth = 5.0f;
        node->shadowDepth = 50.0f;
    }
    ModelNode *node = self->node;
    if (node)
        ModelNode_preDraw(node);
    self->preDraw();
}

void ModelHolder_runInteract(PlayerModel *self)
{
    self->interact();
}

void ModelHolder_runUpdate(PlayerModel *self)
{
    if (self->mover)
        FallingBody_update(self->mover);
    ModelNode *node = self->node;
    if (node)
        ModelNode_update(node);
    self->update();
}

static inline f32 between(f32 value, const f32 &lowest, const f32 &highest)
{
    return (value >? lowest) <? highest;
}

/* The weights of the joints that aim. */
void ModelHolder_updateAim(PlayerModel *self)
{
    for (s32 i = 0; i < 3; i++) {
        /* matching device: the joint is found by its distance in bytes. */
        PlayerModel *shifted = (PlayerModel *)((u8 *)self + i * sizeof(AimedJoint));
        if (shifted->joints[0].name)
            shifted->joints[0].weight = between(shifted->joints[0].weight + shifted->joints[0].change, 0.0f, 1.0f);
    }
    self->aims = true;
}

void ModelPoser_pose(ModelPoser *self)
{
    ModelHolder_aimJoints(self->owner);
    ModelChains *chains = self->owner->chains;
    if (chains)
        ModelChains_apply(chains);
}

void ModelPoser_update(ModelPoser *self)
{
    ModelHolder_updateAim(self->owner);
    ModelChains *chains = self->owner->chains;
    if (chains)
        ModelChains_update(chains);
}

/* The functions behind the arrays. */
void ModelNodeArray_visit(ModelNode **nodes, NodeVisitor *visitor)
{
    visitAll(nodes, visitor);
}

void ModelChainArray_construct(ModelChainArray *chains)
{
    chains->items[0] = 0;
    chains->items[1] = 0;
}

void ModelChainArray_visit(ModelChainArray *chains, ChainArrayVisitor *visitor)
{
    visitBoth(chains, visitor);
}

void ModelChainArray_destruct(ModelChainArray *chains)
{
    s32 left = 2;
    do {
        s32 i = left - 1;
        ModelChain **place = (ModelChain **)(i * 4 + (u32)chains);
        if (*place) {
            ModelChain *chain = *place;
            ModelChain_destruct(chain);
            _ZdlPv(chain);
            *place = 0;
        }
        left = i;
    } while (left != 0);
}

}
