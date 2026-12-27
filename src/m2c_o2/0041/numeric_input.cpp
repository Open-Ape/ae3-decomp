extern "C" {
long strtol(const char *, char **, int);
unsigned long strtoul(const char *, char **, int);
long long strtoll(const char *, char **, int);
unsigned long long strtoull(const char *, char **, int);
double strtod(const char *, char **);
int sscanf(const char *, const char *, ...);
int finitef(float);
int *__errno(void);
char *setlocale(int, const char *);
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

/* Parses a signed long in the requested base for stream input and sets failbit on incomplete or out-of-range input. */
extern "C" void std_convert_to_v_long(const char *text, long *out, int *state, const void *locale, int base) {
    read_integer<long, strtol>(text, out, state, base);
}

/* Parses an unsigned long in the requested base for stream input and sets failbit on incomplete or out-of-range input. */
extern "C" void std_convert_to_v_unsigned_long(const char *text, unsigned long *out, int *state, const void *locale, int base) {
    read_integer<unsigned long, strtoul>(text, out, state, base);
}

/* Parses a signed long long in the requested base for stream input and sets failbit on incomplete or out-of-range input. */
extern "C" void std_convert_to_v_long_long(const char *text, long long *out, int *state, const void *locale, int base) {
    read_integer<long long, strtoll>(text, out, state, base);
}

/* Parses an unsigned long long in the requested base for stream input and sets failbit on incomplete or out-of-range
 * input. */
extern "C" void std_convert_to_v_unsigned_long_long(const char *text, unsigned long long *out, int *state, const void *locale, int base) {
    read_integer<unsigned long long, strtoull>(text, out, state, base);
}

/* Parses stream input as a float in the C locale and sets failbit for invalid, nonfinite or out-of-range values. */
extern "C" void std_convert_to_v_float(const char *text, float *out, int *state, const void *locale) {
    char *end;
    float value;
    if (*state & failbit) return;

    char *saved = setlocale(0, "C");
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
    setlocale(0, saved);
}

/* Parses stream input as a double in the C locale and sets failbit if conversion is incomplete or out of range. */
extern "C" void std_convert_to_v_double(const char *text, double *out, int *state, const void *locale) {
    char *end;
    double value;
    if (*state & failbit) return;

    char *saved = setlocale(0, "C");
    *__errno() = 0;
    value = strtod(text, &end);
    if (end != text && !*end && *__errno() != range_error) {
        *out = value;
    } else {
        *state |= failbit;
    }
    setlocale(0, saved);
}

/* Reads a long double from numeric or monetary text in the C locale and sets failbit on conversion or range failure. */
extern "C" void std_convert_to_v_long_double(const char *text, long double *out, int *state, const void *locale) {
    long double value;
    unsigned long count;
    char *saved;
    if (*state & failbit) return;

    saved = setlocale(0, "C");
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
    setlocale(0, saved);
}
