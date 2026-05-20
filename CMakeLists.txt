cmake_minimum_required(VERSION 3.16)

project(GD32F103CBT6_SNOWFALL C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(${PROJECT_NAME}
    Core/Startup/startup_gd32f103cbt6.c
    Core/Src/board.c
    Core/Src/main.c
    Core/Src/ssd1306.c
    Core/Src/ssd1306_fonts.c
    Drivers/CMSIS/Device/GD/GD32F10x/Source/system_gd32f10x.c
    Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_gpio.c
    Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_i2c.c
    Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_misc.c
    Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_rcu.c
    Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_timer.c
    Core/Inc/board.h
    Core/Inc/main.h
    Core/Inc/ssd1306.h
    Core/Inc/ssd1306_conf.h
    Core/Inc/ssd1306_fonts.h)

set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".elf")

target_include_directories(${PROJECT_NAME} PRIVATE
    Core/Inc
    Drivers/CMSIS/Include
    Drivers/CMSIS/Device/GD/GD32F10x/Include
    Drivers/GD32F10x_standard_peripheral/Include
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    GD32F10X_MD
    USE_STDPERIPH_DRIVER
)

target_compile_options(${PROJECT_NAME} PRIVATE
    -mcpu=cortex-m3
    -mthumb
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wextra
    -Wno-unused-parameter
    $<$<CONFIG:Debug>:-Og>
    $<$<CONFIG:Debug>:-g3>
    $<$<NOT:$<CONFIG:Debug>>:-Os>
)

target_link_options(${PROJECT_NAME} PRIVATE
    -mcpu=cortex-m3
    -mthumb
    -T${CMAKE_CURRENT_SOURCE_DIR}/GD32F103CBT6_FLASH.ld
    -Wl,-Map=${PROJECT_NAME}.map
    -Wl,--gc-sections
    -specs=nano.specs
    -specs=nosys.specs
)

target_link_libraries(${PROJECT_NAME} PRIVATE m)

if(NOT CMAKE_OBJCOPY)
    find_program(CMAKE_OBJCOPY arm-none-eabi-objcopy)
endif()

if(CMAKE_OBJCOPY)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}> ${PROJECT_NAME}.hex
        COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}> ${PROJECT_NAME}.bin
    )
endif()
