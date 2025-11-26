cmake_minimum_required(VERSION 3.15)
project(fltk-fedwiki-client LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find fltk-config provided by the Nix fltk package
find_program(FLTK_CONFIG fltk-config REQUIRED)

if(NOT FLTK_CONFIG)
  message(FATAL_ERROR "fltk-config not found. Is FLTK in your dev shell?")
endif()

# Ask fltk-config for compiler and linker flags
execute_process(
  COMMAND ${FLTK_CONFIG} --cxxflags
  OUTPUT_VARIABLE FLTK_CXXFLAGS
  OUTPUT_STRIP_TRAILING_WHITESPACE
)
execute_process(
  COMMAND ${FLTK_CONFIG} --ldflags
  OUTPUT_VARIABLE FLTK_LDFLAGS
  OUTPUT_STRIP_TRAILING_WHITESPACE
)

# Turn the flag strings into CMake lists
separate_arguments(FLTK_CXXFLAGS_LIST NATIVE_COMMAND "${FLTK_CXXFLAGS}")
separate_arguments(FLTK_LDFLAGS_LIST NATIVE_COMMAND "${FLTK_LDFLAGS}")

message(STATUS "FLTK cxxflags: ${FLTK_CXXFLAGS_LIST}")
message(STATUS "FLTK ldflags:  ${FLTK_LDFLAGS_LIST}")

add_executable(fltk-fedwiki-client
    src/main.cpp
    src/WikiClientApp.cpp
    src/Log.cpp
)

# Apply the flags from fltk-config
target_compile_options(fltk-fedwiki-client PRIVATE
    ${FLTK_CXXFLAGS_LIST}
)
target_link_options(fltk-fedwiki-client PRIVATE
    ${FLTK_LDFLAGS_LIST}
)
