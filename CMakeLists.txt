cmake_minimum_required(VERSION 3.10)
project(abstract_structur_engine)

add_subdirectory(external/glfw)
add_subdirectory(external/GLAD)
add_subdirectory(external/glm)

file(GLOB fucking_SRC
    "src/**.cpp"
    "src/**/**.cpp"
    "src/**/**/**.cpp"
    "src/**/**/**/**.cpp"
    "src/**/**/**/**/**.cpp"
    "src/**/**/**/**/**/**.cpp"
)

add_executable(${PROJECT_NAME} ${fucking_SRC})
target_include_directories(${PROJECT_NAME} PRIVATE src external/glfw/include include)
target_link_libraries(${PROJECT_NAME} PRIVATE GLAD glfw glm::glm)