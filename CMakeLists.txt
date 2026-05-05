cmake_minimum_required(VERSION 4.2)
project(RaylibTest1)

set(CMAKE_CXX_STANDARD 20)

# Gde su headeri (raylib.h)
include_directories(C:/raylib/w64devkit/include)

# Gde je libraylib.a
link_directories(C:/raylib/w64devkit/lib)

add_executable(RaylibTest1 main.cpp
        Loadingmap.h
        Loadingmap.cpp
        tinyxml2.h
        tinyxml2.cpp)

# Linkovanje biblioteka
target_link_libraries(RaylibTest1
        raylib
        opengl32
        gdi32
        winmm
)

# Da koristi main() umesto WinMain
target_link_options(RaylibTest1 PRIVATE -mconsole)