#if NETFRAMEWORK
using System;
using System.Collections.Generic;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Media;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Threading;
using System.Windows.Forms;
using NUnit.Framework;

namespace Bw2.GodsTool.Tests;

[TestFixture, Apartment(ApartmentState.STA)]
public class EditorRegressionTests
{
    [Test]
    public void EditorIncludesExactlyTheEightPlayableAdvisorLines()
    {
        var assembly = typeof(MainForm).Assembly;
        var clips = assembly.GetManifestResourceNames().Where(n => n.EndsWith(".wav")).ToArray();
        Assert.That(clips, Is.EquivalentTo(new[]
        {
            "Advisors.BW2T_HELP_TEXT_EVIL_INTERRUPTION_14.wav",
            "Advisors.BW2T_HELP_TEXT_GUIDANCE_BATTLE_ALERT_WINNING_EA_02.wav",
            "Advisors.BW2T_HELP_TEXT_GUIDANCE_BATTLE_ALERT_WINNING_EA_08.wav",
            "Advisors.BW2T_HELP_TEXT_GUIDANCE_KILLING_EA_08.wav",
            "Advisors.BW2T_HELP_TEXT_INTERRUPTION_01.wav",
            "Advisors.BW2T_HELP_TEXT_INTERRUPTION_02.wav",
            "Advisors.BW2T_HELP_TEXT_INTERRUPTION_06.wav",
            "Advisors.BW2T_HELP_TEXT_INTERRUPTION_25.wav",
        }));
        foreach (var name in clips)
        {
            using var stream = assembly.GetManifestResourceStream(name)!;
            using var player = new SoundPlayer(stream);
            player.Load();
            Assert.That(player.IsLoadCompleted, Is.True, name);
        }
    }

    [Test]
    public void ClickingAdvisorsPlaysDifferentLinesWithoutOpeningHelp()
    {
        Application.EnableVisualStyles();
        string path = Path.Combine(Path.GetTempPath(), Guid.NewGuid().ToString());
        var played = new List<byte[]>();
        using var form = new MainForm(path, path, player =>
        {
            using var copy = new MemoryStream();
            player.Stream.Position = 0;
            player.Stream.CopyTo(copy);
            played.Add(copy.ToArray());
        });
        // A regression to ShowDialog would block an unattended test indefinitely.
        bool openedDialog = false;
        using var guard = new System.Windows.Forms.Timer { Interval = 100 };
        guard.Tick += (_, _) =>
        {
            foreach (var dialog in Application.OpenForms.Cast<Form>().Where(f => f.Modal).ToArray())
            {
                openedDialog = true;
                dialog.Close();
            }
        };
        guard.Start();
        var picture = form.Controls.Find("AdvisorsPictureBox", true).Single();
        var click = typeof(Control).GetMethod("OnClick", BindingFlags.Instance | BindingFlags.NonPublic)!;
        for (int i = 0; i < 4; i++)
            click.Invoke(picture, new object[] { EventArgs.Empty });
        guard.Stop();
        Assert.That(openedDialog, Is.False);
        Assert.That(played, Has.Count.EqualTo(4));
        for (int i = 1; i < played.Count; ++i)
            Assert.That(played[i], Is.Not.EqualTo(played[i - 1]));
        Assert.That(Directory.Exists(path), Is.False);
    }

    private static IEnumerable<string> Collisions(Control parent)
    {
        var visible = parent.Controls.Cast<Control>().Where(c => c.Visible).ToArray();
        for (int i = 0; i < visible.Length; ++i)
        {
            var c = visible[i];
            if (!parent.ClientRectangle.Contains(c.Bounds))
                yield return $"{c.Name} exceeds {parent.Name} at {c.Bounds}";
            foreach (var other in visible.Skip(i + 1))
                if (c.Bounds.IntersectsWith(other.Bounds))
                    yield return $"{c.Name} overlaps {other.Name} at {Rectangle.Intersect(c.Bounds, other.Bounds)}";
            if (c is Panel)
                foreach (var problem in Collisions(c)) yield return problem;
        }
    }

    private static void Capture(Form form, string name)
    {
        form.Refresh();
        // Windows limits the outer Form bitmap to the monitor's maximum tracking
        // size. Render the real child controls individually for off-screen tests.
        var size = form.TopLevel ? form.Size : form.ClientSize;
        using var picture = new Bitmap(size.Width, size.Height);
        if (form.TopLevel) form.DrawToBitmap(picture, new Rectangle(Point.Empty, size));
        else
        {
            using (var graphics = Graphics.FromImage(picture)) graphics.Clear(form.BackColor);
            foreach (var child in form.Controls.Cast<Control>().Reverse())
                if (child.Visible) child.DrawToBitmap(picture, child.Bounds);
        }
        picture.Save(Path.Combine(TestContext.CurrentContext.WorkDirectory, name + ".png"));
    }

    [Test]
    public void MaximizeAndRestoreAfterScrollingPreserveBounds()
    {
        Application.EnableVisualStyles();
        string path = Path.Combine(Path.GetTempPath(), Guid.NewGuid().ToString());
        using var form = new MainForm(path, path);
        form.Show();
        Control Find(string name) => form.Controls.Find(name, true).Single();
        for (int i = 0; i < 2; ++i)
        {
            form.ClientSize = new Size(790, 530);
            form.AutoScrollPosition = new Point(130, 100);
            Assert.That(form.AutoScrollPosition.X, Is.LessThan(0));
            form.WindowState = FormWindowState.Maximized;
            form.PerformLayout();
            Capture(form, "maximized");
            if (form.ClientSize.Width >= form.AutoScrollMinSize.Width && form.ClientSize.Height >= form.AutoScrollMinSize.Height)
            {
                Assert.That(form.AutoScrollPosition, Is.EqualTo(Point.Empty));
                Assert.That(Collisions(form), Is.Empty);
                Assert.That(Find("StatusPanel").Right, Is.EqualTo(form.ClientSize.Width));
                Assert.That(Find("StatusPanel").Bottom, Is.EqualTo(form.ClientSize.Height));
            }
            form.WindowState = FormWindowState.Normal;
            form.PerformLayout();
            Assert.That(form.HorizontalScroll.Visible && form.VerticalScroll.Visible, Is.True);
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct ThumbBounds { public int Left, Top, Right, Bottom; }

    [DllImport("user32.dll")]
    private static extern IntPtr SendMessage(IntPtr window, int message, IntPtr wParam, out ThumbBounds bounds);

    [TestCase(998, 683)]
    [TestCase(1366, 704)]
    [TestCase(1920, 1040)]
    public void ResizingFillsTheWindowWithoutOverlap(int width, int height)
    {
        Application.EnableVisualStyles();
        string path = Path.Combine(Path.GetTempPath(), Guid.NewGuid().ToString());
        // A child form can exceed the CI runner's physical 1024x768 monitor.
        using var host = new Panel { Size = new Size(width, height) };
        using var form = new MainForm(path, path) { TopLevel = false, FormBorderStyle = FormBorderStyle.None };
        host.Controls.Add(form);
        host.CreateControl();
        form.Show();
        var preview = $"workspace-{width}";
        form.SetTheme(width == 1920);
        width = width * form.DeviceDpi / 96;
        height = height * form.DeviceDpi / 96;
        host.Size = new Size(width, height);
        form.ClientSize = host.Size;
        form.PerformLayout();
        Capture(form, preview);
        Control Find(string name) => form.Controls.Find(name, true).Single();
        var collisions = Collisions(form).ToList();
        foreach (string menu in new[] { "File", "Options", "Help" })
        {
            var button = (Button)Find(menu + "Button");
            button.PerformClick();
            Assert.That(Find(menu + "Panel").Visible, Is.True);
            collisions.AddRange(Collisions(form).Select(problem => menu + " menu — " + problem));
            button.PerformClick();
        }
        foreach (var issue in collisions) Console.WriteLine(issue);
        Assert.Multiple(() =>
        {
            Assert.That(((TextBox)Find("ActiveDirectoryTextBox")).Multiline, Is.False,
                "The game path should use a single line without scrollbars over the next button.");
            foreach (var label in form.Controls.OfType<Label>())
            {
                var size = TextRenderer.MeasureText(label.Text, label.Font);
                Assert.That(label.Width, Is.GreaterThanOrEqualTo(size.Width), label.Name + " should fit on a single line");
            }
            // The native thumb has a fixed offset even when its control is stretched.
            const int getThumbRect = 0x0400 + 25;
            var sizeBar = Find("CreatureSizeTrackBar");
            var hold = Find("CreatureSizeCheckBox");
            SendMessage(sizeBar.Handle, getThumbRect, IntPtr.Zero, out var thumb);
            Assert.That(thumb.Right, Is.GreaterThan(thumb.Left));
            Assert.That(sizeBar.Left + (thumb.Left + thumb.Right) / 2,
                Is.EqualTo(hold.Left + hold.Width / 2).Within(2), "Keep the thumb centred under the lock");
            Assert.That(form.ClientSize, Is.EqualTo(host.Size));
            Assert.That(collisions, Is.Empty);
            Assert.That(Find("StatusPanel").Right, Is.EqualTo(width));
            Assert.That(Find("StatusPanel").Bottom, Is.EqualTo(height));
            Assert.That(Find("CreateVisualEffectButton").Right, Is.GreaterThan(width * 0.95));
            Assert.That(Find("CreateArmyButton").Bottom, Is.GreaterThan(height * 0.89));
            Assert.That(Find("PlayerAlignmentTrackBar").Width, Is.GreaterThan(width * 0.22));
            Assert.That(Find("LaunchButton").Top, Is.GreaterThanOrEqualTo(Find("SaveProfileButton").Bottom + 3));
            Assert.That(Find("OptionsButton").Left, Is.GreaterThanOrEqualTo(Find("FileButton").Right + 2));
        });
    }
}
#endif
