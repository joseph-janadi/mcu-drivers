#!/bin/bash

if [ "$#" -ne 1 ]; then
    echo "Usage: $0 <driver-name>"
    exit 1
fi

vim \
    include/mcu_drivers/$1/$1.h \
    src/$1/$1.c \
    include/mcu_drivers/$1/$1_hal.h \
    platform/msp432e401y/$1_hal.c \
    include/mcu_drivers/$1/$1_types.h
