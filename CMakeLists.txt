cmake_minimum_required(VERSION 3.22)
project( logger_project )

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Статическая или динамическая библиотека
option(BUILD_SHARED_LIBS "Build shared libraries" ON)


include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_subdirectory(logger)
add_subdirectory(app)
add_subdirectory(tests)
