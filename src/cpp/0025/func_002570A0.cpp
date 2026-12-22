// Moves the cursor of a wrapping cell grid with the direction buttons of one controller port.
#include "common.h"

struct PadStick {
    s32 direction;
    u8 pressed;
    s32 port;
    s32 frames;
};

struct Grid {
    s32 field_00;
    s8 *cells;
    u32 mirrorColumns : 1;
    u32 mirrorRows : 1;
    s32 x;
    s32 y;
    s32 lastX;
    s32 lastY;

    bool mirrorX() const { return mirrorColumns; }
};

enum { CELL_SKIP_ROW_END = -3, CELL_END = -2, CELL_BLOCKED = -1 };

extern PadStick D_00699D38[];
extern "C" s32 func_0038AA78(PadStick *stick, s32 repeat);
extern "C" s32 func_00257080(Grid *grid, s32 x, s32 y);

static inline s32 readStick(PadStick *stick, bool repeat) {
    return func_0038AA78(stick, repeat ? 4 : 0);
}

extern "C" s32 func_002570A0(Grid *grid, s32 port, s32 repeatArg, u8 diagonals) {
    PadStick *stick = &D_00699D38[port];
    bool repeat = repeatArg != 0;
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;

    if (readStick(stick, repeat) == 1) {
        if (grid->mirrorRows) down = true;
        else up = true;
    }
    if (readStick(stick, repeat) == 2) {
        if (grid->mirrorRows) up = true;
        else down = true;
    }
    if (readStick(stick, repeat) == 3 || (diagonals && readStick(stick, repeat) == 7)) {
        if (grid->mirrorX()) right = true;
        else left = true;
    }
    if (readStick(stick, repeat) == 4 || (diagonals && readStick(stick, repeat) == 8)) {
        if (grid->mirrorX()) left = true;
        else right = true;
    }

    if (up) {
        s32 start = grid->y;
        for (;;) {
            if (--grid->y < 0) grid->y = grid->lastY;
            switch (func_00257080(grid, grid->x, grid->y)) {
            case CELL_SKIP_ROW_END:
            case CELL_END:
                continue;
            case CELL_BLOCKED:
                grid->y = start;
                return 0;
            default:
                return 1;
            }
        }
    }
    if (down) {
        s32 start = grid->y;
        for (;;) {
            grid->y++;
            switch (func_00257080(grid, grid->x, grid->y)) {
            case CELL_END:
                grid->y = -1;
                continue;
            case CELL_SKIP_ROW_END:
                continue;
            case CELL_BLOCKED:
                grid->y = start;
                return 0;
            default:
                return 1;
            }
        }
    }
    if (left) {
        s32 start = grid->x;
        for (;;) {
            if (--grid->x < 0) grid->x = grid->lastX;
            switch (func_00257080(grid, grid->x, grid->y)) {
            case CELL_SKIP_ROW_END:
            case CELL_END:
                continue;
            case CELL_BLOCKED:
                grid->x = start;
                return 0;
            default:
                return 1;
            }
        }
    }
    if (right) {
        s32 start = grid->x;
        for (;;) {
            grid->x++;
            switch (func_00257080(grid, grid->x, grid->y)) {
            case CELL_END:
                grid->x = -1;
                continue;
            case CELL_SKIP_ROW_END:
                continue;
            case CELL_BLOCKED:
                grid->x = start;
                return 0;
            default:
                return 1;
            }
        }
    }
    return 0;
}
