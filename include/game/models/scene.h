#ifndef GAME_MODELS_SCENE_H
#define GAME_MODELS_SCENE_H

#include "game/types.h"
#include "game/models/i3d.h"

/*
 * Scene: everything that is drawn together: models, backgrounds, lights, fog, one weather effect and the small screens that
 * show the scene from another side. SceneManager holds all scenes by name and draws them.
 *
 * The stage has the scene "default"; menus, the gallery and the mini games make a scene of their own and hide or remove it at
 * the end. The usual way to a scene is
 *
 *     Scene *scene = SceneManager_find(getSceneManager(), name);       or SceneManager_getFirst for the one made first
 *
 * Course of a scene: SceneManager_create, Scene_addDefaultLights or Scene_loadLights, Scene_createModel for each model.
 * In each frame: the owner calls Scene_preDraw and Scene_update, SceneManager_draw draws all scenes. SceneManager_remove
 * deletes the scene with all its models.
 *
 * The files of a stage bring their data in sections (scene_loadFiles reads them): "i3r" models, "ops" places for copies of a
 * model, "ltb" lights, "occ" occluders, "rsv" zones, "fog", "cts" textures that move.
 *
 * Original names: Scene::Ambient, Scene::DirLight, Scene::PointLight, Scene::HemiSphLight, Scene::SpotLight,
 * Scene::LightManager and Scene::LightManager::LightRegion (signatures of LMAlloc<T>::allocate). All other names are ours.
 */

struct Model;               /* a drawn object with skeleton and motions, 0x120 bytes */
struct RenderContext;       /* takes the drawing commands of one pass; renderContexts has all of them */
struct SceneCamera;         /* 0x10 bytes; D_0064943C is the one of the player's view */
struct SceneOccluders;      /* big flat things that hide what is behind them, and the test of a sphere against the view */
struct SceneZones;          /* boxes of the stage; the ones with a player or camera in them are active */
struct ModelAnimation;

/* A matrix whose rows have names. The functions of the scene take a Matrix (game/models/i3d.h); this has the same contents. */
struct SceneMatrix {
    simd::Vector x, y, z, w;    /* w: the position */

    operator const Matrix &() const { return *(const Matrix *)this; }
};

/* A place in a list: the iterator of std::vector. */
template <class T> struct VectorPlace {
    T *place;

    explicit VectorPlace(T *const &place) : place(place) {}
    T *const &base() const { return place; }
    T &operator*() const { return *place; }
    VectorPlace &operator++() { ++place; return *this; }
    VectorPlace &operator--() { --place; return *this; }
    VectorPlace operator--(int) { VectorPlace old = *this; --place; return old; }
    VectorPlace operator++(int) { VectorPlace old = *this; ++place; return old; }
    VectorPlace operator+(const s32 &count) const { return VectorPlace(place + count); }
    VectorPlace operator-(const s32 &count) const { return VectorPlace(place - count); }
};

template <class T> inline bool operator==(const VectorPlace<T> &a, const VectorPlace<T> &b) { return a.base() == b.base(); }
template <class T> inline bool operator!=(const VectorPlace<T> &a, const VectorPlace<T> &b) { return a.base() != b.base(); }
template <class T> inline s32 operator-(const VectorPlace<T> &a, const VectorPlace<T> &b) { return a.base() - b.base(); }

/* What std::vector is in the game. */
template <class T> struct SceneVector {
    typedef VectorPlace<T> Place;
    typedef VectorPlace<const T> ConstPlace;

    T *start, *finish, *limit;

    Place begin() { return Place(start); }
    Place end() { return Place(finish); }
    ConstPlace begin() const { return ConstPlace(start); }
    ConstPlace end() const { return ConstPlace(finish); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 index) { return *(begin() + index); }
    const T &operator[](u32 index) const { return *(begin() + index); }
};

/* The lists of the lights have a word for the allocator in front. */
template <class T> struct LightVector {
    typedef VectorPlace<T> Place;
    typedef VectorPlace<const T> ConstPlace;

    s32 allocator;          /* never used */
    T *start, *finish, *limit;

    Place begin() { return Place(start); }
    Place end() { return Place(finish); }
    ConstPlace begin() const { return ConstPlace(start); }
    ConstPlace end() const { return ConstPlace(finish); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 index) { return *(begin() + index); }
};

/* Fog. The density grows evenly from nearest to farthest; 0 = none. */
struct Fog {
    simd::Vector color;     /* 0x00: red, green, blue from 0 to 1 */
    f32 nearest;            /* 0x10: distance from the camera */
    f32 nearestDensity;     /* 0x14: density at this distance */
    f32 farthest;           /* 0x18 */
    f32 farthestDensity;    /* 0x1C */
};

/* The same as a scene keeps it, and as the drawing functions take it (I3dFog_prepare). */
struct FogData {
    f32 red, green, blue;   /* 0x00 */
    s32 unknown_0C;
    f32 nearest;            /* 0x10 */
    f32 nearestDensity;     /* 0x14 */
    f32 farthest;           /* 0x18 */
    f32 farthestDensity;    /* 0x1C */
};

/* The number of a light: its kind here, its place in the list of its kind in the lower 12 bits. */
enum LightId {
    LIGHT_NONE = -1,
    LIGHT_AMBIENT = 0x1000,
    LIGHT_DIRECTIONAL = 0x2000,
    LIGHT_POINT = 0x3000,
    LIGHT_HEMISPHERE = 0x4000,
    LIGHT_SPOT = 0x5000,
    LIGHT_KIND = 0xF000,
    LIGHT_INDEX = 0x0FFF
};

/* Up to this many lights of each kind shine on one model; ambient light is only added up. */
enum { LIGHTS_ON_MODEL = 4 };

/* The lights that shine on one model, as they go to the drawing library. */
struct LightSet {
    struct Directional { simd::Vector direction, color; };
    struct Point { simd::Vector position, color; };
    struct Hemisphere { simd::Vector direction, color, otherColor; };
    struct Spot { simd::Vector position, direction, color; f32 innerAngle, outerAngle; };

    /* Counts and lists in the order of the library. */
    struct Parameters {
        simd::Vector ambient;
        s32 directionalCount;
        Directional *directional;
        s32 pointCount;
        Point *points;
        s32 spotCount;
        Spot *spots;
        s32 hemisphereCount;
        Hemisphere *hemispheres;
        s32 unknown_30;             /* another kind of light that scenes do not have */
        void *unknown_34;           /* always 0 */
    };

    s32 mask;                       /* 0x000: only lights with one of these bits; -1 for all */
    simd::Vector ambient;           /* 0x010: 1.0 = full light */
    simd::Vector unknown_20;        /* 0x020: 0; (0, 0, 1) for backgrounds, but nothing reads it */
    Directional directional[LIGHTS_ON_MODEL];
    s32 directionalCount, directionalLimit; /* 0x0B0 */
    Point points[LIGHTS_ON_MODEL];
    s32 pointCount, pointLimit;             /* 0x140 */
    Hemisphere hemispheres[LIGHTS_ON_MODEL];
    s32 hemisphereCount, hemisphereLimit;   /* 0x210 */
    Spot spots[LIGHTS_ON_MODEL];
    s32 spotCount, spotLimit;               /* 0x320 */
    Parameters parameters;          /* 0x330 */
};                                  /* 0x370 */

/* A small screen in the picture ("subscreen") shows the scene from a camera of its own: sub cameras, the monkey radar. */
struct SubScreenSource {
    virtual bool isOn();                        /* 0x00 */
    virtual simd::Vector getPosition();         /* 0x04: of the camera */
    virtual bool getCamera(SceneCamera *out);   /* 0x08 */
    virtual bool getSize(s32 *widthAndHeight);  /* 0x0C: two numbers */
};

struct SubScreen {
    SubScreenSource *source;    /* 0x00 */
    bool isFresh;               /* 0x04: isOn and the matrices are those of this frame */
    bool isOn;                  /* 0x05 */
    Matrix toSides;             /* 0x10: the point seen from the four sides of the view; negative: outside */
    Matrix toView;              /* 0x50: into the space of the camera */

    explicit SubScreen(SubScreenSource *source) : source(source), isFresh(false), isOn(false) {}
};                              /* 0x90 */

struct Scene {
    struct Light;
    struct Ambient;
    struct DirLight;
    struct PointLight;
    struct HemiSphLight;
    struct SpotLight;
    struct LightManager;

    struct Models {
        SceneVector<Model *> models;        /* 0x00 */
        SceneVector<Model *> backgrounds;   /* 0x0C: drawn first and always around the camera */
    };

    struct Animations {
        Scene *scene;                       /* 0x00 */
        SceneVector<ModelAnimation *> list; /* 0x04 */
    };

    /* What SceneEffect is: Scene_setEffect makes it. The script function set_scene_eff calls them by these names. */
    enum EffectKind {
        EFFECT_SNOW = 0,
        EFFECT_RAIN = 1,
        EFFECT_LENSFLARE = 2,
        EFFECT_SHIMMER = 3,
        EFFECT_MIST = 4
    };

    simd::Octaword name;                /* 0x00 */
    s32 hidden;                         /* 0x20: not 0: models are not drawn; the small screens still are */
    Models *models;                     /* 0x24 */
    LightManager *lights;               /* 0x28 */
    SceneOccluders *occluders;          /* 0x2C */
    SceneZones *zones;                  /* 0x30 */
    SceneVector<SubScreen> *subScreens; /* 0x34 */
    s32 subScreensInTurn;               /* 0x38: 1: only one small screen in each frame, by turns. Nothing sets it. */
    s32 subScreenCount;                 /* 0x3C: small screens that were on in the last frame */
    u64 frame;                          /* 0x40: counts the frames, for the turns */
    struct SceneEffect *effect;         /* 0x48: weather or 0 */
    FogData *fog;                       /* 0x4C: 0 for none */
    Animations *animations;             /* 0x50 */
    u64 mask;                           /* 0x58: only models with one of these bits are drawn; -1 for all */
    u8 red, green, blue, alpha;         /* 0x60: laid over the finished picture; 128 each at the start: no change */
    bool mixesColor;                    /* 0x64: true: the picture is mixed with the color, alpha 128 = only the picture.
                                           false: the color is taken away from it, the rest multiplied by alpha / 128 */
};                                      /* 0x70 */

/* The base class of all lights. A light ignores the setters for what it has not. */
struct Scene::Light {
    simd::Octaword name;    /* 0x10 */
    simd::Vector color;     /* 0x30: 1.0 = full light; may be more */
    bool off;               /* 0x40 */
    s32 mask;               /* 0x44: shines on models whose LightSet::mask has one of these bits; 15 for new lights */

    Light(const simd::Octaword &name, simd::Vector color) : name(name), color(color), off(false), mask(15) {}
    Light(const Light &other);

    virtual ~Light() {}
    virtual void setOtherColor(simd::Vector);   /* 0x08 */
    virtual simd::Vector getOtherColor();       /* 0x0C */
    virtual void setDirection(simd::Vector);    /* 0x10 */
    virtual simd::Vector getDirection();        /* 0x14 */
    virtual void setPosition(simd::Vector);     /* 0x18 */
    virtual simd::Vector getPosition();         /* 0x1C */
    virtual void setParameter(const char *name, simd::Vector value);    /* 0x20: "innerAngle", "outerAngle" */
    virtual simd::Vector getParameter(const char *name);                /* 0x24 */
    virtual s32 getKind() = 0;                  /* 0x28: 1 to 5, as LightId >> 12 */
};                          /* 0x50 */

/* Light from everywhere. */
struct Scene::Ambient : Scene::Light {
    Ambient(const simd::Octaword &name, simd::Vector color) : Light(name, color) {}
    virtual ~Ambient() {}
    virtual s32 getKind();
};                          /* 0x50 */

/* Light from far away, like the sun. */
struct Scene::DirLight : Scene::Light {
    simd::Vector direction; /* 0x50: towards the light */

    DirLight(const simd::Octaword &name, simd::Vector direction, simd::Vector color) : Light(name, color), direction(direction) {}
    DirLight(const DirLight &other);
    virtual ~DirLight() {}
    virtual void setDirection(simd::Vector direction);
    virtual simd::Vector getDirection();
    virtual s32 getKind();
};                          /* 0x60 */

/* Light from a point into all directions. */
struct Scene::PointLight : Scene::Light {
    simd::Vector position;  /* 0x50: with the radius in the last lane; its square makes the color stronger */

    PointLight(const PointLight &other);
    virtual ~PointLight() {}
    virtual void setPosition(simd::Vector position);
    virtual simd::Vector getPosition();
    virtual s32 getKind();
};                          /* 0x60 */

/* Light from a half of the sky: two colors, for surfaces that look towards the light and for those that look away. */
struct Scene::HemiSphLight : Scene::Light {
    simd::Vector direction;     /* 0x50 */
    simd::Vector otherColor;    /* 0x60: probably the color from below */

    HemiSphLight(const HemiSphLight &other);
    virtual ~HemiSphLight() {}
    virtual void setOtherColor(simd::Vector color);
    virtual simd::Vector getOtherColor();
    virtual void setDirection(simd::Vector direction);
    virtual simd::Vector getDirection();
    virtual s32 getKind();
};                              /* 0x70 */

/* A cone of light. */
struct Scene::SpotLight : Scene::Light {
    simd::Vector direction; /* 0x50 */
    simd::Vector position;  /* 0x60 */
    f32 innerAngle;         /* 0x70: radians from the middle; full light up to here */
    f32 outerAngle;         /* 0x74: no light from here on */

    SpotLight(const SpotLight &other);
    SpotLight &operator=(const SpotLight &other);
    virtual ~SpotLight() {}
    virtual void setDirection(simd::Vector direction);
    virtual simd::Vector getDirection();
    virtual void setPosition(simd::Vector position);
    virtual simd::Vector getPosition();
    virtual void setParameter(const char *name, simd::Vector value);
    virtual simd::Vector getParameter(const char *name);
    virtual s32 getKind();
};                          /* 0x80 */

/*
 * The lights of a scene and the places where they shine. A light has regions: boxes or spheres in the stage; at their edge it
 * grows weaker. A new light first gets a region without a border, the first real region takes its place.
 *
 * Models that move ask for the lights at their position (LightManager_collectAt). So that this is fast the regions lie in an
 * octree: call Scene_buildLightTree after lights were added or regions changed.
 */
struct Scene::LightManager {
    struct LightRegion {
        enum Shape { EVERYWHERE = -1, BOX = 0, SPHERE = 1 };

        Matrix matrix;          /* 0x00: from the region into the world */
        simd::Vector size;      /* 0x40: half the edges of a box, or the radius in the first lane */
        simd::Vector high, low; /* 0x50: corners of the box around it in the world */
        s32 shape;              /* 0x70 */
        s32 light;              /* 0x74: LightId */

        /* A region without a border. */
        explicit LightRegion(s32 light) : shape(EVERYWHERE), light(light) {}
    };                          /* 0x80 */

    /* A node of the octree: a box with the regions that fit into it but into none of its children. */
    struct Tree {
        simd::Vector center;        /* 0x00 */
        simd::Vector halfSize;      /* 0x10 */
        SceneVector<LightRegion *> regions; /* 0x20 */
        bool hasChildren;           /* 0x2C */
        Tree *children[8];          /* 0x30: 0 for an empty one */
    };                              /* 0x50 */

    LightVector<DirLight> directional;      /* 0x00 */
    LightVector<PointLight> points;         /* 0x10 */
    LightVector<HemiSphLight> hemispheres;  /* 0x20 */
    LightVector<Ambient> ambients;          /* 0x30 */
    LightVector<SpotLight> spots;           /* 0x40 */
    LightVector<LightRegion> regions;       /* 0x50 */
    Tree *tree;                             /* 0x60: 0: all regions are tried */
};

/* All scenes, in the order in which they were made. */
struct SceneManager {
    /* std::list: a ring of nodes, where end->next is the first one. */
    struct Link { Link *next, *previous; };
    struct Node : Link { Scene *scene; };
    struct List { Node *end; };

    List *scenes;           /* 0x00 */
    s32 nextContext;        /* 0x04: the next free place in renderContexts for a small screen; 1 again in each frame */
};

extern "C" {
/* The manager; made at the first call. */
SceneManager *getSceneManager();
/* Makes an empty scene. If there is another one already, the new scene is hidden (see Scene_setHidden). */
Scene *SceneManager_create(SceneManager *self, const simd::Octaword &name);
/* The scene with this name, or 0. */
Scene *SceneManager_find(SceneManager *self, const simd::Octaword &name);
/* The scene that was made first; there must be one. */
Scene *SceneManager_getFirst(SceneManager *self);
/* Deletes the scene with this name and everything in it. */
void SceneManager_remove(SceneManager *self, const simd::Octaword &name);
/* Draws all scenes; once in each frame. */
void SceneManager_draw(SceneManager *self);

/* 1: the models are not drawn, 0: they are. */
void Scene_setHidden(Scene *self, s32 hidden);
/* Moves on the weather and what moves by itself on models; once in each frame of the game. */
void Scene_update(Scene *self);
/* The second part of that, when the models have their pose of this frame. */
void Scene_preDraw(Scene *self);

/* --- Models. isBackground: 1: it is drawn first and moves with the camera. --- */

/* Makes a model from the files that are loaded and puts it into the scene. type is the name in the files; if the scene has a
 * model of this name already, the new one is called type_1, type_2, ... */
Model *Scene_createModel(Scene *self, const simd::Octaword &type, const Matrix &matrix, s32 isBackground);
/* The same with a second, simpler type for distances from 200 on. */
Model *Scene_createModelWithFar(Scene *self, const simd::Octaword &type, const simd::Octaword &farType,
                                const Matrix &matrix, s32 isBackground);
/* Makes one copy of a type for each place in a list ("ops"). 0, or -1 if the data is something else. */
s32 Scene_placeModels(Scene *self, const simd::Octaword &type, const void *places);
/* The model or background with this name, or 0. */
Model *Scene_findModel(Scene *self, const simd::Octaword &name);
/* Takes a model out of the scene and deletes it. */
void Scene_deleteModel(Scene *self, Model *model);
/* The same by name. false if there is none. */
s32 Scene_deleteModelByName(Scene *self, const simd::Octaword &name);
s32 Scene_getModelCount(Scene *self);
s32 Scene_getBackgroundCount(Scene *self);
/* First all models, then the backgrounds. */
Model *Scene_getModelAt(Scene *self, u32 index);
/* Whether a sphere (radius in the last lane) can be seen by the camera or on a small screen; depth gets its distance. */
s32 Scene_isVisible(Scene *self, simd::Vector sphere, f32 *depth);

/* --- What moves by itself on a model. name is its own name; material, node and motion are names in the model. --- */

/* The texture of a material slides: offset at the start and way per frame, 1.0 = the whole texture. */
void Scene_addTextureScroll(Scene *self, const simd::Octaword &name, const simd::Octaword &model,
                            const simd::Octaword &material, s32 layer, simd::Vector offset, simd::Vector speed);
/* The texture turns: 1.0 = once around. */
void Scene_addTextureRotation(Scene *self, const simd::Octaword &name, const simd::Octaword &model,
                              const simd::Octaword &material, s32 layer, simd::Vector angle, simd::Vector speed);
/* A node of the model moves and turns the texture. stepsU, stepsV: it jumps by 1/steps; 0: it slides. */
void Scene_addTextureNode(Scene *self, const simd::Octaword &name, const simd::Octaword &model,
                          const simd::Octaword &material, s32 layer, const simd::Octaword &node, s32 stepsU, s32 stepsV);
/* The model plays a motion again and again. */
void Scene_addModelMotion(Scene *self, const simd::Octaword &name, const simd::Octaword &model, const simd::Octaword &motion);

/* --- Lights. id is a LightId. After adding call Scene_buildLightTree. --- */

/* Removes all lights and adds "ambient", "sun1" and "sun2": white light for menus and before the lights of a stage. */
void Scene_addDefaultLights(Scene *self);
/* Adds the lights and regions of a file ("ltb"). Their number, or -1 if the data is something else. */
s32 Scene_loadLights(Scene *self, const void *data);
/* Each copies the light and gives back its id. */
s32 Scene_addAmbient(Scene *self, const Scene::Ambient &light);
s32 Scene_addDirLight(Scene *self, const Scene::DirLight &light);
s32 Scene_addPointLight(Scene *self, const Scene::PointLight &light);
s32 Scene_addHemiSphLight(Scene *self, const Scene::HemiSphLight &light);
s32 Scene_addSpotLight(Scene *self, const Scene::SpotLight &light);
void Scene_clearLights(Scene *self);
void Scene_buildLightTree(Scene *self);
/* 0 if there is none. The pointer is good until the next light is added. */
Scene::Light *Scene_getLight(Scene *self, s32 id);
Scene::Light *Scene_findLight(Scene *self, const simd::Octaword &name);
s32 Scene_findLightId(Scene *self, const simd::Octaword &name);
s32 Scene_getLightCount(Scene *self);
/* Writes the ids of all lights; there must be room for Scene_getLightCount. */
void Scene_getLightIds(Scene *self, s32 *ids);
const simd::Octaword *Scene_getLightName(Scene *self, s32 id);
simd::Vector Scene_getLightColor(Scene *self, s32 id);
void Scene_setLightColor(Scene *self, s32 id, simd::Vector color);
/* The second color of a hemisphere light; 0 for all others. */
simd::Vector Scene_getLightOtherColor(Scene *self, s32 id);
void Scene_setLightOtherColor(Scene *self, s32 id, simd::Vector color);
simd::Vector Scene_getLightDirection(Scene *self, s32 id);
void Scene_setLightDirection(Scene *self, s32 id, simd::Vector direction);
simd::Vector Scene_getLightPosition(Scene *self, s32 id);
void Scene_setLightPosition(Scene *self, s32 id, simd::Vector position);
s32 Scene_getLightKind(Scene *self, s32 id);
u8 Scene_isLightOff(Scene *self, s32 id);
void Scene_setLightOff(Scene *self, s32 id, bool off);

/* --- Fog and weather --- */

void Scene_setFog(Scene *self, const Fog &fog);
/* false if the scene has no fog. */
s32 Scene_getFog(Scene *self, Fog *out);
void Scene_removeFog(Scene *self);
/* Replaces the weather; kind is a Scene::EffectKind. */
void Scene_setEffect(Scene *self, u32 kind);
void Scene_removeEffect(Scene *self);
/* Sets a value of the weather by its name (16 bytes): "PARTICLE_NUM", "SPEED", "FAR_Z", ...; see the classes in scene.cpp. */
void Scene_setEffectParameter(Scene *self, u128 name, simd::Vector value);

/* --- Small screens --- */

void Scene_addSubScreen(Scene *self, SubScreenSource *source);
void Scene_removeSubScreen(Scene *self, SubScreenSource *source);

/* --- Occluders and zones of a stage --- */

void Scene_loadOccluders(Scene *self, const u8 *data);      /* "occ" */
void Scene_loadZones(Scene *self, const void *data);        /* "rsv" */
/* In each frame: forget the points of the last one, add the player and the cameras, then find the zones they are in. */
void Scene_clearZonePoints(Scene *self);
void Scene_addZonePoint(Scene *self, simd::Vector point);
void Scene_addSubScreensToZones(Scene *self);
void Scene_updateZones(Scene *self);
}

#endif
