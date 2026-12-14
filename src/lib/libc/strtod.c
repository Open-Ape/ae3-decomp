// strtod: newlib's wrapper around _strtod_r with the global reentrancy structure.
struct _reent;
extern struct _reent *_impure_ptr;
double _strtod_r(struct _reent *, const char *, char **);

double strtod(const char *s, char **end)
{
    return _strtod_r(_impure_ptr, s, end);
}
