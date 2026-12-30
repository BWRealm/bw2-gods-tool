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
        // Verify the full design at the CI desktop DPI even if the runner uses a small virtual monitor.
        form.FitLayout(new Size(1920, 1080));
        form.Refresh();
        using var image = new Bitmap(form.Width, form.Height);
        form.DrawToBitmap(image, new Rectangle(Point.Empty, form.Size));
        image.Save(Path.Combine(TestContext.CurrentContext.WorkDirectory, dark ? "dark.png" : "light.png"));
        Console.WriteLine($"Layout {form.ClientSize} on {Screen.PrimaryScreen.WorkingArea} / DPI {form.DeviceDpi}");
        Assert.That(form.ClientSize.Width, Is.InRange(990, 1010));
        Assert.That(form.Controls.Find("CreateVisualEffectButton", true).Single().Right, Is.LessThan(form.ClientSize.Width));
        Assert.That(form.Controls.Find("CreateArmyButton", true).Single().Bottom, Is.LessThan(form.ClientSize.Height));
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
    }
}
#endif
