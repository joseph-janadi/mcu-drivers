#!/bin/bash

if [[ "$#" -ne 1 ]]; then
    echo "Usage: ${0} <platform>"
    exit 1
fi

platform=$1

case "$platform" in
    msp)
        target="ti_msp432"
        interface="xds110"
        ;;
    *)
        echo "Error: unsupported platform: $platform"
        exit 1
        ;;
esac

openocd \
    -f interface/${interface}.cfg \
    -f target/${target}.cfg
