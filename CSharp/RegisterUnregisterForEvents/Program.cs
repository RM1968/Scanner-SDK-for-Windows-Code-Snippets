/*
  File: Program.cs
  Description: Code Snippet to register/unregister for events using CoreScanner 
  Version: 1.0.0.2
  Date: 2026-04-30
  Copyright:  ©2026 Zebra Technologies Corporation and/or its affiliates. All rights reserved.
*/

using System;
using System.IO;
using System.Threading;
using System.Xml.Linq;
using System.Linq;
using CoreScanner;
using CoreScannerLib;

namespace CoreScannerSnippet
{
    /// <summary>
    /// Register/unregister for events using CoreScanner demo program 
    /// </summary>
    internal static class Program
    {
        /// <summary>
        /// Register/Unregister for events using CoreScanner 
        /// </summary>
        /// <param name="args">Command line arguments.</param>
        private static void Main(string[] args)
        {
            // Initialize CoreScanner COM object
            CCoreScanner coreScannerObject = new CCoreScanner();

            const int AppHandle = 0;
            const short NumberOfScannerTypes = 1;
            short[] scannerTypes = { (short)ScannerType.All }; //  All scanner types

            try
            {
                // Open CoreScanner COM Object
                coreScannerObject.Open(
                    AppHandle,              // Application handle
                    scannerTypes,           // Array of scanner types
                    NumberOfScannerTypes,   // Length of scanner types array
                    out int status);        // Command execution success/failure return status

                if (status != (int)Status.Success)
                {
                    Console.WriteLine($"CoreScanner Open() - Failed. Error Code: {status}");
                    return;
                }

                Console.WriteLine("CoreScanner Open() - Success");

                try
                {
                    RegisterAndProcessBarcodeEvents(coreScannerObject);
                }
                finally
                {
                    CloseCoreScannerObject(coreScannerObject, AppHandle);
                }
            }
            catch (Exception exception)
            {
                Console.WriteLine($"Exception: {exception}");
            }

            Console.WriteLine("Press any key to exit.");
            Console.ReadKey();
        }

        /// <summary>
        /// Registers for barcode events, waits for user input, and then unregisters.
        /// </summary>
        /// <param name="coreScannerObject">The CoreScanner COM object.</param>
        private static void RegisterAndProcessBarcodeEvents(CCoreScanner coreScannerObject)
        {
            const int EventIdCount = 1; // Number of events to register (only barcode events)
            int[] eventIdList = { (int)EventType.Barcode }; // Register for barcode events only
            string eventIds = string.Join(",", eventIdList);

            string inXml = $"<inArgs><cmdArgs><arg-int>{EventIdCount}</arg-int><arg-int>{eventIds}</arg-int></cmdArgs></inArgs>";
            string outXml;
            int status;

            // Call register for events
            coreScannerObject.ExecCommand(
                (int)Opcode.RegisterForEvents,  // Opcode: Register for events
                ref inXml,                      // Input XML
                out outXml,                     // Output XML
                out status);                    // Command execution success/failure return status

            if (status == (int)Status.Success)
            {
                Console.WriteLine("CoreScanner RegisterForEvents() - Success");
            }
            else
            {
                Console.WriteLine($"CoreScanner RegisterForEvents() - Failed. Error Code: {status}");
                return;
            }

            // Add barcode data event handler
            coreScannerObject.BarcodeEvent += CoreScannerObject_BarcodeEvent;

            try
            {
                Console.WriteLine("Scan a barcode now, press any key to exit.");
                while (!Console.KeyAvailable)
                {
                    Thread.Sleep(10);
                }

                // Call unregister for events
                coreScannerObject.ExecCommand(
                    (int)Opcode.UnregisterForEvents, // Opcode: Unregister for events
                    ref inXml,                       // Input XML
                    out outXml,                      // Output XML
                    out status);                     // Command execution success/failure return status

                if (status == (int)Status.Success)
                {
                    Console.WriteLine("CoreScanner UnregisterForEvents() - Success");
                }
                else
                {
                    Console.WriteLine($"CoreScanner UnregisterForEvents() - Failed. Error Code: {status}");
                }
            }
            finally
            {
                coreScannerObject.BarcodeEvent -= CoreScannerObject_BarcodeEvent;
            }
        }

        /// <summary>
        /// Closes the CoreScanner COM object.
        /// </summary>
        /// <param name="coreScannerObject">The CoreScanner COM object.</param>
        /// <param name="appHandle">The application handle.</param>
        private static void CloseCoreScannerObject(CCoreScanner coreScannerObject, int appHandle)
        {
            // Close CoreScanner COM Object
            coreScannerObject.Close(appHandle,       // Application handle
                                    out int status); // Command execution success/failure return status

            if (status == (int)Status.Success)
            {
                Console.WriteLine("CoreScanner Close() - Success");
            }
            else
            {
                Console.WriteLine($"CoreScanner Close() - Failed. Error Code: {status}");
            }
        }

        /// <summary>
        /// Barcode data event handler.
        /// </summary>
        /// <param name="eventType">Barcode event type.</param>
        /// <param name="barcodeData">Output XML containing barcode data.</param>
        private static void CoreScannerObject_BarcodeEvent(short eventType, ref string barcodeData)
        {
            Console.WriteLine($"Decode Event Type: {Enum.GetName(typeof(DecodeEventType), eventType)}");

            XDocument document = XDocument.Load(new StringReader(barcodeData));
            int barcodeDataType = int.Parse(document.Descendants("datatype").First().Value);
            string barcodeDataLabel = document.Descendants("datalabel").First().Value;

            Console.WriteLine($"Decode Data Type: {Enum.GetName(typeof(CodeType), barcodeDataType)}");
            Console.WriteLine($"Decode Data Label: {barcodeDataLabel}");
            Console.WriteLine("Output Xml:");
            Console.WriteLine(barcodeData + Environment.NewLine);
        }
    }
}