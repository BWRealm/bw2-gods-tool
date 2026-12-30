using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Windows.Forms;

namespace Bw2.GodsTool;

internal sealed partial class MainForm : Form
{
    private readonly Artwork artwork = new();
    private readonly GameClient client = new();
    private readonly string gameRoot;
    private readonly string localRoot;
    private readonly List<CheckBox> sessionChecks = new();
    private readonly List<Action> refreshStats = new();
    private string selectedPath = "white.exe";
    private bool dark, busy, live, resetting, configured;
    private bool wasConnected;
    private GameSettings? profiles;
    private Form? diagnostics;

    internal MainForm(string gameRoot, string? userRoot = null)
    {
        this.gameRoot = gameRoot;
        localRoot = userRoot ?? Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
            "BWRealm", "GodsTool");
        InitializeComponent();
        // Recover margin space at 1024x768 without shrinking text or slider travel.
        int Pixel(int designUnits) => (int)Math.Round(designUnits * sidePanel.Width / 348.0);
        foreach (Control c in Controls)
        {
            if (c == sidePanel || c == statusPanel || c == gameControlsLabel) continue;
            if (c.Left >= Pixel(930)) c.Left -= Pixel(68);
            else if (c.Left >= Pixel(370)) c.Left -= Pixel(24);
        }
        statusPanel.Width = Pixel(1146);
        connectionLabel.Left -= Pixel(89);
        connectionPictureBox.Left -= Pixel(89);
        twoEdgePictureBox.Left -= Pixel(89);
        DoubleBuffered = true;
        // Decorative shadows belong behind their controls, also during PrintWindow.
        connectionCorner.Hide();
        twoEdgePictureBox.Hide();
        sidePanel.Paint += (_, e) => e.Graphics.DrawImage(artwork.Get("Corner"), connectionCorner.Bounds);
        statusPanel.Paint += (_, e) => e.Graphics.DrawImage(artwork.Get("Edge"), twoEdgePictureBox.Bounds);
        MinimumSize = new Size(600, 420);
        Text = "Black and White 2 - God's Tool";
        editorVersionLabel.Text = "v" + Application.ProductVersion.Split('+')[0];
        notificationLabel.LinkBehavior = LinkBehavior.NeverUnderline;
        notificationLabel.LinkColor = Color.Black;
        notificationLabel.LinkArea = new LinkArea(0, 0);
        EnableMenus();
        LoadPreferences();
        SetTheme(dark);
        ConfigureLauncher();
        BindGameControls();
        enableCheatsCheckBox.Click += async (_, _) =>
        {
            if (!enableCheatsCheckBox.Checked) { ResetSession(); Poll(); return; }
            busy = true;
            enableCheatsCheckBox.Enabled = false;
            connectionLabel.Text = "Connecting...";
            try
            {
                await client.ConnectAsync(selectedPath, localRoot);
                wasConnected = true;
                Notify("Connected. Load a land to edit.");
            }
            catch (Exception ex)
            {
                enableCheatsCheckBox.Checked = false;
                Notify("Could not connect to the game.");
                MessageBox.Show(this, ex.Message, "Game connection", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            }
            finally { busy = false; enableCheatsCheckBox.Enabled = true; Poll(); }
        };
        var timer = new Timer(components) { Interval = 250 };
        timer.Tick += (_, _) => Poll();
        timer.Start();
        Poll();
        Notify("Load a land, then select Enable Cheats.");
    }

    protected override void OnLoad(EventArgs e)
    {
        base.OnLoad(e);
        FitLayout(Screen.FromControl(this).WorkingArea.Size);
        CenterToScreen();
    }

    internal void FitLayout(Size workingArea)
    {
        // The archived designer used 144 DPI. Measure its scaled controls after
        // WinForms has applied the current font and DPI, including the footer.
        AutoScrollPosition = Point.Empty;
        AutoScroll = false;
        var chrome = SizeFromClientSize(Size.Empty);
        var width = Math.Max(statusPanel.Right, createVisualEffectButton.Right) + 2;
        var height = Math.Max(sidePanel.Bottom, statusPanel.Bottom) + 2;
        Size = new Size(Math.Min(width + chrome.Width, workingArea.Width),
            Math.Min(height + chrome.Height, workingArea.Height));
        AutoScroll = true;
    }

    protected override void OnFormClosing(FormClosingEventArgs e)
    {
        if (busy) { e.Cancel = true; Notify("Waiting for the game connection to finish."); return; }
        base.OnFormClosing(e);
        if (!e.Cancel) Guard(SavePreferences);
    }

    private void EnableMenus()
    {
        void Menu(Panel? selected)
        {
            foreach (var p in new[] { filePanel, optionsPanel, helpPanel })
            {
                p.Visible = p == selected && !p.Visible;
                if (p.Visible) p.BringToFront();
            }
        }
        fileButton.Click += (_, _) => Menu(filePanel);
        optionsButton.Click += (_, _) => Menu(optionsPanel);
        helpButton.Click += (_, _) => Menu(helpPanel);
        exitButton.Click += (_, _) => Close();
        darkModeButton.Click += (_, _) => { SetTheme(!dark); Menu(null); };
        aboutButton.Click += (_, _) => { Menu(null); ShowAbout(); };
        keyMapButton.Click += (_, _) => { Menu(null); ShowShortcuts(); };
        advisorsPictureBox.Click += (_, _) => ShowShortcuts();
        siteLinkLabel.LinkClicked += (_, _) => Open("https://bwrealm.net/");
        websitePicture.Click += (_, _) => Open("https://bwrealm.net/");
        discordPicture.Click += (_, _) => Open("https://discord.gg/EtmRWXCWf3");
        youtubePicture.Click += (_, _) => Open("https://www.youtube.com/results?search_query=BWRealm+Egerion");
        foreach (var picture in new[] { advisorsPictureBox, websitePicture, discordPicture, youtubePicture })
            picture.Cursor = Cursors.Hand;
        hints.SetToolTip(advisorsPictureBox, "Hotkey map");
        debugModeCheckBox.Click += (_, _) => ToggleDiagnostics();
    }

    internal void SetTheme(bool enabled)
    {
        dark = enabled;
        BackColor = enabled ? Color.FromArgb(46, 50, 62) : Color.FromArgb(240, 240, 240);
        foreach (Control c in Controls)
            if (c is Label || c is CheckBox) c.ForeColor = enabled ? Color.White : Color.Black;
        darkModeButton.Text = enabled ? "Light Theme" : "Dark Theme";
    }

    private void Notify(string text) => notificationLabel.Text = text;

    private void Poll()
    {
        if (busy) return;
        bool connected = client.Connected;
        if (!connected && wasConnected) ResetSession();
        live = connected && client.Read();
        connectionLabel.Text = live ? "In game" : connected ? "Waiting for land" : "Disconnected";
        cheatStatePictureBox.Image = artwork.Get(connected ? "Active" : "Inactive");
        connectionPictureBox.Image = artwork.Get(connected ? "Connected" : "Offline");
        string Stat(Feature id) => live ? client.Stats[(int)id].ToString() : "N/A";
        townPopulationTextBox.Text = Stat(Feature.TownPopulation);
        townTechLevelTextBox.Text = Stat(Feature.Technology);
        armyPopulationTextBox.Text = Stat(Feature.Soldiers);
        if (diagnostics != null)
            diagnostics.Controls[0].Text = connectionLabel.Text + Environment.NewLine + string.Join(Environment.NewLine,
                Enum.GetValues(typeof(Feature)).Cast<Feature>().Where(id => id <= Feature.Impressiveness ||
                    (id >= Feature.CreatureAlignment && id <= Feature.Boredom) || id >= Feature.TownPopulation && id < Feature.Count)
                    .Select(id => id.ToString().PadRight(22) + Stat(id)));
        if (!live) return;
        if (!configured)
        {
            configured = true;
            if (keyboardMappingCheckBox.Checked) Send(new Command(Feature.Hotkeys, Mode.Hold));
            if (windowedModeCheckBox.Checked) Send(new Command(Feature.Windowed, value: 1));
            if (crashDumpsCheckBox.Checked) Send(new Command(Feature.CrashDumps));
            Notify("Game controls active.");
        }
        foreach (var update in refreshStats) update();
    }

    private bool Send(Command command)
    {
        if (resetting) return false;
        if (live && client.Send(command))
        {
            Notify("Sent to game   /   " + command.Id);
            return true;
        }
        Notify(live ? "Check the selected values." : "Load a land and enable cheats first.");
        return false;
    }

    private void ResetSession()
    {
        client.Disconnect();
        resetting = true;
        enableCheatsCheckBox.Checked = false;
        foreach (var check in sessionChecks) check.Checked = false;
        for (int i = 0; i < abodeRotateDeleteCheckedListBox.Items.Count; ++i)
            abodeRotateDeleteCheckedListBox.SetItemChecked(i, false);
        wasConnected = resetting = live = configured = false;
        Notify("Disconnected. Session locks cleared.");
    }

    private void Guard(Action action)
    {
        try { action(); }
        catch (Exception ex) { MessageBox.Show(this, ex.Message, Text, MessageBoxButtons.OK, MessageBoxIcon.Warning); }
    }

    private void Open(string address) => Guard(() => Process.Start(new ProcessStartInfo(address) { UseShellExecute = true })?.Dispose());
}
