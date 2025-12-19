/*******************************************************************************
  PDID Lib Header

  File Name:
    pdid_api.h

  Summary:
    PDID header PDID feature

  Description:
    None

  Remarks:
    None

*******************************************************************************/

// DOM-IGNORE-BEGIN
/*******************************************************************************
* © 2025 Microchip Technology Inc. and its subsidiaries. All rights reserved.
* 
* Subject to your compliance with these terms, you may use this Microchip software 
* and any derivatives exclusively with Microchip products. You are responsible for 
* complying with third party license terms applicable to your use of third party 
* software (including open source software) that may accompany this Microchip software. 
* 
* SOFTWARE IS “AS IS.” NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO 
* THIS SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, 
* OR FITNESS FOR A PARTICULAR PURPOSE.
* 
* IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, INCIDENTAL 
* OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND WHATSOEVER RELATED TO THE 
* SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR 
* THE DAMAGES ARE FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP’S TOTAL 
* LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT EXCEED AMOUNT OF FEES, IF 
* ANY, YOU PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
*******************************************************************************/
// DOM-IGNORE-END

#ifndef PDID_API_H
#define PDID_API_H

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility

extern "C" {

#endif
// DOM-IGNORE-END

    
// *****************************************************************************
// *****************************************************************************
// Section: Interface Routines
// *****************************************************************************
// *****************************************************************************
/* The following functions make up the methods (set of possible operations) of
this interface.
*/

// *****************************************************************************
/* Function:
    uint32_t PDID_Enable (void);

  Summary:
    Enable the PDID feature of this device;

  Description:
    This function will enable this device's PDID, which means "Programming and 
    Debugging Interface Disable". After this function executed successfully, 
    followed by a RESET, this device can NOT be programmed or debugged any more,
    by using any external programming or debugging tool. 
 
  Precondition:
    This function should be called after chip runs up with clock settings etc...

  Parameters:
    None.

  Returns:
    0xA5 - Success or Already enabled.
    Others - Failed
 
  Example:
    <code>
        if (0xA5 == PDID_Enable()) {
            // Success and then RESET the device
            SYS_RESET_SoftwareReset();
        }
    </code>

  Remarks:
    After PDID_Enable() executed successfully, a reset is needed, which can be
    software reset, power on reset, user reset, etc... 
*/
    uint32_t PDID_Enable(void);

// *****************************************************************************
/* Function:
    uint32_t PDID_Status (void);

  Summary:
    Return the PDID status of this device  

  Description:
    This function will check and return its status of the PDID feature.
 
  Precondition:
    This function should be called after chip runs up with clock settings etc...

  Parameters:
    None.

  Returns:
    0xBAAD0003 - PDID feature NOT available
    0xA5 - PDID enabled
    0x0 - PDID not enabled

  Example:
    <code>
    uint32_t val;
    val = PDID_Status();
    </code>

  Remarks:
    None
*/
    uint32_t PDID_Status(void);
    
//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif // PDID_API_H
/*******************************************************************************
 End of File
*/