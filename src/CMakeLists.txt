# This is the main binary. List your C files here.
add_executable(dormant
    dormant.c
    )

pico_set_program_name(dormant "test")
pico_set_program_version(dormant "0.1")

# Modify the below lines to enable/disable output over UART/USB.
# These are mutually exclusive, only set one.
pico_enable_stdio_uart(dormant 1)
pico_enable_stdio_usb(dormant 0)

# Add the libraries to the build
target_link_libraries(dormant PRIVATE
  pico_stdlib
  hardware_sleep
)

# The CYW43 is the Wifi/Bluetooth module. If the board is set to pico_w, this
# variable will be set and the wireless libraries added.
if(PICO_CYW43_SUPPORTED)
    # For led support on pico_w
    target_link_libraries(dormant PRIVATE
        pico_cyw43_arch_none
    )
endif()

# Another pico macro which generates the uf2 file in addition to the elf
pico_add_extra_outputs(dormant)

find_program(OPENOCD openocd)
find_program(PICOTOOL picotool)

add_custom_target(flash ${PICOTOOL} load -f $<TARGET_FILE:dormant> DEPENDS dormant)
add_custom_target(openocd_flash ${OPENOCD} -s ${OPENOCD_PATH} -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c 'adapter speed 5000' -c program "$<TARGET_FILE:dormant>" verify reset exit' DEPENDS dormant)