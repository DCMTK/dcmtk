# declare executables
DCMTK_ADD_TEST_EXECUTABLE(dcmnet_tests
  tasccfg.cc
  tassocleak.cc
  tdimse.cc
  tdump.cc
  tests.cc
  tparseassoc.cc
  tpool.cc
  tscuscp.cc
  tscusession.cc
  tuseridopt.cc
)

# make sure executables are linked to the corresponding libraries
DCMTK_TARGET_LINK_MODULES(dcmnet_tests dcmnet)

# This macro parses tests.cc and registers all tests
DCMTK_ADD_TESTS(dcmnet)
