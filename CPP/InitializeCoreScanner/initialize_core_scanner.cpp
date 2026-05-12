/*******************************************************************************************
* @file initialize_core_scanner.cpp
* @brief This file contains code snippet to Initialize/Open/Close CoreScanner COM Object
* @version 1.0.0.2
* @date 2026-04-30
* @copyright  ©2026 Zebra Technologies Corporation and/or its affiliates. All rights reserved.
********************************************************************************************/

#include <iostream>
#include "targetver.h"
#include "afxctl.h"
#include "_core_scanner_i.c"
#include "_core_scanner.h"
#include "common_defs.h"

namespace {
    constexpr SHORT kNumberOfScannerTypes = 1;
}

int main()
{
    ICoreScanner* scanner_interface = nullptr;  // Main CoreScanner COM Interface
    HRESULT hr = S_FALSE;

    // Initialize COM
    CoInitialize(nullptr);

    // Create the CoreScanner COM object
    std::cout << "Initializing CoreScanner COM Object" << std::endl;
    hr = CoCreateInstance(CLSID_CCoreScanner, nullptr, CLSCTX_ALL, IID_ICoreScanner,
        reinterpret_cast<void**>(&scanner_interface));
    if (FAILED(hr))
    {
        std::cout << "CoreScanner COM Object creation failed" << std::endl;
        CoUninitialize();
        return -1;
    }

    if (scanner_interface != nullptr)
    {
        std::cout << "CoreScanner COM Object Creation Success" << std::endl;
        SHORT scanner_types[kNumberOfScannerTypes] = { SCANNER_TYPES_ALL };  //  All scanner types
        LONG app_handle = 0;
        LONG status = -1;

        SAFEARRAYBOUND bound = { kNumberOfScannerTypes, 0 };
        SAFEARRAY* scanner_types_array = SafeArrayCreate(VT_I2, 1, &bound);

        for (long i = 0; i < kNumberOfScannerTypes; ++i)
        {
            SafeArrayPutElement(scanner_types_array, &i, &scanner_types[i]);
        }

        // Open scanner connection
        hr = scanner_interface->Open(
            app_handle,            // Application handle
            scanner_types_array,   // Array of scanner types    
            kNumberOfScannerTypes, // Length of scanner types array 
            &status);              // Command execution success/failure return status   

        if ((hr == S_OK) && (status == STATUS_SUCCESS))
        {
            std::cout << "CoreScanner Open() - Success" << std::endl;
        }
        else
        {
            std::cout << "CoreScanner Open() - Failed. Error Code : " << status << std::endl;
        }
        SafeArrayDestroy(scanner_types_array);

        // Close scanner connection 
        hr = scanner_interface->Close(app_handle, &status);

        if ((hr == S_OK) && (status == STATUS_SUCCESS))
        {
            std::cout << "CoreScanner Close() - Success" << std::endl;
        }
        else
        {
            std::cout << "CoreScanner Close() - Failed. Error Code : " << status << std::endl;
            scanner_interface->Release();
            CoUninitialize();
            return -1;
        }

        scanner_interface->Release();
    }
    else
    {
        std::cout << "CoreScanner COM interface creation failed" << std::endl;
        CoUninitialize();
        return -1;
    }

    // Uninitialize COM
    CoUninitialize();

    std::cout << "Press any key to exit." << std::endl;
    std::cin.get();

    return 0;
}