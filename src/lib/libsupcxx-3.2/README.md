# libsupc++ (GCC 3.2)

GCC 3.2's C++ runtime support library, unchanged: `del_op`, `del_opv`, `eh_catch`, `eh_exception`, `eh_terminate`,
`eh_throw`, `new_op`, `new_opv`, `pure` and `tinfo` (as `.cpp`), with their private headers (`unwind-cxx.h`,
`tinfo.h`, ...). That is 58 functions, all reported OK by `tools/build.sh`, plus the `__class_type_info` and
`__si_class_type_info` vtables and typeinfo objects, which `tools/compare_obj.py` also finds identical. The
sources are under the GPL with the runtime exception, stated in each file.

The DWARF personality routine in `eh_personality.cpp` comes from GCC revision `1bc59af5`. Its exception-table helpers are declared separately so their existing retail implementations can be checked as call targets. The routine matches 1,112 bytes at `0x0041B090`. [GCC exception runtime source](https://github.com/gcc-mirror/gcc/blob/1bc59af5/libstdc%2B%2B-v3/libsupc%2B%2B/eh_personality.cc)

Compiled with EE GCC 3.2 build 030926 (`build.compiler`) and `-O2 -G0 -nostdinc++` (`build.flags`), with
libstdc++'s include tree (`include/libstdcxx/`, which has libsupc++'s public headers `exception`, `new`,
`typeinfo`, `cxxabi.h`) and newlib's headers.

Not here: `eh_alloc.cc`, which Sony patched; `new_handler.cc`, whose `std::nothrow` is not where link order would
put it; and libsupc++'s other files, which have not been matched yet.

See `src/lib/libstdcxx-3.2/README.md` for how the addresses were found.
