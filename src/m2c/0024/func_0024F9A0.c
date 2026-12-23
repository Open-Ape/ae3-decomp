#include "common.h"

/* f(self, s) -> func_00627248(self, s, strlen(s)) (a string assign of a C string), which returns the string. */
u32 strlen(const char *s);
void *func_00627248(void *self, const char *s, u32 n);

/* matching device: an inlined assign that keeps its result in a variable; the call stays a jal with its own epilogue, as in retail. */
static inline void *assign(void *self, const char *s, u32 n)
{
    void *string = func_00627248(self, s, n);
    return string;
}

void *func_0024F9A0(void *self, const char *s)
{
    void *string = assign(self, s, strlen(s));
    return string;
}
