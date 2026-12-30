using System;
using System.IO;
using System.Threading;
using System.Windows.Forms;

namespace Bw2.GodsTool;

internal static class Program
{
    [STAThread]
    private static void Main()
    {
        using var instance = new Mutex(true, @"Local\BWRealm.GodsTool", out var first);
        if (!first)
        {
            MessageBox.Show("BW2 God's Tool is already running.");
            return;
        }
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);
        using var form = new MainForm(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
            "Black & White 2"));
        Application.Run(form);
    }
}
