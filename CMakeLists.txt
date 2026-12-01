cmake_minimum_required(VERSION 3.21)
project(mc_b173_registry LANGUAGES C CXX)

add_library(mc_b173_registry STATIC
    src/api.cpp
    src/blocks_rules.cpp
    src/blocks_table.cpp
    src/craft_matcher.cpp
    src/items_table.cpp
    src/materials.cpp
    src/mining.cpp
    src/recipes_shaped.cpp
    src/recipes_shapeless.cpp
)

target_include_directories(mc_b173_registry PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(mc_b173_registry PUBLIC cxx_std_20)
set_target_properties(mc_b173_registry PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_compile_options(mc_b173_registry PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)

if(PROJECT_IS_TOP_LEVEL)
    enable_testing()

    add_library(test_c_abi_obj OBJECT tests/test_c_abi.c)
    target_include_directories(test_c_abi_obj PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    set_target_properties(test_c_abi_obj PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED ON
        C_EXTENSIONS OFF
    )
    target_compile_options(test_c_abi_obj PRIVATE
        $<$<C_COMPILER_ID:MSVC>:/W4>
        $<$<NOT:$<C_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
    )

    add_executable(test_c_abi $<TARGET_OBJECTS:test_c_abi_obj>)
    target_link_libraries(test_c_abi PRIVATE mc_b173_registry)
    set_target_properties(test_c_abi PROPERTIES LINKER_LANGUAGE CXX)
    add_test(NAME test_c_abi COMMAND test_c_abi)

    add_executable(test_blocks_items tests/test_blocks_items.cpp)
    target_include_directories(test_blocks_items PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    )
    target_link_libraries(test_blocks_items PRIVATE mc_b173_registry)
    target_compile_features(test_blocks_items PRIVATE cxx_std_20)
    set_target_properties(test_blocks_items PROPERTIES
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )
    target_compile_options(test_blocks_items PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
    )
    add_test(NAME test_blocks_items COMMAND test_blocks_items)

    add_executable(test_crafting_mining tests/test_crafting_mining.cpp)
    target_include_directories(test_crafting_mining PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    )
    target_link_libraries(test_crafting_mining PRIVATE mc_b173_registry)
    target_compile_features(test_crafting_mining PRIVATE cxx_std_20)
    set_target_properties(test_crafting_mining PROPERTIES
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )
    target_compile_options(test_crafting_mining PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
    )
    add_test(NAME test_crafting_mining COMMAND test_crafting_mining)

    add_executable(test_inspect tests/test_inspect.cpp)
    target_include_directories(test_inspect PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    )
    target_link_libraries(test_inspect PRIVATE mc_b173_registry)
    target_compile_features(test_inspect PRIVATE cxx_std_20)
    set_target_properties(test_inspect PROPERTIES
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )
    target_compile_options(test_inspect PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
    )
    add_test(NAME test_inspect COMMAND test_inspect)
endif()
