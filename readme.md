[![MCHP](images/microchip.png)](https://www.microchip.com)

# **Getting Started With the SAMD21 PDID Library**

## Project Overview  
The Program and Debug Interface Disable (PDID) is a security feature used in microcontrollers to prevent unauthorized access to the device's memory. Once activated, PDID restricts access to the reprogrammable Flash memory, making it only writable by coding, executing on the device itself. Attempts to read or reprogram the device through external interfaces, such as the debug port, will fail. This feature is designed to protect the microcontroller from external threats and unauthorized access to its memory and proprietary application firmware. This feature is leveraged to enhance security, particularly for boot processes.

## Related Documentation  
- [SAMD21 Product Page](https://www.microchip.com/en-us/product/atsamd21g17)  
- [SAM D21 DA1 Family Data Sheet](https://ww1.microchip.com/downloads/en/DeviceDoc/SAM-D21DA1-Family-Data-Sheet-DS40001882G.pdf)
- [SAMD21 Curiosity Nano Evaluation Kit User Guide](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU32/ProductDocuments/UserGuides/SAMD21-Curiosity-Nano-Evaluation-Kit-User-Guide-DS70005409D.pdf)

## Software Used
- [MPLAB® X IDE v6.25](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide) or newer
- [MPLAB® XC32 v5.00](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers/xc32) or newer compiler
- [MPLAB® Code Configurator (MCC) v5.6.2](https://www.microchip.com/en-us/tools-resources/configure/mplab-code-configurator) plug-in or newer
- [SAMD21 DFP v3.7.262](https://packs.download.microchip.com/#collapse-Microchip-SAMD21-DFP-pdsc)

## Hardware Used
- [SAM D21 Curiosity Nano Evaluation Kit (DM320119)](https://www.microchip.com/en-us/development-tool/DM320119)  
    <div><img src="images/board.png" width="600", alt="DM320119"/></div>  

## Devices Supported by the PDID Library
This feature is available only on select SAMD21 family devices and silicon revisions. Contact a local Microchip sales office for additional information on silicon availability.

## Folder Structure and Contents
The following items are provided in the ATSAMD21 PDID library release:  
- pdid-example  
  - `atsamd21_cnano_sys_cmd_pdid.X`
  - src
- pdid-lib  
  - `samd21_pdid_lib.X.a`  
  - `pdid_api.h`  
- images  
- `readme.md`  

## How to Use the PDID Library in a User Application  
The PDID script is available as a library (`.a`) to the user along with a header (`.h`) file. These are the steps to use this library in a user application:  
1. From the user application Project settings, navigate to _Config:[user config name]>Libraries_.  
    <div><img src="images/Step%201-1a.png" alt="Project Settings Button"/></div>  
    <div><img src="images/Step%201-1b.png" alt="Project Settings 'Libraries' Option"/></div>  

2. Select Add Library/Object File…  
    <div><img src="images/Step%201-2.png" width=600 alt="'Add Library/Object File...' Button"/></div>  

3. Locate the library (`.a`) file and select it. This example uses the [ATSAMD21G17D](https://www.microchip.com/en-us/development-tool/DM320119) and the library files have been moved to the src folder, so we will be selecting the file named `samd21_pdid_lib.X.a`. 
    <div><img src="images/Step%201-3.png" width=600 alt="'samd21_pdid_lib.X.a' File Explorer"/></div>  

4. Select **Apply** and **OK** to close out the project settings window.  

5. In the Projects window, right click Header Files folder and select the Add Existing Item… menu option.  
    <div><img src="images/Step%201-5.png" alt="'Add Existing Item...' Button Option"/></div>  

6. Locate the `pdid_api.h` file provided with the library and select it. In this example, the header file has been moved into the src folder. 
    <div><img src="images/Step%201-6.png" width=600 alt="'pdid_api.h' File Explorer"/></div>  

7. In the user application, include the header file using `#include "pdid_api.h`.  
    <div><img src="images/Step%201-7.png" width=600 alt="Include library header"/></div>  

8. Now add the `PDID_Enable();` function call to the user application to enable PDID.
    <div><img src="images/Step%201-8.png" width=600 alt="Enable PDID"/></div>  

>*NOTE*  
If the user application uses the Watchdog Timer (WDT), ensure the period is greater than 16 ms to give it enough time to complete the PDID enabling process.

## How to Run the Provided PDID Example Application
Example projects are provided to show how the PDID can be enabled from a command line using a simple [Harmony](https://www.microchip.com/en-us/tools-resources/configure/mplab-harmony) system command project. Typing `help` will display the different commands available, including the `pdid` command which is used to enable the PDID.

Steps for running the PDID example application for the [ATSAMD21G17D](https://www.microchip.com/en-us/development-tool/DM320119):
1. Open a serial terminal connected to the device serial communication port with the following settings:  
    - Speed: 115200  
    - Data: 8 bits  
    - Parity: none  
    - Stop bits: 1 bit  

2. Download the PDID example application `atsamd21_cnano_sys_cmd_pdid`.  

3. Open the example application project in MPLAB® X.  

4. Program the device with the example application.  

5. Press 'Enter' when prompted to begin a command line session.  
    <div><img src="images/Step%202-5.png" width=400  alt="Prompt: Sys_Cmd for PDID Test! Press 'Enter' to start command interaction..."/></div>  

6. Enter `help` to see all the available commands or `help pdid` to see all the PDID test commands.  
    <div><img src="images/Step%202-6.png" width=600 alt="Command list: pdid, status, reset, q, help"/></div>  

7. Enter `status` to check the PDID status of the device. In this case, the status is `0x0` because PDID has not been enabled yet. This command has three possible outputs:  
    - `0x0`: PDID is NOT enabled  
    -	`0xa5`: PDID is enabled  
    -	`0xbaad0003`: PDID is not supported on this device  
    <div><img src="images/Step%202-7.png" width=250 alt="PDID Status: 0x0"/></div>  

8. Enter `pdid` to execute the PDID process. 

9. On successful PDID execution, the output will show `PDID enabling succeeds, return: 0xa5`. The `status` command will also return `0xa5`, indicating that PDID is enabled.  
    <div><img src="images/Step%202-9a.png" width=400 alt="PDID enabling succeeds, return: 0xa5"/></div>  
    <div><img src="images/Step%202-9b.png" width=250 alt="PDID Status: 0xa5"/></div>  

10. Software reset or power cycle the device.    

11. The device can no longer be reprogrammed or debugged.  
    <div><img src="images/Step%202-11a.png" width=600 alt="TransferFault"/></div>  
    <div><img src="images/Step%202-11b.png" width=600 alt="Failed to program the target device. Debugger coult not be started. Terminating debug session."/></div>  
