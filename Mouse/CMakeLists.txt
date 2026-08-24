cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(Dropwing)

target_sources(app PRIVATE src/main.c src/paw3395.c src/paw3395_registers.c src/mouse.c src/esb_ptx.c src/buttons.c)