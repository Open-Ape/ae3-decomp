/*
 * CurvePath (a smooth way through points), IndexPool (numbers drawn by lot) and enemy_splitWords.
 */
#include "game/enemies/navigation_path.h"
#include "game/enemies/navigation_math.h"

extern "C" {
extern u8 gameRandom[];                                 /* the random numbers of the game */
s32 Random_int(void *random, s32 low, s32 high);     /* a whole number from low to high - 1 */

/* Draws one of the numbers that are left and marks it as drawn. -1 if none is left. The mode "enemyspawn" chooses with it at
 * which of its places enemies appear. */
s32 IndexPool_take(IndexPool *self)
{
    s32 chosen = Random_int(gameRandom, 0, self->left);
    s32 count = self->count;
    s32 passed = 0;
    for (s32 i = 0; i < count; i++) {
        s32 number = self->numbers[i];
        if (number >= 0) {
            if (passed == chosen) {
                self->numbers[i] = -1;
                self->left--;
                return number;
            }
            passed++;
        }
    }
    return -1;
}

/* A point of the curve between start (progress 0) and end (progress 1). It leaves start in the direction from `before` to
 * `end` and comes to end in the direction from `start` to `after`, so that the pieces join without a bend. */
Vector curve_interpolate(const Vector *before, const Vector *start, const Vector *end, const Vector *after, f32 progress)
{
    f32 square = progress * progress;
    f32 cube = square * progress;
    f32 weight0 = cube * -0.5f + square - progress * 0.5f;
    f32 weight1 = cube * 1.5f - square * 2.5f + 1.0f;
    f32 weight2 = cube * -1.5f + square * 2.0f + progress * 0.5f;
    f32 weight3 = cube * 0.5f - square * 0.5f;

    Floats part0 = scale(*before, weight0);
    Floats part1 = scale(*start, weight1);
    Floats part2 = scale(*end, weight2);
    Floats part3 = scale(*after, weight3);
    Vector point;
    point = add(add(add(part0, part1), part2), part3);
    return point;
}

static inline __attribute__((always_inline)) Vector pointAt(const CurvePath *path, f32 progress)
{
    return curve_interpolate(&path->points[0], &path->points[1], &path->points[2], &path->points[3], progress);
}

/* CurvePath_measure stands here in the original file; it has a source of its own: navigation_path/CurvePath_measure.cpp. */

/*
 * Begins at the first point of the source. The first point also serves as the one before it. Returns 0 if there is no source
 * or if it has fewer than three points.
 * position is set to the second point, though the path begins at the first one; the next advance puts it right.
 */
s32 CurvePath_start(CurvePath *self)
{
    if (!self->source)
        return 0;
    self->source->start(self);
    self->points[0] = self->source->getPoint(self);
    if (!self->source->next(self))
        return 0;
    self->points[1] = self->points[0];
    self->position = self->points[2] = self->source->getPoint(self);
    if (!self->source->next(self))
        return 0;
    self->points[3] = self->source->getPoint(self);
    self->length = CurvePath_measure(self, 0.0f);
    self->progress = 0.0f;
    self->last = false;
    return 1;
}

/* Goes on by a part of the present piece (1: a whole piece, the most that a call can do) and sets the position. When the
 * source has no more points, one more piece follows, to its last point. Returns 0 at the end of the path. */
s32 CurvePath_advance(CurvePath *self, f32 step)
{
    if (step == 0.0f)
        return 1;
    self->progress += step;
    if (self->progress >= 1.0f) {
        if (self->last) {
            self->progress = 1.0f;
            if (self->source)
                self->source->finish(self);
            return 0;
        }
        self->progress -= 1.0f;
        if (self->source) {
            self->points[0] = self->points[1];
            self->points[1] = self->points[2];
            self->points[2] = self->points[3];
            if (self->source->next(self))
                self->points[3] = self->source->getPoint(self);
            else
                self->last = true;
            self->length = CurvePath_measure(self, self->progress);
        }
    }
    self->position = pointAt(self, self->progress);
    return 1;
}

/* a / sqrt(b). matching device: the processor has one instruction for it; retail has two idle ones before it. */
static inline f32 divideByRoot(f32 a, f32 b)
{
    f32 result;
    asm("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/*
 * Goes on by a distance in units; called once per frame with the speed. The same step of progress is a different distance at
 * different places of the curve: so a copy tries the step first, and the step is corrected with the distance that came out.
 * Returns 0 at the end of the path or without a source.
 */
s32 CurvePath_moveBy(CurvePath *self, f32 distance)
{
    if (distance == 0.0f)
        return 1;
    if (!self->source)
        return 0;
    f32 step = distance / self->length;
    self->source->save(self);
    CurvePath trial = *self;
    CurvePath_advance(&trial, step);
    Floats way = subtract(trial.position, self->position);
    step *= divideByRoot(distance, dot(way, way));
    self->source->restore(self);
    return CurvePath_advance(self, step);
}

/* Cuts a line into words at blanks and tabs. The line is changed: a 0 stands behind each word. words: gets the addresses, at
 * most `most` of them. Returns how many there are. Used for the lines of settings and scripts of the enemies. */
s32 enemy_splitWords(char *line, char **words, s32 most)
{
    s32 count = 0;
    u8 first;
    while ((first = *line)) {
        char letter = first;
        while (letter == ' ' || letter == '\t')
            letter = *++line;
        if (!*line)
            break;
        *words++ = line;
        ++count;
        while (*line && *line != ' ' && *line != '\t')
            ++line;
        if (*line)
            *line++ = 0;
        if (count == most)
            break;
    }
    return count;
}
}
