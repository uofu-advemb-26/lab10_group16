# Lab 10 - one executable per power-measurement scenario.
# Each .c file has its own main(). Build them all with `cmake --build build`,
# or one at a time with e.g. `cmake --build build --target busy_loop`.

find_program(OPENOCD openocd)
find_program(PICOTOOL picotool)

# Common setup shared by every scenario:
#   - UART stdio only (USB is unplugged during measurements)
#   - pico_stdlib
#   - .uf2 output
#   - flash_<name> (picotool) and openocd_flash_<name> (debug probe) targets
function(lab10_executable name)
    add_executable(${name} ${name}.c)

    pico_set_program_name(${name} "${name}")
    pico_set_program_version(${name} "0.1")

    # Mutually exclusive, only set one.
    pico_enable_stdio_uart(${name} 1)
    pico_enable_stdio_usb(${name} 0)

    target_link_libraries(${name} PRIVATE pico_stdlib)

    pico_add_extra_outputs(${name})

    if(PICOTOOL)
        add_custom_target(flash_${name}
            ${PICOTOOL} load -f $<TARGET_FILE:${name}>
            DEPENDS ${name}
            VERBATIM)
    endif()

    if(OPENOCD)
        if(OPENOCD_PATH)
            set(_ocd_search -s ${OPENOCD_PATH})
        else()
            set(_ocd_search "")
        endif()
        add_custom_target(openocd_flash_${name}
            ${OPENOCD} ${_ocd_search}
                -f interface/cmsis-dap.cfg
                -f target/rp2040.cfg
                -c "adapter speed 5000"
                -c "program $<TARGET_FILE:${name}> verify reset exit"
            DEPENDS ${name}
            VERBATIM)
    endif()
endfunction()

# 1. Blink an LED with sleep_ms (bare metal)
lab10_executable(blink_sleep)

# 2. Blink an LED from a FreeRTOS task
lab10_executable(blink_freertos)
target_link_libraries(blink_freertos PRIVATE
    FreeRTOS-Kernel-Heap4
)

# 3. Busy loop, 100% CPU (file has #pragma GCC optimize ("O0") at the top)
lab10_executable(busy_loop)

# 4. GPIO interrupt toggles the LED, main loop sits in __wfi()
lab10_executable(gpio_wfi)

# 5. Sleep demo (wake on timer alarm)
lab10_executable(sleep_alarm)
target_link_libraries(sleep_alarm PRIVATE
    hardware_sleep
)

# 6. Dormant demo (wake on GPIO edge)
lab10_executable(dormant_gpio)
target_link_libraries(dormant_gpio PRIVATE
    hardware_sleep
)

# The wireless (CYW43) library is left out on purpose: the lab uses an external
# LED so the wireless chip stays off and doesn't skew the power measurements.