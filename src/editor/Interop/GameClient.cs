using System;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Threading.Tasks;

namespace Bw2.GodsTool;

internal sealed class GameClient : IDisposable
{
    private Process? game;
    public bool Connected => game != null && !game.HasExited;
    public int[] Stats { get; } = new int[(int)Feature.Count];

    internal static bool Supported(string file)
    {
        var info = FileVersionInfo.GetVersionInfo(file);
        return info.FileDescription == "Black & White 2 Core Application" &&
               info.ProductName == "Black & White 2(tm)" &&
               info.FileMajorPart == 1 && info.FileMinorPart == 2 &&
               info.FileBuildPart == 0 && info.FilePrivatePart == 0;
    }

    private static Process FindGame(string selectedPath)
    {
        string name = Path.GetFileNameWithoutExtension(selectedPath);
        var candidates = Process.GetProcessesByName(name);
        Process? found = null;
        try
        {
            foreach (var candidate in candidates)
            {
                if (candidate.HasExited) continue;
                var path = candidate.MainModule.FileName;
                if (Path.IsPathRooted(selectedPath) && !path.Equals(selectedPath, StringComparison.OrdinalIgnoreCase)) continue;
                if (!Supported(path)) continue;
                if (found != null) throw new InvalidOperationException("Close extra copies of Black & White 2 first.");
                found = candidate;
            }
            if (found == null) throw new InvalidOperationException("Start Black & White 2 with Fan Patch, then connect. Select the game file if it was renamed.");
            return found;
        }
        catch
        {
            found = null;
            throw;
        }
        finally
        {
            foreach (var candidate in candidates) if (candidate != found) candidate.Dispose();
        }
    }

    public async Task ConnectAsync(string selectedPath, string root)
    {
        Disconnect();
        var target = FindGame(selectedPath);
        try
        {
            var library = NativePackage.Extract(root);
            NativeBridge.Load(library);
            if (NativeBridge.GameProcess() != target.Id)
            {
                if (target.Modules.Cast<ProcessModule>().Any(m => m.ModuleName.Equals(NativePackage.Library, StringComparison.OrdinalIgnoreCase)
                    || m.ModuleName.Equals("BW2EditorLib.dll", StringComparison.OrdinalIgnoreCase)))
                    throw new InvalidOperationException("A different editor library is loaded. Restart the game before continuing.");
                await Task.Run(() => GameLoader.Connect(target, library));
            }
            for (int i = 0; i < 60 && !target.HasExited; i++)
            {
                if (NativeBridge.GameProcess() == target.Id && NativeBridge.OpenSession(target.Id) == 1)
                {
                    game = target;
                    return;
                }
                await Task.Delay(100);
            }
            throw new InvalidOperationException("The game did not confirm the connection. Check the game version and restart it.");
        }
        finally { if (game != target) target.Dispose(); }
    }

    public bool Read()
    {
        if (!Connected) return false;
        int result = NativeBridge.ReadStats(Stats, Stats.Length);
        if (result < 0) Disconnect();
        return result == 1;
    }
    public bool Send(Command command) => Connected && NativeBridge.Submit(in command) == 1;

    public void Disconnect()
    {
        if (game == null) return;
        NativeBridge.OpenSession(0);
        game.Dispose();
        game = null;
    }

    public void Dispose() => Disconnect();
}
