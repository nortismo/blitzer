# Tests and preview on the PC: tools/check.sh test
cmake_minimum_required(VERSION 3.16)
project(blitzer_host C)
enable_testing()

set(COMPONENTS ${CMAKE_CURRENT_SOURCE_DIR}/../../components)
set(UNITY $ENV{IDF_PATH}/components/unity/unity/src)
set(CMAKE_C_STANDARD 17)
set(CMAKE_BUILD_TYPE Debug)

add_library(unity STATIC ${UNITY}/unity.c)
target_include_directories(unity PUBLIC ${UNITY})

add_compile_options(-Wall -Wextra -Werror -fsanitize=address,undefined
                    -fno-sanitize-recover=all)
add_link_options(-fsanitize=address,undefined)

add_library(ticket STATIC
            ${COMPONENTS}/ticket/fonts.c ${COMPONENTS}/ticket/photo.c
            ${COMPONENTS}/ticket/shapes.c ${COMPONENTS}/ticket/text.c
            ${COMPONENTS}/ticket/ticket.c ${COMPONENTS}/ticket/zpl.c)
target_include_directories(ticket PUBLIC ${COMPONENTS}/ticket ${COMPONENTS}/ticket/include)

add_executable(test_ticket test_ticket.c)
target_link_libraries(test_ticket ticket unity)
add_test(NAME ticket COMMAND test_ticket)

add_executable(test_trigger test_trigger.c
               ${COMPONENTS}/trigger/debounce.c ${COMPONENTS}/trigger/press_length.c
               ${COMPONENTS}/trigger/press_rules.c ${COMPONENTS}/trigger/ready_light.c
               ${COMPONENTS}/../main/sequence.c)
target_include_directories(test_trigger PRIVATE ${COMPONENTS}/trigger/include
                           ${COMPONENTS}/../main)
target_link_libraries(test_trigger unity)
add_test(NAME trigger COMMAND test_trigger)

add_executable(test_flash test_flash.c ${COMPONENTS}/capture/flash_rules.c)
target_include_directories(test_flash PRIVATE ${COMPONENTS}/capture)
target_link_libraries(test_flash unity)
add_test(NAME flash COMMAND test_flash)

add_executable(draw_ticket draw_ticket.c)
target_link_libraries(draw_ticket ticket)
