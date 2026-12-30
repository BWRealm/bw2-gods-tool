using System;
using System.Collections.Generic;
using System.Drawing;

namespace Bw2.GodsTool;

internal sealed class Artwork : IDisposable
{
    private readonly Dictionary<string, Bitmap> images = new();

    public Bitmap Get(string name)
    {
        if (images.TryGetValue(name, out var cached)) return cached;
        using var stream = typeof(MainForm).Assembly.GetManifestResourceStream(name + ".png");
        using var source = Image.FromStream(stream!);
        return images[name] = new Bitmap(source);
    }

    public void Dispose()
    {
        foreach (var image in images.Values) image.Dispose();
        images.Clear();
    }
}
