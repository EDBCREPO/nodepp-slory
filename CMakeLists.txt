cmake_minimum_required(VERSION 3.6)
project( SLOW_LORY CXX) 

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(SLORY_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")

include(FetchContent)
FetchContent_Declare(
	nodepp
	GIT_REPOSITORY   https://github.com/NodeppOfficial/nodepp
	GIT_TAG          origin/main
	GIT_PROGRESS     ON
)
FetchContent_MakeAvailable(nodepp)

set(EMCC_LINK_FLAGS
	"-O3"
	"-march=native"
	"-mtune=native"
)

add_executable( main ./main.cpp )
target_link_options  ( main PRIVATE ${EMCC_LINK_FLAGS})
target_include_directories( main PRIVATE ${SLORY_INCLUDE_DIR})
target_link_libraries( main PUBLIC nodepp )