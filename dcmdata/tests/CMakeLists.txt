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
  trledec.cc
  tsequen.cc
  tspchrs.cc
  tstrval.cc
  ttag.cc
  tuidprop.cc
  tvrat.cc
  tvrcomp.cc
  tvrdatim.cc
  tvrds.cc
  tvris.cc
  tvrint.cc
  tvrputs.cc
  tvrobow.cc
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
