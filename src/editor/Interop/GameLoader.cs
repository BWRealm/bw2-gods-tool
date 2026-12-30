using System;
using System.Diagnostics;
using System.IO;
using System.ComponentModel;
using System.Runtime.InteropServices;
using System.Text;

namespace Bw2.GodsTool
{

    internal static class GameLoader
    {
        private const string DLL_NAME = "kernel32";
        private const string LIBRARY_W = "LoadLibraryW";

        private const int PROCESS_CREATE_THREAD = 0x0002;
        private const int PROCESS_QUERY_INFORMATION = 0x0400;
        private const int PROCESS_VM_OPERATION = 0x0008;
        private const int PROCESS_VM_WRITE = 0x0020;
        private const int PROCESS_VM_READ = 0x0010;
        private const uint MEM_COMMIT = 0x00001000;
        private const uint MEM_RESERVE = 0x00002000;
        private const uint PAGE_READWRITE = 4;
        private const uint MEM_RELEASE = 0x00008000;

        [DllImport(DLL_NAME, CharSet = CharSet.Ansi, ExactSpelling = true, SetLastError = true)]
        private static extern IntPtr GetProcAddress(IntPtr hModule, string procName);

        [DllImport(DLL_NAME, SetLastError = true, ExactSpelling = true)]
        private static extern IntPtr VirtualAllocEx(IntPtr hProcess, IntPtr lpAddress,
            uint dwSize, uint flAllocationType, uint flProtect);

        [DllImport(DLL_NAME, SetLastError = true)]
        private static extern bool WriteProcessMemory(IntPtr hProcess, IntPtr lpBaseAddress, byte[] lpBuffer,
            uint nSize, out UIntPtr lpNumberOfBytesWritten);

        [DllImport(DLL_NAME, SetLastError = true)]
        private static extern IntPtr CreateRemoteThread(IntPtr hProcess, IntPtr lpThreadAttributes, uint dwStackSize,
            IntPtr lpStartAddress, IntPtr lpParameter, uint dwCreationFlags,
            IntPtr lpThreadId);

        [DllImport(DLL_NAME, SetLastError = true)]
        private static extern uint WaitForSingleObject(IntPtr hHandle, uint dwMilliseconds);

        [DllImport(DLL_NAME, SetLastError = true, ExactSpelling = true)]
        private static extern bool VirtualFreeEx(IntPtr hProcess, IntPtr lpAddress, uint nSize, uint dwFreeType);

        [DllImport(DLL_NAME, SetLastError = true)]
        private static extern IntPtr OpenProcess(int dwDesiredAccess, bool bInheritHandle, int dwProcessId);

        [DllImport(DLL_NAME, CharSet = CharSet.Auto)]
        private static extern IntPtr GetModuleHandle(string lpModuleName);

        [DllImport(DLL_NAME)]
        private static extern bool CloseHandle(IntPtr handle);

        // Only the selected BW2 process and the embedded application library are accepted.
        internal static void Connect(Process game, string library)
        {
            if (game.HasExited || !GameClient.Supported(game.MainModule.FileName) ||
                Path.GetFileName(library) != NativePackage.Library)
                throw new InvalidOperationException("Unsupported game or editor library.");

            const int access = PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | PROCESS_VM_OPERATION |
                               PROCESS_VM_WRITE | PROCESS_VM_READ;
            var handle = OpenProcess(access, false, game.Id);
            if (handle == IntPtr.Zero) throw new Win32Exception();
            IntPtr buffer = IntPtr.Zero, thread = IntPtr.Zero;
            bool completed = false;
            try
            {
                var data = Encoding.Unicode.GetBytes(library + "\0");
                var length = (uint)data.Length;
                buffer = VirtualAllocEx(handle, IntPtr.Zero, length, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
                if (buffer == IntPtr.Zero || !WriteProcessMemory(handle, buffer, data, length, out var written)
                    || written.ToUInt32() != length) throw new Win32Exception();

                var load = GetProcAddress(GetModuleHandle(DLL_NAME), LIBRARY_W);
                if (load == IntPtr.Zero) throw new Win32Exception();
                thread = CreateRemoteThread(handle, IntPtr.Zero, 0, load, buffer, 0, IntPtr.Zero);
                if (thread == IntPtr.Zero) throw new Win32Exception();
                completed = WaitForSingleObject(thread, 8000) == 0;
                if (!completed) throw new TimeoutException("Game connection timed out. Restart the game.");
            }
            finally
            {
                // A delayed game thread may still be using its argument after a timeout.
                if (buffer != IntPtr.Zero && (completed || thread == IntPtr.Zero))
                    VirtualFreeEx(handle, buffer, 0, MEM_RELEASE);
                if (thread != IntPtr.Zero) CloseHandle(thread);
                CloseHandle(handle);
            }
        }
    }
}
