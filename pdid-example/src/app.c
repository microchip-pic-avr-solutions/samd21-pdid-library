/*******************************************************************************
* Copyright (C) 2025 Microchip Technology Inc. and its subsidiaries.
*
* Subject to your compliance with these terms, you may use Microchip software
* and any derivatives exclusively with Microchip products. It is your
* responsibility to comply with third party license terms applicable to your
* use of third party software (including open source software) that may
* accompany Microchip software.
*
* THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
* EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
* WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
* PARTICULAR PURPOSE.
*
* IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
* INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
* WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
* BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
* FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
* ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
* THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
*******************************************************************************/

/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    app.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include "app.h"
#include "configuration.h"
#include "system/reset/sys_reset.h"
#include "system/time/sys_time.h"
#include "peripheral/wdt/plib_wdt.h"
#include "user.h"
#include "pdid_lib/pdid_api.h"

// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    This structure should be initialized by the APP_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

APP_DATA appData;

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Functions
// *****************************************************************************
// *****************************************************************************

/* TODO:  Add any necessary callback functions.
*/

// *****************************************************************************
// *****************************************************************************
// Section: Application Local Functions
// *****************************************************************************
// *****************************************************************************
static void _Command_PdidStatus (SYS_CMD_DEVICE_NODE* pCmdIO, int argc, char** argv)
{
    const void* cmdIoParam = pCmdIO->cmdIoParam;
    uint32_t ret_val = 0;   
     
    SYS_CONSOLE_MESSAGE("Execute cmd 'status'\r\n");

    if (argc > 1)
    {
        (*pCmdIO->pCmdApi->msg)(cmdIoParam,  "Usage: status\r\n");
        (*pCmdIO->pCmdApi->msg)(cmdIoParam,  "Ex: status\r\n"); 
    }      
    
    ret_val = PDID_Status();
        
    (*pCmdIO->pCmdApi->print)(cmdIoParam, "PDID Status: 0x%x\r\n", ret_val);
}
    
static void _Command_PdidEnable (SYS_CMD_DEVICE_NODE* pCmdIO, int argc, char** argv)
{
    const void* cmdIoParam = pCmdIO->cmdIoParam;
    uint32_t ret_val = 0;   
    uint32_t timeStamp1;
    uint32_t timeStamp2;
    uint32_t timeDiffMs;
     
    SYS_CONSOLE_MESSAGE("Execute cmd 'pdid'\r\n");

    if (argc > 1)
    {
        (*pCmdIO->pCmdApi->msg)(cmdIoParam,  "Usage: pdid\r\n");
        (*pCmdIO->pCmdApi->msg)(cmdIoParam,  "Ex: pdid\r\n"); 
    }      

    timeStamp1 = SYS_TIME_CounterGet();
    ret_val = PDID_Enable();
    timeStamp2 = SYS_TIME_CounterGet(); 
    
    timeDiffMs = SYS_TIME_CountToMS(timeStamp2 - timeStamp1);  
    
    (*pCmdIO->pCmdApi->print) (cmdIoParam, "Takes %d ms\r\n", timeDiffMs);
    
    if (ret_val != 0xa5) {
        (*pCmdIO->pCmdApi->print)(cmdIoParam, "PDID enabling fails, return: 0x%x\r\n", ret_val);
        return;
    }
    
    (*pCmdIO->pCmdApi->print)(cmdIoParam, "PDID enabling succeeds, return: 0x%x\r\n", ret_val);
}

static const SYS_CMD_DESCRIPTOR    pdidCmdTbl[]=
{      
    {"status",     _Command_PdidStatus,  ": Get the PDID status of this device"},
    {"pdid",     _Command_PdidEnable,  ": Disable the device prog/debug interface permanently"},
};
// *****************************************************************************
// *****************************************************************************
// Section: Application Initiaization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

/***************************l****************************************************
  Function:
    void APP_Initialize ( void )

  Remarks:
    See prototype in app.h.
 */

void APP_Initialize ( void )
{
    /* Place the App state machine in its initial state. */
    appData.state = APP_STATE_WAIT_UART_CONSOLE_CONFIGURED;
}

static void APP_DebugAPIDemonstrate(void)
{
    SYS_CONSOLE_MESSAGE("\n\r---Sys Cmd for PDID Test!---\r\n");
    SYS_CONSOLE_MESSAGE("Type 'Enter' to start command interaction...\r\n");
}
/******************************************************************************
  Function:
    void APP_Tasks ( void )

  Remarks:
    See prototype in app.h.
 */
void APP_Tasks ( void )
{
    switch ( appData.state )
    {
        case APP_STATE_WAIT_UART_CONSOLE_CONFIGURED:
            if (SYS_CONSOLE_Status(SYS_CONSOLE_INDEX_0) == SYS_STATUS_READY)
            {
                appData.state = APP_STATE_GET_CONSOLE_HANDLE;
            }
            break;

        case APP_STATE_GET_CONSOLE_HANDLE:
            /* Get handles to both the USB console instances */
            appData.consoleHandle = SYS_CONSOLE_HandleGet(SYS_CONSOLE_INDEX_0);

            if (appData.consoleHandle != SYS_CONSOLE_HANDLE_INVALID)
            {
                appData.state = APP_STATE_DEMONSTRATE_DEBUG_APIS;
            }
            else
            {
                appData.state = APP_STATE_ERROR;
            }
            break;

        case APP_STATE_DEMONSTRATE_DEBUG_APIS:
            APP_DebugAPIDemonstrate();
            appData.state = APP_STATE_ADD_PDID_CMDS;
            break;
            
        case APP_STATE_ADD_PDID_CMDS:
            if (!SYS_CMD_ADDGRP(pdidCmdTbl, sizeof(pdidCmdTbl)/sizeof(*pdidCmdTbl), "pdid", ": PDID test commands"))
            {
                SYS_CONSOLE_MESSAGE("Failed to create PDID Commands\r\n");
                return;
            }
            appData.state = APP_STATE_IDLE;
            break;
            
        case APP_STATE_ERROR:
        default:
            break;

    }
    
    WDT_Clear(); 
}


/*******************************************************************************
 End of File
 */
