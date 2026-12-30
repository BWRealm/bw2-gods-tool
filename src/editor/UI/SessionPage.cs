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

    private void BuildSession()
    {
        BeginPage("Session");
        try
        {
            if (File.Exists(Preferences))
            {
                var prefs = File.ReadAllLines(Preferences);
                dark = prefs.Contains("dark");
                var saved = prefs.FirstOrDefault(File.Exists);
                if (saved != null && GameClient.Supported(saved)) selectedPath = saved;
            }
        }
        catch (Exception e) when (e is IOException || e is UnauthorizedAccessException)
        {
            Notify("Could not read preferences.");
        }
        exeLabel.Text = selectedPath;
        Heading("Black & White 2   /   Fan Patch");
        Row(exeLabel, ButtonFor("Browse…", Browse, 145));
        connect.Click += async (_, _) =>
        {
            if (client.Connected) { ResetSession(); Poll(); return; }
            busy = true;
            connect.Enabled = false;
            status.Text = "Connecting…";
            try
            {
                await client.ConnectAsync(selectedPath, localRoot);
                Notify("Connected. Load a land or choose an editor page.");
            }
            catch (Exception ex)
            {
                Notify("Connection failed.");
                MessageBox.Show(this, ex.Message, "Game connection", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            }
            finally { busy = false; connect.Enabled = true; Poll(); }
        };
        Row(ButtonFor("Launch game", Launch, 145), connect);
        Heading("Live statistics");
        Row(Caption("Town population", 176), Caption("Technology level", 176), Caption("Soldiers", 176));
        foreach (var label in counters)
        {
            label.Font = new Font(Font.FontFamily, 16, FontStyle.Bold);
            label.Height = 36;
        }
        Row(counters);
        Heading("Before editing");
        Row(Caption("Back up your saves. Some changes persist when you save the game.", 600));
        Row(Caption("Connect after loading a land. Use Disconnect before switching game versions.", 605));
        Row(Caption("The embedded DLL is verified and cached in your local BWRealm folder.", 605));
    }

    private void Browse()
    {
        if (busy || client.Connected) { Notify("Disconnect before choosing a different game."); return; }
        using var picker = new OpenFileDialog { Filter = "Game executable (*.exe)|*.exe", FileName = "white.exe" };
        if (picker.ShowDialog(this) != DialogResult.OK) return;
        Guard(() =>
        {
            if (!GameClient.Supported(picker.FileName)) throw new InvalidDataException("Select a compatible Black & White 2 executable.");
            exeLabel.Text = selectedPath = picker.FileName;
            SavePreferences();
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
                else selectedPath = exeLabel.Text = found;
            }
            if (!GameClient.Supported(selectedPath)) throw new InvalidDataException("Unsupported game build.");
            using var game = Process.Start(new ProcessStartInfo(selectedPath)
            {
                WorkingDirectory = Path.GetDirectoryName(selectedPath), UseShellExecute = true
            });
            Notify("Load a land, then choose Connect.");
        });
    }

    private void SavePreferences()
    {
        Directory.CreateDirectory(localRoot);
        File.WriteAllLines(Preferences, new[] { dark ? "dark" : "light", Path.IsPathRooted(selectedPath) ? selectedPath : "" });
    }

    private void Guard(Action action)
    {
        try { action(); }
        catch (Exception ex) { MessageBox.Show(this, ex.Message, Text, MessageBoxButtons.OK, MessageBoxIcon.Warning); }
    }

    private void BuildProfiles()
    {
        BeginPage("Profiles");
        Heading("Game preferences");
        var profiles = SelectFrom(Array.Empty<string>(), 335);
        var resolution = SelectFrom(Array.Empty<string>(), 335);
        GameSettings? settings = null;
        void RefreshProfiles()
        {
            settings = new GameSettings(gameRoot);
            profiles.Items.Clear();
            profiles.Items.AddRange(settings.Profiles());
            profiles.SelectedItem = GameSettings.Decode(settings.Value("DefaultProfile"));
            resolution.Items.Clear();
            string active = settings.Value("ScreenW") + " x " + settings.Value("ScreenH");
            if (active != " x ") resolution.Items.Add(active);
            foreach (var display in Screen.AllScreens)
            {
                var size = display.Bounds.Width + " x " + display.Bounds.Height;
                if (!resolution.Items.Contains(size)) resolution.Items.Add(size);
            }
            resolution.SelectedItem = active;
        }
        void LoadModes()
        {
            using var search = new ManagementObjectSearcher("SELECT HorizontalResolution, VerticalResolution FROM CIM_VideoControllerResolution");
            using var results = search.Get();
            foreach (ManagementObject mode in results)
            {
                using (mode)
                {
                    var label = mode["HorizontalResolution"] + " x " + mode["VerticalResolution"];
                    if (label != " x " && !resolution.Items.Contains(label)) resolution.Items.Add(label);
                }
            }
        }
        Row(Caption("Default profile", 143), profiles);
        Row(Caption("Screen resolution", 143), resolution);
        Row(ButtonFor("Refresh", () => Guard(RefreshProfiles)), ButtonFor("Find display modes", () => Guard(LoadModes), 169),
            ButtonFor("Save changes", () => Guard(() =>
            {
                if (settings == null || client.Connected) { Notify("Close the game and refresh profiles before saving."); return; }
                var parts = resolution.Text.Split('x');
                int w = 0, h = 0;
                if (parts.Length == 2) { int.TryParse(parts[0], out w); int.TryParse(parts[1], out h); }
                if (profiles.SelectedIndex < 0 && w == 0) { Notify("Choose a profile or resolution."); return; }
                settings.Save(profiles.SelectedItem as string, w, h);
                RefreshProfiles();
                Notify("Saved. Your previous settings are in Settings.ini.bak.");
            }), 150));
        Heading("Save location");
        Row(Caption(gameRoot, 600));
        Row(Caption("Close the game before saving. The editor keeps a backup of Settings.ini.", 610));
        try { RefreshProfiles(); }
        catch (Exception ex) when (ex is IOException || ex is UnauthorizedAccessException)
        {
            Row(Caption("Settings unavailable. Check folder access and choose Refresh.", 610));
        }
    }

    private void BuildHelp()
    {
        BeginPage("Help");
        Heading("Keyboard shortcuts");
        Row(Caption("Enable hotkeys in Options. The game window must have focus.", 600));
        Row(Caption("Left Ctrl + 1–4", 155), Caption("Player alignment, mana, tribe, colour", 450));
        Row(Caption("Left Ctrl + 5–8", 155), Caption("Lightning, influence, births, shaped roads", 450));
        Row(Caption("Left Ctrl + 0", 155), Caption("Toggle windowed mode", 450));
        Row(Caption("Right Ctrl + 1–5", 155), Caption("Creature alignment, fatness, muscle, size, hair", 450));
        Row(Caption("Right Ctrl + 6–9", 155), Caption("Health, fear, anger, boredom", 450));
        Row(Caption("Right Ctrl + 0", 155), Caption("Cycle creature type. Some types require mods.", 450));
        Heading("About");
        Row(Caption("BW2 God's Tool by Egerion   /   An independent BWRealm project", 600));
        Row(ButtonFor("GPL v3", () => License("GPL.txt")), ButtonFor("Microsoft Detours", () => License("Detours.txt"), 176));
    }

    private void License(string name)
    {
        using var reader = new StreamReader(typeof(MainForm).Assembly.GetManifestResourceStream(name)!);
        using var window = new Form { Text = name, Size = new Size(760, 520), StartPosition = FormStartPosition.CenterParent };
        window.Controls.Add(new TextBox { Multiline = true, ReadOnly = true, Dock = DockStyle.Fill, ScrollBars = ScrollBars.Vertical,
            Text = reader.ReadToEnd().Replace("\r\n", "\n").Replace("\n", "\r\n") });
        window.ShowDialog(this);
    }
}
