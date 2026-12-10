# STM32F446RE bare-metal drivers

This STM32CubeIDE project implements register-level GPIO and I²C drivers in C for the STM32F446RE. The GPIO examples use the onboard LED and user button on a NUCLEO-F446RE or external components.

## Project layout

| Path | Contents |
| --- | --- |
| `drivers/Inc/` | STM32F446xx register definitions, peripheral addresses, and public driver headers |
| `drivers/Src/` | GPIO and I²C implementations and the default application entry point |
| `Src/` | Standalone GPIO examples and C runtime support files |
| `Startup/` | Reset handler and interrupt vector table |
| `STM32F446RETX_FLASH.ld`, `STM32F446RETX_RAM.ld` | Flash and RAM linker scripts. The Debug configuration uses the Flash script. |

## Build and flash

1. In STM32CubeIDE, choose **File → Import → General → Existing Projects into Workspace** and select this directory.
2. Select **Debug** under **Project → Build Configurations → Set Active**. This configuration includes the driver sources and headers.
3. To run a GPIO example, right-click its source file and use **Resource Configurations → Exclude from Build** to clear the exclusion for **Debug**. Exclude `drivers/Src/main.c` and keep the other examples excluded so the build has exactly one `main()`. The default entry point runs an empty loop.
4. Choose **Project → Build Project**. If an existing generated build reports an undefined reference to `main`, check the source exclusions and clean the project in STM32CubeIDE before rebuilding.
5. Connect the NUCLEO-F446RE through its ST-LINK USB port. Launch the project's debug configuration and resume execution if the debugger stops at `main()`.

## GPIO examples

| Example | Pins | Behavior |
| --- | --- | --- |
| [Onboard LED toggling](Src/001_OnBoardLED_toggling.c) | PA5 | Toggles the onboard LED output, configured as open-drain. |
| [Onboard button polling](Src/002_Handling_OnBoard_Botton_LED.c) | PC13 button, PA5 LED | Polls the user button and toggles the LED while the input is low. |
| [External button polling](Src/003_external_btn_LED.c) | PB12 button, PC8 LED | Polls an active-low button and toggles the LED while the input is low. |
| [External button interrupt](Src/004_GPIO_Interrupt_externalBtns.c) | PC2 button, PC3 LED | Uses EXTI2 to toggle the LED on both button edges. |

For the external examples, wire the button between its input pin and GND. The input uses the internal pull-up. Wire the LED from its output pin to GND through a series resistor.

## Driver status

- **GPIO** supports pin configuration, pin and port reads and writes, output toggling, and EXTI interrupt setup and handling.
- **I²C** currently implements peripheral clock control, initialization, and a polling master transmit routine named `MasterSendData`. The transmit routine waits for status flags without a timeout. Receive support and an I²C application example are still pending, and several functions declared in the I²C header still need implementations.
