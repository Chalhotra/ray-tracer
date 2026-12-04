# Ray Tracer

I'm building a small C++ ray tracer as I work through [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html).

## Build and run

You'll need CMake 3.16 or newer and a C++17 compiler. From the project root, run

```sh
cmake -S . -B build/Release -DCMAKE_BUILD_TYPE=Release
cmake --build build/Release
./build/Release/MyProject > render.ppm
```

Open `render.ppm` with a viewer that supports PPM images.
