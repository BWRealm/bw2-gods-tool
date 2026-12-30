using System;
using System.IO;
using NUnit.Framework;
using NUnitLite;

namespace Bw2.GodsTool.Tests;

internal class Program
{
    [STAThread]
    public static int Main(string[] args) => new AutoRun().Execute(args);
}

[TestFixture]
public class CoreTests
{
    [TestCase("A B", "L\"_A_0020_B\"")]
    [TestCase("A_2", "L\"_A___2\"")]
    [TestCase("0020", "L\"_0_0_2_0\"")]
    public void ProfileNamesRoundTrip(string name, string encoded)
    {
        Assert.That(GameSettings.Encode(name), Is.EqualTo(encoded));
        Assert.That(GameSettings.Decode(encoded), Is.EqualTo(name));
    }

    [TestCase("")]
    [TestCase("L")]
    [TestCase("L\"_\"")]
    public void InvalidProfileIsEmpty(string invalid) =>
        Assert.That(GameSettings.Decode(invalid), Is.Empty);

    [TestCase(0, 0, 0)]
    [TestCase(9, 9, 99)]
    [TestCase(10, -1, 100)]
    [TestCase(14, -1, 104)]
    public void ArmySelectionMapsToGameId(int type, int level, int expected) =>
        Assert.That(Commands.Army(type, level, 20, 0, 1).Value, Is.EqualTo(expected));

    [TestCase(-1, 0)]
    [TestCase(15, 0)]
    [TestCase(3, -1)]
    public void RejectMissingSelection(int type, int level) =>
        Assert.Throws<ArgumentOutOfRangeException>(() => Commands.Army(type, level, 20, 0, 1));

    [Test]
    public void ActionIsIndependentOfDuration()
    {
        var cmd = Commands.Perform(Feature.Action, 201, 5);
        Assert.That(cmd.Value, Is.EqualTo(201));
        Assert.That(cmd.Option, Is.EqualTo(5));
    }

    [TestCase("0001", true)]
    [TestCase("-1", false)]
    [TestCase("../1", false)]
    [TestCase("1234567890", false)]
    [TestCase("١٢", false)]
    public void RejectMalformedLand(string text, bool valid) =>
        Assert.That(Commands.TryLand(text, out _), Is.EqualTo(valid));
}

[TestFixture]
public class SettingsIntegrationTests
{
    private string root = "";
    [SetUp]
    public void SetUp() => root = Path.Combine(Path.GetTempPath(), Guid.NewGuid().ToString());
    [TearDown]
    public void TearDown()
    {
        if (Directory.Exists(root)) Directory.Delete(root, true);
    }

    [Test]
    public void MissingGameCreatesNothing()
    {
        var settings = new GameSettings(root);
        Assert.That(settings.Profiles(), Is.Empty);
        Assert.That(settings.Value("ScreenW"), Is.Empty);
        Assert.That(Directory.Exists(root), Is.False);
    }

    [TestCase("[Settings]\r\nScreenW=800\r\nOther=keep\r\n[Other]\r\nScreenW=99\r\n")]
    [TestCase("Other=keep\nScreenW=800\n[Other]\nScreenW=99\n")]
    public void OnlyExplicitSaveWritesSettingsAndPreservesOriginal(string original)
    {
        Directory.CreateDirectory(Path.Combine(root, "Profiles", "~A B"));
        var path = Path.Combine(root, "Settings.ini");
        File.WriteAllText(path, original);
        var settings = new GameSettings(root);
        Assert.That(settings.Profiles(), Is.EquivalentTo(new[] { "A B" }));
        Assert.That(settings.Value("ScreenW"), Is.EqualTo("800"));
        Assert.That(File.ReadAllText(path), Is.EqualTo(original));
        settings.Save("A B", 1280, 720);
        Assert.That(File.ReadAllText(path + ".bak"), Is.EqualTo(original));
        Assert.That(File.ReadAllText(path), Does.Contain("Other=keep").And.Contain("ScreenW=99"));
        var reloaded = new GameSettings(root);
        Assert.That(reloaded.Value("ScreenW"), Is.EqualTo("1280"));
        Assert.That(reloaded.Value("ScreenH"), Is.EqualTo("720"));
        Assert.That(GameSettings.Decode(reloaded.Value("DefaultProfile")), Is.EqualTo("A B"));
    }
}

[TestFixture]
public class NativePackageTests
{
    [Test]
    public void MaterializeOnceVerifyReuseAndRejectTampering()
    {
        string folder = Path.Combine(Path.GetTempPath(), Guid.NewGuid().ToString(), "Şehir 1");
        try
        {
            byte[] sample = { 1, 2, 3, 4 };
            var path = NativePackage.Materialize(folder, sample);
            var modified = File.GetLastWriteTimeUtc(path);
            Assert.That(NativePackage.Materialize(folder, sample), Is.EqualTo(path));
            Assert.That(File.GetLastWriteTimeUtc(path), Is.EqualTo(modified));
            Assert.That(NativePackage.Materialize(folder, new byte[] { 1, 2, 3, 5 }), Is.Not.EqualTo(path));
            File.WriteAllBytes(path, new byte[] { 4, 3, 2, 1 });
            Assert.Throws<InvalidDataException>(() => NativePackage.Materialize(folder, sample));
        }
        finally
        {
            if (Directory.Exists(folder)) Directory.Delete(Path.GetDirectoryName(folder)!, true);
        }
    }
}
