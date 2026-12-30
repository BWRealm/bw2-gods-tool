#if NETFRAMEWORK
using System;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Threading;
using System.Windows.Forms;
using NUnit.Framework;

namespace Bw2.GodsTool.Tests;

[TestFixture, Apartment(ApartmentState.STA)]
public class WindowsTests
{
    [Test]
    public void X86BridgeRejectsDisconnectedCalls()
    {
        Assert.That(IntPtr.Size, Is.EqualTo(4));
        Assert.That(Marshal.SizeOf<Command>(), Is.EqualTo(24));
        var root = Path.Combine(TestContext.CurrentContext.WorkDirectory, "cache test");
        var path = NativePackage.Extract(root);
        Assert.That(Path.GetFileName(path), Is.EqualTo(NativePackage.Library));
        NativeBridge.Load(path);
        Assert.That(NativeBridge.ProtocolVersion(), Is.EqualTo(1));
        Assert.That(NativeBridge.GameProcess(), Is.Zero);
        Assert.That(NativeBridge.OpenSession(1), Is.Zero);
        var invalid = new Command(Feature.Count);
        Assert.That(NativeBridge.Submit(in invalid), Is.Zero);
        Assert.That(NativeBridge.ReadStats(new int[2], 2), Is.Zero);
    }

    [Test]
    public void RefuseNonGameExecutable() =>
        Assert.That(GameClient.Supported(typeof(WindowsTests).Assembly.Location), Is.False);

    [TestCase(false)]
    [TestCase(true)]
    public void OriginalFormKeepsAllThreeColumnsAndScrollsOnSmallScreens(bool dark)
    {
        Application.EnableVisualStyles();
        string root = Path.Combine(Path.GetTempPath(), Guid.NewGuid().ToString());
        using var form = new MainForm(root, root);
        form.SetTheme(dark);
        form.Show();
        form.Refresh();
        using var image = new Bitmap(form.Width, form.Height);
        form.DrawToBitmap(image, new Rectangle(Point.Empty, form.Size));
        image.Save(Path.Combine(TestContext.CurrentContext.WorkDirectory, dark ? "dark.png" : "light.png"));
        Console.WriteLine($"Layout {form.ClientSize} on {Screen.PrimaryScreen.WorkingArea} / DPI {form.DeviceDpi}");
        Control Find(string name) => form.Controls.Find(name, true).Single();
        var edits = (CheckedListBox)Find("AbodeRotateDeleteCheckedListBox");
        Assert.Multiple(() =>
        {
            Assert.That(edits.Width, Is.EqualTo(Find("EntityTypeComboBox").Width), "Removing the scrollbar must preserve column width.");
            Assert.That(edits.GetItemRectangle(1).Bottom, Is.LessThanOrEqualTo(edits.ClientSize.Height), "Both hand actions must be visible.");
            Assert.That(Find("PlayerColourLabel").Bottom, Is.LessThanOrEqualTo(Find("PlayerColourComboBox").Top));
            Assert.That(Find("TributeLabel").Bottom, Is.LessThanOrEqualTo(Find("TributeTextBox").Top));
            var screen = Screen.FromControl(form).WorkingArea;
            if (screen.Width >= 1024 * form.DeviceDpi / 96 && screen.Height >= 728 * form.DeviceDpi / 96)
            {
                Assert.That(form.HorizontalScroll.Visible || form.VerticalScroll.Visible, Is.False);
                Assert.That(Find("CreateVisualEffectButton").Right, Is.LessThan(form.ClientSize.Width));
                Assert.That(Find("CreateArmyButton").Bottom, Is.LessThan(form.ClientSize.Height));
            }
        });
        Assert.That(Directory.Exists(root), Is.False);
        Assert.That(form.Controls.Find("EnableCheatsCheckBox", true).Single().Visible, Is.True);
        Assert.That(form.Controls.Find("ArmyControlsLabel", true).Single().Visible, Is.True);
        var track = (TrackBar)form.Controls.Find("CreatureSizeTrackBar", true).Single();
        Assert.That(track.Orientation, Is.EqualTo(Orientation.Vertical));
        Assert.That(form.Controls.OfType<TrackBar>().Count(), Is.EqualTo(11));
        Assert.That(form.Controls.Find("PlayerAlignmentTrackBar", true).Single().Left, Is.LessThan(track.Left));
        form.ClientSize = new Size(790, 530);
        form.PerformLayout();
        Assert.That(form.HorizontalScroll.Visible && form.VerticalScroll.Visible);
        form.Close();
        if (Directory.Exists(root)) Directory.Delete(root, true);
    }
}
#endif
