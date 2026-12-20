#include "common.h"

/* Layout inferred from the four control points and the callback slots. */
struct Path;
struct Source {
    virtual void reset(Path *);
    virtual s128 next(Path *);
    virtual s32 advance(Path *);
    virtual s32 begin(Path *);
    virtual s32 end(Path *);
    virtual void finish(Path *);
};

struct Path {
    s128 position;
    s128 points[4];
    s128 unk50;
    f32 t;
    f32 length;
    Source *source;
    bool last;
};

extern "C" s128 func_0018790C(const s128 *, const s128 *, const s128 *, const s128 *, f32);

static inline s128 sample(const Path *path, f32 t)
{
    return func_0018790C(&path->points[0], &path->points[1], &path->points[2], &path->points[3], t);
}

extern "C" f32 func_001879E4(Path *, f32);

extern "C" s32 func_00187C0C(Path *path, f32 dt)
{
    if (dt == 0.0f)
        return 1;
    path->t += dt;
    if (path->t >= 1.0f) {
        if (path->last) {
            path->t = 1.0f;
            if (path->source)
                path->source->finish(path);
            return 0;
        }
        path->t -= 1.0f;
        if (path->source) {
            path->points[0] = path->points[1];
            path->points[1] = path->points[2];
            path->points[2] = path->points[3];
            if (path->source->advance(path))
                path->points[3] = path->source->next(path);
            else
                path->last = true;
            path->length = func_001879E4(path, path->t);
        }
    }
    path->position = sample(path, path->t);
    return 1;
}
