cmake_minimum_required(VERSION 3.21)

project(TK80 VERSION 1.0.0 LANGUAGES CXX)

include(GNUInstallDirs)

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)
find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(AO REQUIRED IMPORTED_TARGET ao)
pkg_check_modules(SNDFILE REQUIRED IMPORTED_TARGET sndfile)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(Z80_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/../Z80" CACHE PATH
    "Path to a Z80 source tree used when no installed Z80 package is found")

find_package(Z80 1.2 CONFIG QUIET)
if(NOT Z80_FOUND)
    if(EXISTS "${Z80_SOURCE_DIR}/CMakeLists.txt")
        set(Z80_BUILD_SHARED OFF CACHE BOOL "" FORCE)
        set(Z80_BUILD_STATIC ON CACHE BOOL "" FORCE)
        add_subdirectory("${Z80_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/_deps/Z80")
    else()
        message(FATAL_ERROR
            "Z80 was not found. Install the Z80 project or set Z80_SOURCE_DIR.")
    endif()
endif()

qt_add_executable(TK80
    src/main.cpp
    src/tk80mainwindow.cpp
    src/tk80mainwindow.h
    src/tk80mainwindow.ui
    src/myclient.cpp
    src/myclient.h
    src/keyboard.cpp
    src/keyboard.h
    src/CustomDrawingDelegate.cpp
    src/CustomDrawingDelegate.h
    src/dialog8255.cpp
    src/dialog8255.h
    src/dialog8255.ui
    src/port.cpp
    src/port.h
    src/cpu.cpp
    src/cpu.h
    src/mymemory.cpp
    src/mymemory.h
    src/memorydump.ui
    src/TKSound.cpp
    src/TKSound.h
    src/Exception.cpp
    src/Exception.h
    resources/resources.qrc
)

set_target_properties(TK80 PROPERTIES OUTPUT_NAME "TK-80")
target_compile_features(TK80 PRIVATE cxx_std_20)
target_include_directories(TK80 PRIVATE src ROMS)
target_link_libraries(TK80 PRIVATE
    Qt6::Widgets
    Z80::Z80
    Threads::Threads
    PkgConfig::AO
    PkgConfig::SNDFILE
)
target_compile_options(TK80 PRIVATE
    $<$<AND:$<CONFIG:Debug>,$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>>:-O0;-g>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-Wno-unused-parameter;-Wno-unused-const-variable>
)

set_target_properties(TK80 PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

option(TK80_REBUILD_ROMS "Reassemble the TK-80 ROM images with zmac" OFF)
if(TK80_REBUILD_ROMS)
    find_program(ZMAC_EXECUTABLE NAMES zmac REQUIRED)
    add_custom_target(TK80_roms
        COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/zout"
        COMMAND "${ZMAC_EXECUTABLE}" -cfm8 --oo cim,lst
                --od "${CMAKE_CURRENT_BINARY_DIR}/zout"
                "${CMAKE_CURRENT_SOURCE_DIR}/ROMS/tk-80.asm"
        COMMAND "${ZMAC_EXECUTABLE}" -I "${CMAKE_CURRENT_SOURCE_DIR}/ROMS"
                -cfm8 --oo hex,lst
                --od "${CMAKE_CURRENT_BINARY_DIR}/zout"
                "${CMAKE_CURRENT_SOURCE_DIR}/ROMS/eeprom.asm"
        DEPENDS ROMS/tk-80.asm ROMS/tk-80.inc ROMS/eeprom.asm
        COMMENT "Assembling TK-80 ROM images"
        VERBATIM
    )
endif()

install(TARGETS TK80
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
