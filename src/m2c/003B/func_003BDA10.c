#include "common.h"
#include "m2c_macros.h"

void func_003BD318(void *);
void func_003BD450(void *, void *, void *);
void func_003BD498(void *, void *);
s32 func_003BD538(void *, void *);
void func_003BD500(void *, void *, const void *);

void func_003BDA10(void *arg0, const void *translation, void *arg2, void *arg3) {
    struct { s128 matrix[4]; s128 cross; } local;

    func_003BD318(local.matrix);
    func_003BD450(&local.cross, arg3, arg2);
    func_003BD498(local.matrix, &local.cross);
    func_003BD498(&local.matrix[2], arg2);
    func_003BD450(&local.matrix[1], &local.matrix[2], local.matrix);
    func_003BD500(local.matrix, local.matrix, translation);
    func_003BD538(arg0, local.matrix);
}
