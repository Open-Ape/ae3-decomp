extern "C" {
long strtol(const char *, char **, int);
unsigned long strtoul(const char *, char **, int);
long long strtoll(const char *, char **, int);
unsigned long long strtoull(const char *, char **, int);
double strtod(const char *, char **);
int sscanf(const char *, const char *, ...);
int finitef(float);
int *__errno(void);
char *func_0042A520(int, const char *);
}

enum { failbit = 4, range_error = 34 };

template <class T, T (*parse)(const char *, char **, int)>
static inline __attribute__((always_inline)) void read_integer(
        const char *text, T *out, int *state, int base) {
    if (*state & failbit) return;

    char *end;
    *__errno() = 0;
    T value = parse(text, &end, base);
    if (end != text && *end == '\0' && *__errno() != range_error) {
        *out = value;
    } else {
        *state |= failbit;
    }
}

extern "C" void func_0041CD18(const char *text, long *out, int *state, const void *locale, int base) {
    read_integer<long, strtol>(text, out, state, base);
}

extern "C" void func_0041CDC8(const char *text, unsigned long *out, int *state, const void *locale, int base) {
    read_integer<unsigned long, strtoul>(text, out, state, base);
}

extern "C" void func_0041CE78(const char *text, long long *out, int *state, const void *locale, int base) {
    read_integer<long long, strtoll>(text, out, state, base);
}

extern "C" void func_0041CF28(const char *text, unsigned long long *out, int *state, const void *locale, int base) {
    read_integer<unsigned long long, strtoull>(text, out, state, base);
}

extern "C" void func_0041CFD8(const char *text, float *out, int *state, const void *locale) {
    char *end;
    float value;
    if (*state & failbit) return;

    char *saved = func_0042A520(0, "C");
    *__errno() = 0;
    value = strtod(text, &end);
    if (!finitef(value)) {
        *__errno() = range_error;
    }
    if (end != text && !*end && *__errno() != range_error) {
        *out = value;
    } else {
        *state |= failbit;
    }
    func_0042A520(0, saved);
}

extern "C" void func_0041D0D0(const char *text, double *out, int *state, const void *locale) {
    char *end;
    double value;
    if (*state & failbit) return;

    char *saved = func_0042A520(0, "C");
    *__errno() = 0;
    value = strtod(text, &end);
    if (end != text && !*end && *__errno() != range_error) {
        *out = value;
    } else {
        *state |= failbit;
    }
    func_0042A520(0, saved);
}

extern "C" void func_0041D1A0(const char *text, long double *out, int *state, const void *locale) {
    long double value;
    unsigned long count;
    char *saved;
    if (*state & failbit) return;

    saved = func_0042A520(0, "C");
    *__errno() = 0;
    count = sscanf(text, "%Lf", &value);
    if (*__errno() == range_error) {
        count = 0;
    }
    if (count && count != (unsigned long)-1) {
        *out = value;
    } else {
        *state |= failbit;
    }
    func_0042A520(0, saved);
}
