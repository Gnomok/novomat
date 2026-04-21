# CMake generated Testfile for 
# Source directory: D:/novomat/log-analyzer
# Build directory: D:/novomat/log-analyzer/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(LogParserTests "D:/novomat/log-analyzer/build/log_parser_tests.exe")
set_tests_properties(LogParserTests PROPERTIES  _BACKTRACE_TRIPLES "D:/novomat/log-analyzer/CMakeLists.txt;54;add_test;D:/novomat/log-analyzer/CMakeLists.txt;0;")
add_test(LogQueryTests "D:/novomat/log-analyzer/build/log_query_tests.exe")
set_tests_properties(LogQueryTests PROPERTIES  _BACKTRACE_TRIPLES "D:/novomat/log-analyzer/CMakeLists.txt;55;add_test;D:/novomat/log-analyzer/CMakeLists.txt;0;")
subdirs("third_party/googletest")
