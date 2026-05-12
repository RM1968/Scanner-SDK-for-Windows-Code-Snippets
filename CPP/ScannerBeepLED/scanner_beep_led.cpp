/*******************************************************************************************
* @file scanner_beep_led.cpp
* @brief This file contains code snippet to trigger scanner beep/LED using CoreScanner
* @version 1.0.0.2
* @date 2026-04-30
* @copyright  ©2026 Zebra Technologies Corporation and/or its affiliates. All rights reserved.
********************************************************************************************/

#include "afxctl.h"
#include <iostream>
#include <string>
#include <conio.h>
#include "targetver.h"
#include "_core_scanner_i.c"
#include "_core_scanner.h"
#include "common_defs.h"

namespace {
    constexpr int kEventIdCount = 1;

    ICoreScanner* g_scanner_interface = nullptr;  // Main CoreScanner COM Interface
    LONG g_app_handle = 0;
    SHORT g_num_scanners = 0;
    SAFEARRAY* g_get_scanners_array = nullptr;
    SHORT* g_scanner_id_array = nullptr;
}

/**
* @brief Initialize COM - Create the CoreScanner COM object
* @return true if initialization successful, false otherwise
*/
bool InitializeCOM()
{
    // Initialize COM
    CoInitialize(nullptr);

    // Create the CoreScanner COM object
    std::cout << "Initializing CoreScanner COM object" << std::endl;
    HRESULT hr = CoCreateInstance(CLSID_CCoreScanner, nullptr, CLSCTX_ALL, IID_ICoreScanner,
        reinterpret_cast<void**>(&g_scanner_interface));
    if (FAILED(hr))
    {
        std::cout << "CoreScanner COM object creation - Failed" << std::endl;
        return false;
    }

    if (g_scanner_interface != nullptr)
    {
        std::cout << "CoreScanner COM object creation  - Success" << std::endl;
        return true;
    }

    std::cout << "CoreScanner COM interface creation failed" << std::endl;
    return false;
}

/**
* @brief Uninitialize COM
*/
void UninitializeCOM()
{
    CoUninitialize();
}

/**
* @brief Opens scanner connection
* @return true if open successful, false otherwise
*/
bool Open()
{
    constexpr SHORT kNumberOfScannerTypes = 1;
    SHORT scanner_types[kNumberOfScannerTypes] = { SCANNER_TYPES_ALL };
    LONG status = -1;

    SAFEARRAYBOUND bound[kNumberOfScannerTypes];
    bound[0].lLbound = 0;
    bound[0].cElements = kNumberOfScannerTypes;

    SAFEARRAY* scanner_types_array = SafeArrayCreate(VT_I2, 1, bound);
    for (long i = 0; i < kNumberOfScannerTypes; ++i)
    {
        SafeArrayPutElement(scanner_types_array, &i, &scanner_types[i]);
    }

    // Open scanner connection
    HRESULT hr = g_scanner_interface->Open(
        g_app_handle,          // Application handle
        scanner_types_array,   // Array of scanner types    
        kNumberOfScannerTypes, // Length of scanner types array 
        &status);              // Command execution success/failure return status   

    bool success = (hr == S_OK) && (status == STATUS_SUCCESS);
    if (success)
    {
        std::cout << "CoreScanner Open() - Success" << std::endl;
    }
    else
    {
        std::cout << "CoreScanner Open() - Failed. Error Code : " << status << std::endl;
    }

    SafeArrayDestroy(scanner_types_array);
    return success;
}

/**
* @brief Get connected scanners
* @return true if GetScanners successful, false otherwise
*/
bool GetScanners()
{
    SAFEARRAYBOUND bound_get_scanner_array[1];
    LONG status = -1;
    BSTR out_xml = nullptr;

    bound_get_scanner_array[0].lLbound = 0;
    bound_get_scanner_array[0].cElements = MAX_NUM_DEVICES;
    g_get_scanners_array = SafeArrayCreate(VT_I2, 1, bound_get_scanner_array);

    // Get connected scanners
    HRESULT hr = g_scanner_interface->GetScanners(
        &g_num_scanners,       // Returns number of scanners discovered 
        g_get_scanners_array,  // Returns array of connected scanner ids 
        &out_xml,              // Output xml containing discovered scanners information 
        &status);              // Command execution success/failure return status   

    if ((hr != S_OK) || (status != STATUS_SUCCESS))
    {
        std::cout << "CoreScanner GetScanner() - Failed. Error Code : " << status << std::endl;
        return false;
    }

    std::cout << "CoreScanner GetScanners()- Success" << std::endl;
    std::cout << " Total Scanners : " << g_num_scanners << std::endl;

    std::string scanner_id_list;
    SafeArrayAccessData(g_get_scanners_array, reinterpret_cast<void**>(&g_scanner_id_array));

    for (SHORT n = 0; n < g_num_scanners; ++n)
    {
        if (n > 0)
        {
            scanner_id_list += ",";
        }
        scanner_id_list += " " + std::to_string(g_scanner_id_array[n]);
    }

    std::cout << " Scanner IDs :" << scanner_id_list << std::endl;

    std::wstring out_str(out_xml, SysStringLen(out_xml));
    std::string get_scanners_output_xml(out_str.begin(), out_str.end());
    std::cout << " Out xml : " << std::endl;
    std::cout << get_scanners_output_xml << std::endl;

    return true;
}

/**
* @brief Close scanner connection
* @return true if close successful, false otherwise
*/
bool Close()
{
    LONG status = -1;

    // Close scanner connection 
    HRESULT hr = g_scanner_interface->Close(g_app_handle, &status);

    if ((hr == S_OK) && (status == STATUS_SUCCESS))
    {
        std::cout << "CoreScanner Close() - Success" << std::endl;
        return true;
    }

    std::cout << "CoreScanner Close() - Failed. Error Code : " << status << std::endl;
    return false;
}

/**
* @brief Trigger scanner SetAction (beep/led) using CoreScanner
* @param scanner_id Scanner id of specific scanner to send command
* @param action_code SetAction (beeper/led pattern) code
* @return true if SetAction successful, false otherwise
*/
bool SetAction(int scanner_id, int action_code)
{
    LONG status = -1;
    BSTR out_xml = nullptr;

    std::string in_xml = "<inArgs>"
        "<scannerID>" + std::to_string(scanner_id) + "</scannerID>"
        "<cmdArgs>"
        "<arg-int>" + std::to_string(action_code) + "</arg-int>"
        "</cmdArgs>"
        "</inArgs>";

    CComBSTR input = in_xml.c_str();

    // Send scanner action
    HRESULT hr = g_scanner_interface->ExecCommand(
        SET_ACTION,  // Opcode: for SET_ACTION (beep/Led)
        &input,      // Input xml
        &out_xml,    // Output xml 
        &status);    // Command execution success/failure return status   

    if ((hr == S_OK) && (status == STATUS_SUCCESS))
    {
        std::cout << "CoreScanner Scanner SetAction(" << action_code
            << ") scanner ID:[" << scanner_id << "] - Success" << std::endl;
        return true;
    }

    std::cout << "CoreScanner Scanner SetAction(" << action_code
        << ")  scanner ID:[" << scanner_id << "] - Failed. Error Code : " << status << std::endl;
    return false;
}

/**
* @brief Wait display message and wait for user input
* @param message Message to display before waiting
*/
void WaitForInput(const std::string& message)
{
    std::cout << message << std::endl;
    MSG msg = {};
    while (true)
    {
        PeekMessage(&msg, nullptr, 0, 0, 0);
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        if (_kbhit())
        {
            break;
        }
    }
    std::getchar();
}

/**
* @brief Main Program Entry Point
*/
int main()
{
    if (!InitializeCOM())
    {
        return EXIT_FAILURE;
    }

    if (Open())
    {
        if (GetScanners())
        {
            if (g_num_scanners > 0)
            {
                // Select first scanner found
                int scanner_id = g_scanner_id_array[0];

                // Beep scanner (one short high) using setAction
                std::cout << "Beep scanner (one short high) using setAction" << std::endl;
                SetAction(scanner_id, ONESHORTHIGH);
                std::cout << " " << std::endl;

                // Trigger scanner LED3 (Red) on using setAction
                std::cout << "Trigger scanner LED3 (Red) on using setAction" << std::endl;
                SetAction(scanner_id, LED3ON);

                WaitForInput("LED3 (red) switched on, press any key to continue");

                // Trigger scanner LED3 (Red) off using setAction
                std::cout << "Trigger scanner LED3 (Red) off using setAction" << std::endl;
                SetAction(scanner_id, LED3OFF);
                std::cout << "LED3 (red) switched off" << std::endl;
            }
            else
            {
                std::cout << "No scanners found." << std::endl;
            }
        }

        if (g_get_scanners_array != nullptr)
        {
            SafeArrayUnaccessData(g_get_scanners_array);
            SafeArrayDestroy(g_get_scanners_array);
        }
    }

    Close();
    UninitializeCOM();
    WaitForInput("Press any key to exit.");

    return EXIT_SUCCESS;
}