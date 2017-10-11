file(GLOB SRC_FILES src/*.cpp)
add_executable(encoder ${SRC_FILES})

list(APPEND CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/encoder/cmake_modules)

find_package(CImg REQUIRED)
list(APPEND PROJ_INCLUDE_DIRS ${CImg_INCLUDE_DIRS})
list(APPEND PROJ_LIBRARY_DIRS ${CImg_SYSTEM_LIBS_DIR})

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${CIMG_CFLAGS}")

link_directories(${CImg_SYSTEM_LIBS_DIR})
include_directories(${CImg_INCLUDE_DIRS})

target_link_libraries(encoder simplewav ${CImg_SYSTEM_LIBS}) 
