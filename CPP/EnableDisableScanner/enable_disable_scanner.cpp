/*******************************************************************************************
* @file enable_disable_scanner.cpp
* @brief This file contains code snippet to enable/disable barcode scanner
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
    constexpr SHORT kNumberOfScannerTypes = 1;

    ICoreScanner* g_scanner_interface = nullptr; // Main CoreScanner COM Interface
    LONG g_app_handle = 0;
    SHORT g_num_scanners = 0;
    SAFEARRAY* g_scanners_array = nullptr;
    SHORT* g_scanner_id_array = nullptr;
}

/**
 * @brief Initialize COM and create the CoreScanner COM object.
 * @return true if initialization succeeded, false otherwise.
 */
bool InitializeCOM()
{
    CoInitialize(nullptr);

    std::cout << "Initializing CoreScanner COM object" << std::endl;
    HRESULT hr = CoCreateInstance(
        CLSID_CCoreScanner,
        nullptr,
        CLSCTX_ALL,
        IID_ICoreScanner,
        reinterpret_cast<void**>(&g_scanner_interface));

    if (FAILED(hr) || g_scanner_interface == nullptr)
    {
        std::cout << "CoreScanner COM object creation - Failed" << std::endl;
        return false;
    }

    std::cout << "CoreScanner COM object creation - Success" << std::endl;
    return true;
}

/**
 * @brief Uninitialize COM.
 */
void UninitializeCOM()
{
    if (g_scanner_interface != nullptr)
    {
        g_scanner_interface->Release();
        g_scanner_interface = nullptr;
    }
    CoUninitialize();
}

/**
 * @brief Opens scanner connection.
 * @return true if open succeeded, false otherwise.
 */
bool Open()
{
    SHORT scanner_types[kNumberOfScannerTypes] = { SCANNER_TYPES_ALL }; //  All scanner types
    LONG status = -1;

    SAFEARRAYBOUND bound[1] = {};
    bound[0].lLbound = 0;
    bound[0].cElements = kNumberOfScannerTypes;

    SAFEARRAY* scanner_types_array = SafeArrayCreate(VT_I2, 1, bound);
    if (scanner_types_array == nullptr)
    {
        std::cout << "Failed to create scanner types array" << std::endl;
        return false;
    }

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

    SafeArrayDestroy(scanner_types_array);

    if (hr == S_OK && status == STATUS_SUCCESS)
    {
        std::cout << "CoreScanner Open() - Success" << std::endl;
        return true;
    }

    std::cout << "CoreScanner Open() - Failed. Error Code: " << status << std::endl;
    return false;
}

/**
 * @brief Get connected scanners.
 * @return true if GetScanners succeeded, false otherwise.
 */
bool GetScanners()
{
    SAFEARRAYBOUND bound[1] = {};
    bound[0].lLbound = 0;
    bound[0].cElements = MAX_NUM_DEVICES;

    g_scanners_array = SafeArrayCreate(VT_I2, 1, bound);
    if (g_scanners_array == nullptr)
    {
        std::cout << "Failed to create scanners array" << std::endl;
        return false;
    }

    LONG status = -1;
    BSTR out_xml = nullptr;
    
    // Get connected scanners
    HRESULT hr = g_scanner_interface->GetScanners(
        &g_num_scanners,       // Returns number of scanners discovered
        g_scanners_array,      // Returns array of connected scanner ids
        &out_xml,              // Output xml containing discovered scanners information 
        &status);              // Command execution success/failure return status

    if (hr != S_OK || status != STATUS_SUCCESS)
    {
        std::cout << "CoreScanner GetScanners() - Failed. Error Code: " << status << std::endl;
        return false;
    }

    std::cout << "CoreScanner GetScanners() - Success" << std::endl;
    std::cout << " Total Scanners: " << g_num_scanners << std::endl;

    hr = SafeArrayAccessData(g_scanners_array, reinterpret_cast<void**>(&g_scanner_id_array));
    if (FAILED(hr))
    {
        std::cout << "Failed to access scanner array data" << std::endl;
        return false;
    }

    std::string scanner_id_list;
    for (SHORT n = 0; n < g_num_scanners; ++n)
    {
        if (n > 0)
        {
            scanner_id_list += ", ";
        }
        scanner_id_list += std::to_string(g_scanner_id_array[n]);
    }
    std::cout << " Scanner IDs: " << scanner_id_list << std::endl;

    if (out_xml != nullptr)
    {
        std::wstring out_str(out_xml, SysStringLen(out_xml));
        std::string get_scanners_output_xml(out_str.begin(), out_str.end());
        std::cout << " Out xml:" << std::endl << get_scanners_output_xml << std::endl;
        SysFreeString(out_xml);
    }

    return true;
}

/**
 * @brief Close scanner connection.
 * @return true if close succeeded, false otherwise.
 */
bool Close()
{
    LONG status = -1;

    // Close scanner connection
    HRESULT hr = g_scanner_interface->Close(g_app_handle,  // Application handle 
                 &status);                                 // Command execution success/failure return status

    if (hr == S_OK && status == STATUS_SUCCESS)
    {
        std::cout << "CoreScanner Close() - Success" << std::endl;
        return true;
    }

    std::cout << "CoreScanner Close() - Failed. Error Code: " << status << std::endl;
    return false;
}

/**
 * @brief Enable all scanners.
 * @return true if all scanners enabled successfully, false otherwise.
 */
bool Enable()
{
    if (g_num_scanners <= 0)
    {
        std::cout << "No scanners found." << std::endl;
        return false;
    }

    std::cout << "Enabling all scanners" << std::endl;

    for (SHORT n = 0; n < g_num_scanners; ++n)
    {
        std::string in_xml = "<inArgs><scannerID>" +
            std::to_string(g_scanner_id_array[n]) +
            "</scannerID></inArgs>";

        CComBSTR input(in_xml.c_str());
        BSTR out_xml = nullptr;
        LONG status = -1;

        // Enable Scanner
        HRESULT hr = g_scanner_interface->ExecCommand(
            DEVICE_SCAN_ENABLE,                        // Opcode: ScannerEnable
            &input,                                    // Input xml
            &out_xml,                                  // Output xml
            &status); // Command execution success/failure return status

        if (hr != S_OK || status != STATUS_SUCCESS)
        {
            std::cout << "CoreScanner ScannerEnable() scanner ID:["
                << g_scanner_id_array[n] << "] - Failed. Error Code: " << status << std::endl;
            return false;
        }

        std::cout << "CoreScanner ScannerEnable() scanner ID:["
            << g_scanner_id_array[n] << "] - Success" << std::endl;
    }

    return true;
}

/**
 * @brief Disable all scanners.
 * @return true if all scanners disabled successfully, false otherwise.
 */
bool Disable()
{
    if (g_num_scanners <= 0)
    {
        std::cout << "No scanners found." << std::endl;
        return false;
    }

    std::cout << "Disabling all scanners" << std::endl;

    for (SHORT n = 0; n < g_num_scanners; ++n)
    {
        std::string in_xml = "<inArgs><scannerID>" +
            std::to_string(g_scanner_id_array[n]) +
            "</scannerID></inArgs>";

        CComBSTR input(in_xml.c_str());
        BSTR out_xml = nullptr;
        LONG status = -1;

        // Disable Scanner
        HRESULT hr = g_scanner_interface->ExecCommand(
            DEVICE_SCAN_DISABLE,                       // Opcode: ScannerDisable
            &input,                                    // Input xml
            &out_xml,                                  // Output xml
            &status);                                  // Command execution success/failure return status

        if (hr != S_OK || status != STATUS_SUCCESS)
        {
            std::cout << "CoreScanner ScannerDisable() scanner ID:["
                << g_scanner_id_array[n] << "] - Failed. Error Code: " << status << std::endl;
            return false;
        }

        std::cout << "CoreScanner ScannerDisable() scanner ID:["
            << g_scanner_id_array[n] << "] - Success" << std::endl;
    }

    return true;
}

/**
 * @brief Display message and wait for user input.
 * @param message The message to display.
 */
void WaitForInput(const std::string& message)
{
    std::cout << message << std::endl;

    MSG msg = {};
    while (!_kbhit())
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    _getch();
}

/**
 * @brief Main program entry point.
 * @return EXIT_SUCCESS on success, EXIT_FAILURE on failure.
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
            if (Disable())
            {
                WaitForInput("All scanners disabled, press any key to continue.");
            }

            if (Enable())
            {
                WaitForInput("All scanners enabled, press any key to continue.");
            }
        }

        if (g_scanners_array != nullptr)
        {
            SafeArrayUnaccessData(g_scanners_array);
            SafeArrayDestroy(g_scanners_array);
            g_scanners_array = nullptr;
        }
    }

    Close();
    UninitializeCOM();
    WaitForInput("Press any key to exit.");

    return EXIT_SUCCESS;
}