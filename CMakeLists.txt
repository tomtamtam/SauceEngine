cmake_minimum_required(VERSION 3.20)
project(SauceEngine)

# Install everything under /usr instead of /usr/local (unless the user overrides it)
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "Install path prefix" FORCE)
endif()

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#GLAD
add_library(glad STATIC
    Engine/vendor/glad/src/glad.c
)
target_include_directories(glad PUBLIC Engine/vendor/glad/include)
set_target_properties(glad PROPERTIES POSITION_INDEPENDENT_CODE ON)

include(FetchContent)

#GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

#CURL
find_package(CURL REQUIRED)

#GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.1
)
FetchContent_MakeAvailable(glm)

#IMGUI
add_library(imgui STATIC
  ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui/imgui.cpp
    ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui/imgui_draw.cpp
    ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui/imgui_widgets.cpp
    ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui/imgui_tables.cpp
    ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui/imgui_demo.cpp
    ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui/backends/imgui_impl_glfw.cpp
    ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
  ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui
    ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui/backends
)
target_link_libraries(imgui PUBLIC glfw glad)

# JSON
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.12.0
)
FetchContent_MakeAvailable(nlohmann_json)

# LUA
FetchContent_Declare(
    lua
    GIT_REPOSITORY "https://github.com/marovira/lua"
    GIT_TAG 5.4.8
  )

FetchContent_MakeAvailable(lua)

# ENTT
FetchContent_Declare(
    entt
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG        v3.16.0
)
FetchContent_MakeAvailable(entt)

# ASSIMP
FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG        v6.0.5
)

set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ZLIB ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(assimp)

# STB IMAGE
add_library(stb_image STATIC
  	${CMAKE_SOURCE_DIR}/Engine/vendor/stb_image/stb_image.cpp
)
target_include_directories(stb_image PUBLIC Engine/vendor/stb_image)
set_target_properties(stb_image PROPERTIES POSITION_INDEPENDENT_CODE ON)

# nativefiledialog
set(NATIVEFILEDIALOG_DIR "${CMAKE_SOURCE_DIR}/Engine/vendor/nativefiledialog")
add_library(nativefiledialog STATIC
    "${NATIVEFILEDIALOG_DIR}/nfd_common.c"
)
target_include_directories(nativefiledialog
    PUBLIC
        "${NATIVEFILEDIALOG_DIR}/include"
        "${NATIVEFILEDIALOG_DIR}"
)
if(WIN32)
    target_sources(nativefiledialog PRIVATE
        "${NATIVEFILEDIALOG_DIR}/nfd_win.cpp"
    )
elseif(APPLE)
    target_sources(nativefiledialog PRIVATE
        "${NATIVEFILEDIALOG_DIR}/nfd_cocoa.m"
    )
    target_link_libraries(nativefiledialog PRIVATE "-framework Cocoa")
else() # Linux/Unix - using GTK backend
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTK3 REQUIRED gtk+-3.0)
    target_sources(nativefiledialog PRIVATE
        "${NATIVEFILEDIALOG_DIR}/nfd_gtk.c"
    )
    target_include_directories(nativefiledialog PRIVATE ${GTK3_INCLUDE_DIRS})
    target_link_libraries(nativefiledialog PRIVATE ${GTK3_LIBRARIES})
    target_compile_options(nativefiledialog PRIVATE ${GTK3_CFLAGS_OTHER})
endif()
set_target_properties(nativefiledialog PROPERTIES
    C_STANDARD 11
)

#UTILS
add_library(SauceUtils SHARED
    ${CMAKE_SOURCE_DIR}/Util/Fetch.cpp
)

target_link_libraries(SauceUtils PRIVATE
    CURL::libcurl
)

#ENGINE (Shared Library)
add_library(SauceEngine SHARED
    ${CMAKE_SOURCE_DIR}/Engine/src/Core/UUID.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Core/Application.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Core/AssetSystem.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Window.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Renderer.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Viewport.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Buffers/IndexBuffer.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Buffers/VertexArray.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Buffers/VertexBuffer.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Texture.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Shader.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/ECS/Scene.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/ECS/ScriptableEntity.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/ECS/Entity.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Core/ScriptEngine.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Core/SceneSerializer.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Core/StandaloneRuntime.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Input/KeyboardListener.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Input/MouseListener.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Input/Gamepad.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Input/GamepadListener.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Input/InputSystem.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Framebuffer.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Render/Mesh.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Platform/Linux/OpenGL/Renderer.cpp

    ${CMAKE_SOURCE_DIR}/Engine/vendor/json/json.cpp
    ${CMAKE_SOURCE_DIR}/Engine/vendor/utils_hpp/escapes.cpp
)

target_include_directories(SauceEngine PUBLIC
    ${CMAKE_SOURCE_DIR}/Engine/src
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/Engine/vendor
)

target_link_libraries(SauceEngine PUBLIC
    glad
    glfw
    glm::glm
    nlohmann_json::nlohmann_json
    stb_image
    lua::lua
    EnTT::EnTT
    assimp
)

#OpenGL
add_library(sauce_opengl INTERFACE)
if(WIN32)
    target_link_libraries(sauce_opengl INTERFACE opengl32)
elseif(APPLE)
    find_library(OPENGL_LIBRARY OpenGL REQUIRED)
    target_link_libraries(sauce_opengl INTERFACE ${OPENGL_LIBRARY})
else()
    find_package(OpenGL REQUIRED)
    target_link_libraries(sauce_opengl INTERFACE OpenGL::GL)
endif()

target_link_libraries(SauceEngine PUBLIC sauce_opengl)

# UI Editor
add_executable(sauce-editor
    ${CMAKE_SOURCE_DIR}/Editor/UI/main.cpp
    ${CMAKE_SOURCE_DIR}/Editor/Shared/Shared.cpp

    ${CMAKE_SOURCE_DIR}/Editor/UI/App/EditorApp.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/App/ProjectSelector.cpp

    ${CMAKE_SOURCE_DIR}/Editor/UI/Core/CommandStack.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/Core/Actions.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/Core/Settings.cpp

    ${CMAKE_SOURCE_DIR}/Editor/UI/Panels/AssetBrowserPanel.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/Panels/ConsolePanel.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/Panels/FPSPanel.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/Panels/InspectorPanel.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/Panels/RunWindowPanel.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/Panels/SceneHierarchyPanel.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/Panels/ToolBarPanel.cpp
    ${CMAKE_SOURCE_DIR}/Editor/UI/Panels/ViewportPanel.cpp

    ${CMAKE_SOURCE_DIR}/Engine/vendor/imgui/misc/cpp/imgui_stdlib.cpp
    ${CMAKE_SOURCE_DIR}/Engine/src/Platform/Linux/ImGui/Renderer.cpp

    ${CMAKE_SOURCE_DIR}/Engine/vendor/json/json.cpp
    ${CMAKE_SOURCE_DIR}/Engine/vendor/utils_hpp/escapes.cpp
)

target_link_libraries(sauce-editor PRIVATE
    glad
    glfw
    glm::glm
    nlohmann_json::nlohmann_json
    stb_image
    imgui
    sauce_opengl
    SauceEngine
    nativefiledialog
)

target_include_directories(sauce-editor PUBLIC
    ${CMAKE_SOURCE_DIR}/Engine/src
    ${CMAKE_SOURCE_DIR}/Engine/vendor
)

include(GNUInstallDirs)

set(VENDOR_DEST "${CMAKE_INSTALL_INCLUDEDIR}/SauceEngine/vendor")

# Editor finds libSauceEngine.so relative to itself
set_target_properties(sauce-editor PROPERTIES
    INSTALL_RPATH "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}"
)

install(TARGETS SauceEngine sauce-editor
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# Engine headers
install(DIRECTORY "${CMAKE_SOURCE_DIR}/Engine/src/"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/SauceEngine"
    FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)

# Vendored headers: each include root merged into .../SauceEngine/vendor
set(VENDOR_INCLUDE_ROOTS
    "${glfw_SOURCE_DIR}/include"                 # GLFW/
    "${glm_SOURCE_DIR}"                          # glm/
    "${nlohmann_json_SOURCE_DIR}/include"        # nlohmann/
    "${entt_SOURCE_DIR}/src"                     # entt/
    "${assimp_SOURCE_DIR}/include"               # assimp/
    "${assimp_BINARY_DIR}/include"               # assimp/config.h (generated)
    "${lua_SOURCE_DIR}"                          # check: see note below
    "${CMAKE_SOURCE_DIR}/Engine/vendor/glad/include"   # glad/, KHR/
    "${CMAKE_SOURCE_DIR}/Engine/vendor/stb_image"
    "${CMAKE_SOURCE_DIR}/Engine/vendor/imgui"
    "${CMAKE_SOURCE_DIR}/Engine/vendor/json"
    "${CMAKE_SOURCE_DIR}/Engine/vendor/utils_hpp"
)

foreach(root IN LISTS VENDOR_INCLUDE_ROOTS)
    if(EXISTS "${root}")
        install(DIRECTORY "${root}/"
            DESTINATION "${VENDOR_DEST}"
            FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp" PATTERN "*.inl"
        )
    endif()
endforeach()

# Data directory -> <prefix>/share/SauceEngine
install(DIRECTORY "${CMAKE_SOURCE_DIR}/Data/"
    DESTINATION "${CMAKE_INSTALL_DATADIR}/SauceEngine"
)

# .desktop File
install(FILES "${CMAKE_SOURCE_DIR}/Data/sauce-engine.desktop"
	DESTINATION "${CMAKE_INSTALL_DATADIR}/applications"
)
