This is a fork of LLVM's libclc applying some fixes of a known good state.

This projects intention is not to do a hard fork, nor to have any actual development going on here.
Its main purpose is to function as a reliable base mesa can use and fix issues that won't be addressed upstream.
It also functions as a version pin, so that unexpected changes upstream won't cause regressions as the interface between the OpenCL runtimes using libclc and libclc itself is not stable.

Alternatively to using this fork distributions can patch their own libclc project with the commits titled with "libclc: ..."
