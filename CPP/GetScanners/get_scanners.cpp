/*******************************************************************************************
* @file get_scanners.cpp
* @brief This file contains code snippet to get connected scanners using CoreScanner COM Object
* @version 1.0.0.2
* @date 2026-04-30
* @copyright  ©2026 Zebra Technologies Corporation and/or its affiliates. All rights reserved.
********************************************************************************************/

#include <iostream>
#include <string>
#include <sstream>
#include "targetver.h"
#include "afxctl.h"
#include "_core_scanner_i.c"
#include "_core_scanner.h"
#include "common_defs.h"

namespace {
    constexpr SHORT kNumberOfScannerTypes = 1;
    constexpr int kExitSuccess = 0;
    constexpr int kExitFailure = -1;
}

int main()
{
    ICoreScanner* pScannerInterface = nullptr; // Main CoreScanner COM Interface
    SHORT numScanners = 0;
    BSTR outXml = nullptr;

    // Initialize COM
    CoInitialize(nullptr);

    // Create the CoreScanner COM object
    std::cout << "Initializing CoreScanner COM object" << std::endl;
    HRESULT hr = CoCreateInstance(CLSID_CCoreScanner, nullptr, CLSCTX_ALL,
        IID_ICoreScanner, reinterpret_cast<void**>(&pScannerInterface));
    if (FAILED(hr))
    {
        std::cout << "CoreScanner COM object creation - Failed" << std::endl;
        CoUninitialize();
        return kExitFailure;
    }

    if (pScannerInterface == nullptr)
    {
        std::cout << "CoreScanner COM interface creation failed" << std::endl;
        CoUninitialize();
        return kExitFailure;
    }

    std::cout << "CoreScanner COM object creation  - Success" << std::endl;

    SHORT scannerTypes[kNumberOfScannerTypes] = { SCANNER_TYPES_ALL }; //  All scanner types
    LONG appHandle = 0;
    LONG status = -1;

    SAFEARRAYBOUND bound = { kNumberOfScannerTypes, 0 };
    SAFEARRAY* pScannerTypesArray = SafeArrayCreate(VT_I2, 1, &bound);

    for (long i = 0; i < kNumberOfScannerTypes; ++i)
    {
        SafeArrayPutElement(pScannerTypesArray, &i, &scannerTypes[i]);
    }

    // Open scanner connection
    hr = pScannerInterface->Open(
        appHandle,             // Application handle
        pScannerTypesArray,    // Array of scanner types
        kNumberOfScannerTypes, // Length of scanner types array
        &status);              // Command execution success/failure return status

    if ((hr != S_OK) || (status != STATUS_SUCCESS))
    {
        std::cout << "CoreScanner Open() - Failed. Error Code : " << status << std::endl;
        SafeArrayDestroy(pScannerTypesArray);
        pScannerInterface->Release();
        CoUninitialize();
        return kExitFailure;
    }

    std::cout << "CoreScanner Open() - Success" << std::endl;

    SAFEARRAYBOUND boundGetScannerArray = { MAX_NUM_DEVICES, 0 };
    SAFEARRAY* pGetScannersArray = SafeArrayCreate(VT_I2, 1, &boundGetScannerArray);

    // Get connected scanners
    hr = pScannerInterface->GetScanners(
        &numScanners,          // Returns number of scanners discovered
        pGetScannersArray,     // Returns array of connected scanner ids
        &outXml,               // Output xml containing discovered scanners information
        &status);              // Command execution success/failure return status

    if ((hr == S_OK) && (status == STATUS_SUCCESS))
    {
        std::cout << "CoreScanner GetScanners()- Success" << std::endl;
        std::cout << " Total Scanners : " << numScanners << std::endl;

        std::string scannerIdList;
        SHORT* pArrayValues = nullptr;

        if (SUCCEEDED(SafeArrayAccessData(pGetScannersArray, reinterpret_cast<void**>(&pArrayValues))))
        {
            for (SHORT n = 0; n < numScanners; ++n)
            {
                if (n > 0)
                {
                    scannerIdList += ",";
                }
                scannerIdList += " " + std::to_string(pArrayValues[n]);
            }
            SafeArrayUnaccessData(pGetScannersArray);
        }

        std::cout << " Scanner IDs :" << scannerIdList << std::endl;

        if (outXml != nullptr)
        {
            std::wstring outStr(outXml, SysStringLen(outXml));
            std::string getScannersOutputXml(outStr.begin(), outStr.end());
            std::cout << " Out xml : " << std::endl;
            std::cout << getScannersOutputXml << std::endl;
            SysFreeString(outXml);
        }
    }
    else
    {
        std::cout << "CoreScanner GetScanner() - Failed. Error Code : " << status << std::endl;
    }

    SafeArrayDestroy(pGetScannersArray);

    // Close scanner connection 
    hr = pScannerInterface->Close(appHandle, &status);

    if ((hr == S_OK) && (status == STATUS_SUCCESS))
    {
        std::cout << "CoreScanner Close() - Success" << std::endl;
    }
    else
    {
        std::cout << "CoreScanner Close() - Failed. Error Code : " << status << std::endl;
    }

    SafeArrayDestroy(pScannerTypesArray);
    pScannerInterface->Release();
    CoUninitialize();

    std::cout << "Press any key to exit." << std::endl;
    std::cin.get();

    return kExitSuccess;
}