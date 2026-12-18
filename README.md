# mcu-drivers

Peripheral drivers for ARM Cortex-M microcontrollers, with a thin HAL per chip.

## Supported MCUs

| MCU         | GPIO | Timer |
|-------------|------|-------|
| MSP432E401Y | WIP  | WIP   |

## Example Applications

- blink_counter
    - Blinks an on-board LED using a busy-wait loop that counts down from a
      fixed value.
    - Drivers required: GPIO
- button_poll
    - Continually polls the state of an on-board button and writes the
      matching value to an on-board LED.
    - Drivers required: GPIO
- blink_interrupt
    - Toggles an on-board LED every second. A periodic timer interrupt sets a
      flag in its callback; the main loop toggles the LED when the flag is set.
    - Drivers required: GPIO, Timer
- button_interrupt
    - Toggles an on-board LED when an on-board button is pressed. The button's
      GPIO interrupt sets a flag on the falling edge. The main loop toggles the
      LED if the time since the last accepted press exceeds the debounce period,
      which is measured by reading the count value of a periodic timer.
    - Drivers required: GPIO, Timer
- pwm
    - Outputs a 1-kHz PWM signal with a 50% duty cycle on PA4. The pin uses its
      PWM alternate function and the timer generates the waveform.
    - Drivers required: GPIO, Timer
    - The image below shows the PWM waveform. The average period is about 990 µs
      (vs. the programmed 1000 µs), an error of 1%. This value falls within the
      ±6% tolerance of the PIOSC clock source.

      ![PWM output at 1 kHz, 50% duty](docs/images/pwm_1khz_50pct.png)
