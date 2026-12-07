# declare executables
DCMTK_ADD_TEST_EXECUTABLE(oflog_tests
  tests.cc
  tappend.cc
  tfilter.cc
  tsnprintf.cc
  tsocket.cc
  tsync.cc
  ttime.cc
)

# make sure executables are linked to the corresponding libraries
DCMTK_TARGET_LINK_MODULES(oflog_tests oflog)

# This macro parses tests.cc and registers all tests
DCMTK_ADD_TESTS(oflog)
