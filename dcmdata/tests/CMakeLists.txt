# Declare test which shall be conditionally registered (i.e. declared).
# NOTE: Check for these tests that NO definition is given.
set(cond_registers "")
if(WITH_ZLIB_HR)
  string(APPEND cond_registers \n "OFTEST_REGISTER(dcmdata_parser_deflatedBufferStreamRead);")
endif()
configure_file(tests.cc.in "${CMAKE_CURRENT_SOURCE_DIR}/tests.cc")
unset(cond_registers)

# declare executables
DCMTK_ADD_TEST_EXECUTABLE(dcmdata_tests
  tbytestr.cc
  tchval.cc
  tcond.cc
  tdicdir.cc
  tdict.cc
  telemlen.cc
  tfhstrm.cc
  tfrmsiz.cc
  tests.cc
  tfilter.cc
  tgenuid.cc
  ti2dbmp.cc
  titem.cc
  tjsonrd.cc
  tmatch.cc
  tmaxlen.cc
  tnesting.cc
  tnewdcme.cc
  tparent.cc
  tparser.cc
  tpath.cc
  tpread.cc
  tsequen.cc
  tspchrs.cc
  tstrval.cc
  ttag.cc
  tvrcomp.cc
  tvrdatim.cc
  tvrds.cc
  tvrfd.cc
  tvrol.cc
  tvrov.cc
  tvrpn.cc
  tvrsv.cc
  tvrui.cc
  tvruv.cc
  txfer.cc
  # dcmodify app sources needed for condition check tests (tcond.cc)
  ${CMAKE_CURRENT_SOURCE_DIR}/../apps/mdfdsman.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/../apps/mdfconen.cc
)

if(BUILD_APPS)
  # include path for dcmodify app headers (mdfdsman.h, mdfconen.h)
  target_include_directories(dcmdata_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../apps)
ENDIF()

# make sure executables are linked to the corresponding libraries
DCMTK_TARGET_LINK_MODULES(dcmdata_tests i2d)

# This macro parses tests.cc and registers all tests
DCMTK_ADD_TESTS(dcmdata)
