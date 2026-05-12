/*
  File: Program.cs
  Description: Code Snippet to trigger scanner beep/LED using CoreScanner 
  Version: 1.0.0.2
  Date: 2026-04-30
  Copyright:  ©2026 Zebra Technologies Corporation and/or its affiliates. All rights reserved.
*/

using System;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using CoreScanner;
using CoreScannerLib;

namespace CoreScannerSnippet
{
    /// <summary>
    /// Trigger scanner beep/LED using CoreScanner demo program 
    /// </summary>
    internal static class Program
    {
        private const int AppHandle = 0;
        private const int InitialStatus = -1;

        /// <summary>
        /// Trigger scanner beep/LED using CoreScanner 
        /// </summary>
        /// <param name="args">Command line arguments</param>
        private static void Main(string[] args)
        {
            CCoreScanner coreScannerObject = null;

            try
            {
                // Initialize CoreScanner COM object
                coreScannerObject = new CCoreScanner();

                if (!TryOpenCoreScanner(coreScannerObject, out int status))
                {
                    Console.WriteLine($"CoreScanner Open() - Failed. Error Code: {status}");
                    return;
                }

                Console.WriteLine("CoreScanner Open() - Success");

                if (!TryGetScanners(coreScannerObject, out int[] scannerIdList, out int scannerCount, out status))
                {
                    Console.WriteLine($"CoreScanner GetScanner() - Failed. Error Code: {status}");
                    return;
                }

                Console.WriteLine("CoreScanner GetScanners()- Success");
                Console.WriteLine($" Total Scanners: {scannerCount}");
                Console.WriteLine($" Scanner IDs: {string.Join(", ", scannerIdList)}");

                if (scannerCount == 0)
                {
                    Console.WriteLine("CoreScanner GetScanner() - No scanners found");
                    return;
                }

                int currentScannerId = scannerIdList[0];
                ExecuteScannerActions(coreScannerObject, currentScannerId);
            }
            catch (COMException comException)
            {
                Console.WriteLine($"COM Exception: {comException.Message}");
            }
            catch (Exception exception)
            {
                Console.WriteLine($"Exception: {exception}");
            }
            finally
            {
                CloseCoreScanner(coreScannerObject);
                Console.WriteLine("Press any key to exit.");
                Console.ReadKey();
            }
        }

        private static bool TryOpenCoreScanner(CCoreScanner coreScannerObject, out int status)
        {
            short[] scannerTypes = { (short)ScannerType.All };

            coreScannerObject.Open(
                AppHandle,
                scannerTypes,
                (short)scannerTypes.Length,
                out status);

            return status == (int)Status.Success;
        }

        private static bool TryGetScanners(CCoreScanner coreScannerObject, out int[] scannerIdList, out int scannerCount, out int status)
        {
            int[] tempScannerIdList = new int[Constant.MaxNumDevices];

            // Get connected scanners
            coreScannerObject.GetScanners(
                out short numOfScanners, // Returns number of scanners discovered
                tempScannerIdList,       // Returns array of connected scanner ids
                out string outXml,       // Output xml containing discovered scanners information
                out status);             // Command execution success/failure return status

            scannerCount = numOfScanners;

            if (status != (int)Status.Success)
            {
                scannerIdList = Array.Empty<int>();
                return false;
            }

            scannerIdList = new int[numOfScanners];
            Array.Copy(tempScannerIdList, scannerIdList, numOfScanners);
            Console.WriteLine($" Out xml:{Environment.NewLine}{outXml}");
            return true;
        }

        private static void ExecuteScannerActions(CCoreScanner coreScannerObject, int scannerId)
        {
            // Trigger Scanner Beep
            ExecuteBeep(coreScannerObject, scannerId, BeepCode.OneShortHigh);

            // Turn LED on
            ExecuteLedAction(coreScannerObject, scannerId, LEDCode.Led3On, "on");

            Console.WriteLine("LED3 (red) switched on, press any key to continue.");
            WaitForKeyPress();

            // Turn LED off
            ExecuteLedAction(coreScannerObject, scannerId, LEDCode.Led3Off, "off");

            Console.WriteLine("LED3 (red) switched off, press any key to continue.");
        }

        private static void ExecuteBeep(CCoreScanner coreScannerObject, int scannerId, BeepCode beepCode)
        {
            Console.WriteLine("Beep scanner (one short high) using setAction");

            string inXml = BuildActionXml(scannerId, (int)beepCode);
            ExecuteCommand(coreScannerObject, Opcode.SetAction, inXml, out int status);

            string result = status == (int)Status.Success ? "Success" : $"Failed. Error Code: {status}";
            Console.WriteLine($"Scanner Beep() scanner ID:[{scannerId}] - {result}");
            Console.WriteLine();
        }

        private static void ExecuteLedAction(CCoreScanner coreScannerObject, int scannerId, LEDCode ledCode, string action)
        {
            Console.WriteLine($"Trigger scanner LED3 (Red) {action} using setAction");

            string inXml = BuildActionXml(scannerId, (int)ledCode);
            ExecuteCommand(coreScannerObject, Opcode.SetAction, inXml, out int status);

            string result = status == (int)Status.Success ? "Success" : $"Failed. Error Code: {status}";
            Console.WriteLine($"Scanner LED {action}, scanner ID:[{scannerId}] - {result}");
        }

        private static string BuildActionXml(int scannerId, int actionCode)
        {
            var sb = new StringBuilder();
            sb.Append("<inArgs>");
            sb.Append("<scannerID>").Append(scannerId).Append("</scannerID>");
            sb.Append("<cmdArgs>");
            sb.Append("<arg-int>").Append(actionCode).Append("</arg-int>");
            sb.Append("</cmdArgs>");
            sb.Append("</inArgs>");
            return sb.ToString();
        }

        private static void ExecuteCommand(CCoreScanner coreScannerObject, Opcode opcode, string inXml, out int status)
        {
            coreScannerObject.ExecCommand(
                (int)opcode,
                ref inXml,
                out string outXml,
                out status);
        }

        private static void CloseCoreScanner(CCoreScanner coreScannerObject)
        {
            if (coreScannerObject == null)
            {
                return;
            }

            coreScannerObject.Close(AppHandle, out int status);

            string result = status == (int)Status.Success ? "Success" : $"Failed. Error Code: {status}";
            Console.WriteLine($"CoreScanner Close() - {result}");
        }

        private static void WaitForKeyPress()
        {
            while (!Console.KeyAvailable)
            {
                Thread.Sleep(10);
            }

            Console.ReadKey(intercept: true);
            Console.WriteLine();
        }
    }
}