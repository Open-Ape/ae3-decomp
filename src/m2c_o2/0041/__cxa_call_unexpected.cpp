// __cxa_call_unexpected (libsupc++ eh_personality.cc, GCC 3.2): called when a function's exception specification
// is violated; runs the unexpected handler and checks what it throws against the specification.
#include "common.h"

namespace std {
class type_info {
public:
    virtual ~type_info();
private:
    const char *__name;
};

class exception {
public:
    exception() throw() {}
    virtual ~exception() throw();
    virtual const char *what() const throw();
};

class bad_exception : public exception {
public:
    bad_exception() throw() {}
    virtual ~bad_exception() throw();
};

typedef void (*unexpected_handler)();
typedef void (*terminate_handler)();
}

struct _Unwind_Exception {
    u64 exception_class;
    void (*exception_cleanup)(s32, _Unwind_Exception *);
    u64 private_1;
    u64 private_2;
};

struct __cxa_exception {
    std::type_info *exceptionType;
    void (*exceptionDestructor)(void *);
    std::unexpected_handler unexpectedHandler;
    std::terminate_handler terminateHandler;
    __cxa_exception *nextException;
    int handlerCount;
    int handlerSwitchValue;
    const unsigned char *actionRecord;
    const unsigned char *languageSpecificData;
    void *catchTemp;
    void *adjustedPtr;
    _Unwind_Exception unwindHeader;
};

struct __cxa_eh_globals {
    __cxa_exception *caughtExceptions;
    unsigned int uncaughtExceptions;
};

struct lsda_header_info {
    u32 Start;
    u32 LPStart;
    u32 ttype_base;
    const unsigned char *TType;
    const unsigned char *action_table;
    unsigned char ttype_encoding;
    unsigned char call_site_encoding;
};

extern "C" {
void *__cxa_begin_catch(void *) throw();
void __cxa_end_catch();
void cxxabiv1_unexpected(std::unexpected_handler) __attribute__((noreturn));   /* __unexpected */
void cxxabiv1_terminate(std::terminate_handler) __attribute__((noreturn));    /* __terminate */
__cxa_eh_globals *__cxa_get_globals_fast() throw();
const unsigned char *parse_lsda_header(void *context, const unsigned char *p, lsda_header_info *info);
bool check_exception_spec(lsda_header_info *info, const std::type_info *throw_type, s64 filter_value);
}

static inline __cxa_exception *__get_exception_header_from_ue(_Unwind_Exception *exc)
{
    return reinterpret_cast<__cxa_exception *>(exc + 1) - 1;
}

extern "C" void __cxa_call_unexpected(void *exc_obj_in)
{
    _Unwind_Exception *exc_obj = reinterpret_cast<_Unwind_Exception *>(exc_obj_in);

    __cxa_begin_catch(exc_obj);

    struct end_catch_protect {
        end_catch_protect() {}
        ~end_catch_protect() { __cxa_end_catch(); }
    } end_catch_protect_obj;

    __cxa_exception *xh = __get_exception_header_from_ue(exc_obj);

    try {
        cxxabiv1_unexpected(xh->unexpectedHandler);
    } catch (...) {
        __cxa_eh_globals *globals = __cxa_get_globals_fast();
        __cxa_exception *new_xh = globals->caughtExceptions;

        lsda_header_info info;
        parse_lsda_header(0, xh->languageSpecificData, &info);
        info.ttype_base = (u32)xh->catchTemp;

        if (check_exception_spec(&info, new_xh->exceptionType, xh->handlerSwitchValue))
            throw;

        const std::type_info &bad_exc = typeid(std::bad_exception);
        if (check_exception_spec(&info, &bad_exc, xh->handlerSwitchValue))
            throw std::bad_exception();

        cxxabiv1_terminate(xh->terminateHandler);
    }
}
