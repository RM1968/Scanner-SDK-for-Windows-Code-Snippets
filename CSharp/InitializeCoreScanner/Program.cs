/*
  File: Program.cs
  Description: Code Snippet to Initialize/Open/Close CoreScanner 
  Version: 1.0.0.2
  Date: 2026-04-30
  Copyright:  ©2026 Zebra Technologies Corporation and/or its affiliates. All rights reserved.
*/

using System;
using CoreScanner;
using CoreScannerLib;

namespace CoreScannerSnippet
{
    internal class Program
    {
        /// <summary>
        /// Initialize/Open/Close CoreScanner 
        /// </summary>
        /// <param name="args">Command line arguments.</param>
        private static void Main(string[] args)
        {
            CCoreScanner coreScannerObject = new CCoreScanner();

            int appHandle = 0;
            const short NumberOfScannerTypes = 1;
            short[] scannerTypes = { (short)ScannerType.All }; //  All scanner types
            int status;

            try
            {
                // Open CoreScanner COM Object
                coreScannerObject.Open(
                    appHandle,            // Application handle
                    scannerTypes,         // Array of scanner types
                    NumberOfScannerTypes, // Length of scanner types array
                    out status);          // Command execution success/failure return status

                if (status == (int)Status.Success)
                {
                    Console.WriteLine("CoreScanner Open() - Success");
                }
                else
                {
                    Console.WriteLine($"CoreScanner Open() - Failed. Error Code : {status}");
                }

                // Send CoreScanner commands ..

                // Close CoreScanner COM Object
                coreScannerObject.Close(appHandle,   // Application handle
                                        out status); // Command execution success/failure return status

                if (status == (int)Status.Success)
                {
                    Console.WriteLine("CoreScanner Close() - Success");
                }
                else
                {
                    Console.WriteLine($"CoreScanner Close() - Failed. Error Code : {status}");
                }
            }
            catch (Exception exception)
            {
                Console.WriteLine($"Exception : {exception}");
            }

            Console.WriteLine("Press any key to exit.");
            Console.ReadKey();
        }
    }
}