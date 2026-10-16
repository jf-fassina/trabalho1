cmake_minimum_required(VERSION 3.20)

project(RPG-Trabalho
  VERSION 1.0
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # used by clangd

set(SRC_DIR     "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(ASSETS_DIR  "${CMAKE_CURRENT_SOURCE_DIR}/assets")
set(SDL3_LOCAL  "${CMAKE_CURRENT_SOURCE_DIR}/lib/sdl3")

# Sources
file(GLOB LOGIC_SOURCES CONFIGURE_DEPENDS
  "${SRC_DIR}/game/*.cpp"
  "${SRC_DIR}/character/*.cpp"
  "${SRC_DIR}/item/*.cpp"
  "${SRC_DIR}/map/*.cpp"
  "${SRC_DIR}/save/*.cpp"
)

file(GLOB RENDER_SOURCES CONFIGURE_DEPENDS
  "${SRC_DIR}/render/*.cpp"
)

add_library(project_warnings INTERFACE)
if(MSVC)
  target_compile_options(project_warnings INTERFACE /W4)
else()
  target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# logic
add_library(logic STATIC ${LOGIC_SOURCES})
target_include_directories(logic PUBLIC ${INCLUDE_DIR})
target_link_libraries(logic PRIVATE project_warnings)

# render
add_library(render STATIC ${RENDER_SOURCES})
target_include_directories(render PUBLIC ${INCLUDE_DIR})
target_link_libraries(render PUBLIC logic PRIVATE project_warnings)

# SDL3
find_package(SDL3 QUIET CONFIG)
if(NOT SDL3_FOUND AND EXISTS "${SDL3_LOCAL}/CMakeLists.txt")
  add_subdirectory(${SDL3_LOCAL} EXCLUDE_FROM_ALL)
endif()

if(TARGET SDL3::SDL3)
  message(STATUS "SDL3: found, linking to render")
  target_link_libraries(render PUBLIC SDL3::SDL3)
else()
  message(STATUS "SDL3: not found (put it in lib/sdl3 or install it); building without it")
endif()

add_executable(${PROJECT_NAME} ${SRC_DIR}/main.cpp)
target_link_libraries(${PROJECT_NAME}
  PRIVATE
    logic
    render
    project_warnings
)

# Copy assets
if(EXISTS "${ASSETS_DIR}")
  add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${ASSETS_DIR}" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
  )
endif()
