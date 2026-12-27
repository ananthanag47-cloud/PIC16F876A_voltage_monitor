# PIC16F876A_voltage_monitor
Reads a simulated battery voltage with a PIC16F876A ADC and reports it over UART
# PIC16F876A Battery Voltage Monitor

Reads a simulated single-cell Li-ion battery voltage with the 10-bit ADC and sends
the voltage and a Low / Normal / High level over UART at 9600 baud.

## Tools
PIC16F876A, MPLAB X, XC8, Proteus (4 MHz clock)

## Voltage levels
| Level  | Voltage        |
|--------|----------------|
| Low    | below 3.0 V    |
| Normal | 3.0 V to 4.2 V |
| High   | above 4.2 V    |

## How it works
- ADC channel AN0 reads a potentiometer (simulating the battery).
- The ADC value is converted to millivolts and printed over UART.
- The level is chosen by comparing the ADC value with set limits.
