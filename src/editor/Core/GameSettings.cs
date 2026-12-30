using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Text;

namespace Bw2.GodsTool;

// BW2 files can be sectionless. Preserve unrelated entries, encoding and line endings.
internal sealed class GameSettings
{
    private readonly string path;
    private readonly string profiles;
    private readonly List<string> lines;
    private readonly string newline;
    private readonly Encoding encoding;
    private readonly byte[] original;
    private readonly int start;
    private int end;

    public GameSettings(string root)
    {
        path = Path.Combine(root, "Settings.ini");
        profiles = Path.Combine(root, "Profiles");
        original = File.Exists(path) ? File.ReadAllBytes(path) : Array.Empty<byte>();
        using var stream = new MemoryStream(original);
        using var reader = new StreamReader(stream, Encoding.Default, true);
        var text = reader.ReadToEnd();
        encoding = reader.CurrentEncoding;
        if (encoding.CodePage == 65001)
            encoding = new UTF8Encoding(original.Take(3).SequenceEqual(new byte[] { 0xef, 0xbb, 0xbf }));
        newline = text.Contains("\r\n") ? "\r\n" : "\n";
        lines = text.Replace("\r\n", "\n").Split('\n').ToList();
        start = lines.FindIndex(s => s.Trim().Equals("[Settings]", StringComparison.OrdinalIgnoreCase)) + 1;
        end = lines.FindIndex(start, s => s.TrimStart().StartsWith("[", StringComparison.Ordinal));
        if (end < 0) end = lines.Count;
    }

    public string[] Profiles() => !Directory.Exists(profiles) ? Array.Empty<string>() :
        Directory.GetDirectories(profiles).Select(p => Path.GetFileName(p)!)
            .Where(name => name.Contains("~")).Select(name => name.Replace("~", ""))
            .Where(name => name.Length > 0).OrderBy(name => name).ToArray();

    public static string Encode(string name) =>
        "L\"_" + string.Join("_", name.Select(c => c == ' ' ? "0020" : c.ToString())) + "\"";

    public static string Decode(string text)
    {
        if (!text.StartsWith("L\"", StringComparison.Ordinal) || !text.EndsWith("\"", StringComparison.Ordinal))
            return "";
        var name = new StringBuilder();
        for (int i = 2; i < text.Length - 1;)
        {
            if (text[i++] != '_' || i >= text.Length - 1) return "";
            if (i + 4 < text.Length && text.Substring(i, 4) == "0020")
            {
                name.Append(' ');
                i += 4;
            }
            else name.Append(text[i++]);
        }
        return name.ToString();
    }

    private int Find(string key) => lines.FindIndex(start, end - start, s =>
        s.Contains("=") && s.Substring(0, s.IndexOf('=')).Trim().Equals(key, StringComparison.OrdinalIgnoreCase));

    public string Value(string key)
    {
        var i = Find(key);
        return i < 0 ? "" : lines[i].Substring(lines[i].IndexOf('=') + 1).Trim();
    }

    private void Update(string key, string value)
    {
        var i = Find(key);
        if (i < 0) lines.Insert(end++, key + "=" + value);
        else lines[i] = lines[i].Substring(0, lines[i].IndexOf('=') + 1) + value;
    }

    public void Save(string? name, int width, int height)
    {
        if (original.Length == 0) throw new IOException("Start the game once to create Settings.ini.");
        if (!File.ReadAllBytes(path).SequenceEqual(original))
            throw new IOException("Settings changed on disk. Refresh profiles before saving.");
        if (!string.IsNullOrEmpty(name))
        {
            if (!Profiles().Contains(name)) throw new IOException("This profile no longer exists.");
            Update("DefaultProfile", Encode(name!));
        }
        if (width > 0 && height > 0)
        {
            Update("ScreenW", width.ToString(CultureInfo.InvariantCulture));
            Update("ScreenH", height.ToString(CultureInfo.InvariantCulture));
        }
        var temp = path + "." + Guid.NewGuid().ToString("N") + ".tmp";
        try
        {
            File.WriteAllText(temp, string.Join(newline, lines), encoding);
            File.Replace(temp, path, path + ".bak");
        }
        finally { if (File.Exists(temp)) File.Delete(temp); }
    }
}
