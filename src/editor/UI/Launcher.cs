using System;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Management;
using System.Windows.Forms;

namespace Bw2.GodsTool;

internal sealed partial class MainForm
{
    private string Preferences => Path.Combine(localRoot, "preferences.txt");

    private void LoadPreferences()
    {
        saveSettingsCheckBox.Checked = true;
        try
        {
            if (!File.Exists(Preferences)) return;
            var prefs = File.ReadAllLines(Preferences);
            saveSettingsCheckBox.Checked = !prefs.Contains("disabled");
            dark = prefs.Contains("dark");
            keyboardMappingCheckBox.Checked = prefs.Contains("hotkeys");
            windowedModeCheckBox.Checked = prefs.Contains("windowed");
            var saved = prefs.FirstOrDefault(s => Path.IsPathRooted(s) && File.Exists(s));
            if (saved != null && GameClient.Supported(saved)) selectedPath = saved;
        }
        catch (Exception e) when (e is IOException || e is UnauthorizedAccessException || e is ArgumentException)
        {
            Notify("Could not read preferences.");
        }
    }

    private void SavePreferences()
    {
        if (!saveSettingsCheckBox.Checked && !File.Exists(Preferences)) return;
        Directory.CreateDirectory(localRoot);
        File.WriteAllLines(Preferences, saveSettingsCheckBox.Checked ? new[] {
            dark ? "dark" : "light", Path.IsPathRooted(selectedPath) ? selectedPath : "",
            keyboardMappingCheckBox.Checked ? "hotkeys" : "", windowedModeCheckBox.Checked ? "windowed" : ""
        } : new[] { "disabled" });
    }

    private void ConfigureLauncher()
    {
        activeDirectoryTextBox.Text = selectedPath;
        defineCustomExeButton.Click += (_, _) => Browse();
        launchButton.Click += (_, _) => Launch();
        profileScreenResComboBox.DropDownStyle = ComboBoxStyle.DropDownList;
        profileScreenResComboBox.DropDown += (_, _) => Guard(LoadModes);
        saveProfileButton.Click += (_, _) => Guard(SaveProfile);
        try { RefreshProfiles(); }
        catch (Exception ex) when (ex is IOException || ex is UnauthorizedAccessException)
        {
            hints.SetToolTip(saveProfileButton, ex.Message);
        }
    }

    private void RefreshProfiles()
    {
        profiles = new GameSettings(gameRoot);
        activeProfileListBox.Items.Clear();
        activeProfileListBox.Items.AddRange(profiles.Profiles());
        activeProfileListBox.SelectedItem = GameSettings.Decode(profiles.Value("DefaultProfile"));
        profileScreenResComboBox.Items.Clear();
        var active = profiles.Value("ScreenW") + " x " + profiles.Value("ScreenH");
        if (active != " x ") profileScreenResComboBox.Items.Add(active);
        foreach (var display in Screen.AllScreens)
        {
            var size = display.Bounds.Width + " x " + display.Bounds.Height;
            if (!profileScreenResComboBox.Items.Contains(size)) profileScreenResComboBox.Items.Add(size);
        }
        profileScreenResComboBox.SelectedItem = active;
    }

    private void LoadModes()
    {
        using var search = new ManagementObjectSearcher("SELECT HorizontalResolution, VerticalResolution FROM CIM_VideoControllerResolution");
        using var results = search.Get();
        foreach (ManagementObject mode in results)
        {
            using (mode)
            {
                var label = mode["HorizontalResolution"] + " x " + mode["VerticalResolution"];
                if (label != " x " && !profileScreenResComboBox.Items.Contains(label)) profileScreenResComboBox.Items.Add(label);
            }
        }
    }

    private void SaveProfile()
    {
        if (client.Connected) { Notify("Close the game before saving profile settings."); return; }
        if (profiles == null) { RefreshProfiles(); return; }
        var parts = profileScreenResComboBox.Text.Split('x');
        int w = 0, h = 0;
        if (parts.Length == 2) { int.TryParse(parts[0], out w); int.TryParse(parts[1], out h); }
        if (activeProfileListBox.SelectedIndex < 0 && w == 0) { Notify("Choose a profile or resolution."); return; }
        try { profiles.Save(activeProfileListBox.SelectedItem as string, w, h); }
        finally { RefreshProfiles(); }
        Notify("Saved. Previous settings are in Settings.ini.bak.");
    }

    private void Browse()
    {
        if (busy || client.Connected) { Notify("Disconnect before choosing a different game."); return; }
        using var picker = new OpenFileDialog { Filter = "Game executable (*.exe)|*.exe", FileName = "white.exe" };
        if (picker.ShowDialog(this) != DialogResult.OK) return;
        Guard(() =>
        {
            if (!GameClient.Supported(picker.FileName)) throw new InvalidDataException("Select a compatible Black & White 2 executable.");
            activeDirectoryTextBox.Text = selectedPath = picker.FileName;

        });
    }

    private void Launch()
    {
        if (busy || client.Connected) { Notify("The game is already connected."); return; }
        Guard(() =>
        {
            if (!Path.IsPathRooted(selectedPath))
            {
                string root = AppDomain.CurrentDomain.BaseDirectory;
                string? found = new[] { Path.Combine(root, "white.exe"), Path.GetFullPath(Path.Combine(root, "..", "white.exe")) }
                    .FirstOrDefault(File.Exists);
                if (found == null) { Browse(); if (!Path.IsPathRooted(selectedPath)) return; }
                else selectedPath = activeDirectoryTextBox.Text = found;
            }
            if (!GameClient.Supported(selectedPath)) throw new InvalidDataException("Unsupported game build.");
            using var game = Process.Start(new ProcessStartInfo(selectedPath)
            {
                WorkingDirectory = Path.GetDirectoryName(selectedPath),
                UseShellExecute = true
            });
            Notify("Load a land, then select Enable Cheats.");
        });
    }

}
