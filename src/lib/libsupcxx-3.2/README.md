# libsupc++ (GCC 3.2)

GCC 3.2's C++ runtime support library, unchanged: `del_op`, `del_opv`, `eh_catch`, `eh_exception`, `eh_terminate`,
`eh_throw`, `new_op`, `new_opv`, `pure` and `tinfo` (as `.cpp`), with their private headers (`unwind-cxx.h`, `tinfo.h`,
...). That is 58 functions, all reported OK by `tools/build.sh`, plus the vtables and typeinfo objects of `tinfo.cpp`,
which `tools/compare_obj.py` also finds identical. The sources are under the GPL with the runtime exception, stated in
each file.

The DWARF personality routine in `eh_personality.cpp` comes from GCC revision `1bc59af5`. Its exception-table helpers
are declared separately, so that their own sources are checked as call targets. The routine matches 1,112 bytes at
`0x0041B090`.
[GCC exception runtime source](https://github.com/gcc-mirror/gcc/blob/1bc59af5/libstdc%2B%2B-v3/libsupc%2B%2B/eh_personality.cc)

Compiled with EE GCC 3.2 build 030926 (`build.compiler`) and `-O2 -G0 -nostdinc++` (`build.flags`), with libstdc++'s
include tree (`include/libstdcxx/`, which has libsupc++'s public headers `exception`, `new`, `typeinfo`, `cxxabi.h`) and
newlib's headers.

Not here: `eh_alloc.cc`, which Sony patched (its two functions are in `src/m2c_o2/0041/`), and `new_handler.cc`, whose
`std::nothrow` is not where link order would put it (`std::set_new_handler` is in `src/m2c_o2/0041/func_0041B720.cpp`,
the destructors of `std::bad_alloc` are in `src/cpp/0041/`). The per-thread exception data (`eh_globals.cc`) and the
personality routine's helpers are in `src/lib/libc/`, `src/m2c_o2/0041/` and `src/m2c/0041/`.

See `src/lib/libstdcxx-3.2/README.md` for how the addresses were found.
