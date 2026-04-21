# CMake generated Testfile for 
# Source directory: D:/novomat/blueprint-layout
# Build directory: D:/novomat/blueprint-layout/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(LayoutTests "D:/novomat/blueprint-layout/build/layout_tests.exe")
set_tests_properties(LayoutTests PROPERTIES  _BACKTRACE_TRIPLES "D:/novomat/blueprint-layout/CMakeLists.txt;60;add_test;D:/novomat/blueprint-layout/CMakeLists.txt;0;")
subdirs("third_party/googletest")
