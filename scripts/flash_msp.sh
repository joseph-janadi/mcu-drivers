#!/bin/bash

openocd \
    -f interface/xds110.cfg \
    -f target/ti_msp432.cfg \
    -c "program $1 verify reset exit"
