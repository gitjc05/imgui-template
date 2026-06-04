cmake_minimum_required(VERSION 3.20)

project(imgui_template LANGUAGES C CXX)

find_package(OpenCV REQUIRED CONFIG COMPONENTS core
    HINTS "${CMAKE_CURRENT_SOURCE_DIR}/../../Dependencies/opencv/build"
)

add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

add_library(glfw STATIC IMPORTED GLOBAL)
set_target_properties(glfw PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw/lib/glfw3.lib"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw/include"
)

add_library(imgui STATIC
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/backends/imgui_impl_glfw.cpp
    external/imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
    external/imgui
    external/imgui/backends
)
target_link_libraries(imgui PUBLIC glfw glad opengl32)

add_library(assignment STATIC
    src/assignment_cost_matrix.cpp
    src/lapjv.cpp
)
target_include_directories(assignment PUBLIC include ${OpenCV_INCLUDE_DIRS})
target_compile_features(assignment PUBLIC cxx_std_20)

add_executable(imgui_template
    src/app_ui.cpp
    src/main.cpp
    src/opencv_texture.cpp
    src/texture_2d.cpp
    src/ui_update.cpp
)
target_include_directories(imgui_template PRIVATE include ${OpenCV_INCLUDE_DIRS})
target_compile_features(imgui_template PRIVATE cxx_std_20)
target_link_libraries(imgui_template PRIVATE imgui ${OpenCV_LIBS} gdi32 user32 shell32)

add_executable(lapjv_smoke_test EXCLUDE_FROM_ALL tests/lapjv_smoke_test.cpp)
target_link_libraries(lapjv_smoke_test PRIVATE assignment)

if(TARGET opencv_world)
    add_custom_command(TARGET imgui_template POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:opencv_world>"
            "$<TARGET_FILE_DIR:imgui_template>"
    )
endif()

if(MSVC)
    target_compile_options(imgui_template PRIVATE /W4 /permissive-)
    target_compile_options(assignment PRIVATE /W4 /permissive-)
    target_compile_options(lapjv_smoke_test PRIVATE /W4 /permissive-)
endif()
