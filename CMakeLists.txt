cmake_minimum_required(VERSION 3.30)

project(axiom
	VERSION 1.0.0
	LANGUAGES CXX
)


add_library(axiom INTERFACE)
add_library(axiom::axiom ALIAS axiom)
target_include_directories(axiom INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(axiom INTERFACE cxx_std_26)
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	target_compile_options(axiom INTERFACE -freflection)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
	target_compile_options(axiom INTERFACE -freflection-latest)
endif()


add_executable(axiom-sandbox ${CMAKE_CURRENT_SOURCE_DIR}/sandbox/main.cpp)
target_link_libraries(axiom-sandbox PRIVATE axiom)
add_library(liteway-private-common INTERFACE)
if (MSVC)
	target_compile_options(axiom-sandbox INTERFACE /EHsc /W4)
else()
	target_compile_options(axiom-sandbox INTERFACE -fno-exceptions -Wall -Wextra -Wpedantic)
endif()
