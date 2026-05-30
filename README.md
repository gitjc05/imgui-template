# ImGui OpenGL Template

A compact C++ Dear ImGui starter using OpenCV, GLAD, GLFW, and the OpenGL 3
backend.

The default workspace contains:

- A top-left 4:3 texture uploaded from a 512x384 `cv::Mat`.
- A scrollable text column on the right.
- A scrollable lower text section.
- A `cv::Mat` upload adapter for 8-bit grayscale, BGR, and BGRA images.

The texture scales with a constant aspect ratio. Its right edge touches the
text column and its bottom edge touches the lower text section, without unused
panel space between them.

## Build

From a regular Windows terminal:

```bat
scripts\build.bat
out\build\release\imgui_template.exe
```

The script locates Visual Studio through `vswhere`, configures CMake, and builds
an optimized release binary with NMake.

For a debug build:

```bat
scripts\build.bat debug
out\build\debug\imgui_template.exe
```

## OpenCV

OpenCV is required and discovered with `find_package(OpenCV REQUIRED CONFIG
COMPONENTS core)`. The primary demo image is created as a `cv::Mat` and passed
through `uploadCvMat(Texture2D&, const cv::Mat&)`.

The CMake project checks the local `../../Dependencies/opencv/build` SDK folder
as a hint and copies the selected release or debug OpenCV DLL beside the
executable. When OpenCV is installed elsewhere, configure with:

```bat
cmake --preset release -DOpenCV_DIR=C:\path\to\opencv\build
cmake --build --preset release
```

## Dependencies

The required GLAD, GLFW, and Dear ImGui files are vendored under `external`.
OpenCV remains an external system dependency.
