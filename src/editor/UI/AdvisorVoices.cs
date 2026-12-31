using System;
using System.ComponentModel;
using System.IO;
using System.Linq;
using System.Media;

namespace Bw2.GodsTool;

internal sealed class AdvisorVoices : Component
{
    private readonly Random random = new();
    private readonly Action<SoundPlayer> play;
    private readonly string[] names = typeof(AdvisorVoices).Assembly.GetManifestResourceNames()
        .Where(name => name.StartsWith("Advisors.", StringComparison.Ordinal) && name.EndsWith(".wav", StringComparison.Ordinal))
        .ToArray();
    private int previous = -1;
    private SoundPlayer? current;

    internal AdvisorVoices(Action<SoundPlayer>? play)
    {
        this.play = play ?? (player => player.Play());
    }

    internal void Play()
    {
        if (names.Length == 0) throw new InvalidDataException("The advisor voice clips are missing.");
        // Keep the stream alive for asynchronous playback. A second click interrupts the first.
        int next = random.Next(names.Length);
        if (next == previous && names.Length > 1)
            next = (previous + 1 + random.Next(names.Length - 1)) % names.Length;
        Stop();
        var stream = typeof(AdvisorVoices).Assembly.GetManifestResourceStream(names[next])!;
        current = new SoundPlayer(stream);
        current.Load();
        play(current);
        previous = next;
    }

    private void Stop()
    {
        if (current == null) return;
        current.Stop();
        current.Stream?.Dispose();
        current.Dispose();
        current = null;
    }

    protected override void Dispose(bool disposing)
    {
        if (disposing) Stop();
        base.Dispose(disposing);
    }
}
