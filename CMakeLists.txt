cmake_minimum_required(VERSION 3.10)
project(abstract_structur_engine)

add_subdirectory(external/glfw)
add_subdirectory(external/GLAD)
add_subdirectory(external/glm)
add_subdirectory(external/openal)
add_subdirectory(external/fast_gltf)
add_subdirectory(external/freetype)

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
target_link_libraries(${PROJECT_NAME} PRIVATE GLAD glfw glm::glm OpenAL::OpenAL fastgltf::fastgltf freetype)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:OpenAL::OpenAL>"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)