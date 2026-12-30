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
    private static readonly Color Rail = Color.FromArgb(23, 35, 48);
    private static readonly Color Accent = Color.FromArgb(15, 111, 102);
    private static readonly Color Gold = Color.FromArgb(248, 203, 117);
    private readonly Dictionary<string, (Panel Body, Button Tab)> pages = new();
    private readonly List<Action> refreshStats = new();
    private readonly List<CheckBox> sessionChecks = new();
    private readonly GameClient client = new();
    private readonly Timer timer = new() { Interval = 250 };
    private readonly string gameRoot;
    private readonly string localRoot;
    private readonly Panel body = new() { Dock = DockStyle.Fill };
    private readonly FlowLayoutPanel rail = new() { Dock = DockStyle.Left, Width = 175, BackColor = Rail,
        FlowDirection = FlowDirection.TopDown, WrapContents = false, AutoScroll = true };
    private readonly Label status = new() { AutoSize = false, TextAlign = ContentAlignment.MiddleRight, Dock = DockStyle.Right, Width = 205 };
    private readonly Label title = new() { Dock = DockStyle.Fill, TextAlign = ContentAlignment.MiddleLeft };
    private readonly Label message = new() { Dock = DockStyle.Bottom, Height = 38, TextAlign = ContentAlignment.MiddleLeft,
        Padding = new Padding(24, 0, 8, 0), AutoEllipsis = true };
    private readonly Button connect = ActionButton("Connect", 138);
    private readonly Label exeLabel = Caption("white.exe", 403);
    private readonly Label[] counters = { Caption("—", 176), Caption("—", 176), Caption("—", 176) };
    private string selectedPath = "white.exe";
    private bool busy, live, resetting, dark;
    private int y;
    private Panel page = null!;
    internal IEnumerable<string> PageNames => pages.Keys;

    public MainForm(string gameRoot, string? userRoot = null)
    {
        this.gameRoot = gameRoot;
        localRoot = userRoot ?? Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
            "BWRealm", "GodsTool");
        Text = "BW2 God's Tool";
        Font = new Font("Segoe UI", 10);
        StartPosition = FormStartPosition.CenterScreen;
        AutoScaleDimensions = new SizeF(96, 96);
        AutoScaleMode = AutoScaleMode.Dpi;
        ClientSize = new Size(864, 592);
        MinimumSize = new Size(720, 480);
        SuspendLayout();
        var header = new Panel { Dock = DockStyle.Top, Height = 72, Padding = new Padding(25, 0, 25, 0) };
        title.Font = new Font(Font.FontFamily, 19, FontStyle.Bold);
        header.Controls.Add(title);
        header.Controls.Add(status);
        Controls.Add(body);
        Controls.Add(message);
        Controls.Add(header);
        Controls.Add(rail);
        var brand = new Label { Text = "God's Tool", ForeColor = Color.White, Font = new Font(Font.FontFamily, 17, FontStyle.Bold),
            Margin = new Padding(17, 23, 0, 0), Width = 156, Height = 34 };
        rail.Controls.Add(brand);
        rail.Controls.Add(new Label { Text = "BLACK && WHITE 2", ForeColor = Gold, Font = new Font(Font.FontFamily, 8, FontStyle.Bold),
            Margin = new Padding(20, 0, 0, 23), Width = 145, Height = 21 });
        BuildSession();
        BuildPlayer();
        BuildCreature();
        BuildArmy();
        BuildWorld();
        BuildOptions();
        BuildProfiles();
        BuildHelp();
        rail.Controls.Add(new Label { Text = "v" + Application.ProductVersion.Split('+')[0] + "    /    x86",
            ForeColor = Color.Silver, Width = 148, Margin = new Padding(20, 22, 0, 0) });
        ApplyTheme();
        ShowPage("Session");
        timer.Tick += (_, _) => Poll();
        timer.Start();
        Poll();
        Notify("Start the game, load a land, then connect.");
        ResumeLayout(true);
    }

    protected override void OnFormClosing(FormClosingEventArgs e)
    {
        if (busy) { e.Cancel = true; Notify("Waiting for the game connection to finish."); return; }
        base.OnFormClosing(e);
    }

    protected override void Dispose(bool disposing)
    {
        if (disposing) { timer.Dispose(); client.Dispose(); }
        base.Dispose(disposing);
    }

    private void BeginPage(string name)
    {
        page = new Panel { Dock = DockStyle.Fill, AutoScroll = true, Visible = false, Name = name };
        body.Controls.Add(page);
        var tab = ActionButton("    " + name, 155);
        tab.Height = 42;
        tab.Margin = new Padding(10, 2, 0, 2);
        tab.TextAlign = ContentAlignment.MiddleLeft;
        tab.Click += (_, _) => ShowPage(name);
        rail.Controls.Add(tab);
        pages.Add(name, (page, tab));
        y = 8;
    }

    internal void ShowPage(string name)
    {
        title.Text = name;
        foreach (var pair in pages)
        {
            bool selected = pair.Key == name;
            pair.Value.Body.Visible = selected;
            pair.Value.Tab.BackColor = selected ? Color.FromArgb(44, 69, 83) : Rail;
            pair.Value.Tab.ForeColor = selected ? Gold : Color.FromArgb(220, 229, 235);
        }
        pages[name].Body.BringToFront();
    }

    private static Label Caption(string text, int width) => new()
    {
        Text = text, Width = width, Height = 32, TextAlign = ContentAlignment.MiddleLeft,
        AutoEllipsis = true, UseMnemonic = false
    };

    private static Button ActionButton(string text, int width) => new()
    {
        Text = text, Width = width, Height = 34, BackColor = Accent, ForeColor = Color.White,
        FlatStyle = FlatStyle.Flat, FlatAppearance = { BorderSize = 0 }, Cursor = Cursors.Hand
    };

    private static Button ButtonFor(string text, Action action, int width = 125)
    {
        var button = ActionButton(text, width);
        button.Click += (_, _) => action();
        return button;
    }

    private static ComboBox SelectFrom(string[] names, int width = 220)
    {
        var combo = new ComboBox { Width = width, DropDownStyle = ComboBoxStyle.DropDownList, DropDownWidth = Math.Max(width, 290),
            MaxDropDownItems = 14, IntegralHeight = false, DropDownHeight = 260 };
        combo.Items.AddRange(names);
        if (names.Length > 0) combo.SelectedIndex = 0;
        return combo;
    }

    private static NumericUpDown Number(int min, int max, int value, int width = 100) => new()
    {
        Minimum = min, Maximum = max, Value = value, Width = width, ThousandsSeparator = true
    };

    private void Heading(string text)
    {
        if (y > 8) y += 12;
        var label = Caption(text.ToUpperInvariant(), 610);
        label.Font = new Font(Font.FontFamily, 9, FontStyle.Bold);
        label.Tag = "heading";
        Row(label);
    }

    private void Row(params Control[] controls)
    {
        int x = 26;
        int height = controls.Max(c => c.Height);
        foreach (var control in controls)
        {
            if (string.IsNullOrEmpty(control.AccessibleName))
                control.AccessibleName = string.IsNullOrEmpty(control.Text) || control is ComboBox || control is NumericUpDown
                    ? controls[0].Text : control.Text;
            control.Location = new Point(x, y + (height - control.Height) / 2);
            page.Controls.Add(control);
            x += control.Width + 10;
        }
        y += height + 7;
        page.AutoScrollMinSize = new Size(0, y + 10);
    }

    private void ApplyTheme()
    {
        var surface = dark ? Color.FromArgb(35, 48, 61) : Color.White;
        BackColor = dark ? Rail : Color.FromArgb(240, 245, 245);
        ForeColor = dark ? Color.WhiteSmoke : Rail;
        foreach (var item in pages.Values)
        {
            item.Body.BackColor = surface;
            foreach (Control child in item.Body.Controls)
            {
                if (child.Tag as string == "heading") child.ForeColor = dark ? Gold : Accent;
                if (child is TextBoxBase || child is ComboBox || child is NumericUpDown)
                {
                    child.BackColor = dark ? Rail : Color.White;
                    child.ForeColor = ForeColor;
                }
            }
        }
    }

    private void Notify(string text) => message.Text = text;

    private void Poll()
    {
        if (busy) return;
        var connected = client.Connected;
        if (!connected && connect.Text == "Disconnect") ResetSession();
        live = connected && client.Read();
        status.Text = live ? "●   In game" : connected ? "●   Waiting for a land" : "○   Disconnected";
        status.ForeColor = live ? (dark ? Color.Turquoise : Accent) : (dark ? Gold : Color.FromArgb(89, 103, 119));
        connect.Text = connected ? "Disconnect" : "Connect";
        for (int i = 0; i < counters.Length; i++)
            counters[i].Text = live ? client.Stats[(int)Feature.TownPopulation + i].ToString("N0") : "—";
        if (live) foreach (var update in refreshStats) update();
    }

    private bool Send(Command command)
    {
        if (resetting) return false;
        if (live && client.Send(command))
        {
            Notify("Sent to game   /   " + command.Id);
            return true;
        }
        Notify("Connect to a running land on the Session page first.");
        return false;
    }

    private void ResetSession()
    {
        client.Disconnect();
        resetting = true;
        foreach (var check in sessionChecks) check.Checked = false;
        resetting = false;
        live = false;
        connect.Text = "Connect";
        Notify("Disconnected. Session locks have been cleared.");
    }
}
