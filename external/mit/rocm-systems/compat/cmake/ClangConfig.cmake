# find_package(Clang) and find_package(LLVM) for these projects, which
# ask them only for programs to run while building: the tools'.
foreach(p clang llvm-objcopy)
  if(NOT TARGET ${p})
    add_executable(${p} IMPORTED GLOBAL)
  endif()
endforeach()
set_target_properties(clang PROPERTIES IMPORTED_LOCATION
  $ENV{NETBSD_TOOLDIR}/bin/$ENV{NETBSD_TRIPLE}-clang)
set_target_properties(llvm-objcopy PROPERTIES IMPORTED_LOCATION
  $ENV{NETBSD_TOOLDIR}/bin/nbllvm-objcopy)
