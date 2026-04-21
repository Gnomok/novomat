# CMake generated Testfile for 
# Source directory: D:/novomat/ticket-machine
# Build directory: D:/novomat/ticket-machine/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test(ChangeAlgorithmTests "D:/novomat/ticket-machine/build/Debug/change_tests.exe")
  set_tests_properties(ChangeAlgorithmTests PROPERTIES  _BACKTRACE_TRIPLES "D:/novomat/ticket-machine/CMakeLists.txt;53;add_test;D:/novomat/ticket-machine/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test(ChangeAlgorithmTests "D:/novomat/ticket-machine/build/Release/change_tests.exe")
  set_tests_properties(ChangeAlgorithmTests PROPERTIES  _BACKTRACE_TRIPLES "D:/novomat/ticket-machine/CMakeLists.txt;53;add_test;D:/novomat/ticket-machine/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test(ChangeAlgorithmTests "D:/novomat/ticket-machine/build/MinSizeRel/change_tests.exe")
  set_tests_properties(ChangeAlgorithmTests PROPERTIES  _BACKTRACE_TRIPLES "D:/novomat/ticket-machine/CMakeLists.txt;53;add_test;D:/novomat/ticket-machine/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test(ChangeAlgorithmTests "D:/novomat/ticket-machine/build/RelWithDebInfo/change_tests.exe")
  set_tests_properties(ChangeAlgorithmTests PROPERTIES  _BACKTRACE_TRIPLES "D:/novomat/ticket-machine/CMakeLists.txt;53;add_test;D:/novomat/ticket-machine/CMakeLists.txt;0;")
else()
  add_test(ChangeAlgorithmTests NOT_AVAILABLE)
endif()
subdirs("third_party/googletest")
