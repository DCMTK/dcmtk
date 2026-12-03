# create library from source files
DCMTK_ADD_LIBRARY(ofstd
  ofchrenc.cc
  ofcmdln.cc
  ofconapp.cc
  ofcond.cc
  ofconfig.cc
  ofconsol.cc
  ofcrc32.cc
  ofdate.cc
  ofdatime.cc
  oferror.cc
  offile.cc
  offilsys.cc
  offname.cc
  ofipc.cc
  ofjsmn.cc
  oflist.cc
  ofstd.cc
  ofstring.cc
  ofstrutl.cc
  ofthread.cc
  oftime.cc
  oftimer.cc
  oftempf.cc
  ofxml.cc
  ofuuid.cc
  ofuuidgn.cc
  ofmath.cc
  ofsockad.cc
  ofrand.cc
  ofwhere.c
  ofstub.cc
  ofsha256.cc
)

if(CMAKE_SYSTEM_NAME STREQUAL "QNX")
  target_compile_features(ofstd${DCMTK_LIBRARY_SUFFIX} PRIVATE cxx_std_17)
endif()

DCMTK_TARGET_LINK_LIBRARIES(ofstd config ${CHARSET_CONVERSION_LIBS} ${SOCKET_LIBS} ${THREAD_LIBS} ${WIN32_STD_LIBRARIES})
DCMTK_TARGET_LINK_MODULES(ofstd oficonv)
