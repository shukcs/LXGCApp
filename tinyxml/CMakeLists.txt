SET(CMAKE_C_FLAGS "-fPIC -O0 -Wall")  #c  
SET(CMAKE_CXX_FLAGS "-fPIC -O2 -Wall")  #c++

add_definitions(-D _LIB)

INCLUDE_DIRECTORIES(
	.
)
set(SRC_LIST
	tinystr.cpp
	tinystr.h
	tinyxml.cpp
	tinyxml.h
	tinyxmlerror.cpp
	tinyxmlparser.cpp
)

add_library(tinyxml STATIC ${SRC_LIST})

target_compile_definitions(tinyxml PRIVATE SHARE_LIBRARY)
target_include_directories(tinyxml PUBLIC .)

if(MSVC)
    target_compile_options(tinyxml PRIVATE /wd4244 /wd4267 /wd4018 /wd4800 /wd4100)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(tinyxml PRIVATE -Wno-deprecated-declarations)
endif()