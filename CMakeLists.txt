cmake_minimum_required(VERSION 3.14)
project(PixelToasting)
find_package(X11 REQUIRED)
find_package(Eigen3 REQUIRED)

add_library(PixelToaster
    third_party/pixeltoaster/PixelToaster.cpp
)

target_include_directories(PixelToaster PUBLIC third_party)

add_executable(PixelToasting 
    src/main.cpp 
    src/camera.cpp
    src/camera.h
    src/inputListener.cpp
    src/inputListener.h
    )

target_link_libraries(PixelToasting PRIVATE PixelToaster X11 Eigen3::Eigen)
