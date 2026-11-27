cmake_minimum_required(VERSION 3.16)

project(MyProject LANGUAGES CXX)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set ( SOURCE_ONE_WEEKEND
  main.cc
  camera.h
  color.h
  hittable.h
  hittable_list.h
  interval.h
  material.h
  ray.h
  rtweekend.h
  sphere.h
  vec3.h
)
# Create executable from source files
add_executable(MyProject
    main.cpp
)
