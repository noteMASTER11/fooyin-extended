find_package(projectM4 QUIET COMPONENTS Playlist)

if(TARGET libprojectM::projectM AND TARGET libprojectM::playlist)
    message(STATUS "Using system projectM")
    return()
endif()

if(NOT FETCH_PROJECTM)
    message(STATUS "System projectM not found and FETCH_PROJECTM=OFF; not fetching projectM")
    return()
endif()

message(STATUS "Using 3rd-party projectM")

function(setup_projectm)
    include(FetchContent)

    set(fooyin_build_shared_libs ${BUILD_SHARED_LIBS})

    set(BUILD_SHARED_LIBS OFF)
    set(BUILD_TESTING OFF)
    set(BUILD_DOCS OFF)
    set(ENABLE_INSTALL OFF)
    set(ENABLE_PLAYLIST ON)
    set(ENABLE_SDL_UI OFF)
    set(ENABLE_SYSTEM_PROJECTM_EVAL OFF)

    # projectM 4.1.7 uses the top-level CMake version in its public header.
    # Keep its version local to this function and independent of fooyin's.
    set(CMAKE_PROJECT_VERSION_MAJOR 4)
    set(CMAKE_PROJECT_VERSION_MINOR 1)
    set(CMAKE_PROJECT_VERSION_PATCH 7)
    set(CMAKE_PROJECT_VERSION "${CMAKE_PROJECT_VERSION_MAJOR}.${CMAKE_PROJECT_VERSION_MINOR}.${CMAKE_PROJECT_VERSION_PATCH}")

    FetchContent_Declare(
        projectm
        GIT_REPOSITORY https://github.com/projectM-visualizer/projectm.git
        GIT_TAG v${CMAKE_PROJECT_VERSION}
        GIT_SHALLOW TRUE
        GIT_SUBMODULES_RECURSE TRUE EXCLUDE_FROM_ALL
    )

    FetchContent_MakeAvailable(projectm)

    set(BUILD_SHARED_LIBS
        ${fooyin_build_shared_libs}
        CACHE BOOL "Build fooyin libraries as shared" FORCE
    )
endfunction()

setup_projectm()
