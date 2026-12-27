#include "common.h"

struct Vec4 { u128 q; };

struct Matrix {
    Vec4 row[4];

    /* The copy made for each by-value argument. */
    Matrix(const Matrix &other)
    {
        row[0] = other.row[0];
        row[1] = other.row[1];
        row[2] = other.row[2];
        row[3] = other.row[3];
    }

    /* The function's own copy of the caller's matrix. */
    explicit Matrix(const Matrix *other)
    {
        u128 r1 = other->row[1].q;
        u128 r2 = other->row[2].q;
        u128 r3 = other->row[3].q;
        u128 r0 = other->row[0].q;
        /* matching device: empty asm ordering the row loads; it emits no code. */
        asm("" : "=m"(((Matrix *)other)->row[1]) : "m"(other->row[3]));
        asm("" : "+r"(r2));
        row[0].q = r0;
        row[1].q = r1;
        row[3].q = r3;
        row[2].q = r2;
    }
};

extern "C" {
extern void *D_00649300;
void *dmaPacket_addPlainLineStrip(void *, void *, Matrix, s32, s32, const u128 *, s32);
void sceVu0CopyVector(u128 *, const u128 *);
void *debugDraw_drawLineStrip(void *, const Matrix *, const u128 *, s32, s32, bool);
}

/* Draws a strip of points; when asked, also draws a line joining its two ends. */
void *debugDraw_drawLineStrip(void *packet, const Matrix *source, const u128 *points, s32 count, s32 mode, bool close)
{
    Matrix matrix(source);
    void *kind;
    /* matching device: empty asm; the global is read after the matrix's third row is stored. */
    asm("" : "=r"(kind) : "0"(D_00649300), "m"(matrix.row[2]));
    packet = dmaPacket_addPlainLineStrip(packet, kind, matrix, count, mode, points, 0);
    if (close) {
        u128 ends[2];
        u128 point;
        const u128 *input = &point;
        point = points[0];
        sceVu0CopyVector(&ends[0], input);
        point = points[count - 1];
        sceVu0CopyVector(&ends[1], input);
        packet = dmaPacket_addPlainLineStrip(packet, D_00649300, matrix, 2, mode, ends, 0);
    }
    return packet;
}
