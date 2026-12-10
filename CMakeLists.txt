cmake_minimum_required(VERSION 3.18) 

project(LostAtC VERSION 1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(LostAtC
    src/app.c
    src/render.c
    src/entity.c
    src/controls.c
    src/const.c
    src/enemy.c
    src/bullet.c
    src/pool.c
    src/player.c
    src/UI.c
    src/bg.c
    src/island.c
    src/refuel.c
    src/audio.c
)

#add_library()

#Paths for Raylib
set(RAYLIB_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/inc")
set(RAYLIB_LIBRARY_DIR "${CMAKE_SOURCE_DIR}/lib")

target_include_directories(LostAtC PRIVATE
    ${RAYLIB_INCLUDE_DIR}
    "${RAYLIB_INCLUDE_DIR}/game"
)

find_library(RAYLIB_LIBRARY
    NAMES raylib
    PATHS ${RAYLIB_LIBRARY_DIR}
    NO_DEFAULT_PATH
    REQUIRED
)

target_link_libraries(LostAtC PRIVATE
    ${RAYLIB_LIBRARY}
    opengl32
    gdi32
    winmm
)

target_link_options(LostAtC PRIVATE
    -static-libgcc
)

file(GLOB RAYLIB_DLLS
    "${RAYLIB_LIBRARY_DIR}/*.dll"
)

set(RELEASE_DIR "${CMAKE_SOURCE_DIR}/release")

add_custom_command(TARGET LostAtC POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${RELEASE_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:LostAtC>"
        "${RELEASE_DIR}"
)

foreach(DLL ${RAYLIB_DLLS})
    add_custom_command(TARGET LostAtC POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${DLL}"
            "${RELEASE_DIR}"
    )
endforeach()

add_custom_command(TARGET LostAtC POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "${RELEASE_DIR}/assets"
)


foreach(DLL ${RAYLIB_DLLS})
    add_custom_command(TARGET LostAtC POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${DLL}"
        "$<TARGET_FILE_DIR:LostAtC>"
    )
endforeach()

add_custom_command(TARGET LostAtC POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:LostAtC>/assets"
)