set(SRC_FILES
   src/Debug.c
)

add_library(leon-debug SHARED ${SRC_FILES})

target_include_directories(leon-debug PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)