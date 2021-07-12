//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core assembly for the MapWindow 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/19/2009 1:06:14 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using System;
using System.Windows.Forms;
using MapWindow.Projections;
namespace MapWindow.Forms
{
    /// <summary>
    /// ProjectionCustomDialog
    /// </summary>
    public class ProjectionCustomDialog : Form
    {
        #region Events

        /// <summary>
        /// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
        /// </summary>
        public event EventHandler ChangesApplied;

        #endregion

        private Panel panel1;
        private Button btnApply;
        private Button btnCancel;
        private Button cmdOk;
        private Label label1;
        private ComboBox cmbTransform;
        private Components.DoubleBox dbFalseEasting;
        private Components.DoubleBox dbFalseNorthing;
        private Components.DoubleBox dbCentralMeridian;
        private Components.DoubleBox dbLatitudeOfOrigin;
        private Components.DoubleBox dbScaleFactor;
        private Components.DoubleBox dbLat1;
        private Components.DoubleBox dbLat2;
        private ComboBox comboBox1;
        private Label label2;
        private Components.DoubleBox dbZone;
        private CheckBox chkSouth;
        private GroupBox grpGeographic;
        private Label label3;
        private ComboBox cmbMeridian;
        private Components.DoubleBox dbMeridian;
        private ProjectionInfo _selectedProjectionInfo = new ProjectionInfo();
        private ComboBox cmbDatums;
        private Label label4;
        private ComboBox cmbEllipsoid;
        private Label label5;
        private RadioButton radGridShift;
        private RadioButton rad7;
        private RadioButton rad3;
        private MapWindow.Components.DoubleBox dbA;
        private RadioButton radWGS84;
        private MapWindow.Components.DoubleBox dbB;

        #region Private Variables

        



        #endregion


        #region Windows Form Designer generated code

        /// <summary>
        /// Required designer variable.
        /// </summary>
        protected readonly System.ComponentModel.IContainer components;


        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.panel1 = new System.Windows.Forms.Panel();
            this.btnApply = new System.Windows.Forms.Button();
            this.btnCancel = new System.Windows.Forms.Button();
            this.cmdOk = new System.Windows.Forms.Button();
            this.label1 = new System.Windows.Forms.Label();
            this.cmbTransform = new System.Windows.Forms.ComboBox();
            this.comboBox1 = new System.Windows.Forms.ComboBox();
            this.label2 = new System.Windows.Forms.Label();
            this.chkSouth = new System.Windows.Forms.CheckBox();
            this.grpGeographic = new System.Windows.Forms.GroupBox();
            this.dbB = new MapWindow.Components.DoubleBox();
            this.dbA = new MapWindow.Components.DoubleBox();
            this.radWGS84 = new System.Windows.Forms.RadioButton();
            this.radGridShift = new System.Windows.Forms.RadioButton();
            this.rad7 = new System.Windows.Forms.RadioButton();
            this.rad3 = new System.Windows.Forms.RadioButton();
            this.cmbEllipsoid = new System.Windows.Forms.ComboBox();
            this.label5 = new System.Windows.Forms.Label();
            this.cmbDatums = new System.Windows.Forms.ComboBox();
            this.label4 = new System.Windows.Forms.Label();
            this.dbMeridian = new MapWindow.Components.DoubleBox();
            this.label3 = new System.Windows.Forms.Label();
            this.cmbMeridian = new System.Windows.Forms.ComboBox();
            this.dbZone = new MapWindow.Components.DoubleBox();
            this.dbLat2 = new MapWindow.Components.DoubleBox();
            this.dbLat1 = new MapWindow.Components.DoubleBox();
            this.dbScaleFactor = new MapWindow.Components.DoubleBox();
            this.dbLatitudeOfOrigin = new MapWindow.Components.DoubleBox();
            this.dbCentralMeridian = new MapWindow.Components.DoubleBox();
            this.dbFalseNorthing = new MapWindow.Components.DoubleBox();
            this.dbFalseEasting = new MapWindow.Components.DoubleBox();
            this.panel1.SuspendLayout();
            this.grpGeographic.SuspendLayout();
            this.SuspendLayout();
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.btnApply);
            this.panel1.Controls.Add(this.btnCancel);
            this.panel1.Controls.Add(this.cmdOk);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Bottom;
            this.panel1.Location = new System.Drawing.Point(0, 458);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(444, 51);
            this.panel1.TabIndex = 14;
            // 
            // btnApply
            // 
            this.btnApply.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.btnApply.DialogResult = System.Windows.Forms.DialogResult.Cancel;
            this.btnApply.Location = new System.Drawing.Point(357, 16);
            this.btnApply.Name = "btnApply";
            this.btnApply.Size = new System.Drawing.Size(75, 23);
            this.btnApply.TabIndex = 2;
            this.btnApply.Text = "&Apply";
            this.btnApply.UseVisualStyleBackColor = true;
            this.btnApply.Click += new System.EventHandler(this.btnApply_Click);
            // 
            // btnCancel
            // 
            this.btnCancel.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.btnCancel.DialogResult = System.Windows.Forms.DialogResult.Cancel;
            this.btnCancel.Location = new System.Drawing.Point(276, 16);
            this.btnCancel.Name = "btnCancel";
            this.btnCancel.Size = new System.Drawing.Size(75, 23);
            this.btnCancel.TabIndex = 1;
            this.btnCancel.Text = "Cancel";
            this.btnCancel.UseVisualStyleBackColor = true;
            this.btnCancel.Click += new System.EventHandler(this.btnCancel_Click);
            // 
            // cmdOk
            // 
            this.cmdOk.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.cmdOk.DialogResult = System.Windows.Forms.DialogResult.OK;
            this.cmdOk.Location = new System.Drawing.Point(195, 16);
            this.cmdOk.Name = "cmdOk";
            this.cmdOk.Size = new System.Drawing.Size(75, 23);
            this.cmdOk.TabIndex = 0;
            this.cmdOk.Text = "OK";
            this.cmdOk.UseVisualStyleBackColor = true;
            this.cmdOk.Click += new System.EventHandler(this.cmdOk_Click);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(12, 18);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(107, 13);
            this.label1.TabIndex = 0;
            this.label1.Text = "Projection &Transform:";
            // 
            // cmbTransform
            // 
            this.cmbTransform.FormattingEnabled = true;
            this.cmbTransform.Location = new System.Drawing.Point(125, 15);
            this.cmbTransform.Name = "cmbTransform";
            this.cmbTransform.Size = new System.Drawing.Size(305, 21);
            this.cmbTransform.TabIndex = 1;
            // 
            // comboBox1
            // 
            this.comboBox1.FormattingEnabled = true;
            this.comboBox1.Items.AddRange(new object[] {
            "Meters",
            "Feet",
            "International Feet"});
            this.comboBox1.Location = new System.Drawing.Point(309, 143);
            this.comboBox1.Name = "comboBox1";
            this.comboBox1.Size = new System.Drawing.Size(121, 21);
            this.comboBox1.TabIndex = 10;
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(242, 148);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(61, 13);
            this.label2.TabIndex = 9;
            this.label2.Text = "Linear Unit:";
            // 
            // chkSouth
            // 
            this.chkSouth.AutoSize = true;
            this.chkSouth.Location = new System.Drawing.Point(195, 180);
            this.chkSouth.Name = "chkSouth";
            this.chkSouth.Size = new System.Drawing.Size(54, 17);
            this.chkSouth.TabIndex = 12;
            this.chkSouth.Text = "&South";
            this.chkSouth.UseVisualStyleBackColor = true;
            // 
            // grpGeographic
            // 
            this.grpGeographic.Controls.Add(this.dbB);
            this.grpGeographic.Controls.Add(this.dbA);
            this.grpGeographic.Controls.Add(this.radWGS84);
            this.grpGeographic.Controls.Add(this.radGridShift);
            this.grpGeographic.Controls.Add(this.rad7);
            this.grpGeographic.Controls.Add(this.rad3);
            this.grpGeographic.Controls.Add(this.cmbEllipsoid);
            this.grpGeographic.Controls.Add(this.label5);
            this.grpGeographic.Controls.Add(this.cmbDatums);
            this.grpGeographic.Controls.Add(this.label4);
            this.grpGeographic.Controls.Add(this.dbMeridian);
            this.grpGeographic.Controls.Add(this.label3);
            this.grpGeographic.Controls.Add(this.cmbMeridian);
            this.grpGeographic.Location = new System.Drawing.Point(12, 210);
            this.grpGeographic.Name = "grpGeographic";
            this.grpGeographic.Size = new System.Drawing.Size(417, 242);
            this.grpGeographic.TabIndex = 13;
            this.grpGeographic.TabStop = false;
            this.grpGeographic.Text = "Geographic Info";
            // 
            // dbB
            // 
            this.dbB.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbB.BackColorRegular = System.Drawing.Color.Empty;
            this.dbB.Caption = "Semi-Minor Axis:";
            this.dbB.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbB.IsValid = true;
            this.dbB.Location = new System.Drawing.Point(222, 208);
            this.dbB.Name = "dbB";
            this.dbB.RegularHelp = "Enter a double precision floating point value.";
            this.dbB.Size = new System.Drawing.Size(189, 27);
            this.dbB.TabIndex = 12;
            this.dbB.Value = 0;
            // 
            // dbA
            // 
            this.dbA.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbA.BackColorRegular = System.Drawing.Color.Empty;
            this.dbA.Caption = "Semi-Major Axis:";
            this.dbA.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbA.IsValid = true;
            this.dbA.Location = new System.Drawing.Point(22, 208);
            this.dbA.Name = "dbA";
            this.dbA.RegularHelp = "Enter a double precision floating point value.";
            this.dbA.Size = new System.Drawing.Size(189, 27);
            this.dbA.TabIndex = 11;
            this.dbA.Value = 0;
            // 
            // radWGS84
            // 
            this.radWGS84.AutoSize = true;
            this.radWGS84.Location = new System.Drawing.Point(287, 118);
            this.radWGS84.Name = "radWGS84";
            this.radWGS84.Size = new System.Drawing.Size(63, 17);
            this.radWGS84.TabIndex = 8;
            this.radWGS84.TabStop = true;
            this.radWGS84.Text = "&WGS84";
            this.radWGS84.UseVisualStyleBackColor = true;
            // 
            // radGridShift
            // 
            this.radGridShift.AutoSize = true;
            this.radGridShift.Location = new System.Drawing.Point(287, 95);
            this.radGridShift.Name = "radGridShift";
            this.radGridShift.Size = new System.Drawing.Size(68, 17);
            this.radGridShift.TabIndex = 6;
            this.radGridShift.TabStop = true;
            this.radGridShift.Text = "&Grid Shift";
            this.radGridShift.UseVisualStyleBackColor = true;
            // 
            // rad7
            // 
            this.rad7.AutoSize = true;
            this.rad7.Location = new System.Drawing.Point(185, 118);
            this.rad7.Name = "rad7";
            this.rad7.Size = new System.Drawing.Size(82, 17);
            this.rad7.TabIndex = 7;
            this.rad7.TabStop = true;
            this.rad7.Text = "&7 Parameter";
            this.rad7.UseVisualStyleBackColor = true;
            // 
            // rad3
            // 
            this.rad3.AutoSize = true;
            this.rad3.Location = new System.Drawing.Point(185, 95);
            this.rad3.Name = "rad3";
            this.rad3.Size = new System.Drawing.Size(82, 17);
            this.rad3.TabIndex = 5;
            this.rad3.TabStop = true;
            this.rad3.Text = "&3 Parameter";
            this.rad3.UseVisualStyleBackColor = true;
            // 
            // cmbEllipsoid
            // 
            this.cmbEllipsoid.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.cmbEllipsoid.FormattingEnabled = true;
            this.cmbEllipsoid.Location = new System.Drawing.Point(22, 181);
            this.cmbEllipsoid.Name = "cmbEllipsoid";
            this.cmbEllipsoid.Size = new System.Drawing.Size(189, 21);
            this.cmbEllipsoid.TabIndex = 10;
            this.cmbEllipsoid.SelectedIndexChanged += new System.EventHandler(this.cmbEllipsoid_SelectedIndexChanged);
            // 
            // label5
            // 
            this.label5.AutoSize = true;
            this.label5.Location = new System.Drawing.Point(10, 165);
            this.label5.Name = "label5";
            this.label5.Size = new System.Drawing.Size(84, 13);
            this.label5.TabIndex = 9;
            this.label5.Text = "Known &Ellipsoid:";
            // 
            // cmbDatums
            // 
            this.cmbDatums.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.cmbDatums.FormattingEnabled = true;
            this.cmbDatums.Location = new System.Drawing.Point(23, 95);
            this.cmbDatums.Name = "cmbDatums";
            this.cmbDatums.Size = new System.Drawing.Size(137, 21);
            this.cmbDatums.TabIndex = 4;
            this.cmbDatums.SelectedIndexChanged += new System.EventHandler(this.cmbDatums_SelectedIndexChanged);
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(10, 79);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(82, 13);
            this.label4.TabIndex = 3;
            this.label4.Text = "Known &Datums:";
            // 
            // dbMeridian
            // 
            this.dbMeridian.AutoSize = true;
            this.dbMeridian.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbMeridian.BackColorRegular = System.Drawing.Color.Empty;
            this.dbMeridian.Caption = "Custom Longitude:";
            this.dbMeridian.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbMeridian.IsValid = true;
            this.dbMeridian.Location = new System.Drawing.Point(185, 34);
            this.dbMeridian.Name = "dbMeridian";
            this.dbMeridian.RegularHelp = "Enter a double precision floating point value.";
            this.dbMeridian.Size = new System.Drawing.Size(226, 27);
            this.dbMeridian.TabIndex = 2;
            this.dbMeridian.Value = 0;
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(10, 21);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(91, 13);
            this.label3.TabIndex = 0;
            this.label3.Text = "Known &Meridians:";
            // 
            // cmbMeridian
            // 
            this.cmbMeridian.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.cmbMeridian.FormattingEnabled = true;
            this.cmbMeridian.Location = new System.Drawing.Point(21, 37);
            this.cmbMeridian.Name = "cmbMeridian";
            this.cmbMeridian.Size = new System.Drawing.Size(139, 21);
            this.cmbMeridian.TabIndex = 1;
            this.cmbMeridian.SelectedIndexChanged += new System.EventHandler(this.cmbMeridian_SelectedIndexChanged);
            // 
            // dbZone
            // 
            this.dbZone.AutoSize = true;
            this.dbZone.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbZone.BackColorRegular = System.Drawing.Color.Empty;
            this.dbZone.Caption = "Zone:";
            this.dbZone.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbZone.IsValid = true;
            this.dbZone.Location = new System.Drawing.Point(15, 173);
            this.dbZone.Name = "dbZone";
            this.dbZone.RegularHelp = "Enter a double precision floating point value.";
            this.dbZone.Size = new System.Drawing.Size(122, 27);
            this.dbZone.TabIndex = 11;
            this.dbZone.Value = 0;
            // 
            // dbLat2
            // 
            this.dbLat2.AutoSize = true;
            this.dbLat2.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbLat2.BackColorRegular = System.Drawing.Color.Empty;
            this.dbLat2.Caption = "Standard Parallel 2:";
            this.dbLat2.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbLat2.IsValid = true;
            this.dbLat2.Location = new System.Drawing.Point(223, 107);
            this.dbLat2.Name = "dbLat2";
            this.dbLat2.RegularHelp = "Enter a double precision floating point value.";
            this.dbLat2.Size = new System.Drawing.Size(207, 27);
            this.dbLat2.TabIndex = 7;
            this.dbLat2.Value = 0;
            // 
            // dbLat1
            // 
            this.dbLat1.AutoSize = true;
            this.dbLat1.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbLat1.BackColorRegular = System.Drawing.Color.Empty;
            this.dbLat1.Caption = "Standard Parallel 1:";
            this.dbLat1.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbLat1.IsValid = true;
            this.dbLat1.Location = new System.Drawing.Point(12, 107);
            this.dbLat1.Name = "dbLat1";
            this.dbLat1.RegularHelp = "Enter a double precision floating point value.";
            this.dbLat1.Size = new System.Drawing.Size(198, 27);
            this.dbLat1.TabIndex = 6;
            this.dbLat1.Value = 0;
            // 
            // dbScaleFactor
            // 
            this.dbScaleFactor.AutoSize = true;
            this.dbScaleFactor.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbScaleFactor.BackColorRegular = System.Drawing.Color.Empty;
            this.dbScaleFactor.Caption = "Scale Factor:";
            this.dbScaleFactor.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbScaleFactor.IsValid = true;
            this.dbScaleFactor.Location = new System.Drawing.Point(12, 140);
            this.dbScaleFactor.Name = "dbScaleFactor";
            this.dbScaleFactor.RegularHelp = "Enter a double precision floating point value.";
            this.dbScaleFactor.Size = new System.Drawing.Size(198, 27);
            this.dbScaleFactor.TabIndex = 8;
            this.dbScaleFactor.Value = 0;
            // 
            // dbLatitudeOfOrigin
            // 
            this.dbLatitudeOfOrigin.AutoSize = true;
            this.dbLatitudeOfOrigin.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbLatitudeOfOrigin.BackColorRegular = System.Drawing.Color.Empty;
            this.dbLatitudeOfOrigin.Caption = "Latitude of Origin:";
            this.dbLatitudeOfOrigin.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbLatitudeOfOrigin.IsValid = true;
            this.dbLatitudeOfOrigin.Location = new System.Drawing.Point(223, 76);
            this.dbLatitudeOfOrigin.Name = "dbLatitudeOfOrigin";
            this.dbLatitudeOfOrigin.RegularHelp = "Enter a double precision floating point value.";
            this.dbLatitudeOfOrigin.Size = new System.Drawing.Size(207, 26);
            this.dbLatitudeOfOrigin.TabIndex = 5;
            this.dbLatitudeOfOrigin.Value = 0;
            // 
            // dbCentralMeridian
            // 
            this.dbCentralMeridian.AutoSize = true;
            this.dbCentralMeridian.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbCentralMeridian.BackColorRegular = System.Drawing.Color.Empty;
            this.dbCentralMeridian.Caption = "Central Meridian:";
            this.dbCentralMeridian.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbCentralMeridian.IsValid = true;
            this.dbCentralMeridian.Location = new System.Drawing.Point(12, 76);
            this.dbCentralMeridian.Name = "dbCentralMeridian";
            this.dbCentralMeridian.RegularHelp = "Enter a double precision floating point value.";
            this.dbCentralMeridian.Size = new System.Drawing.Size(198, 26);
            this.dbCentralMeridian.TabIndex = 4;
            this.dbCentralMeridian.Value = 0;
            // 
            // dbFalseNorthing
            // 
            this.dbFalseNorthing.AutoSize = true;
            this.dbFalseNorthing.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbFalseNorthing.BackColorRegular = System.Drawing.Color.Empty;
            this.dbFalseNorthing.Caption = "False Northing:";
            this.dbFalseNorthing.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbFalseNorthing.IsValid = true;
            this.dbFalseNorthing.Location = new System.Drawing.Point(216, 45);
            this.dbFalseNorthing.Name = "dbFalseNorthing";
            this.dbFalseNorthing.RegularHelp = "Enter a double precision floating point value.";
            this.dbFalseNorthing.Size = new System.Drawing.Size(214, 26);
            this.dbFalseNorthing.TabIndex = 3;
            this.dbFalseNorthing.Value = 0;
            // 
            // dbFalseEasting
            // 
            this.dbFalseEasting.AutoSize = true;
            this.dbFalseEasting.BackColorInvalid = System.Drawing.Color.Salmon;
            this.dbFalseEasting.BackColorRegular = System.Drawing.Color.Empty;
            this.dbFalseEasting.Caption = "False Easting:";
            this.dbFalseEasting.InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
                "ating point value.";
            this.dbFalseEasting.IsValid = true;
            this.dbFalseEasting.Location = new System.Drawing.Point(12, 45);
            this.dbFalseEasting.Name = "dbFalseEasting";
            this.dbFalseEasting.RegularHelp = "Enter a double precision floating point value.";
            this.dbFalseEasting.Size = new System.Drawing.Size(198, 29);
            this.dbFalseEasting.TabIndex = 2;
            this.dbFalseEasting.Value = 0;
            // 
            // ProjectionCustomDialog
            // 
            this.AcceptButton = this.cmdOk;
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.CancelButton = this.btnCancel;
            this.ClientSize = new System.Drawing.Size(444, 509);
            this.Controls.Add(this.grpGeographic);
            this.Controls.Add(this.chkSouth);
            this.Controls.Add(this.dbZone);
            this.Controls.Add(this.label2);
            this.Controls.Add(this.comboBox1);
            this.Controls.Add(this.dbLat2);
            this.Controls.Add(this.dbLat1);
            this.Controls.Add(this.dbScaleFactor);
            this.Controls.Add(this.dbLatitudeOfOrigin);
            this.Controls.Add(this.dbCentralMeridian);
            this.Controls.Add(this.dbFalseNorthing);
            this.Controls.Add(this.dbFalseEasting);
            this.Controls.Add(this.cmbTransform);
            this.Controls.Add(this.label1);
            this.Controls.Add(this.panel1);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.HelpButton = true;
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "ProjectionCustomDialog";
            this.ShowIcon = false;
            this.ShowInTaskbar = false;
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "Custom Projection";
            this.Load += new System.EventHandler(this.ProjectionCustomDialog_Load);
            this.panel1.ResumeLayout(false);
            this.grpGeographic.ResumeLayout(false);
            this.grpGeographic.PerformLayout();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        #region Constructors

        /// <summary>
        /// Creates a new instance of CollectionPropertyGrid
        /// </summary>
        public ProjectionCustomDialog()
        {
            InitializeComponent();
        }

        #endregion

        #region Methods

        #endregion

        #region Properties

        /// <summary>
        /// gets or sets the selected projection info
        /// </summary>
        public ProjectionInfo SelectedProjectionInfo
        {
            get { return _selectedProjectionInfo; }
            set { _selectedProjectionInfo = value; }
        }

        #endregion

        #region Events

        #endregion

        #region Event Handlers

        private void btnApply_Click(object sender, EventArgs e)
        {
            OnApplyChanges();
        }

        private void btnCancel_Click(object sender, EventArgs e)
        {
            Close();
        }


        private void cmdOk_Click(object sender, EventArgs e)
        {
            OnApplyChanges();
            Close();
        }



        #endregion

        #region Protected Methods

        
        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        /// <summary>
        /// Fires the ChangesApplied event
        /// </summary>
        protected virtual void OnApplyChanges()
        {
            if (ChangesApplied != null) ChangesApplied(this, new EventArgs());
        }

        #endregion

        private void ProjectionCustomDialog_Load(object sender, EventArgs e)
        {
            foreach(ITransform transform in TransformManager.DefaultTransformManager.Transforms)
            {
                cmbTransform.Items.Add(transform.Name);
            }
            cmbTransform.SelectedIndex = 0;
            
            string[] meridians = Enum.GetNames(typeof (Proj4Meridians));
            foreach (string meridian in meridians)
            {
                cmbMeridian.Items.Add(meridian);
            }
            cmbMeridian.SelectedIndex = 0;
            
            string[] datums = Enum.GetNames(typeof (Proj4Datums));
            foreach (string datum in datums)
            {
                cmbDatums.Items.Add(datum);
            }
            cmbDatums.SelectedIndex = 0;

            string[] ellipsoids = Enum.GetNames(typeof (Proj4Ellipsoids));
            foreach (string ellipsoid in ellipsoids)
            {
                cmbEllipsoid.Items.Add(ellipsoid);
            }
            cmbEllipsoid.SelectedIndex = 0;

        }

        private void cmbDatums_SelectedIndexChanged(object sender, EventArgs e)
        {
            Datum d = new Datum((string)cmbDatums.SelectedItem);
            _selectedProjectionInfo.GeographicInfo.Datum = d;
            switch(d.DatumType)
            {
                case DatumTypes.GridShift:
                    radGridShift.Checked = true;
                    break;
                case DatumTypes.Param3:
                    rad3.Checked = true;
                    break;
                case DatumTypes.Param7:
                    rad7.Checked = true;
                    break;
                case DatumTypes.WGS84:
                    radWGS84.Checked = true;
                    break;
            }
            cmbEllipsoid.SelectedItem = d.Spheroid.Name;
        }

        private void cmbEllipsoid_SelectedIndexChanged(object sender, EventArgs e)
        {
            Proj4Ellipsoids ell = (Proj4Ellipsoids)Enum.Parse(typeof (Proj4Ellipsoids), (string) cmbEllipsoid.SelectedItem);
            Spheroid sph = new Spheroid(ell);
            _selectedProjectionInfo.GeographicInfo.Datum.Spheroid = sph;
            dbA.Value = sph.EquatorialRadius;
            dbB.Value = sph.PolarRadius;
        }

        private void cmbMeridian_SelectedIndexChanged(object sender, EventArgs e)
        {
            Proj4Meridians mer = (Proj4Meridians) Enum.Parse(typeof (Proj4Meridians), (string) cmbMeridian.SelectedItem);
            Meridian m = new Meridian(mer);
            _selectedProjectionInfo.GeographicInfo.Meridian = m;
            dbMeridian.Value = m.Longitude;
        }

       







    }
}