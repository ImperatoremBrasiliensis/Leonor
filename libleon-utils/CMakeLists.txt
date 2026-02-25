set(SRC_FILES
   src/Allocator.c
   src/Memory.c
)

add_library(leon-utils SHARED ${SRC_FILES})

target_include_directories(leon-utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)