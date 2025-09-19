cmake_minimum_required(VERSION 3.0)
project(mc-pricer CXX)

# Prefix
if (NOT PREFIX)
    set(PREFIX ${CMAKE_CURRENT_BINARY_DIR})
endif (NOT PREFIX)
set(CMAKE_INSTALL_PREFIX ${PREFIX} CACHE STRING "Installation prefix." FORCE)

if (CXX)
    set(CMAKE_CXX_COMPILER ${CXX})
endif (CXX)

set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake ${CMAKE_MODULE_PATH})

# Release or Debug
if (NOT CMAKE_BUILD_TYPE)
    message(STATUS "Setting build type to 'Debug' as none was specified.")
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build." FORCE)
endif ()


# Detect PNL
find_package(Pnl REQUIRED)
set(LIBS ${LIBS} ${PNL_LIBRARIES})
include_directories(${PNL_INCLUDE_DIRS})
if(${CMAKE_BUILD_TYPE} STREQUAL "Release")
    add_definitions(-DPNL_RANGE_CHECK_OFF)
endif()

# Add jlparser
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if (WIN32)
    include(CheckCXXCompilerFlag)
    CHECK_CXX_COMPILER_FLAG("/std:c++latest" _cpp_latest_flag_supported)
    if (_cpp_latest_flag_supported)
        add_compile_options("/std:c++latest")
    endif()
endif()
add_subdirectory(src/3rdparty/jlparser)


### Ne rien modifier dans la partie au dessus de cette ligne.
add_library(Option src/AsianOption.cpp src/BasketOption.cpp src/PerformanceOption.cpp)
add_library(BlackScholesModel src/BlackScholesModel.cpp)
add_library(MonteCarlo src/MonteCarlo.cpp)
add_library(PricingResults src/PricingResults.cpp)

# add_executable(Basket src/tests/testBasket.cpp)
# target_link_libraries(Basket Option MonteCarlo BlackScholesModel ${LIBS})

# add_executable(put src/tests/testput.cpp)
# target_link_libraries(put Option MonteCarlo BlackScholesModel ${LIBS})

# add_executable(geom_d2 src/tests/testgeom_d2.cpp)
# target_link_libraries(geom_d2 Option MonteCarlo BlackScholesModel ${LIBS})

# add_executable(geom_d10 src/tests/testgeom_d10.cpp)
# target_link_libraries(geom_d10 Option MonteCarlo BlackScholesModel ${LIBS})

# add_executable(maxcall_d5 src/tests/testmaxcall_d5.cpp)
# target_link_libraries(maxcall_d5 Option MonteCarlo BlackScholesModel ${LIBS})

add_executable(mcam src/price.cpp)
target_link_libraries(mcam PricingResults Option MonteCarlo BlackScholesModel jl_parser ${LIBS})


# Print compiler flags
get_directory_property(DirDefs COMPILE_DEFINITIONS)
message(STATUS "COMPILE_DEFINITIONS = ${DirDefs}")
if (${CMAKE_BUILD_TYPE} STREQUAL "Release")
    message(STATUS "C++ Flags: ${CMAKE_CXX_FLAGS} ${CMAKE_CXX_FLAGS_RELEASE} ${CMAKE_LINKER_EXE_FLAGS}" )
else()
    message(STATUS "C++ Flags: ${CMAKE_CXX_FLAGS} ${CMAKE_CXX_FLAGS_DEBUG} ${CMAKE_LINKER_EXE_FLAGS}" )
endif()
enable_testing()
