# SWALLDARE - Shear Wall Design & Report
SWALLDARE is a cutting-edge solution designed specifically for structural consultants seeking to revolutionize their concrete wall design process. Our comprehensive platform is tailored to meet the rigorous standards of the NSR-10 (Colombia) guidelines.

By leveraging the results of structural analysis, SWallDes enables users to input moment and shear force calculations generated from their preferred method, whether that be SAP2000, RCB, STAAD PRO, or others. Our platform integrates these analysis results with our design process, allowing structural consultants to create high-quality, cost-effective, and safe beam designs that exceed the highest standards.

Experience the power of optimized concrete beam design with SWALLDARE - the ultimate solution for structural consultants seeking to elevate their practice.

<p align="center">
<img src="screenshot.png" alt="Early phase of SWALLDARE software in debug mode."
width="650px"></p>
<p align="center">SWALLDARE is under construction.</p>


## Compile
Compiling SWALLDARE is a straightforward process that requires minimal effort, thanks to the efficient build tool, CMake. To get started, simply follow these simple steps:

```bash
cmake -B build -S . -A x64
cmake --build build
```

These commands will seamlessly compile our C++ program for the Windows platform. 

## Dependencies
The libraries required to compile BEAMDARE are as follows:

- GLFW: is an Open Source, multi-platform library for OpenGL, OpenGL ES and Vulkan development on the desktop.
- GLEW: is a cross-platform open-source C/C++ extension loading library, provides OpenGL extension wrangler.
- GLM: is a C++ mathematics library for graphics software based on the OpenGL Shading Language (GLSL) specifications.
- ImGui: is a bloat-free graphical user interface library for C++.
- SQLite: is a library that implements a small, fast, self-contained, high-reliability, full-featured, SQL database engine.
- FreeType: is a library for high-quality output (glyph images) of most vector and bitmap font formats.
- STB Image: is a single-file library for C/C++ image loader.
- Font Awesome: is a library that implements generate Icon Font for C/C++.
