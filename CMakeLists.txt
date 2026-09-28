cmake_minimum_required(VERSION 4.4.3)

project(RPG-Trabalho
  VERSION 0.0
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 3. Variáveis de diretório
set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
# As variáveis abaixo não estão sendo usadas, mas mantidas caso precise depois
set(LOGIC_DIR "${INCLUDE_DIR}/logic")
set(RENDER_DIR "${INCLUDE_DIR}/render")

# 4. Criando as bibliotecas
add_library(logic STATIC
  ${SRC_DIR}/logic.cpp
)

# PUBLIC faz com que quem linkar a logic herde esse diretório automaticamente.
target_include_directories(logic
  PUBLIC
    ${INCLUDE_DIR}
)

add_library(render STATIC
  ${SRC_DIR}/render.cpp
)

# Aplica o include na biblioteca render.
target_include_directories(render
  PUBLIC
    ${INCLUDE_DIR}
)

# 5. Criando o executável
add_executable(${PROJECT_NAME}
  ${SRC_DIR}/main.cpp
)

# 6. Linkando as bibliotecas ao executável
target_link_libraries(${PROJECT_NAME}
  PRIVATE
    logic
    render
)
