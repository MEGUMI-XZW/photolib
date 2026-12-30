cmake_minimum_required(VERSION 3.21)

project(photolib VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Sql Concurrent Test)

qt_standard_project_setup()

add_library(photolib_db STATIC
    src/db/schema.h
    src/db/connection.h
    src/db/connection.cpp
    src/db/migration.h
    src/db/migration.cpp
)
target_include_directories(photolib_db PUBLIC src)
target_link_libraries(photolib_db PUBLIC Qt6::Sql)

qt_add_executable(photolib
    src/main.cpp
    src/ui/mainwindow.h
    src/ui/mainwindow.cpp
)
set_target_properties(photolib PROPERTIES WIN32_EXECUTABLE TRUE)
target_link_libraries(photolib PRIVATE Qt6::Widgets Qt6::Sql Qt6::Concurrent photolib_db)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
