#!/bin/bash

if [[ "$#" -ne 2 ]]; then
    echo "Usage: ${0} <platform> <image>"
    exit 1
fi

platform=$1
image=$2

if [[ ! -f "$image" ]]; then
    echo "Error: image file not found: $image"
    exit 1
fi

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
    -f target/${target}.cfg \
    -c "program \"$image\" verify reset exit"
