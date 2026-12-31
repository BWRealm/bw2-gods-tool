#if NETFRAMEWORK
using System;
using System.Collections.Generic;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Media;
using System.Reflection;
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
        var picture = form.Controls.Find("AdvisorsPictureBox", true).Single();
        var click = typeof(Control).GetMethod("OnClick", BindingFlags.Instance | BindingFlags.NonPublic)!;
        for (int i = 0; i < 4; i++)
            click.Invoke(picture, new object[] { EventArgs.Empty });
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
        using var picture = new Bitmap(form.Width, form.Height);
        form.DrawToBitmap(picture, new Rectangle(Point.Empty, form.Size));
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
        form.SetTheme(width == 1920);
        form.ClientSize = host.Size;
        form.PerformLayout();
        Capture(form, $"workspace-{width}");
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
        Assert.That(((TextBox)Find("ActiveDirectoryTextBox")).Multiline, Is.False,
            "The game path should use a single line without scrollbars over the next button.");
        foreach (var issue in collisions) Console.WriteLine(issue);
        Assert.Multiple(() =>
        {
            Assert.That(form.ClientSize, Is.EqualTo(host.Size));
            Assert.That(collisions, Is.Empty);
            Assert.That(Find("StatusPanel").Right, Is.InRange(width - 4, width));
            Assert.That(Find("StatusPanel").Bottom, Is.InRange(height - 4, height));
            Assert.That(Find("CreateVisualEffectButton").Right, Is.GreaterThan(width * 0.95));
            Assert.That(Find("CreateArmyButton").Bottom, Is.GreaterThan(height * 0.89));
            Assert.That(Find("PlayerAlignmentTrackBar").Width, Is.GreaterThan(width * 0.22));
            Assert.That(Find("LaunchButton").Top, Is.GreaterThanOrEqualTo(Find("SaveProfileButton").Bottom + 3));
            Assert.That(Find("OptionsButton").Left, Is.GreaterThanOrEqualTo(Find("FileButton").Right + 2));
        });
    }
}
#endif
