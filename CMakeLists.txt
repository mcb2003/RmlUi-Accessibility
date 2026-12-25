cmake_minimum_required(VERSION 3.25)

project(rmlui-accessibility
    VERSION 0.1.0
    DESCRIPTION "Accessibility plugin for RmlUi"
    LANGUAGES CXX
)

option(RMLUI_ACCESSIBILITY_DEBUG_LOG_UPDATES
    "Log complete incremental accessibility tree updates at debug level"
    OFF
)
option(RMLUI_ACCESSIBILITY_BUILD_EXAMPLE
    "Build the SDL3/SDL_gpu example and integration backend"
    ${PROJECT_IS_TOP_LEVEL}
)

include(CTest)
include(GNUInstallDirs)

# CPM normally downloads dependencies.  Opt in to its find_package() pass first
# so a compatible SDL3 installation can be reused when one is already present.
set(CPM_USE_LOCAL_PACKAGES ON CACHE BOOL "Prefer locally installed CMake packages")
include(cmake/CPM.cmake)

if(RMLUI_ACCESSIBILITY_BUILD_EXAMPLE)
    CPMAddPackage(
        NAME SDL3
        VERSION 3.4.12
        GITHUB_REPOSITORY libsdl-org/SDL
        GIT_TAG release-3.4.12
        GIT_SHALLOW TRUE
        FIND_PACKAGE_ARGUMENTS CONFIG
    )

    if(NOT TARGET SDL3::SDL3)
        message(FATAL_ERROR "SDL3 did not provide the expected SDL3::SDL3 target")
    endif()

    # RmlUi's SDL_gpu renderer uses SDL_image to load textures referenced by RML.
    CPMAddPackage(
        NAME SDL3_image
        VERSION 3.4.4
        GITHUB_REPOSITORY libsdl-org/SDL_image
        GIT_TAG release-3.4.4
        GIT_SHALLOW TRUE
        FIND_PACKAGE_ARGUMENTS CONFIG
        OPTIONS
            "BUILD_SHARED_LIBS OFF"
            "SDL3IMAGE_SAMPLES OFF"
            "SDL3IMAGE_TESTS OFF"
            "SDL3IMAGE_INSTALL OFF"
            "SDL3IMAGE_VENDORED ON"
    )

    if(NOT TARGET SDL3_image::SDL3_image)
        message(FATAL_ERROR "SDL3_image did not provide the expected SDL3_image::SDL3_image target")
    endif()

    # RmlUi uses FreeType for the bundled font that makes the sample self-contained.
    CPMAddPackage(
        NAME Freetype
        VERSION 2.14.3
        GITHUB_REPOSITORY freetype/freetype
        GIT_TAG VER-2-14-3
        GIT_SHALLOW TRUE
        FIND_PACKAGE_ARGUMENTS CONFIG
    )

    if(TARGET freetype AND NOT TARGET Freetype::Freetype)
        add_library(Freetype::Freetype ALIAS freetype)
    endif()

    if(NOT TARGET Freetype::Freetype)
        message(FATAL_ERROR "Freetype did not provide the expected Freetype::Freetype target")
    endif()
endif()

# This commit is the source of the vendored SDL3 + SDL_gpu backend below. Keep
# the RmlUi API and the backend implementation in lockstep.
CPMAddPackage(
    NAME RmlUi
    VERSION 6.4
    GITHUB_REPOSITORY mikke89/RmlUi
    GIT_TAG c77e89e5b3e82f9eba7586b53787645da3493916
    FIND_PACKAGE_ARGUMENTS EXACT CONFIG
    OPTIONS
        "RMLUI_SAMPLES OFF"
        "RMLUI_LUA_BINDINGS OFF"
        "RMLUI_PRECOMPILED_HEADERS OFF"
)

if(NOT TARGET RmlUi::RmlUi)
    message(FATAL_ERROR "RmlUi did not provide the expected RmlUi::RmlUi target")
endif()

# AccessKit does not currently install a package-version file, so probe for a
# system package without a version constraint before asking CPM to build the
# pinned release from source.
find_package(ACCESSKIT CONFIG QUIET)

if(NOT TARGET accesskit)
    set(RMLUI_ACCESSIBILITY_ACCESSKIT_OPTIONS
        "ACCESSKIT_BUILD_HEADERS OFF"
        "ACCESSKIT_BUILD_LIBRARIES ON"
    )
    if(ANDROID)
        list(APPEND RMLUI_ACCESSIBILITY_ACCESSKIT_OPTIONS "ACCESSKIT_ANDROID_EMBEDDED_DEX ON")
    endif()
    CPMAddPackage(
        NAME ACCESSKIT
        VERSION 0.22.3
        GITHUB_REPOSITORY AccessKit/accesskit-c
        GIT_TAG 0.22.3
        GIT_SHALLOW TRUE
        OPTIONS ${RMLUI_ACCESSIBILITY_ACCESSKIT_OPTIONS}
    )
    unset(RMLUI_ACCESSIBILITY_ACCESSKIT_OPTIONS)
endif()

if(NOT TARGET accesskit)
    message(FATAL_ERROR "AccessKit did not provide the expected accesskit target")
endif()

# The source build's Corrosion target does not currently export the include
# directory, unlike AccessKit's installed package target.
if(ACCESSKIT_ADDED)
    target_include_directories(accesskit SYSTEM INTERFACE "${ACCESSKIT_SOURCE_DIR}/include")
endif()

if(RMLUI_ACCESSIBILITY_BUILD_EXAMPLE)
    add_library(rmlui_accessibility_sdl_gpu_backend STATIC)
    add_library(RmlUi::AccessibilitySDLBackend ALIAS rmlui_accessibility_sdl_gpu_backend)

    target_sources(rmlui_accessibility_sdl_gpu_backend
        PRIVATE
            third_party/rmlui_sdl_gpu_backend/RmlUi_Backend_SDL_GPU.cpp
            third_party/rmlui_sdl_gpu_backend/RmlUi_Platform_SDL.cpp
            third_party/rmlui_sdl_gpu_backend/RmlUi_Renderer_SDL_GPU.cpp
    )

    target_include_directories(rmlui_accessibility_sdl_gpu_backend
        SYSTEM PUBLIC
            "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rmlui_sdl_gpu_backend"
    )

    target_compile_features(rmlui_accessibility_sdl_gpu_backend PUBLIC cxx_std_20)
    target_compile_definitions(rmlui_accessibility_sdl_gpu_backend PUBLIC RMLUI_SDL_VERSION_MAJOR=3)
    target_link_libraries(rmlui_accessibility_sdl_gpu_backend
        PUBLIC
            RmlUi::RmlUi
            SDL3::SDL3
            SDL3_image::SDL3_image
    )
endif()

add_library(rmlui_accessibility STATIC)
add_library(RmlUi::Accessibility ALIAS rmlui_accessibility)

target_sources(rmlui_accessibility
    PRIVATE
        src/accessibility/AccessibilityBridge.cpp
        src/accessibility/AccessibilityContext.cpp
        src/accessibility/AccessKitPlatformAdapter.cpp
        src/accessibility/ContextAccessibilityState.cpp
        src/accessibility/AccessibleElement.cpp
        src/accessibility/AccessibleElementSemantic.cpp
        src/accessibility/AccessibleElementFormControlInput.cpp
        src/accessibility/AccessibleElementFormControlSelect.cpp
        src/accessibility/AccessibleElementFormControlTextArea.cpp
        src/accessibility/AccessibleElementImage.cpp
        src/accessibility/AccessibleElementTabSet.cpp
        src/accessibility/ElementAccessibilityState.cpp
        src/accessibility/DocumentAccessibilityState.cpp
)

target_include_directories(rmlui_accessibility
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include/RmlUi/Accessibility"
)

target_compile_features(rmlui_accessibility PUBLIC cxx_std_20)
set_target_properties(rmlui_accessibility PROPERTIES CXX_EXTENSIONS OFF)
target_compile_definitions(rmlui_accessibility
    PRIVATE
        $<$<BOOL:${RMLUI_ACCESSIBILITY_DEBUG_LOG_UPDATES}>:RMLUI_ACCESSIBILITY_DEBUG_LOG_UPDATES>
)
target_link_libraries(rmlui_accessibility PUBLIC RmlUi::RmlUi accesskit)

# ElementImage is not currently installed as a public RmlUi header. The
# plugin subclasses it through the source tree when CPM builds RmlUi.
if(DEFINED RmlUi_SOURCE_DIR)
    target_include_directories(rmlui_accessibility PRIVATE "${RmlUi_SOURCE_DIR}/Source")
endif()

if(RMLUI_ACCESSIBILITY_BUILD_EXAMPLE)
    add_executable(rmlui_accessibility_example)
    add_executable(RmlUi::AccessibilityExample ALIAS rmlui_accessibility_example)

    target_sources(rmlui_accessibility_example
        PRIVATE
            examples/accessibility/application.cpp
            examples/accessibility/main.cpp
    )

    if(DEFINED RmlUi_SOURCE_DIR)
        target_include_directories(rmlui_accessibility_example PRIVATE "${RmlUi_SOURCE_DIR}/Source")
    endif()

    target_compile_features(rmlui_accessibility_example PRIVATE cxx_std_20)
    set_target_properties(rmlui_accessibility_example PROPERTIES
        CXX_EXTENSIONS OFF
    )

    target_link_libraries(rmlui_accessibility_example
        PRIVATE
            RmlUi::Accessibility
            RmlUi::AccessibilitySDLBackend
    )

    add_custom_command(TARGET rmlui_accessibility_example POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:rmlui_accessibility_example>/assets/fonts"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/examples/accessibility/assets/fonts/LatoLatin-Regular.ttf"
            "$<TARGET_FILE_DIR:rmlui_accessibility_example>/assets/fonts/LatoLatin-Regular.ttf"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/examples/accessibility/assets/accessibility-image.svg"
            "$<TARGET_FILE_DIR:rmlui_accessibility_example>/assets/accessibility-image.svg"
        VERBATIM
    )
endif()

if(MSVC)
    target_compile_options(rmlui_accessibility PRIVATE /W4 /permissive-)
    if(RMLUI_ACCESSIBILITY_BUILD_EXAMPLE)
        target_compile_options(rmlui_accessibility_example PRIVATE /W4 /permissive-)
    endif()
else()
    target_compile_options(rmlui_accessibility PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    if(RMLUI_ACCESSIBILITY_BUILD_EXAMPLE)
        target_compile_options(rmlui_accessibility_example PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    endif()
endif()

install(TARGETS rmlui_accessibility
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)
install(DIRECTORY include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    FILES_MATCHING PATTERN "*.h"
    PATTERN "AccessibleElementImage.h" EXCLUDE
)

if(BUILD_TESTING AND PROJECT_IS_TOP_LEVEL AND NOT CMAKE_CROSSCOMPILING)
    add_executable(rmlui_accessibility_element_types tests/accessibility/element_types.cpp)
    target_link_libraries(rmlui_accessibility_element_types PRIVATE RmlUi::Accessibility)
    add_test(NAME rmlui-accessibility-element-types COMMAND rmlui_accessibility_element_types)
endif()

if(BUILD_TESTING AND RMLUI_ACCESSIBILITY_BUILD_EXAMPLE AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(Python3 COMPONENTS Interpreter REQUIRED)

    add_test(
        NAME rmlui-accessibility-atspi
        COMMAND
            "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/accessibility/private_session.py"
            "$<TARGET_FILE:rmlui_accessibility_example>"
    )
    set_tests_properties(rmlui-accessibility-atspi PROPERTIES
        LABELS accessibility
        SKIP_RETURN_CODE 77
        TIMEOUT 60
    )

    add_test(
        NAME rmlui-accessibility-orca
        COMMAND
            "${CMAKE_COMMAND}" -E env "RMLUI_ACCESSIBILITY_TEST=orca"
            "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/accessibility/private_session.py"
            "$<TARGET_FILE:rmlui_accessibility_example>"
    )
    set_tests_properties(rmlui-accessibility-orca PROPERTIES
        LABELS "accessibility;accessibility-orca"
        SKIP_RETURN_CODE 77
        TIMEOUT 90
    )
endif()
