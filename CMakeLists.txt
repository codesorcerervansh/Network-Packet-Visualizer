cmake_minimum_required(VERSION 3.16)
project(NetworkPacketRoutingSimulator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

file(GLOB_RECURSE NPRS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)
list(REMOVE_ITEM NPRS_SOURCES "${CMAKE_SOURCE_DIR}/src/main.cpp")

add_library(nprs_core ${NPRS_SOURCES})
target_include_directories(nprs_core PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(nprs_core PUBLIC SFML::Graphics SFML::Window SFML::System)

add_executable(NPRS src/main.cpp)
target_link_libraries(NPRS PRIVATE nprs_core)

# copy assets (fonts) next to the built binary so relative "assets/fonts/..."
# paths used in SFMLRenderer resolve when running from the build directory
add_custom_command(TARGET NPRS POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:NPRS>/assets)

enable_testing()
add_subdirectory(tests)
