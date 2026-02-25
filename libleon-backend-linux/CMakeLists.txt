set(SRC_FILES
    src/backend.c
)

find_library(lVULKAN NAMES vulkan)

add_library(leon-backend-linux SHARED ${SRC_FILES})

target_link_libraries(leon-backend-linux PRIVATE ${lvulkan})
target_include_directories(leon-backend-linux PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
