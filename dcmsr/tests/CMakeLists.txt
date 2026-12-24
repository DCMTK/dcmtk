# declare executables
DCMTK_ADD_TEST_EXECUTABLE(mkreport mkreport.cc)
DCMTK_ADD_TEST_EXECUTABLE(dcmsr_tests
  tests.cc
  tsrcmr.cc
  tsrcodvl.cc
  tsrconck.cc
  tsrctxgr.cc
  tsrdoc.cc
  tsrdocst.cc
  tsrdoctr.cc
  tsrgoto.cc
  tsrlist.cc
  tsrimgvl.cc
  tsrnumvl.cc
  tsrputs.cc
  tsrtpl.cc
  tsrtradd.cc
  tsrtree.cc
  tsrtrlnk.cc
  tsrtrmod.cc
  tsrtrnid.cc
  tsrwavvl.cc
  tsrxmld.cc
)

# make sure executables are linked to the corresponding libraries
DCMTK_TARGET_LINK_MODULES(mkreport dcmsr dcmimage dcmimgle dcmdata oflog ofstd)
DCMTK_TARGET_LINK_MODULES(dcmsr_tests cmr dcmsr dcmimage dcmimgle dcmdata oflog ofstd)

# This macro parses tests.cc and registers all tests
DCMTK_ADD_TESTS(dcmsr)
