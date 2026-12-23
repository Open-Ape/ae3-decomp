// libsupc++ (GCC 3.2): __cxa_rethrow, which ends in a call to the noreturn std::terminate and so has no epilogue, and
// the function after it, std::set_new_handler (0x0041B768: it exchanges __new_handler, which operator new reads).
#include "common.h"

struct __cxa_exception {
    /* 0x00 */ void *exceptionType;
    /* 0x04 */ void (*exceptionDestructor)(void *);
    /* 0x08 */ void (*unexpectedHandler)();
    /* 0x0C */ void (*terminateHandler)();
    /* 0x10 */ __cxa_exception *nextException;
    /* 0x14 */ int handlerCount;
    /* 0x18 */ int handlerSwitchValue;
    /* 0x1C */ const unsigned char *actionRecord;
    /* 0x20 */ const unsigned char *languageSpecificData;
    /* 0x24 */ void *catchTemp;
    /* 0x28 */ void *adjustedPtr;
    /* 0x2C */ int pad;
    /* 0x30 */ unsigned char unwindHeader[0x20];
};

struct __cxa_eh_globals {
    __cxa_exception *caughtExceptions;
    unsigned int uncaughtExceptions;
};

typedef void (*terminate_handler)();

extern "C" {
__cxa_eh_globals *__cxa_get_globals();
int _Unwind_RaiseException(void *exc);      // _Unwind_Resume_or_Rethrow
void *func_0041A588(void *exc);    // __cxa_begin_catch
void func_0041B5E8() __attribute__((noreturn)); // std::terminate
extern terminate_handler D_0069E698; // __new_handler

void func_0041B720() {
    __cxa_eh_globals *globals = __cxa_get_globals();
    __cxa_exception *header = globals->caughtExceptions;

    if (header) {
        header->handlerCount = -header->handlerCount;
        _Unwind_RaiseException(&header->unwindHeader);
        func_0041A588(&header->unwindHeader);
    }
    func_0041B5E8();
}

terminate_handler func_0041B768(terminate_handler func) {
    terminate_handler old = D_0069E698;
    D_0069E698 = func;
    return old;
}
}
