/* matching device: -Os -G0 -fforce-addr. */
#include "game/entity/GalleryItemEntity.h"
#include "name_compare.h"

struct Name {
    u128 q[2];
    Name() { q[0] = 0; q[1] = 0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Transform { u128 row[4]; };
struct Params {
    Name id, pos, key;
    u8 matches(const Name &n) {
        return sameName(key.q[0], n.q[0]) && sameName(key.q[1], n.q[1]);
    }
};
struct Entry {
    const char *id, *names[3];
    u8 threshold[3], pad;
    u16 start, count;
};
struct Data {
    u8 pad[0x306];
    u8 flags[256];
    /* The index is added to the object address first and the member offset second (retail: n + data, then
       0x306 in the load); flags[n] gives data + n. */
    u8 test(int n) { u8 *d = (u8 *)this; d += n; return d[0x306]; }
};
extern "C" {
extern Data playerStatus;
extern void *stagePlaceholders;
extern Entry D_00699830[];
extern char GalleryItemEntity_vtable[], GalleryItemPart_vtable[];
extern char D_007185C8[], D_00718668[], D_00718678[], D_00718688[];
extern char D_00718698[], D_007186A8[], D_007186B8[], D_007186C8[], D_007186D8[];
void Entity_construct_base(GalleryItemEntity *, const char *, s32, Params *, s32);
void Matrix_construct(Transform *);
void ***getSceneManager();
s32 SceneManager_getFirst(void ****);
s32 PlaceholderTable_find(void *, const Name &);
void Placeholder_getMatrix(Transform *, s32);
/* matching device: load the transform directly into the caller's object. */
static inline Transform &load(Transform &tr, s32 id)
{
    Placeholder_getMatrix(&tr, id);
    return tr;
}
Name Octaword_fromText(const char *) throw();
GalleryItemEntityModel *Scene_createModel(s32, const Name &, const Transform &, s32);
s32 galleryItem_ownsAny(Entry *);
int strcmp(const char *, const char *);

void GalleryItemEntity_construct_base(GalleryItemEntity *self, Params *p)
{
    Entity_construct_base(self, D_00718668, sizeof(GalleryItemEntity), p, 5);
    *(void **)self = GalleryItemEntity_vtable;
    Matrix_construct((Transform *)self->matrix);
    self->itemMethods = GalleryItemPart_vtable;
    self->itemOwner = self;
    s32 h = SceneManager_getFirst((void ****)getSceneManager());
    Transform tr;
    Placeholder_getMatrix(&tr, PlaceholderTable_find(stagePlaceholders, p->pos));
    *(Transform *)self->matrix = tr;
    self->blinks = false;
    for (int i = 0; i < 3; ++i)
        self->models[i] = 0;
    Data *data = &playerStatus;
    for (unsigned j = 0; j < 15; ++j) {
        Entry *e = &D_00699830[j];
        if (p->matches(Octaword_fromText(e->id))) {
            if (!e->count) {
                self->models[0] = Scene_createModel(h, Octaword_fromText(e->names[0]), *(Transform *)self->matrix, 0);
                return;
            }
            /* The first index is read once the count is known to be non-zero (retail has the load behind the
               loop's entry test), so the loop is written with its guard. */
            int total = 0;
            int i = 0;
            if (i < e->count) {
                int first = e->start;
                do {
                    if (data->test(i + first))
                        ++total;
                    ++i;
                } while (i < e->count);
            }
            for (int i = 0; i < 3; ++i) {
                if (e->names[i]) {
                    self->models[i] = Scene_createModel(h, Octaword_fromText(e->names[i]), *(Transform *)self->matrix, 0);
                    if (total < e->threshold[i])
                        self->models[i]->visible = 0;
                }
            }
            if (!strcmp(e->id, D_007185C8)) {
                int clear = 1;
                for (int i = 3; i < 11; ++i) {
                    if (galleryItem_ownsAny(&D_00699830[i])) {
                        clear = 0;
                        break;
                    }
                }
                s32 id = PlaceholderTable_find(stagePlaceholders, Octaword_fromText(clear ? D_00718678 : D_007186D8));
                if (id) {
                    const Name &name = Octaword_fromText(D_00718688);
                    Scene_createModel(h, name, load(tr, id), 0);
                }
                const char *model = D_00718698;
                if (data->flags[0x84])
                    model = D_007186A8;
                id = PlaceholderTable_find(stagePlaceholders, Octaword_fromText(clear ? D_007186B8 : D_007186C8));
                if (id) {
                    const Name &name = Octaword_fromText(model);
                    Scene_createModel(h, name, load(tr, id), 0);
                }
            }
            break;
        }
    }
}
}
