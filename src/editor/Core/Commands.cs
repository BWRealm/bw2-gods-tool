using System;
using System.Globalization;
using System.Linq;
using System.Runtime.InteropServices;

namespace Bw2.GodsTool;

internal enum Feature
{
    PlayerAlignment, Mana, Impressiveness, Tribute, Tribe, Colour, Birth, Influence,
    Roads, FemaleSoldiers, FreeWonders, Mines, Resources, HideBanners, CreatureType,
    Army, MeleeLevel, RangedLevel, SiegeLevel, Land, Lightning, Windowed, Freeze,
    CreatureAlignment, Fatness, Muscle, Size, Hair, Age, Health, Energy, Fear, Anger, Boredom,
    Animation, Action, Spawn, Effect, Rotate, Demolish, Hotkeys, Debug, CrashDumps,
    TownPopulation, Technology, Soldiers, Count
}

internal enum Mode { Empty, Once, Hold, Release }

[StructLayout(LayoutKind.Sequential)]
internal readonly struct Command(Feature id, Mode mode = Mode.Once, int value = 0, int option = 0, int owner = 0, int location = 0)
{
    public readonly Feature Id = id;
    public readonly Mode Mode = mode;
    public readonly int Value = value;
    public readonly int Option = option;
    public readonly int Owner = owner;
    public readonly int Location = location;
}

internal static class Commands
{
    public static Command Army(int type, int level, int size, int owner, int location)
    {
        if (type < 0 || type > 14) throw new ArgumentOutOfRangeException(nameof(type));
        if (type < 10 && (level < 0 || level > 9)) throw new ArgumentOutOfRangeException(nameof(level));
        var unit = type < 10 ? type * 10 + level : 100 + type - 10;
        return new Command(Feature.Army, Mode.Once, unit, type == 14 ? 0 : size, owner, location);
    }

    public static Command Perform(Feature id, int selection, int repeat) =>
        new(id, Mode.Once, selection, repeat);

    public static bool TryEffect(int selection, string scale, string duration, out Command command)
    {
        command = default;
        if (selection < 0 || selection >= Catalog.Effects.Length || scale != "1" ||
            !int.TryParse(duration, NumberStyles.None, CultureInfo.InvariantCulture, out var seconds) ||
            seconds is < 1 or > 60) return false;
        // In the effect slot the option and owner fields carry scale and seconds.
        command = new Command(Feature.Effect, Mode.Once, selection + 1, 1, seconds);
        return true;
    }

    public static bool TryLand(string name, out Command command)
    {
        command = default;
        if (name.Length is < 1 or > 9 || name.Any(c => c < '0' || c > '9')) return false;
        command = new Command(Feature.Land, Mode.Once, int.Parse(name, CultureInfo.InvariantCulture), name.Length);
        return true;
    }
}
