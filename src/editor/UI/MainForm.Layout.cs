using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace Bw2.GodsTool;

internal sealed partial class MainForm
{
    // Coordinates are 96 DPI cells in the original three columns. Always start from
    // these edges, never from the result of a previous resize or scroll.
    private const int WorkspaceWidth = 998, WorkspaceHeight = 683;
    private readonly List<(Control Control, Rectangle Slot)> cells = new();
    private bool ready, arranging;
    private Font? bodyFont, titleFont, boldFont;

    private void Place(Control control, int x, int y, int width, int height)
    {
        if (control is Label label)
        {
            label.AutoSize = false;
            label.TextAlign = ContentAlignment.MiddleCenter;
        }
        if (control is CheckBox check)
        {
            check.AutoSize = false;
            if (check.Text.Length == 0) check.CheckAlign = ContentAlignment.MiddleCenter;
        }
        if (control is TrackBar slider) slider.AutoSize = false;
        cells.Add((control, new Rectangle(x, y, width, height)));
    }

    protected override void OnLoad(EventArgs e)
    {
        base.OnLoad(e);
        if (ready) return;
        BuildSidebar();
        BuildPlayerControls();
        BuildCreatureControls();
        BuildCreationControls();
        Place(statusPanel, 232, 653, 766, 30);
        Place(notificationLabel, 12, 1, 588, 28);
        notificationLabel.TextAlign = ContentAlignment.MiddleLeft;
        Place(connectionLabel, 607, 1, 121, 28);
        Place(connectionPictureBox, 733, 2, 28, 26);
        Place(twoEdgePictureBox, 574, 0, 160, 30);

        var minimum = new Size(WorkspaceWidth * DeviceDpi / 96, WorkspaceHeight * DeviceDpi / 96);
        var screen = Screen.FromControl(this).WorkingArea;
        var window = SizeFromClientSize(minimum);
        Size = new Size(Math.Min(screen.Width, window.Width), Math.Min(screen.Height, window.Height));
        AutoScrollMinSize = minimum;
        AutoScroll = true;
        ready = true;
        ArrangeWorkspace();
        if (TopLevel) CenterToScreen();
    }

    protected override void OnClientSizeChanged(EventArgs e)
    {
        base.OnClientSizeChanged(e);
        if (ready && !arranging && WindowState != FormWindowState.Minimized && !Disposing)
            ArrangeWorkspace();
    }

    private void ArrangeWorkspace()
    {
        arranging = true;
        SuspendLayout();
        try
        {
            var scroll = AutoScrollPosition;
            double sx = Math.Max(ClientSize.Width, AutoScrollMinSize.Width) / (double)WorkspaceWidth;
            double sy = Math.Max(ClientSize.Height, AutoScrollMinSize.Height) / (double)WorkspaceHeight;
            int X(int x) => (int)Math.Round(sx * x);
            int Y(int y) => (int)Math.Round(sy * y);
            ScaleFonts(Math.Min(sx, sy));
            foreach (var (control, cell) in cells)
            {
                int x = X(cell.Left), y = Y(cell.Top);
                int width = X(cell.Right) - x, height = Y(cell.Bottom) - y;
                if (control is TrackBar { Orientation: Orientation.Vertical })
                {
                    // The native thumb stays 11 logical pixels from the leading edge.
                    // The lock above it is centred in the first 24 pixels of this cell.
                    x = X(cell.Left + 12) - 11 * DeviceDpi / 96;
                    width = X(cell.Right) - x;
                }
                if (control.Parent == this) { x += scroll.X; y += scroll.Y; }
                // Native single-line inputs choose their own height from the font.
                if (control is ComboBox || control is TextBox)
                {
                    height = control.Height;
                    y += (Y(cell.Bottom) - Y(cell.Top) - height) / 2;
                }
                control.SetBounds(x, y, width, height);
                if (control is ComboBox combo)
                {
                    combo.DropDownWidth = Math.Max(width, X(255));
                    if (!combo.Focused && combo.DropDownStyle != ComboBoxStyle.DropDownList)
                        combo.Select(0, 0);
                }
            }
            sidePanel.Invalidate();
            statusPanel.Invalidate();
        }
        finally
        {
            ResumeLayout();
            arranging = false;
        }
    }

    private void ScaleFonts(double scale)
    {
        // Grow text in half-point steps. The OS already scales points for DPI.
        float points = Math.Max(9f, (float)Math.Floor(scale * 96 / DeviceDpi * 18) / 2);
        if (bodyFont?.Size == points) return;
        var oldBody = bodyFont;
        var oldTitle = titleFont;
        var oldBold = boldFont;
        if (Font.Size != points) Font = bodyFont = new Font("Segoe UI", points);
        else bodyFont = Font;
        titleFont = new Font("Segoe UI", points * 11 / 9);
        boldFont = new Font("Segoe UI", points, FontStyle.Bold);
        gameControlsLabel.Font = playerLabel.Font = creatureControlLabel.Font = titleFont;
        armyControlsLabel.Font = entityControlsLabel.Font = titleFont;
        workingDirectoryLabel.Font = profileSettingsLabel.Font = siteLinkLabel.Font = boldFont;
        oldBody?.Dispose();
        oldTitle?.Dispose();
        oldBold?.Dispose();
    }

    private void BuildSidebar()
    {
        Place(gameControlsLabel, 0, 0, 232, 26);
        Place(sidePanel, 0, 26, 232, 657);
        Place(fileButton, 4, 3, 72, 24);
        Place(optionsButton, 80, 3, 72, 24);
        Place(helpButton, 156, 3, 72, 24);
        Place(filePanel, 4, 30, 224, 25);
        Place(exitButton, 1, 0, 222, 24);
        Place(optionsPanel, 4, 30, 224, 53);
        Place(darkModeButton, 2, 1, 218, 24);
        Place(saveSettingsCheckBox, 30, 27, 188, 22);
        Place(helpPanel, 4, 30, 224, 53);
        Place(aboutButton, 1, 0, 222, 24);
        Place(keyMapButton, 1, 28, 222, 24);
        Place(connectionCorner, 1, 79, 157, 35);
        Place(enableCheatsCheckBox, 12, 86, 102, 20);
        Place(cheatStatePictureBox, 119, 88, 16, 16);
        Place(keyboardMappingCheckBox, 12, 108, 210, 20);
        Place(crashDumpsCheckBox, 12, 130, 210, 20);
        Place(windowedModeCheckBox, 12, 152, 210, 20);
        Place(debugModeCheckBox, 12, 174, 210, 20);

        Place(profileSettingsLabel, 4, 198, 224, 19);
        Place(activeProfileLabel, 7, 219, 106, 18);
        Place(gameDisplayResolutionLabel, 119, 219, 106, 18);
        activeProfileListBox.IntegralHeight = false;
        Place(activeProfileListBox, 7, 239, 106, 77);
        Place(profileScreenResComboBox, 119, 239, 106, 23);
        Place(saveProfileButton, 119, 265, 106, 24);
        Place(launchButton, 119, 292, 106, 24);

        Place(workingDirectoryPictureBox, 35, 321, 19, 19);
        Place(workingDirectoryLabel, 56, 321, 142, 19);
        Place(activeDirectoryTextBox, 7, 342, 218, 23);
        Place(defineCustomExeButton, 7, 369, 218, 24);
        Place(playgroundLabel, 7, 395, 218, 18);
        Place(landNameTextBox, 32, 415, 88, 24);
        Place(loadCustomLandButton, 125, 415, 48, 24);
        Place(questionMarkSandBoxLandPictureBox, 178, 418, 18, 18);

        Place(playerStatsPanel, 8, 442, 216, 60);
        Place(townStatsLabel, 1, 0, 214, 17);
        var tech = new Label { Text = "Tech", Name = "TechnologyLabel" };
        var army = new Label { Text = "Army Pop.", Name = "ArmyPopulationLabel" };
        playerStatsPanel.Controls.AddRange(new Control[] { tech, army });
        Place(playerStatsLabel, 0, 18, 70, 17);
        Place(tech, 73, 18, 70, 17);
        Place(army, 146, 18, 70, 17);
        Place(townPopulationTextBox, 2, 36, 66, 23);
        Place(townTechLevelTextBox, 75, 36, 66, 23);
        Place(armyPopulationTextBox, 148, 36, 66, 23);

        Place(advisorsPictureBox, 3, 505, 104, 148);
        Place(websitePicture, 112, 511, 26, 27);
        Place(siteLinkLabel, 141, 514, 84, 22);
        FitLogo(youtubePicture);
        FitLogo(discordPicture);
        Place(youtubePicture, 111, 542, 114, 41);
        Place(discordPicture, 111, 585, 114, 41);
        Place(editorVersionLabel, 111, 630, 114, 21);
    }

    // These two original bitmaps have wide transparent margins. Keep their click
    // targets separate while fitting the visible logos to the sidebar.
    private static void FitLogo(PictureBox box)
    {
        var logo = box.Image!;
        box.Image = null;
        box.Paint += (_, e) =>
        {
            int width = Math.Min(box.ClientSize.Width, box.ClientSize.Height * 3);
            int height = width * logo.Height / logo.Width;
            e.Graphics.DrawImage(logo, (box.Width - width) / 2, (box.Height - height) / 2, width, height);
        };
    }

    private void BuildPlayerControls()
    {
        Place(playerLabel, 244, 0, 334, 26);
        void Slider(int y, Label label, Label plus, TrackBar bar, CheckBox hold)
        {
            Place(label, 244, y, 226, 19);
            Place(plus, 472, y, 22, 19);
            Place(bar, 244, y + 20, 253, 29);
            Place(hold, 502, y + 20, 76, 22);
        }
        Slider(34, alignmentLabel, playerAlignmentPlusLabel, playerAlignmentTrackBar, playerAlignmentCheckBox);
        Slider(87, manaLabel, manaPlusLabel, manaTrackBar, manaCheckBox);
        Slider(140, impressLabel, impressivenessPlusLabel, impressTrackBar, impressCheckBox);

        Place(tributeLabel, 244, 195, 156, 19);
        Place(tributeTextBox, 244, 217, 156, 25);
        Place(tributeIncrementButton, 406, 217, 78, 25);
        Place(tributeDecrementButton, 490, 217, 88, 25);
        Place(tribeTypeLabel, 244, 250, 162, 19);
        Place(playerColourLabel, 416, 250, 162, 19);
        Place(tribeTypeComboBox, 244, 272, 162, 24);
        Place(playerColourComboBox, 416, 272, 162, 24);

        var left = new[] { birthCheckBox, influenceCheckBox, streetCheckBox, femaleSoldiersCheckBox, thorPowerCheckBox };
        var right = new[] { wonderCheckBox, mineResourceCheckBox, resourcePileCheckBox, hideBannersCheckBox, freezeTimeCheckBox };
        for (int i = 0; i < left.Length; i++)
        {
            Place(left[i], 244, 307 + i * 24, i == 4 ? 100 : 145, 21);
            Place(right[i], 393, 307 + i * 24, 190, 21);
        }
        Place(questionMarkPictureBox, 345, 405, 17, 17);
    }

    private void BuildCreatureControls()
    {
        Place(creatureControlLabel, 590, 0, 396, 26);
        void Attribute(int column, int y, CheckBox hold, Label plus, TrackBar bar, Label caption)
        {
            int x = 590 + column * 66;
            Place(hold, x + 21, y, 24, 18);
            Place(plus, x + 1, y + 20, 18, 18);
            Place(bar, x + 21, y + 20, 36, 118);
            // Hair Length uses the spare room on each side of the shorter labels.
            int start = column == 4 ? x - 6 : column == 5 ? x + 7 : x;
            int width = column == 4 ? 79 : column == 5 ? 59 : column == 3 ? 60 : 66;
            Place(caption, start, y + 140, width, 20);
        }
        Attribute(0, 34, creatureAlignmentCheckBox, creatureAlignmentPlusLabel, creatureAlignmentTrackBar, creatureAlignmentLabel);
        Attribute(1, 34, creatureSizeCheckBox, creatureSizePlusLabel, creatureSizeTrackBar, creatureSizeLabel);
        Attribute(2, 34, creatureMuscleCheckBox, creatureMusclePlusLabel, creatureStrengthTrackBar, creatureMuscleLabel);
        Attribute(3, 34, creatureFatnessCheckBox, creatureFatnessPlusLabel, creatureFatnessTrackBar, creatureFatnessLabel);
        Attribute(4, 34, creatureHairCheckBox, creatureHairPlusLabel, creatureHairTrackBar, creatureHairLabel);
        Attribute(5, 34, creatureAgeCheckBox, creatureAgePlusLabel, creatureAgeTrackBar, creatureAgeLabel);
        Attribute(0, 205, creatureHealthCheckBox, creatureHealthPlusLabel, creatureHealthTrackBar, creatureHealthLabel);
        Attribute(1, 205, creatureEnergyCheckBox, creatureEnergyPlusLabel, creatureEnergyTrackBar, creatureEnergyLabel);

        Place(creatureEmotionsPanel, 728, 205, 258, 134);
        Place(creatureEmotionsLabel, 2, 2, 252, 20);
        void Emotion(int y, Label label, TrackBar bar, CheckBox hold)
        {
            Place(label, 3, y, 65, 22);
            Place(bar, 69, y, 158, 29);
            Place(hold, 229, y, 22, 22);
        }
        Emotion(28, creatureFearLabel, creatureFearTrackBar, creatureFearCheckBox);
        Emotion(62, creatureAngerLabel, creatureAngerTrackBar, creatureAngerCheckBox);
        Emotion(96, creatureBoredomLabel, creatureBoredomTrackBar, creatureBoredomCheckBox);
        void ActionRow(int y, ComboBox type, ComboBox duration, Button run)
        {
            Place(type, 728, y, 128, 25);
            Place(duration, 861, y, 73, 25);
            Place(run, 939, y, 47, 25);
        }
        ActionRow(354, creatureAnimationComboBox, creatureAnimationDurationComboBox, creatureAnimationButton);
        ActionRow(385, creatureActionComboBox, creatureActionDurationComboBox, creatureActionButton);
    }

    private void BuildCreationControls()
    {
        Place(armyControlsLabel, 244, 432, 334, 27);
        Place(entityControlsLabel, 590, 432, 396, 27);
        void Column(int x, int width, int y, Label label, params Control[] fields)
        {
            Place(label, x, y, width, 20);
            foreach (var field in fields)
            {
                y += 27;
                Place(field, x, y - 4, width, 24);
            }
        }
        Column(244, 150, 464, createArmyLabel, armyTypeComboBox, armySizeComboBox, armyOwnerComboBox,
            armyLevelComboBox, armyGenerationPointComboBox, createArmyButton);
        Column(420, 158, 464, globalMeleeLevelLabel, globalMeleeLevelComboBox);
        Column(420, 158, 518, globalRangedLevelLabel, globalRangedLevelComboBox);
        Column(420, 158, 572, globalSiegeLevelLabel, globalSiegeLevelComboBox);
        Place(abodeRotateDeleteCheckedListBox, 596, 466, 183, 45);
        Column(803, 183, 464, creatureChangerLabel, creatureChangerComboBox);
        Column(596, 183, 518, objectCreationLabel, entityTypeComboBox, entityGenusComboBox,
            entityOwnerComboBox, entityCreateButton);
        Column(803, 183, 518, visualEffectCreationLabel, visualEffectTypeComboBox,
            visualEffectScaleComboBox, visualEffectDurationComboBox, createVisualEffectButton);
    }
}
