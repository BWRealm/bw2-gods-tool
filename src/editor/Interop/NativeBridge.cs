using System;
using System.ComponentModel;
using System.Runtime.InteropServices;

namespace Bw2.GodsTool;

internal static class NativeBridge
{
    private const string Dll = NativePackage.Library;
    private static IntPtr module;

    // Keep the verified module mapped for the editor's lifetime. P/Invoke caches entry points.
    public static void Load(string path)
    {
        if (module != IntPtr.Zero) return;
        module = LoadLibrary(path);
        if (module == IntPtr.Zero) throw new Win32Exception();
        if (ProtocolVersion() != 1) throw new InvalidOperationException("Incompatible game library.");
    }

    [DllImport("kernel32", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern IntPtr LoadLibrary(string path);

    [DllImport(Dll, CallingConvention = CallingConvention.Cdecl)]
    internal static extern int ProtocolVersion();
    [DllImport(Dll, CallingConvention = CallingConvention.Cdecl)]
    internal static extern int GameProcess();
    [DllImport(Dll, CallingConvention = CallingConvention.Cdecl)]
    internal static extern int OpenSession(int pid);
    [DllImport(Dll, CallingConvention = CallingConvention.Cdecl)]
    internal static extern int Submit(in Command command);
    [DllImport(Dll, CallingConvention = CallingConvention.Cdecl)]
    internal static extern int ReadStats([Out] int[] data, int length);
}
