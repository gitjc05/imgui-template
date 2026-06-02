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

## Threaded Handoff

`UiUpdateQueue` is a bounded, lock-free single-producer/single-consumer queue
for handing completed processing results to the GUI thread. Publishing moves
the `cv::Mat` header and vector storage into the queue without copying image
pixels or text items. The GUI consumes only the newest pending update and drops
stale queued frames.

The processing thread should publish completed data without waiting:

```cpp
UiUpdate update{
    .primaryImage = std::move(processedImage),
    .rightColumnItems = std::move(rightItems),
    .lowerRowItems = std::move(lowerItems),
};

if (!updates.tryPublish(std::move(update))) {
    // Queue is full: drop this update and keep processing.
}
```

Each field is optional, so publish only the image or list that changed. Treat a
published `cv::Mat` as immutable. If the processing pipeline must immediately
reuse its pixel buffer, clone the mat on the processing thread before
publishing.

Only the GUI thread calls `AppUi::applyUpdate()`, `uploadCvMat()`, OpenGL, and
Dear ImGui. Repeated images with the same format and dimensions use
`glTexSubImage2D()`. Row-strided OpenCV mats upload directly without a
GUI-thread clone. The text panels use `ImGuiListClipper` so only visible rows
are submitted each frame.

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
