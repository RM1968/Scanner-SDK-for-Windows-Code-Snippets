/*******************************************************************************************
* @file register_unregister_for_events.cpp
* @brief This file contains code snippet to register/unregister for barcode events
* @version 1.0.0.2
* @date 2026-04-30
* @copyright  ©2026 Zebra Technologies Corporation and/or its affiliates. All rights reserved.
********************************************************************************************/
#include <iostream>
#include <string>
#include <conio.h>
#include "targetver.h"
#include "event_sink.h"
#include "_core_scanner_i.c"
#include "_core_scanner.h"
#include "common_defs.h"

namespace {
    constexpr int kEventIdCount = 1;
    constexpr SHORT kNumberOfScannerTypes = 1;
}

int main()
{
    ICoreScanner* scanner_interface = nullptr;  // Main CoreScanner COM Interface
    DWORD cookie = 0;
    EventSink* scanner_event_sink = nullptr;
    LPUNKNOWN scanner_event_sink_unknown = nullptr;

    // Initialize COM
    CoInitialize(nullptr);

    // Create the CoreScanner COM object
    std::cout << "Initializing CoreScanner COM object" << std::endl;
    HRESULT hr = CoCreateInstance(CLSID_CCoreScanner, nullptr, CLSCTX_ALL,
        IID_ICoreScanner, reinterpret_cast<void**>(&scanner_interface));
    if (FAILED(hr))
    {
        std::cout << "CoreScanner COM object creation - Failed" << std::endl;
        CoUninitialize();
        return -1;
    }

    if (!scanner_interface)
    {
        std::cout << "CoreScanner COM interface creation failed" << std::endl;
        CoUninitialize();
        return -1;
    }

    std::cout << "CoreScanner COM object creation  - Success" << std::endl;

    // Create an instance of a sink object to receive CoreScanner events
    scanner_event_sink = new EventSink();
    scanner_event_sink_unknown = scanner_event_sink->GetIDispatch(FALSE);

    // Advise or make a connection
    AfxConnectionAdvise(scanner_interface, DIID__ICoreScannerEvents,
        scanner_event_sink_unknown, FALSE, &cookie);

    SHORT scanner_types[kNumberOfScannerTypes] = { SCANNER_TYPES_ALL };  //  All scanner types
    LONG app_handle = 0;
    LONG status = -1;
    BSTR out_xml = nullptr;

    SAFEARRAYBOUND bound[1] = { { kNumberOfScannerTypes, 0 } };
    SAFEARRAY* scanner_types_array = SafeArrayCreate(VT_I2, 1, bound);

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

    if ((hr != S_OK) || (status != STATUS_SUCCESS))
    {
        std::cout << "COM CoreScanner Open() - Failed" << std::endl;
        SafeArrayDestroy(scanner_types_array);

        if (cookie != 0 && scanner_event_sink)
        {
            AfxConnectionUnadvise(scanner_interface, DIID__ICoreScannerEvents,
                scanner_event_sink_unknown, FALSE, cookie);
            delete scanner_event_sink;
        }
        CoUninitialize();
        return -1;
    }

    std::cout << "CoreScanner Open() - Success" << std::endl;

    // Register for barcode events
    int event_id_list[kEventIdCount] = { EVENT_TYPE_BARCODE };

    std::string event_ids;
    for (int i = 0; i < kEventIdCount; ++i)
    {
        if (i > 0)
        {
            event_ids += ",";
        }
        event_ids += std::to_string(event_id_list[i]);
    }

    std::string in_xml = "<inArgs><cmdArgs><arg-int>";
    in_xml += std::to_string(kEventIdCount);
    in_xml += "</arg-int><arg-int>";
    in_xml += event_ids;
    in_xml += "</arg-int></cmdArgs></inArgs>";

    CComBSTR input = in_xml.c_str();

    // Register for events
    hr = scanner_interface->ExecCommand(REGISTER_FOR_EVENTS,  // Opcode: Register for events
        &input,               // Input xml
        &out_xml,             // Output xml
        &status);             // Command execution success/failure return status

    if ((hr == S_OK) && (status == STATUS_SUCCESS))
    {
        std::cout << "CoreScanner RegisterForEvents() - Success" << std::endl;
    }
    else
    {
        std::cout << "CoreScanner RegisterForEvents() - Failed. Error Code : " << status << std::endl;
    }

    std::cout << "Scan a barcode now, press any key to exit." << std::endl;

    // Message loop to dispatch Windows messages while waiting for barcode events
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

    // Unregister for events
    status = -1;
    hr = scanner_interface->ExecCommand(UNREGISTER_FOR_EVENTS, // Opcode: Unregister for events
        &input,                // Input xml
        &out_xml,              // Output xml
        &status);              // Command execution success/failure return status

    if ((hr == S_OK) && (status == STATUS_SUCCESS))
    {
        std::cout << "CoreScanner UnregisterForEvents() - Success" << std::endl;
    }
    else
    {
        std::cout << "CoreScanner UnregisterForEvents() - Failed. Error Code : " << status << std::endl;
    }

    // Close scanner connection
    status = -1;
    hr = scanner_interface->Close(app_handle, &status);

    if ((hr == S_OK) && (status == STATUS_SUCCESS))
    {
        std::cout << "CoreScanner Close() - Success" << std::endl;
    }
    else
    {
        std::cout << "CoreScanner Close() - Failed. Error Code : " << status << std::endl;
    }

    SafeArrayDestroy(scanner_types_array);

    // Remove event bindings and release memory
    if (cookie != 0 && scanner_event_sink)
    {
        AfxConnectionUnadvise(scanner_interface, DIID__ICoreScannerEvents,
            scanner_event_sink_unknown, FALSE, cookie);
        delete scanner_event_sink;
    }

    // Uninitialize COM
    CoUninitialize();
    std::cout << "Press any key to exit." << std::endl;
    getchar();

    return 0;
}