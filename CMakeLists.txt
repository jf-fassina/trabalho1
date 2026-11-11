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
set(SDL3_TTF_LOCAL "${CMAKE_CURRENT_SOURCE_DIR}/lib/sdl3_ttf")
set(CEREAL_DIR  "${CMAKE_CURRENT_SOURCE_DIR}/lib/cereal/include") # vendored, header-only

# Sources
file(GLOB LOGIC_SOURCES CONFIGURE_DEPENDS
  "${SRC_DIR}/game/*.cpp"
  "${SRC_DIR}/character/*.cpp"
  "${SRC_DIR}/item/*.cpp"
  "${SRC_DIR}/map/*.cpp"
  "${SRC_DIR}/save/*.cpp"
  "${SRC_DIR}/random.cpp"
)

file(GLOB RENDER_SOURCES CONFIGURE_DEPENDS
  "${SRC_DIR}/render/*.cpp"
  "${SRC_DIR}/input/*.cpp"
  "${SRC_DIR}/screen/*.cpp"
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
target_include_directories(logic SYSTEM PUBLIC ${CEREAL_DIR})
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

# SDL3_ttf (fonts): system install first, else the vendored copy (freetype and
# harfbuzz are bundled in it)
if(TARGET SDL3::SDL3)
  find_package(SDL3_ttf QUIET CONFIG)
  if(NOT SDL3_ttf_FOUND AND EXISTS "${SDL3_TTF_LOCAL}/CMakeLists.txt")
    set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)
    set(SDLTTF_SAMPLES OFF CACHE BOOL "" FORCE)
    set(SDLTTF_INSTALL OFF CACHE BOOL "" FORCE)
    add_subdirectory(${SDL3_TTF_LOCAL} EXCLUDE_FROM_ALL)
  endif()
endif()

if(TARGET SDL3::SDL3 AND TARGET SDL3_ttf::SDL3_ttf)
  message(STATUS "SDL3 + SDL3_ttf: found, linking to render")
  target_link_libraries(render PUBLIC SDL3::SDL3 SDL3_ttf::SDL3_ttf)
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

# Map data test: loads every map in assets/data through the Loader
# (ctest --test-dir build). Data validation of the layouts themselves:
# python3 tools/maps/validate.py
# tests/ and tools/ are local-only (.gitignore); skip when absent.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/map_data_test.cpp")
  enable_testing()
  add_executable(map_data_test tests/map_data_test.cpp)
  target_link_libraries(map_data_test PRIVATE logic project_warnings)
  add_test(NAME map_data COMMAND map_data_test "${ASSETS_DIR}/data/")
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tools/maps/validate.py")
    add_test(NAME map_layouts COMMAND python3 "${CMAKE_CURRENT_SOURCE_DIR}/tools/maps/validate.py")
    add_test(NAME map_validator COMMAND python3 "${CMAKE_CURRENT_SOURCE_DIR}/tools/maps/test_validate.py")
  endif()
endif()
