# CMake generated Testfile for 
# Source directory: /workspace/tests
# Build directory: /workspace/build/tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(GuardianCoreTests "/workspace/build/tests/GuardianCoreTests")
set_tests_properties(GuardianCoreTests PROPERTIES  _BACKTRACE_TRIPLES "/workspace/tests/CMakeLists.txt;23;add_test;/workspace/tests/CMakeLists.txt;0;")
subdirs("../_deps/googletest-build")
