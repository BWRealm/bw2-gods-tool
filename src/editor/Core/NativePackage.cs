using System;
using System.IO;
using System.Linq;
using System.Security.Cryptography;

namespace Bw2.GodsTool;

internal static class NativePackage
{
    public const string Library = "Bw2.GodsTool.Native.dll";

    public static string Extract(string root)
    {
        using var stream = typeof(NativePackage).Assembly.GetManifestResourceStream(Library)
            ?? throw new InvalidDataException("The embedded game library is missing.");
        using var data = new MemoryStream();
        stream.CopyTo(data);
        return Materialize(root, data.ToArray());
    }

    internal static string Materialize(string root, byte[] data)
    {
        using var hash = SHA256.Create();
        var digest = hash.ComputeHash(data);
        var folder = Path.Combine(root, "native", BitConverter.ToString(digest).Replace("-", ""));
        Directory.CreateDirectory(folder);
        var path = Path.Combine(folder, Library);
        if (!File.Exists(path))
        {
            var temp = Path.Combine(folder, Guid.NewGuid().ToString("N") + ".tmp");
            try
            {
                File.WriteAllBytes(temp, data);
                File.Move(temp, path);
            }
            catch (IOException) when (File.Exists(path)) { /* Another instance finished first. */ }
            finally { if (File.Exists(temp)) File.Delete(temp); }
        }
        using var file = File.OpenRead(path);
        if (file.Length != data.Length || !hash.ComputeHash(file).SequenceEqual(digest))
            throw new InvalidDataException("Library verification failed. Close the game and remove " + folder);
        return path;
    }
}
