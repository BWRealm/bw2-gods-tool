using System;
using System.Linq;
using System.Windows.Forms;

namespace Bw2.GodsTool;

internal sealed partial class MainForm
{
    private static ComboBox OwnerSelector() => SelectFrom(new[] { "Player", "AI 1", "AI 2", "AI 3", "AI 4" }, 116);

    private void Slider(string name, Feature id, int min = 0, int max = 100)
    {
        var bar = new TrackBar { Minimum = min, Maximum = max, Value = Math.Max(0, min), Width = 267,
            TickStyle = TickStyle.None, AutoSize = false, Height = 28, LargeChange = Math.Max(1, max / 20) };
        var value = Number(min, max, bar.Value, 104);
        var hold = Toggle("Lock", id, () => bar.Value, 80);
        hold.AccessibleName = "Lock " + name;
        bool updating = false;
        void Sync(int n, bool send)
        {
            updating = true;
            bar.Value = Math.Max(min, Math.Min(max, n));
            value.Value = bar.Value;
            updating = false;
            if (send) Send(new Command(id, hold.Checked ? Mode.Hold : Mode.Once, bar.Value));
        }
        bar.Scroll += (_, _) => Sync(bar.Value, true);
        value.ValueChanged += (_, _) => { if (!updating) Sync((int)value.Value, true); };
        refreshStats.Add(() =>
        {
            if (!value.ContainsFocus && !bar.Capture && !hold.Checked) Sync(client.Stats[(int)id], false);
        });
        Row(Caption(name, 129), bar, value, hold);
    }

    private CheckBox Toggle(string text, Feature id, Func<int>? amount = null, int width = 279)
    {
        var box = new CheckBox { Text = text, Width = width, Height = 30 };
        sessionChecks.Add(box);
        box.Click += (_, _) =>
        {
            var mode = box.Checked ? Mode.Hold : Mode.Release;
            if (!Send(new Command(id, mode, amount?.Invoke() ?? 0))) box.Checked = !box.Checked;
        };
        return box;
    }

    private void Choose(string label, Feature id, string[] values, string? warning = null, params int[] warnAt)
    {
        var selector = SelectFrom(values, 270);
        Row(Caption(label, 145), selector, ButtonFor("Apply", () =>
        {
            if (live && warning != null && warnAt.Contains(selector.SelectedIndex) &&
                MessageBox.Show(this, warning, label, MessageBoxButtons.OKCancel, MessageBoxIcon.Warning) != DialogResult.OK) return;
            Send(new Command(id, value: selector.SelectedIndex));
        }));
    }

    private void BuildPlayer()
    {
        BeginPage("Player");
        Heading("Live values");
        Slider("Alignment", Feature.PlayerAlignment, -100);
        Slider("Mana", Feature.Mana, 0, 50000);
        Slider("Impressiveness", Feature.Impressiveness, 0, 100000);
        Heading("Player settings");
        Choose("Tribe", Feature.Tribe, new[] { "Aztec", "Japanese", "Egyptian", "Greek", "Norse" },
            "The Egyptian tribe has incomplete assets. Continue?", 2);
        Choose("Colour", Feature.Colour, new[] { "Green", "Red", "Purple", "Sky blue" });
        var amount = Number(1, 1000000000, 1000, 150);
        Row(Caption("Tribute", 145), amount,
            ButtonFor("Add", () => Send(new Command(Feature.Tribute, value: (int)amount.Value)), 110),
            ButtonFor("Remove", () => Send(new Command(Feature.Tribute, value: -(int)amount.Value))));
    }

    private void BuildCreature()
    {
        BeginPage("Creature");
        Heading("Physical attributes");
        Slider("Alignment", Feature.CreatureAlignment, -100);
        Slider("Fatness", Feature.Fatness);
        Slider("Muscle", Feature.Muscle);
        Slider("Size", Feature.Size, 35);
        Slider("Hair length", Feature.Hair, 0, 300);
        Slider("Age", Feature.Age);
        Slider("Health", Feature.Health);
        Slider("Energy", Feature.Energy);
        Heading("Emotions");
        Slider("Fear", Feature.Fear);
        Slider("Anger", Feature.Anger);
        Slider("Boredom", Feature.Boredom);
        Heading("Creature type and behaviour");
        Choose("Change type", Feature.CreatureType, new[] { "Ape", "Cow", "Tiger", "Wolf", "Lion", "Gorilla",
            "Turtle (mod)", "Zombie ape (mod)", "Jaguar", "Remove creature" },
            "This can remove your current creature. Modded types require matching assets. Continue?", 0, 1, 2, 3, 4, 5, 6, 7, 8, 9);
        foreach (var id in new[] { Feature.Animation, Feature.Action })
        {
            var list = SelectFrom(id == Feature.Action ? Catalog.Actions : Catalog.Animations, 262);
            var repeat = Number(1, 30, 1, 65);
            Row(Caption(id.ToString(), 99), list, Caption("Repeat", 58), repeat,
                ButtonFor("Run", () => Send(Commands.Perform(id, list.SelectedIndex, (int)repeat.Value)), 77));
        }
    }

    private void BuildArmy()
    {
        BeginPage("Army");
        Heading("Create a platoon");
        var type = SelectFrom(new[] { "Aztec melee", "Aztec ranged", "Japanese melee", "Japanese ranged",
            "Egyptian melee", "Egyptian ranged", "Greek melee", "Greek ranged", "Norse melee", "Norse ranged",
            "Skeleton melee", "Marauder", "Seven samurai", "Monks", "Siege weapon" });
        var size = Number(1, 150, 30);
        var level = Number(1, 10, 1);
        var owner = OwnerSelector();
        var location = SelectFrom(new[] { "Town", "Under hand" }, 150);
        type.SelectedIndexChanged += (_, _) => { size.Enabled = type.SelectedIndex != 14; level.Enabled = type.SelectedIndex < 10; };
        Row(Caption("Unit", 118), type, Caption("Owner", 68), owner);
        Row(Caption("Level", 118), level, Caption("Size", 58), size);
        Row(Caption("Location", 118), location, ButtonFor("Create platoon", () =>
            Send(Commands.Army(type.SelectedIndex, (int)level.Value - 1, (int)size.Value, owner.SelectedIndex, location.SelectedIndex)), 164));
        Heading("Starting levels");
        var levels = Enumerable.Range(1, 10).Select(n => "Level " + n).ToArray();
        Choose("Melee", Feature.MeleeLevel, levels);
        Choose("Ranged", Feature.RangedLevel, levels);
        Choose("Siege", Feature.SiegeLevel, levels);
    }

    private void BuildWorld()
    {
        BeginPage("World");
        Heading("Create under the hand");
        var types = SelectFrom(new[] { "Building", "Villager", "Villager child", "Creature" }, 169);
        var owner = OwnerSelector();
        var details = SelectFrom(Catalog.Buildings, 345);
        types.SelectedIndexChanged += (_, _) =>
        {
            details.Items.Clear();
            details.Items.AddRange(types.SelectedIndex switch { 0 => Catalog.Buildings, 3 => Catalog.Creatures, _ => Catalog.Villagers });
            details.SelectedIndex = 0;
            owner.Enabled = types.SelectedIndex != 3;
        };
        Row(Caption("Type", 110), types, Caption("Owner", 70), owner);
        Row(Caption("Variant", 110), details, ButtonFor("Create", () =>
        {
            int kind = new[] { 2, 4, 5, 12 }[types.SelectedIndex];
            Send(new Command(Feature.Spawn, Mode.Once, kind, details.SelectedIndex, owner.Enabled ? owner.SelectedIndex : 0));
        }));
        var rotate = Toggle("Rotate building", Feature.Rotate);
        var remove = Toggle("Demolish building", Feature.Demolish);
        rotate.Click += (_, _) => { if (rotate.Checked) remove.Checked = false; };
        remove.Click += (_, _) => { if (remove.Checked) rotate.Checked = false; };
        Row(rotate, remove);
        Heading("Visual effect");
        var effect = SelectFrom(Catalog.Effects, 345);
        var seconds = Number(1, 60, 5);
        Row(Caption("Effect", 110), effect);
        Row(Caption("Seconds", 110), seconds, ButtonFor("Play effect", () =>
            Send(new Command(Feature.Effect, Mode.Once, effect.SelectedIndex + 1, 1, (int)seconds.Value))));
        Heading("Playground");
        var land = new TextBox { MaxLength = 9, Width = 140 };
        Row(Caption("Land number", 110), land, ButtonFor("Load land", () =>
        {
            if (!Commands.TryLand(land.Text, out var cmd)) { Notify("Enter a land number using 1–9 digits."); return; }
            if (!live || MessageBox.Show(this, "Load Land" + land.Text + ".bwe? Unsaved progress may be lost.", "Playground",
                MessageBoxButtons.OKCancel, MessageBoxIcon.Warning) == DialogResult.OK) Send(cmd);
        }));
    }

    private void BuildOptions()
    {
        BeginPage("Options");
        Heading("Game rules");
        Row(Toggle("Constant births", Feature.Birth), Toggle("Global influence", Feature.Influence));
        Row(Toggle("Shaped roads", Feature.Roads), Toggle("Female soldiers", Feature.FemaleSoldiers));
        Row(Toggle("Instant wonders", Feature.FreeWonders), Toggle("Bottomless mines", Feature.Mines));
        Row(Toggle("Infinite resource piles", Feature.Resources), Toggle("Hide banners", Feature.HideBanners));
        Row(Toggle("Freeze time", Feature.Freeze), Toggle("Lightning   /   Shift + click", Feature.Lightning));
        Heading("Game window and input");
        Row(Toggle("Keyboard shortcuts", Feature.Hotkeys), ButtonFor("Windowed", () => Send(new Command(Feature.Windowed, value: 1))),
            ButtonFor("Full screen", () => Send(new Command(Feature.Windowed, value: 0))));
        Row(ButtonFor("Enable crash dumps", () => Send(new Command(Feature.CrashDumps)), 205),
            Caption("Game diagnostics may contain private data.", 380));
        Heading("Appearance");
        var theme = new CheckBox { Checked = dark, Text = "Dark theme", Width = 210, Height = 32 };
        theme.Click += (_, _) => { dark = theme.Checked; ApplyTheme(); Guard(SavePreferences); };
        Row(theme);
    }
}
