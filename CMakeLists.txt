cmake_minimum_required(VERSION 3.20)
project(NotDefteri LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cekirdek
    src/ogrenci.cpp
    src/ders_tanimi.cpp
    src/degerlendirme.cpp
    src/sinav.cpp
    src/odev.cpp
    src/proje.cpp
    src/ders_kaydi.cpp
    src/harf_notu.cpp
    src/karne.cpp
    src/hatalar.cpp
    src/not_defteri.cpp
)
target_include_directories(cekirdek PUBLIC include)
if(MSVC)
    target_compile_options(cekirdek PUBLIC /W4)
else()
    target_compile_options(cekirdek PUBLIC -Wall -Wextra)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME tum_testler COMMAND testler)
