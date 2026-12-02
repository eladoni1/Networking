# CMakeList.txt : CMake project for msquic_test, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (msquic_test "msquic_test.cpp" "msquic_test.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET msquic_test PROPERTY CXX_STANDARD 20)
endif()

message(STATUS "DEV_LIBS = $ENV{DEV_LIBS}")

set(MSQUIC_ROOT "$ENV{DEV_LIBS}/microsoft_quic")
set(MSQUIC_INSTALLATION_DIR "${MSQUIC_ROOT}/msquic-2.6.4-install")

# 0. Pick the debug or release msquic folder (CMAKE_BUILD_TYPE comes from the preset)
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  set(MSQUIC_DIR "${MSQUIC_INSTALLATION_DIR}/debug")
else()
  set(MSQUIC_DIR "${MSQUIC_INSTALLATION_DIR}/release")
endif()

# 1. Headers (.h)  -> so the compiler finds <msquic.h>
target_include_directories(msquic_test PRIVATE "${MSQUIC_DIR}/include")

# 2. Import library (.lib) -> so the linker finds MsQuicOpen2 & co.
target_link_libraries(msquic_test PRIVATE "${MSQUIC_DIR}/lib/msquic.lib")

# 3. DLL (.dll) -> copied next to msquic_test.exe after every build, so it can run
add_custom_command(TARGET msquic_test POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${MSQUIC_DIR}/bin/msquic.dll"
          "$<TARGET_FILE_DIR:msquic_test>"
)

# TODO: Add tests and install targets if needed.
