/*
  File: Program.cs
  Description: Code Snippet to enable/disable scanner using CoreScanner 
  Version: 1.0.0.2
  Date: 2026-04-30
  Copyright:  ©2026 Zebra Technologies Corporation and/or its affiliates. All rights reserved.
*/

using System;
using System.Threading;
using CoreScanner; // CoreScanner namespace
using CoreScannerLib;

namespace CoreScannerSnippet
{
    /// <summary>
    /// Enable/Disable scanner using CoreScanner demo program.
    /// </summary>
    internal class Program
    {
        /// <summary>
        /// Enable/Disable scanner using CoreScanner.
        /// </summary>
        /// <param name="args">Command line arguments.</param>
        private static void Main(string[] args)
        {
            // Initialize CoreScanner COM object
            CCoreScanner coreScannerObject = new CCoreScanner();

            int appHandle = 0;
            const short NumberOfScannerTypes = 1;
            short[] scannerTypes = { (short)ScannerType.All }; // All scanner types
            int status;

            try
            {
                // Open CoreScanner COM Object
                coreScannerObject.Open(appHandle, // Application handle
                    scannerTypes,                 // Array of scanner types
                    NumberOfScannerTypes,         // Length of scanner types array
                    out status);                  // Command execution success/failure return status

                if (status == (int)Status.Success)
                {
                    Console.WriteLine("CoreScanner Open() - Success");

                    short numOfScanners;
                    string outXml;
                    int[] scannerIdList = new int[Constant.MaxNumDevices];

                    // Get connected scanners
                    coreScannerObject.GetScanners(out numOfScanners, // Returns number of scanners discovered
                        scannerIdList,                               // Returns array of connected scanner ids
                        out outXml,                                  // Output xml containing discovered scanners information
                        out status);                                 // Command execution success/failure return status

                    if (status == (int)Status.Success)
                    {
                        Console.WriteLine("CoreScanner GetScanners()- Success");
                        Console.WriteLine(" Total Scanners : " + numOfScanners);

                        // Resize array to actual number of scanners
                        Array.Resize(ref scannerIdList, numOfScanners);
                        string scannerIds = string.Join(", ", scannerIdList);

                        Console.WriteLine(" Scanner IDs :" + scannerIds);
                        Console.WriteLine(" Out xml : " + Environment.NewLine + outXml);

                        if (numOfScanners > 0)
                        {
                            // Disable all scanners and wait for user input
                            DisableScanners(coreScannerObject, scannerIdList);
                            WaitForKeyPress("All scanners disabled, press any key to continue.");

                            // Enable all scanners and wait for user input
                            EnableScanners(coreScannerObject, scannerIdList);
                            WaitForKeyPress("All scanners enabled, press any key to continue.");
                        }
                        else
                        {
                            Console.WriteLine("No scanners found.");
                        }
                    }
                    else
                    {
                        Console.WriteLine("CoreScanner GetScanner() - Failed. Error Code : " + status);
                    }
                }
                else
                {
                    Console.WriteLine("CoreScanner Open() - Failed. Error Code : " + status);
                }

                // Close CoreScanner COM Object
                coreScannerObject.Close(appHandle, out status);

                if (status == (int)Status.Success)
                {
                    Console.WriteLine("CoreScanner Close() - Success");
                }
                else
                {
                    Console.WriteLine("CoreScanner Close() - Failed. Error Code : " + status);
                }
            }
            catch (Exception exception)
            {
                Console.WriteLine("Exception : " + exception);
            }

            Console.WriteLine("Press any key to exit.");
            Console.ReadKey();
        }

        /// <summary>
        /// Disables all scanners in the provided list.
        /// </summary>
        /// <param name="coreScannerObject">The CoreScanner COM object.</param>
        /// <param name="scannerIdList">Array of scanner IDs to disable.</param>
        private static void DisableScanners(CCoreScanner coreScannerObject, int[] scannerIdList)
        {
            Console.WriteLine("Disabling all scanners");
            ExecuteScannerCommand(coreScannerObject, scannerIdList, Opcode.DeviceScanDisable, "ScannerDisable");
        }

        /// <summary>
        /// Enables all scanners in the provided list.
        /// </summary>
        /// <param name="coreScannerObject">The CoreScanner COM object.</param>
        /// <param name="scannerIdList">Array of scanner IDs to enable.</param>
        private static void EnableScanners(CCoreScanner coreScannerObject, int[] scannerIdList)
        {
            Console.WriteLine("Enabling all scanners");
            ExecuteScannerCommand(coreScannerObject, scannerIdList, Opcode.DeviceScanEnable, "ScannerEnable");
        }

        /// <summary>
        /// Executes a scanner command for all scanners in the list.
        /// </summary>
        /// <param name="coreScannerObject">The CoreScanner COM object.</param>
        /// <param name="scannerIdList">Array of scanner IDs.</param>
        /// <param name="opcode">The operation code to execute.</param>
        /// <param name="operationName">Name of the operation for logging.</param>
        private static void ExecuteScannerCommand(CCoreScanner coreScannerObject, int[] scannerIdList, Opcode opcode, string operationName)
        {
            foreach (int scannerId in scannerIdList)
            {
                int opCode = (int)opcode;

                // Build input XML with scanner ID
                string inXml = string.Format("<inArgs><scannerID>{0}</scannerID></inArgs>", scannerId);
                string outXml;
                int status;

                // Execute command on scanner
                coreScannerObject.ExecCommand(opCode, // Opcode: Scanner Enable
                    ref inXml,                        // Input XML
                    out outXml,                       // Output XML
                    out status);                      // Command execution success/failure return status

                if (status == (int)Status.Success)
                {
                    Console.WriteLine("CoreScanner {0}() scanner ID:[{1}] - Success", operationName, scannerId);
                }
                else
                {
                    Console.WriteLine("CoreScanner {0}() scanner ID:[{1}] - Failed. Error Code : {2}", operationName, scannerId, status);
                }
            }
        }

        /// <summary>
        /// Displays a message and waits for a key press.
        /// </summary>
        /// <param name="message">The message to display.</param>
        private static void WaitForKeyPress(string message)
        {
            Console.WriteLine(message);
            while (!Console.KeyAvailable)
            {
                Thread.Sleep(10);
            }
            Console.ReadKey();
        }
    }
}