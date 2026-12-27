typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Handler Handler;
struct Handler {
    int pad[4];
    int (*notify)(Handler *, unsigned, void *, void *, Vector, Vector);
};
extern int i3d_intersectTriangle(void *, void *, void *, Vector, Vector, unsigned char, int);

/* Modes 0, 1 and 3 constrain the intersection parameter to a line,
 * a forward ray and a segment respectively. */
#define DEFINE_QUERY(name, mode) \
int name(void *line, void *indices, void *vertices, Handler *handler, unsigned id, unsigned char flags) \
{ \
    Vector normal, hit; \
    if (!i3d_intersectTriangle(line, indices, vertices, normal, hit, flags, mode)) \
        return 0; \
    /* Keep the handler in its saved register after the query. */ \
    __asm__("" : "+r"(handler)); \
    if (handler && handler->notify) { \
        id = (id << 16) + 3; \
        __asm__("" : "+r"(id)); \
        if (!handler->notify(handler, id, indices, vertices, normal, hit)) \
            return -1; \
    } \
    return 1; \
}

DEFINE_QUERY(i3d_queryTriangleLine, 0)
DEFINE_QUERY(i3d_queryTriangleRay, 1)
DEFINE_QUERY(i3d_queryTriangleSegment, 3)
