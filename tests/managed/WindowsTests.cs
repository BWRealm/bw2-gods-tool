#if NETFRAMEWORK
using System;
using System.Drawing;
using System.IO;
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

    [Test]
    public void FormOpensWithoutGameAndAllPagesRender()
    {
        Application.EnableVisualStyles();
        using var form = new MainForm(Path.Combine(Path.GetTempPath(), Guid.NewGuid().ToString()), TestContext.CurrentContext.WorkDirectory);
        form.Show();
        foreach (var page in form.PageNames)
        {
            form.ShowPage(page);
            form.Refresh();
            using var image = new Bitmap(form.Width, form.Height);
            form.DrawToBitmap(image, form.Bounds with { X = 0, Y = 0 });
            image.Save(Path.Combine(TestContext.CurrentContext.WorkDirectory, page + ".png"));
        }
        Assert.That(form.PageNames, Does.Contain("Creature"));
        form.Close();
    }
}
#endif
