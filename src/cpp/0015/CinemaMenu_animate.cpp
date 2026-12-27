#include "m2c_ee_packed.h"

namespace {
typedef long long v2di __attribute__((vector_size(16)));

extern "C" u128 simd_Vector_with(u128, int, float);

struct Lane {
    u128 *const p;
    int index;
    Lane(u128 *v, int i) : p(v), index(i) {}

    operator float() const
    {
        u128 bits;
        /* matching device: Preserve the shift delay before extracting the selected word. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
            : "=r"(bits) : "r"(index * 4), "r"(*p));
        float result;
        /* matching device: Transfer just the low word. */
        asm("sll %0,%1,0" : "=r"(result) : "r"(bits));
        return result;
    }

    void setInline(float value) const
    {
        /* matching device: Keep the original lane mask in t7 up to the word extraction. */
        register v2di baseMask asm("t7") = (v2di)(u128)0xFFFFFFFF;
        float bits = value;
        v2di mask = baseMask;
        /* matching device: Extract the scalar into t5 and release the binding before rotation. */
        register v2di low asm("t5");
        asm("pand %0,%1,%2" : "=r"(low) : "r"(bits), "r"(mask));
        v2di word = low;
        int shift = 16 - index * 4;
        /* matching device: Rotate the word and its mask together after the shift delay. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(shift));
        mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
        *p = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)*p, mask), word);
    }

    void operator=(float value) const
    {
        u128 *v = p;
        *v = simd_Vector_with(*v, index, value);
    }
};

struct Vector {
    u128 q;
    Lane operator[](int index) { return Lane(&q, index); }
};

/* matching device: X and size are different fields at the same offset of one record, so the compiler
 * knows that a store to one cannot change the other and orders the loads as retail does. */
struct Place { float x[0]; float size; u8 tail[28]; };
struct Menu;
static inline Place *places(Menu *m) { return (Place *)((u8 *)m + 4); }
static inline Place *extents(Menu *m) { return (Place *)((u8 *)m + 12); }

/* Offsets inferred from the menu initializer and the 32-byte row stride. */
struct Clip { u8 pad[8]; float length; };
struct Object { Clip *clip; };
struct Row { Object *obj; float x, offset, size, scale; int id; float alpha, frame; };
struct Menu {
    Row rows[10];
    int count, order[10], selected;
    u8 forward, pad[7];
    Object *title;
    u8 active;
};
struct State { int group; char name[32]; int selected; float x; u8 forward; u8 pad[3]; };
struct Target { float x, size; };

/* matching device: Keep a separate base for each row column.
 * The field 16 bytes after offset is alpha. The one after size is frame. */
struct Column { float value; u8 pad[12]; int id; u8 tail[12]; };
struct Motion { float value; u8 pad[12]; union { float level; int bits; }; u8 tail[12]; };
struct Part { Column rows[10]; int order[10]; };
static inline Part *part(Menu *m) { return (Part *)((u8 *)m + 4); }
static inline Motion *offsets(Menu *m) { return (Motion *)((u8 *)m + 8); }
static inline Motion *sizes(Menu *m) { return (Motion *)((u8 *)m + 12); }

extern "C" {
extern Target D_00633DF8[];
extern void *D_006A5AA0, *D_006A5AB0, *windowManager;
extern Vector D_00731210;
extern float D_00731220;
void *_Znwj(unsigned);
void WindowManager_construct(void *);
void Layout_setFlags(Object *, int);
void Layout_setOpacity(Object *, float, u8);
/* matching device: the caller passes an argument that the definition does not read. */
void captionKeeper_hide(void *);
void Layout_setOffset(Object *, float, float);
void Layout_setPictureScale(Object *, int, float, float);
u128 Layout_getPicturePoint(Object *, int, int);
void WindowManager_setTextPlace(void *, int, s128);
float WindowManager_setTextOpacity(void *, int, float);
void Layout_setFrame(Object *, float);
/* matching device: the second argument is an index here; the definition types it as a pointer. */
State *CinemaMenu_getItem(Menu *, int);
int CinemaMenu_getItemIndex(Menu *, int);
void CinemaMenu_animateScreening(Menu *, float);
void CinemaMenu_animateFile(Menu *, float);
void CinemaMenu_animateActors(Menu *, float);
void CinemaMenu_animateSets(Menu *, float);
void CinemaMenu_animateCamera(Menu *, float);
void CinemaMenu_animateRename(Menu *, float);
void CinemaMenu_animateMusic(Menu *, float);
void CinemaMenu_animateSounds(Menu *, float);
void CinemaMenu_animateSubtitles(Menu *, float);
void CinemaMenu_animateReturn(Menu *, float);
float sinf(float);
float cosf(float);
void cameraKeeper_setTarget(void *, u128);
}

static inline void *manager()
{
    if (!windowManager) {
        void *p = _Znwj(4096);
        WindowManager_construct(p);
        windowManager = p;
    }
    return windowManager;
}

/* matching device: Order the two scalar reads before packing their low words. */
static inline s128 packXY(float x, float y) { return m2c_ee_ppacw_bits(y, x); }

}

/* Moves the icons and lists one frame further to their places, fades them and turns the background camera slowly. */
extern "C" void CinemaMenu_animate(Menu *m)
{
    Layout_setFlags(m->title, 12);
    Layout_setOpacity(m->title, .86f, 0);
    captionKeeper_hide(D_006A5AB0);
    void *mgr = manager();
    int i;

    for (i = 0; i < m->count; ++i) {
        int n = i - m->selected + 10;
        Layout_setFlags(m->rows[part(m)->order[i]].obj, 12);
        float step;
        if (m->forward) {
            int r = part(m)->order[i];
            float x = places(m)[r].x[0];
            float targetX = D_00633DF8[n].x;
            float size = extents(m)[r].size;
            register float targetSize asm("$f3") = D_00633DF8[n].size;
            targetSize = targetSize - size;
            float xDelta = targetX - x;
            step = targetSize * .2f;
            size += step;
            x += xDelta * .2f;
            places(m)[r].x[0] = x;
            extents(m)[r].size = size;
        } else {
            int r = part(m)->order[i];
            float x = places(m)[r].x[0];
            float targetX = D_00633DF8[n].x;
            float size = extents(m)[r].size;
            float targetSize = D_00633DF8[n].size;
            targetSize = size - targetSize;
            float xDelta = x - targetX;
            step = targetSize * .2f;
            size -= step;
            x -= xDelta * .2f;
            places(m)[r].x[0] = x;
            extents(m)[r].size = size;
        }

        int r = part(m)->order[i];
        Layout_setOffset(m->rows[r].obj, part(m)->rows[r].value - offsets(m)[r].value, -.2f);
        r = part(m)->order[i];
        Layout_setPictureScale(m->rows[r].obj, 0, sizes(m)[r].value, sizes(m)[r].value);
        Vector pos;
        pos.q = Layout_getPicturePoint(m->rows[part(m)->order[i]].obj, 0, 4);
        /* matching device: Form the two 1.0f lanes from a shared integer constant. */
        WindowManager_setTextPlace(mgr, part(m)->rows[part(m)->order[i]].id,
                      m2c_ee_ppacw(m2c_ee_ppacw_bits(0x3f800000, 0x3f800000),
                                   packXY(pos[0] + .02f, pos[1] + .09f)));

        if (m->selected == i) {
            r = part(m)->order[i];
            /* matching device: Store saturated alpha as the integer bit pattern for 1.0f. */
            if (offsets(m)[r].level >= .91999996f)
                offsets(m)[r].bits = 0x3f800000;
            else
                offsets(m)[r].level += .08f;
            r = part(m)->order[i];
            if (m->rows[r].obj->clip->length - 1 <= sizes(m)[r].level)
                sizes(m)[r].level = 1;
            else
                sizes(m)[r].level += 1;
        } else {
            r = part(m)->order[i];
            float alpha = offsets(m)[r].level;
            sizes(m)[r].level = 0;
            if (alpha <= .08f)
                offsets(m)[r].level = 0;
            else
                offsets(m)[r].level = alpha - .08f;
        }
        r = part(m)->order[i];
        float alpha = offsets(m)[r].level;
        WindowManager_setTextOpacity(mgr, part(m)->rows[r].id, alpha);
        r = part(m)->order[i];
        /* matching device: Compute the frame and object addresses separately from the row offset. */
        int offset = r << 5;
        Row *frame = (Row *)((u32)m + offset);
        asm("" : "+r"(offset) : "r"(frame));
        Layout_setFrame(((Row *)(offset + (u32)m))->obj, frame->frame);
        CinemaMenu_getItem(m, part(m)->order[i])->x = pos[0];
    }

    if (m->active) {
        for (i = 0; i < m->count; ++i) {
            int r = part(m)->order[i];
            offsets(m)[r].value += (.2f - offsets(m)[r].value) * .2f;
            if (i != m->selected)
                m->rows[r].scale -= m->rows[r].scale * .2f;
            else
                Layout_setOffset(m->rows[r].obj, part(m)->rows[r].value - offsets(m)[r].value, -.2f);
            r = part(m)->order[i];
            Layout_setOpacity(m->rows[r].obj, m->rows[r].scale, 0);
        }
    } else {
        for (i = 0; i < m->count; ++i) {
            /* matching device: Retain the byte index in t7 across the loop branch. */
            register int off asm("t7") = i << 2;
            int r = ((Menu *)((u8 *)m + off))->order[0];
            float shift = offsets(m)[r].value;
            float scale = m->rows[r].scale;
            shift -= shift * .2f;
            scale += (1 - scale) * .2f;
            offsets(m)[r].value = shift;
            m->rows[r].scale = scale;
            Layout_setOpacity(m->rows[r].obj, m->rows[r].scale, 0);
        }
    }

    CinemaMenu_animateScreening(m, offsets(m)[CinemaMenu_getItemIndex(m, 0)].level);
    CinemaMenu_animateFile(m, offsets(m)[CinemaMenu_getItemIndex(m, 1)].level);
    CinemaMenu_animateActors(m, offsets(m)[CinemaMenu_getItemIndex(m, 2)].level);
    CinemaMenu_animateSets(m, offsets(m)[CinemaMenu_getItemIndex(m, 3)].level);
    CinemaMenu_animateCamera(m, offsets(m)[CinemaMenu_getItemIndex(m, 4)].level);
    CinemaMenu_animateRename(m, offsets(m)[CinemaMenu_getItemIndex(m, 5)].level);
    CinemaMenu_animateMusic(m, offsets(m)[CinemaMenu_getItemIndex(m, 6)].level);
    CinemaMenu_animateSounds(m, offsets(m)[CinemaMenu_getItemIndex(m, 7)].level);
    CinemaMenu_animateSubtitles(m, offsets(m)[CinemaMenu_getItemIndex(m, 8)].level);
    CinemaMenu_animateReturn(m, offsets(m)[CinemaMenu_getItemIndex(m, 9)].level);

    float x = -sinf(D_00731220);
    float z = -cosf(D_00731220);
    /* matching device: Inline only the first insertion and keep the next two lane references. */
    D_00731210[0].setInline(x);
    D_00731210[1] = 8.f;
    D_00731210[2] = z;
    cameraKeeper_setTarget(D_006A5AA0, D_00731210.q);
    if (D_00731220 >= 6.2794f)
        D_00731220 -= 6.28f;
    else
        D_00731220 += .001f;
}
