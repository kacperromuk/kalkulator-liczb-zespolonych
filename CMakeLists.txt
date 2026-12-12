cmake_minimum_required(VERSION 3.21)

project(KalkulatorZespolony VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

add_library(complex_core STATIC
    src/core/Complex.h
    src/core/ComplexMath.h
    src/core/ComplexMath.cpp
)
target_include_directories(complex_core PUBLIC src/core)

qt_add_executable(KalkulatorZespolony WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/MainWindow.ui
)
target_include_directories(KalkulatorZespolony PRIVATE src/ui)
target_link_libraries(KalkulatorZespolony PRIVATE complex_core Qt6::Widgets)

if(EXISTS ${CMAKE_SOURCE_DIR}/tests/test_complex_math.cpp)
    enable_testing()
    add_executable(test_complex_math tests/test_complex_math.cpp)
    target_link_libraries(test_complex_math PRIVATE complex_core)
    add_test(NAME test_complex_math COMMAND test_complex_math)
endif()
