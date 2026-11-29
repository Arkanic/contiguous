cmake_minimum_required(VERSION 3.16)

project(contiguous LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB_RECURSE COMMON_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/common/*.c"
)

if(COMMON_SOURCES)
    add_library(common STATIC ${COMMON_SOURCES})
    target_include_directories(common PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/common"
    )
endif()

set(TOKENIZER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/tokenizer")
file(GLOB TOKENIZER_LIBRARY_SOURCES CONFIGURE_DEPENDS
    "${TOKENIZER_DIR}/joiner.c"
    "${TOKENIZER_DIR}/tokenfile.c"
    "${TOKENIZER_DIR}/toktrie.c"
)

if(TOKENIZER_LIBRARY_SOURCES)
    add_library(tokenizer STATIC ${TOKENIZER_LIBRARY_SOURCES})
    add_library(tokenizer::tokenizer ALIAS tokenizer)
    target_include_directories(tokenizer PUBLIC
        "${TOKENIZER_DIR}"
    )
    if(TARGET common)
        target_link_libraries(tokenizer PUBLIC common)
    endif()

    if(EXISTS "${TOKENIZER_DIR}/main.c")
        add_executable(tokenizer-cli "${TOKENIZER_DIR}/main.c")
        target_link_libraries(tokenizer-cli PRIVATE tokenizer)
    endif()
endif()

function(add_project_executable target project_dir)
    cmake_parse_arguments(PROJECT "" "" "SOURCES" ${ARGN})

    if(PROJECT_SOURCES)
        set(project_sources)
        foreach(source IN LISTS PROJECT_SOURCES)
            if(IS_ABSOLUTE "${source}")
                list(APPEND project_sources "${source}")
            else()
                list(APPEND project_sources "${project_dir}/${source}")
            endif()
        endforeach()
    else()
        file(GLOB_RECURSE project_sources CONFIGURE_DEPENDS
            "${project_dir}/*.c"
        )
    endif()

    if(NOT project_sources)
        message(FATAL_ERROR "No C sources found for executable '${target}'")
    endif()

    add_executable("${target}" ${project_sources})
    if(TARGET common)
        target_link_libraries("${target}" PRIVATE common)
    endif()
endfunction()

file(GLOB project_entries LIST_DIRECTORIES true
    "${CMAKE_CURRENT_SOURCE_DIR}/*"
)

foreach(project_dir IN LISTS project_entries)
    if(NOT IS_DIRECTORY "${project_dir}"
        OR project_dir STREQUAL "${CMAKE_CURRENT_SOURCE_DIR}/common"
        OR project_dir STREQUAL "${TOKENIZER_DIR}"
        OR project_dir STREQUAL "${CMAKE_BINARY_DIR}"
        OR EXISTS "${project_dir}/CMakeCache.txt"
    )
        continue()
    endif()

    get_filename_component(project_name "${project_dir}" NAME)
    if(EXISTS "${project_dir}/CMakeLists.txt")
        add_subdirectory("${project_dir}")
    else()
        file(GLOB_RECURSE project_sources CONFIGURE_DEPENDS
            "${project_dir}/*.c"
        )
        if(project_sources)
            add_project_executable("${project_name}" "${project_dir}")
        endif()
    endif()
endforeach()
