using System;
using System.Drawing;
using System.IO;
using System.Windows.Forms;

namespace Bw2.GodsTool;

internal sealed partial class MainForm
{
    private void ShowAbout()
    {
        using var about = new Form
        {
            Text = "About God's Tool",
            Icon = Icon,
            Size = new Size(675, 455),
            StartPosition = FormStartPosition.CenterParent
        };
        var tabs = new TabControl { Dock = DockStyle.Fill };
        about.Controls.Add(tabs);
        foreach (var resource in new[] { "GPL.txt", "Detours.txt" })
        {
            using var reader = new StreamReader(typeof(MainForm).Assembly.GetManifestResourceStream(resource)!);
            var page = new TabPage(resource == "GPL.txt" ? "God's Tool   /   GPL v3" : "Microsoft Detours");
            tabs.TabPages.Add(page);
            page.Controls.Add(new TextBox
            {
                Multiline = true,
                ReadOnly = true,
                Dock = DockStyle.Fill,
                ScrollBars = ScrollBars.Vertical,
                Text = reader.ReadToEnd().Replace("\r\n", "\n").Replace("\n", "\r\n")
            });
        }
        about.Controls.Add(new Label
        {
            Text = "BW2 God's Tool by Egerion   •   " + editorVersionLabel.Text +
            "   •   BWRealm",
            Height = 43,
            TextAlign = ContentAlignment.MiddleCenter,
            Dock = DockStyle.Top
        });
        about.ShowDialog(this);
    }

    private void ShowShortcuts()
    {
        using var window = new Form
        {
            Text = "Hotkey Sheet",
            Icon = Icon,
            ClientSize = new Size(520, 640),
            StartPosition = FormStartPosition.CenterParent
        };
        window.Controls.Add(new PictureBox
        {
            Image = artwork.Get("Shortcuts"),
            SizeMode = PictureBoxSizeMode.Zoom,
            Dock = DockStyle.Fill,
            BackColor = Color.FromArgb(222, 230, 239)
        });
        window.Controls.Add(new Label
        {
            Text = "Use the number row or keypad while the game has focus.",
            Dock = DockStyle.Bottom,
            Height = 28,
            TextAlign = ContentAlignment.MiddleCenter
        });
        window.ShowDialog(this);
    }

    private void ToggleDiagnostics()
    {
        if (!debugModeCheckBox.Checked) { diagnostics?.Close(); return; }
        diagnostics = new Form { Text = "God's Tool — Debug Panel", Icon = Icon, ClientSize = new Size(355, 410) };
        diagnostics.Controls.Add(new Label
        {
            Dock = DockStyle.Fill,
            Font = new Font(FontFamily.GenericMonospace, 10),
            BackColor = Color.FromArgb(24, 25, 28),
            ForeColor = Color.White,
            Padding = new Padding(12)
        });
        diagnostics.FormClosed += (_, _) => { diagnostics = null; debugModeCheckBox.Checked = false; };
        diagnostics.Show(this);
        Poll();
    }
}
