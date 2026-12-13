#include "common.h"

typedef struct {
    u8 data[0x12c];
    int count;
    u8 tail[0x10];
} Macroblock;

typedef struct {
    u8 reserved[0x130];
    int secondField;
    u8 gap134[0x2c];
    int pictureType;
    u8 gap164[0x20];
    int structure;
    u8 gap188[0x40];
    void *frame[4], *top[4], *bottom[4];
    u8 gap1f8[0x3a8];
    Macroblock blocks[2];
    int index;
} Decoder;

enum {
    MOTION_FIELD = 1, MOTION_FRAME_OR_16X8 = 2, MOTION_DUAL_PRIME = 3,
    PICTURE_PREDICTED = 2, PICTURE_BOTTOM_FIELD = 2, PICTURE_FRAME = 3,
    MOTION_BACKWARD = 4, MOTION_FORWARD = 8
};

void _getRef0(Decoder *decoder, void *reference, int sourceField, int destField,
              int yOffset, int height, int x, int y, int mvX, int mvY,
              int fieldStep, int blend);
void _dualPrimeVector(Decoder *, int [2][2], const int *, int, int);
void _sceMpegError1(Decoder *, const char *, int);
extern const char badFrame[] __asm__("D_00728560"), badField[] __asm__("D_00728580"), badBack[] __asm__("D_007285A0");

/* Select the frame or field reference predictions for a macroblock. */
void _getAllRefs(Decoder *s, int x, int y, int flags, int mode, int mv[2][2][2], int sel[2][2], const int *delta)
{
    int dp[2][2];
    void *refs[2][2];
    int blend = 0;
    int field;
    int refIndex = 1;

    s->blocks[s->index].count = 0;
    if ((flags & MOTION_FORWARD) || s->pictureType == PICTURE_PREDICTED) {
        if (s->structure == PICTURE_FRAME) {
            if (mode == MOTION_FRAME_OR_16X8 || !(flags & MOTION_FORWARD)) {
                _getRef0(s, s->frame[0], 0, 0, 0, 16, x, y, mv[0][0][0], mv[0][0][1], 0, 0);
            } else if (mode == refIndex) {
                _getRef0(s, s->frame[0], sel[0][0], 0, 0, 8, x, y, mv[0][0][0], mv[0][0][1] >> 1, 1, 0);
                _getRef0(s, s->frame[0], sel[1][0], 1, 0, 8, x, y, mv[1][0][0], mv[1][0][1] >> 1, 1, 0);
            } else if (mode == MOTION_DUAL_PRIME) {
                _dualPrimeVector(s, dp, delta, mv[0][0][0], mv[0][0][1] >> 1);
                _getRef0(s, s->frame[0], 0, 0, 0, 8, x, y, mv[0][0][0], mv[0][0][1] >> 1, refIndex, 0);
                _getRef0(s, s->frame[0], 1, 0, 0, 8, x, y, dp[0][0], dp[0][1], refIndex, refIndex);
                _getRef0(s, s->frame[0], 1, 1, 0, 8, x, y, mv[0][0][0], mv[0][0][1] >> 1, refIndex, 0);
                _getRef0(s, s->frame[0], 0, 1, 0, 8, x, y, dp[1][0], dp[1][1], refIndex, refIndex);
            } else {
                _sceMpegError1(s, badFrame, mode);
            }
        } else {
            int predictedPicture = PICTURE_PREDICTED;
            refIndex = 0;
            field = s->structure == PICTURE_BOTTOM_FIELD;
            refs[0][0] = s->top[0];
            refs[0][1] = s->bottom[0];
            refs[1][0] = s->top[1];
            refs[1][1] = s->bottom[1];
            if (s->pictureType == predictedPicture && s->secondField)
                refIndex = field != sel[0][0];
            if (mode == MOTION_FIELD || !(flags & MOTION_FORWARD)) {
                _getRef0(s, refs[refIndex][sel[0][0]], 0, 0, 0, 16, x, y, mv[0][0][0], mv[0][0][1], 0, 0);
            } else if (mode == MOTION_FRAME_OR_16X8) {
                _getRef0(s, refs[refIndex][sel[0][0]], 0, 0, 0, 8, x, y, mv[0][0][0], mv[0][0][1], 0, 0);
                refIndex = s->pictureType == PICTURE_PREDICTED && s->secondField && field != sel[1][0];
                _getRef0(s, refs[refIndex][sel[1][0]], 0, 0, 8, 8, x, y, mv[1][0][0], mv[1][0][1], 0, 0);
            } else if (mode == MOTION_DUAL_PRIME) {
                int dx = mv[0][0][0];
                int dy = mv[0][0][1];
                refIndex = s->secondField ? mode == MOTION_DUAL_PRIME : 0;
                _dualPrimeVector(s, dp, delta, dx, dy);
                _getRef0(s, refs[0][field], 0, 0, 0, 16, x, y, mv[0][0][0], mv[0][0][1], 0, 0);
                _getRef0(s, refs[refIndex][!field], 0, 0, 0, 16, x, y, dp[0][0], dp[0][1], 0, 1);
            } else {
                _sceMpegError1(s, badField, mode);
            }
        }
        blend = 1;
    }
    if (flags & MOTION_BACKWARD) {
        if (s->structure == PICTURE_FRAME) {
            refIndex = 1;
            if (mode == MOTION_FRAME_OR_16X8) {
                _getRef0(s, s->frame[1], 0, 0, 0, 16, x, y, mv[0][1][0], mv[0][1][1], 0, blend);
            } else {
                _getRef0(s, s->frame[1], sel[0][1], 0, 0, 8, x, y, mv[0][1][0], mv[0][1][1] >> 1, refIndex, blend);
                _getRef0(s, s->frame[1], sel[1][1], 1, 0, 8, x, y, mv[1][1][0], mv[1][1][1] >> 1, refIndex, blend);
            }
        } else if (mode == MOTION_FIELD) {
            _getRef0(s, sel[0][1] ? s->bottom[1] : s->top[1], 0, 0, 0, 16, x, y, mv[0][1][0], mv[0][1][1], 0, blend);
        } else if (mode == MOTION_FRAME_OR_16X8) {
            _getRef0(s, sel[0][1] ? s->bottom[1] : s->top[1], 0, 0, 0, 8, x, y, mv[0][1][0], mv[0][1][1], 0, blend);
            _getRef0(s, sel[1][1] ? s->bottom[1] : s->top[1], 0, 0, 8, 8, x, y, mv[1][1][0], mv[1][1][1], 0, blend);
        } else {
            _sceMpegError1(s, badBack, mode);
        }
    }
}
