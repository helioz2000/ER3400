# ER3400 Reader
### Reader, debugger and programmer for ER3400 EAROM

This PCB has been developed for debugging installed ER3400 chips. The PCB is designed to be separated into two boards. The small board is inserted in place of the ER3400 and the ER3400 is inserted into the socket on the small board, hence putting the board between the ER3400 and it's original installation location.

A ribbon cable connects the small PCB to the large PCB which contains the STM64 Nucleo F446RE development board. All ER3400 control, address and data signals are presented on the inputs of the Nucleo. 

The Nucleo processor can record both read and write access to the ER3400. In addition to the data it can also record the address and thereby establish which locations in the ER3400 are being accessed and what values are returned from (or written to) those locations.

This design also contains a voltage sensing input [optional] for the -30V DC signal which is requried for writing/erasing ER3400 memory locations. The input is scaled to the range of the Nucleo analog input (0-3.3V).  
The measured analog signal is scaled as follows:  
`3.3V = 0V`  
`0.27V = -30V`  
`0V = -33V`  
A BAT54S dual Schottky diode is installed to limit the input voltages and thereby protect the analog input.

J3 provides test points for all voltages when the device is used for debugging & fault finding on an installed ER3400.

J5 must be installed to bridge -30V through to the J3 test points.

### ER3400 Programming

When programming an ER3400 it can not be installed in its original location. The ER3400 is installed in the socket on the small PCB and J3 must be used to supply +5V, -12V and -30V.

The -30V switch option must be installed to allow switching of the -30V programming voltage from the Nucleo.

**J5 must be removed**


### Nucleo Configuration
The NUcleo board can be powered from the +5V supply on the PCB. This is definitely requried for ER3400 programming.
J4 must be fitted to provide power supply to the Nucleo board.
The Nucleo board ST-Link CN2 must be removed to isolate USB power supply from the Nucleo.

When used in debugging mode it is better to power the Nucleo via USB and not rely on the 5V supply from the ER3400 circuit. In the is case **J4 must be removed** and the CN2 jumpers on the ST-Link board must be installed.

### Nucleo Development tools

For those not familiar with the STM, the development environment is [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html) which is a free download for all development platform. I would highly recommend [STM32CubeMX](https://www.st.com/en/development-tools/stm32cubemx.html) to start your project and configure your hardware.  
The complete source code is located in the STM32 directory of this project.

## Project information

[Circuit Diagram](Doc/Circuit1.pdf)  
[ER3400 Datasheet](Doc/er3400_gi.pdf)  
[Nucleo 64 Databrief](https://www.st.com/resource/en/data_brief/nucleo-c031c6.pdf)  
[Nucleo 64 User Manual](Doc/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf)  
[STM32F446xx MCU Reference Manual](https://www.st.com/resource/en/reference_manual/rm0390-stm32f446xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)

![PCB_image2](Doc/PCB_Image2.png)
![PCB_image1](Doc/PCB_image1.png)
![Nucleo F446RE](Doc/NucleoF446RE.jpg)

