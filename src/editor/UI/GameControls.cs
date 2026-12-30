using System;
using System.Linq;
using System.Windows.Forms;

namespace Bw2.GodsTool;

internal sealed partial class MainForm
{
    private void Slider(Feature id, TrackBar bar, CheckBox hold)
    {
        sessionChecks.Add(hold);
        hold.AccessibleName = "Lock " + id;
        hints.SetToolTip(hold, hold.AccessibleName);
        bar.AccessibleName = id.ToString();
        void UpdateValue(int n)
        {
            bar.Value = Math.Max(bar.Minimum, Math.Min(bar.Maximum, n));
            hints.SetToolTip(bar, id + "   " + bar.Value);
        }
        bar.Scroll += (_, _) =>
        {
            UpdateValue(bar.Value);
            Send(new Command(id, hold.Checked ? Mode.Hold : Mode.Once, bar.Value));
        };
        hold.Click += (_, _) =>
        {
            if (!Send(new Command(id, hold.Checked ? Mode.Hold : Mode.Release, bar.Value)))
                hold.Checked = !hold.Checked;
        };
        refreshStats.Add(() =>
        {
            if (!bar.Capture && !hold.Checked && client.Stats[(int)id] != bar.Value)
                UpdateValue(client.Stats[(int)id]);
        });
    }

    private void Toggle(Feature id, CheckBox box)
    {
        sessionChecks.Add(box);
        box.Click += (_, _) =>
        {
            if (!Send(new Command(id, box.Checked ? Mode.Hold : Mode.Release))) box.Checked = !box.Checked;
        };
    }

    private void Selection(Feature id, ComboBox list, string? warning = null)
    {
        list.SelectionChangeCommitted += (_, _) =>
        {
            if (list.SelectedIndex < 0) return;
            if (live && warning != null && (id != Feature.Tribe || list.SelectedIndex == 2) &&
                MessageBox.Show(this, warning, Text, MessageBoxButtons.OKCancel, MessageBoxIcon.Warning) != DialogResult.OK) return;
            Send(new Command(id, value: list.SelectedIndex));
        };
    }

    private void BindGameControls()
    {
        Slider(Feature.PlayerAlignment, playerAlignmentTrackBar, playerAlignmentCheckBox);
        Slider(Feature.Mana, manaTrackBar, manaCheckBox);
        Slider(Feature.Impressiveness, impressTrackBar, impressCheckBox);
        Slider(Feature.CreatureAlignment, creatureAlignmentTrackBar, creatureAlignmentCheckBox);
        Slider(Feature.Fatness, creatureFatnessTrackBar, creatureFatnessCheckBox);
        Slider(Feature.Muscle, creatureStrengthTrackBar, creatureMuscleCheckBox);
        Slider(Feature.Size, creatureSizeTrackBar, creatureSizeCheckBox);
        Slider(Feature.Hair, creatureHairTrackBar, creatureHairCheckBox);
        Slider(Feature.Age, creatureAgeTrackBar, creatureAgeCheckBox);
        Slider(Feature.Health, creatureHealthTrackBar, creatureHealthCheckBox);
        Slider(Feature.Energy, creatureEnergyTrackBar, creatureEnergyCheckBox);
        Slider(Feature.Fear, creatureFearTrackBar, creatureFearCheckBox);
        Slider(Feature.Anger, creatureAngerTrackBar, creatureAngerCheckBox);
        Slider(Feature.Boredom, creatureBoredomTrackBar, creatureBoredomCheckBox);
        Toggle(Feature.Influence, influenceCheckBox);
        Toggle(Feature.Birth, birthCheckBox);
        Toggle(Feature.Roads, streetCheckBox);
        Toggle(Feature.FemaleSoldiers, femaleSoldiersCheckBox);
        Toggle(Feature.FreeWonders, wonderCheckBox);
        Toggle(Feature.Mines, mineResourceCheckBox);
        Toggle(Feature.Resources, resourcePileCheckBox);
        Toggle(Feature.Lightning, thorPowerCheckBox);
        Toggle(Feature.Freeze, freezeTimeCheckBox);
        Toggle(Feature.HideBanners, hideBannersCheckBox);
        keyboardMappingCheckBox.Click += (_, _) =>
        {
            if (live) Send(new Command(Feature.Hotkeys, keyboardMappingCheckBox.Checked ? Mode.Hold : Mode.Release));
        };
        windowedModeCheckBox.Click += (_, _) =>
        {
            if (live) Send(new Command(Feature.Windowed, value: windowedModeCheckBox.Checked ? 1 : 0));
        };
        crashDumpsCheckBox.Click += (_, _) =>
        {
            if (crashDumpsCheckBox.Checked && live) Send(new Command(Feature.CrashDumps));
        };
        Selection(Feature.Tribe, tribeTypeComboBox, "The Egyptian tribe has incomplete assets. Continue?");
        Selection(Feature.Colour, playerColourComboBox);
        Selection(Feature.CreatureType, creatureChangerComboBox,
            "This replaces or removes your current creature. Turtle and Zombie Ape require mods. Continue?");
        Selection(Feature.MeleeLevel, globalMeleeLevelComboBox);
        Selection(Feature.RangedLevel, globalRangedLevelComboBox);
        Selection(Feature.SiegeLevel, globalSiegeLevelComboBox);
        tributeTextBox.MaxLength = 10;
        tributeIncrementButton.Click += (_, _) => Tribute(1);
        tributeDecrementButton.Click += (_, _) => Tribute(-1);
        creatureActionButton.Click += (_, _) => Perform(Feature.Action, creatureActionComboBox, creatureActionDurationComboBox);
        creatureAnimationButton.Click += (_, _) => Perform(Feature.Animation, creatureAnimationComboBox, creatureAnimationDurationComboBox);
        armyTypeComboBox.SelectedIndexChanged += (_, _) =>
        {
            armyLevelComboBox.Enabled = armyTypeComboBox.SelectedIndex < 10;
            armySizeComboBox.Enabled = armyTypeComboBox.SelectedIndex != 14;
        };
        createArmyButton.Click += (_, _) => CreateArmy();
        landNameTextBox.MaxLength = 9;
        loadCustomLandButton.Click += (_, _) =>
        {
            if (!Commands.TryLand(landNameTextBox.Text, out var cmd)) { Notify("Enter a land number using 1–9 digits."); return; }
            if (!live || MessageBox.Show(this, "Load Land" + landNameTextBox.Text + ".bwe? Unsaved progress may be lost.",
                "Sandbox", MessageBoxButtons.OKCancel, MessageBoxIcon.Warning) == DialogResult.OK) Send(cmd);
        };
        BindEntities();
        foreach (var list in Controls.OfType<ComboBox>())
        {
            list.DropDownWidth = Math.Max(list.Width, 255);
            list.AutoCompleteSource = AutoCompleteSource.ListItems;
            list.AutoCompleteMode = AutoCompleteMode.SuggestAppend;
        }
    }

    private void Tribute(int sign)
    {
        if (!int.TryParse(tributeTextBox.Text, out int amount) || amount < 1 || amount > 1000000000)
        {
            Notify("Enter a tribute amount between 1 and 1,000,000,000.");
            return;
        }
        Send(new Command(Feature.Tribute, value: sign * amount));
    }

    private void Perform(Feature feature, ComboBox selection, ComboBox duration)
    {
        if (selection.SelectedIndex < 0) { Notify("Choose an animation or action first."); return; }
        var count = int.TryParse(duration.SelectedItem as string, out var n) ? n : 1;
        Send(Commands.Perform(feature, selection.SelectedIndex, count));
    }

    private void CreateArmy()
    {
        var type = armyTypeComboBox.SelectedIndex;
        var level = armyLevelComboBox.SelectedIndex;
        var owner = armyOwnerComboBox.SelectedIndex;
        var location = armyGenerationPointComboBox.SelectedIndex;
        int.TryParse(armySizeComboBox.SelectedItem as string, out int size);
        if (type < 0 || owner < 0 || location < 0 || type < 10 && level < 0 || type < 14 && size < 1)
        {
            Notify("Complete the army selections first.");
            return;
        }
        Send(Commands.Army(type, level, size, owner, location));
    }

    private void BindEntities()
    {
        var kinds = new[] { 2, 4, 5, 12 };
        entityTypeComboBox.Items.AddRange(new[] { "Abode", "Villager", "Villager child", "Creature" });
        entityTypeComboBox.SelectedIndexChanged += (_, _) =>
        {
            int type = entityTypeComboBox.SelectedIndex;
            entityGenusComboBox.Items.Clear();
            entityGenusComboBox.Items.AddRange(type switch { 0 => Catalog.Buildings, 3 => Catalog.Creatures, _ => Catalog.Villagers });
            entityGenusComboBox.SelectedIndex = 0;
            entityOwnerComboBox.Enabled = type != 3;
        };
        entityTypeComboBox.SelectedIndex = 0;
        entityCreateButton.Click += (_, _) =>
        {
            int type = entityTypeComboBox.SelectedIndex;
            int owner = entityOwnerComboBox.Enabled ? entityOwnerComboBox.SelectedIndex : 0;
            if (type < 0 || entityGenusComboBox.SelectedIndex < 0 || owner < 0)
            {
                Notify("Complete the object selections first.");
                return;
            }
            Send(new Command(Feature.Spawn, Mode.Once, kinds[type], entityGenusComboBox.SelectedIndex, owner));
        };
        visualEffectTypeComboBox.Items.AddRange(Catalog.Effects);
        visualEffectDurationComboBox.Items.AddRange(new[] { "1", "2", "10", "15", "30", "60" });
        visualEffectScaleComboBox.SelectedIndex = visualEffectDurationComboBox.SelectedIndex = 0;
        visualEffectScaleComboBox.AccessibleName = "Effect scale";
        visualEffectDurationComboBox.AccessibleName = "Duration in seconds";
        hints.SetToolTip(visualEffectScaleComboBox, "Effect scale. Only 1 is supported.");
        hints.SetToolTip(visualEffectDurationComboBox, "Duration in seconds (1–60)");
        createVisualEffectButton.Click += (_, _) =>
        {
            if (!Commands.TryEffect(visualEffectTypeComboBox.SelectedIndex, visualEffectScaleComboBox.Text,
                visualEffectDurationComboBox.Text, out var effect))
            {
                Notify("Choose an effect, scale 1 and a duration from 1 to 60 seconds.");
                return;
            }
            Send(effect);
        };
        var edits = abodeRotateDeleteCheckedListBox;
        edits.ItemCheck += (_, e) =>
        {
            if (resetting) return;
            bool enabled = e.NewValue == CheckState.Checked;
            var id = e.Index == 0 ? Feature.Rotate : Feature.Demolish;
            if (!Send(new Command(id, enabled ? Mode.Hold : Mode.Release))) { e.NewValue = e.CurrentValue; return; }
            if (enabled)
            {
                resetting = true;
                edits.SetItemChecked(1 - e.Index, false);
                resetting = false;
            }
        };
    }
}
