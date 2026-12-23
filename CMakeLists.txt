cmake_minimum_required(VERSION 3.16)
project(Road LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(Road
    main.cpp
    Board.hpp Board.cpp
    Cell.hpp Cell.cpp
    ERROR.hpp
    Game.hpp Game.cpp
    House.hpp House.cpp
    Money.hpp
    Player.hpp Player.cpp
    State.hpp State.cpp
    Wheel.hpp Wheel.cpp
    Window.hpp Window.cpp
    Render.hpp Render.cpp
    Wheel_render.hpp Wheel_render.cpp
    End_render.hpp End_render.cpp
)

target_include_directories(Road PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/lib")

if(MSVC)
    if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
        message(FATAL_ERROR "Choose x64 for Road")
    endif()
    set(SFML_DIR_WIN "${CMAKE_CURRENT_SOURCE_DIR}/SFML-2.6.2")
    target_include_directories(Road PRIVATE "${SFML_DIR_WIN}/include")
    target_compile_options(Road PRIVATE /utf-8 /EHsc)
    target_compile_definitions(Road PRIVATE NOMINMAX)
    target_link_options(Road PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
    foreach(module graphics window system)
        set(name "sfml-${module}$<$<CONFIG:Debug>:-d>")
        target_link_libraries(Road PRIVATE "${SFML_DIR_WIN}/lib/${name}.lib")
        add_custom_command(TARGET Road POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SFML_DIR_WIN}/bin/${name}-2.dll" "$<TARGET_FILE_DIR:Road>" VERBATIM)
    endforeach()
else()
    find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
    target_link_libraries(Road PRIVATE sfml-graphics sfml-window sfml-system)
endif()

foreach(file Road.json DejaVuSans-Bold.ttf)
    configure_file("${file}" "${file}" COPYONLY)
    add_custom_command(TARGET Road POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/${file}" "$<TARGET_FILE_DIR:Road>" VERBATIM)
endforeach()
set_property(TARGET Road PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Road)
