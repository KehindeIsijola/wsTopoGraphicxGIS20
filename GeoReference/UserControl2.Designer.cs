namespace GeoReference
{
    partial class UserControl2
    {
        /// <summary> 
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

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

        #region Component Designer generated code

        /// <summary> 
        /// Required method for Designer support - do not modify 
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            MW5.Api.Concrete.Envelope envelope1 = new MW5.Api.Concrete.Envelope();
            MW5.Api.Concrete.SpatialReference spatialReference1 = new MW5.Api.Concrete.SpatialReference();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(UserControl2));
            this.pt1X = new System.Windows.Forms.TextBox();
            this.Label1 = new System.Windows.Forms.Label();
            this.Label2 = new System.Windows.Forms.Label();
            this.Label4 = new System.Windows.Forms.Label();
            this.pt1Y = new System.Windows.Forms.TextBox();
            this.Label5 = new System.Windows.Forms.Label();
            this.Label6 = new System.Windows.Forms.Label();
            this.Label7 = new System.Windows.Forms.Label();
            this.pt1Long = new System.Windows.Forms.TextBox();
            this.Label8 = new System.Windows.Forms.Label();
            this.pt1Lat = new System.Windows.Forms.TextBox();
            this.Label3 = new System.Windows.Forms.Label();
            this.Label9 = new System.Windows.Forms.Label();
            this.pt2Y = new System.Windows.Forms.TextBox();
            this.pt2Lat = new System.Windows.Forms.TextBox();
            this.pt2Long = new System.Windows.Forms.TextBox();
            this.Label11 = new System.Windows.Forms.Label();
            this.pt2X = new System.Windows.Forms.TextBox();
            this.Label13 = new System.Windows.Forms.Label();
            this.Label16 = new System.Windows.Forms.Label();
            this.Label18 = new System.Windows.Forms.Label();
            this.Label14 = new System.Windows.Forms.Label();
            this.Label15 = new System.Windows.Forms.Label();
            this.pt3Y = new System.Windows.Forms.TextBox();
            this.pt3Lat = new System.Windows.Forms.TextBox();
            this.pt3Long = new System.Windows.Forms.TextBox();
            this.Label17 = new System.Windows.Forms.Label();
            this.pt3X = new System.Windows.Forms.TextBox();
            this.Label19 = new System.Windows.Forms.Label();
            this.Label10 = new System.Windows.Forms.Label();
            this.Label12 = new System.Windows.Forms.Label();
            this.Button3 = new System.Windows.Forms.Button();
            this.chbAutoRectify = new System.Windows.Forms.CheckBox();
            this.Button2 = new System.Windows.Forms.Button();
            this.Button1 = new System.Windows.Forms.Button();
            this.Button4 = new System.Windows.Forms.Button();
            this.LinkLabel1 = new System.Windows.Forms.LinkLabel();
            this.rdZoomIn = new System.Windows.Forms.RadioButton();
            this.rdZoomOut = new System.Windows.Forms.RadioButton();
            this.rdPan = new System.Windows.Forms.RadioButton();
            this.rdSelectPt = new System.Windows.Forms.RadioButton();
            this.btnOk = new System.Windows.Forms.Button();
            this.btnCancel = new System.Windows.Forms.Button();
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.groupBox2 = new System.Windows.Forms.GroupBox();
            this.groupBox3 = new System.Windows.Forms.GroupBox();
            this.mapControl1 = new MW5.Api.Map.MapControl();
            this.menuStrip1 = new System.Windows.Forms.MenuStrip();
            this.fileToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.openToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.toolStripSeparator = new System.Windows.Forms.ToolStripSeparator();
            this.toolStripSeparator2 = new System.Windows.Forms.ToolStripSeparator();
            this.exitToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.helpToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.toolStripSeparator5 = new System.Windows.Forms.ToolStripSeparator();
            this.aboutToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.groupBox1.SuspendLayout();
            this.groupBox2.SuspendLayout();
            this.groupBox3.SuspendLayout();
            this.menuStrip1.SuspendLayout();
            this.SuspendLayout();
            // 
            // pt1X
            // 
            this.pt1X.Enabled = false;
            this.pt1X.Location = new System.Drawing.Point(53, 40);
            this.pt1X.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt1X.Name = "pt1X";
            this.pt1X.Size = new System.Drawing.Size(105, 20);
            this.pt1X.TabIndex = 0;
            // 
            // Label1
            // 
            this.Label1.Location = new System.Drawing.Point(24, 44);
            this.Label1.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label1.Name = "Label1";
            this.Label1.Size = new System.Drawing.Size(19, 16);
            this.Label1.TabIndex = 2;
            this.Label1.Text = "X:";
            // 
            // Label2
            // 
            this.Label2.Font = new System.Drawing.Font("Microsoft Sans Serif", 8.25F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.Label2.Location = new System.Drawing.Point(311, 8);
            this.Label2.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label2.Name = "Label2";
            this.Label2.Size = new System.Drawing.Size(445, 44);
            this.Label2.TabIndex = 3;
            this.Label2.Text = "This tool will georeference image or grid objects and optionally rectify them.";
            // 
            // Label4
            // 
            this.Label4.Location = new System.Drawing.Point(24, 68);
            this.Label4.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label4.Name = "Label4";
            this.Label4.Size = new System.Drawing.Size(19, 16);
            this.Label4.TabIndex = 6;
            this.Label4.Text = "Y:";
            // 
            // pt1Y
            // 
            this.pt1Y.Enabled = false;
            this.pt1Y.Location = new System.Drawing.Point(53, 64);
            this.pt1Y.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt1Y.Name = "pt1Y";
            this.pt1Y.Size = new System.Drawing.Size(105, 20);
            this.pt1Y.TabIndex = 1;
            // 
            // Label5
            // 
            this.Label5.Location = new System.Drawing.Point(24, 20);
            this.Label5.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label5.Name = "Label5";
            this.Label5.Size = new System.Drawing.Size(139, 16);
            this.Label5.TabIndex = 7;
            this.Label5.Text = "Image Coordinates";
            // 
            // Label6
            // 
            this.Label6.AutoSize = true;
            this.Label6.Location = new System.Drawing.Point(24, 92);
            this.Label6.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label6.Name = "Label6";
            this.Label6.Size = new System.Drawing.Size(87, 13);
            this.Label6.TabIndex = 8;
            this.Label6.Text = "Location of Point";
            // 
            // Label7
            // 
            this.Label7.Location = new System.Drawing.Point(10, 116);
            this.Label7.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label7.Name = "Label7";
            this.Label7.Size = new System.Drawing.Size(67, 16);
            this.Label7.TabIndex = 12;
            this.Label7.Text = "X Coord:";
            // 
            // pt1Long
            // 
            this.pt1Long.Location = new System.Drawing.Point(67, 112);
            this.pt1Long.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt1Long.Name = "pt1Long";
            this.pt1Long.Size = new System.Drawing.Size(105, 20);
            this.pt1Long.TabIndex = 2;
            // 
            // Label8
            // 
            this.Label8.Location = new System.Drawing.Point(10, 140);
            this.Label8.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label8.Name = "Label8";
            this.Label8.Size = new System.Drawing.Size(62, 16);
            this.Label8.TabIndex = 10;
            this.Label8.Text = "Y Coord:";
            // 
            // pt1Lat
            // 
            this.pt1Lat.Location = new System.Drawing.Point(67, 136);
            this.pt1Lat.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt1Lat.Name = "pt1Lat";
            this.pt1Lat.Size = new System.Drawing.Size(105, 20);
            this.pt1Lat.TabIndex = 3;
            // 
            // Label3
            // 
            this.Label3.AutoSize = true;
            this.Label3.Location = new System.Drawing.Point(24, 92);
            this.Label3.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label3.Name = "Label3";
            this.Label3.Size = new System.Drawing.Size(87, 13);
            this.Label3.TabIndex = 8;
            this.Label3.Text = "Location of Point";
            // 
            // Label9
            // 
            this.Label9.Location = new System.Drawing.Point(24, 68);
            this.Label9.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label9.Name = "Label9";
            this.Label9.Size = new System.Drawing.Size(19, 16);
            this.Label9.TabIndex = 6;
            this.Label9.Text = "Y:";
            // 
            // pt2Y
            // 
            this.pt2Y.Enabled = false;
            this.pt2Y.Location = new System.Drawing.Point(53, 64);
            this.pt2Y.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt2Y.Name = "pt2Y";
            this.pt2Y.Size = new System.Drawing.Size(105, 20);
            this.pt2Y.TabIndex = 1;
            // 
            // pt2Lat
            // 
            this.pt2Lat.Location = new System.Drawing.Point(67, 136);
            this.pt2Lat.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt2Lat.Name = "pt2Lat";
            this.pt2Lat.Size = new System.Drawing.Size(105, 20);
            this.pt2Lat.TabIndex = 3;
            // 
            // pt2Long
            // 
            this.pt2Long.Location = new System.Drawing.Point(67, 112);
            this.pt2Long.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt2Long.Name = "pt2Long";
            this.pt2Long.Size = new System.Drawing.Size(105, 20);
            this.pt2Long.TabIndex = 2;
            // 
            // Label11
            // 
            this.Label11.Location = new System.Drawing.Point(24, 44);
            this.Label11.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label11.Name = "Label11";
            this.Label11.Size = new System.Drawing.Size(19, 16);
            this.Label11.TabIndex = 2;
            this.Label11.Text = "X:";
            // 
            // pt2X
            // 
            this.pt2X.Enabled = false;
            this.pt2X.Location = new System.Drawing.Point(53, 40);
            this.pt2X.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt2X.Name = "pt2X";
            this.pt2X.Size = new System.Drawing.Size(105, 20);
            this.pt2X.TabIndex = 0;
            // 
            // Label13
            // 
            this.Label13.Location = new System.Drawing.Point(24, 20);
            this.Label13.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label13.Name = "Label13";
            this.Label13.Size = new System.Drawing.Size(139, 16);
            this.Label13.TabIndex = 7;
            this.Label13.Text = "Image Coordinates";
            // 
            // Label16
            // 
            this.Label16.Location = new System.Drawing.Point(10, 140);
            this.Label16.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label16.Name = "Label16";
            this.Label16.Size = new System.Drawing.Size(62, 16);
            this.Label16.TabIndex = 13;
            this.Label16.Text = "Y Coord:";
            // 
            // Label18
            // 
            this.Label18.Location = new System.Drawing.Point(10, 116);
            this.Label18.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label18.Name = "Label18";
            this.Label18.Size = new System.Drawing.Size(62, 16);
            this.Label18.TabIndex = 14;
            this.Label18.Text = "X Coord:";
            // 
            // Label14
            // 
            this.Label14.Location = new System.Drawing.Point(20, 92);
            this.Label14.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label14.Name = "Label14";
            this.Label14.Size = new System.Drawing.Size(87, 13);
            this.Label14.TabIndex = 0;
            // 
            // Label15
            // 
            this.Label15.Location = new System.Drawing.Point(20, 68);
            this.Label15.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label15.Name = "Label15";
            this.Label15.Size = new System.Drawing.Size(16, 16);
            this.Label15.TabIndex = 1;
            // 
            // pt3Y
            // 
            this.pt3Y.Enabled = false;
            this.pt3Y.Location = new System.Drawing.Point(44, 64);
            this.pt3Y.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt3Y.Name = "pt3Y";
            this.pt3Y.Size = new System.Drawing.Size(88, 20);
            this.pt3Y.TabIndex = 2;
            // 
            // pt3Lat
            // 
            this.pt3Lat.Location = new System.Drawing.Point(56, 136);
            this.pt3Lat.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt3Lat.Name = "pt3Lat";
            this.pt3Lat.Size = new System.Drawing.Size(88, 20);
            this.pt3Lat.TabIndex = 3;
            // 
            // pt3Long
            // 
            this.pt3Long.Location = new System.Drawing.Point(56, 112);
            this.pt3Long.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt3Long.Name = "pt3Long";
            this.pt3Long.Size = new System.Drawing.Size(88, 20);
            this.pt3Long.TabIndex = 4;
            // 
            // Label17
            // 
            this.Label17.Location = new System.Drawing.Point(20, 44);
            this.Label17.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label17.Name = "Label17";
            this.Label17.Size = new System.Drawing.Size(16, 16);
            this.Label17.TabIndex = 5;
            // 
            // pt3X
            // 
            this.pt3X.Enabled = false;
            this.pt3X.Location = new System.Drawing.Point(44, 40);
            this.pt3X.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.pt3X.Name = "pt3X";
            this.pt3X.Size = new System.Drawing.Size(88, 20);
            this.pt3X.TabIndex = 6;
            // 
            // Label19
            // 
            this.Label19.Location = new System.Drawing.Point(20, 20);
            this.Label19.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label19.Name = "Label19";
            this.Label19.Size = new System.Drawing.Size(116, 16);
            this.Label19.TabIndex = 7;
            this.Label19.Text = "Image Coordinates";
            // 
            // Label10
            // 
            this.Label10.Location = new System.Drawing.Point(8, 140);
            this.Label10.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label10.Name = "Label10";
            this.Label10.Size = new System.Drawing.Size(52, 16);
            this.Label10.TabIndex = 13;
            this.Label10.Text = "Y Coord:";
            // 
            // Label12
            // 
            this.Label12.Location = new System.Drawing.Point(8, 116);
            this.Label12.Margin = new System.Windows.Forms.Padding(4, 0, 4, 0);
            this.Label12.Name = "Label12";
            this.Label12.Size = new System.Drawing.Size(52, 16);
            this.Label12.TabIndex = 14;
            this.Label12.Text = "X Coord:";
            // 
            // Button3
            // 
            this.Button3.Location = new System.Drawing.Point(674, 471);
            this.Button3.Name = "Button3";
            this.Button3.Size = new System.Drawing.Size(92, 20);
            this.Button3.TabIndex = 4;
            this.Button3.Text = "&Georeference";
            this.Button3.Click += new System.EventHandler(this.Button3_Click);
            // 
            // chbAutoRectify
            // 
            this.chbAutoRectify.Checked = true;
            this.chbAutoRectify.CheckState = System.Windows.Forms.CheckState.Checked;
            this.chbAutoRectify.Location = new System.Drawing.Point(584, 248);
            this.chbAutoRectify.Name = "chbAutoRectify";
            this.chbAutoRectify.Size = new System.Drawing.Size(235, 28);
            this.chbAutoRectify.TabIndex = 19;
            this.chbAutoRectify.Text = "Rectify Such That North is Straight Up";
            // 
            // Button2
            // 
            this.Button2.Location = new System.Drawing.Point(443, 471);
            this.Button2.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.Button2.Name = "Button2";
            this.Button2.Size = new System.Drawing.Size(92, 20);
            this.Button2.TabIndex = 0;
            this.Button2.Text = "&Load File";
            this.Button2.Click += new System.EventHandler(this.Button2_Click);
            // 
            // Button1
            // 
            this.Button1.Location = new System.Drawing.Point(552, 473);
            this.Button1.Name = "Button1";
            this.Button1.Size = new System.Drawing.Size(92, 20);
            this.Button1.TabIndex = 20;
            this.Button1.Text = "&Start Over";
            this.Button1.Click += new System.EventHandler(this.Button1_Click);
            // 
            // Button4
            // 
            this.Button4.Location = new System.Drawing.Point(346, 471);
            this.Button4.Name = "Button4";
            this.Button4.Size = new System.Drawing.Size(76, 20);
            this.Button4.TabIndex = 5;
            this.Button4.Text = "&Close";
            this.Button4.Click += new System.EventHandler(this.Button4_Click);
            // 
            // LinkLabel1
            // 
            this.LinkLabel1.Location = new System.Drawing.Point(710, 279);
            this.LinkLabel1.Name = "LinkLabel1";
            this.LinkLabel1.Size = new System.Drawing.Size(56, 16);
            this.LinkLabel1.TabIndex = 21;
            this.LinkLabel1.TabStop = true;
            this.LinkLabel1.Text = "Warnings";
            this.LinkLabel1.LinkClicked += new System.Windows.Forms.LinkLabelLinkClickedEventHandler(this.LinkLabel1_LinkClicked);
            // 
            // rdZoomIn
            // 
            this.rdZoomIn.Appearance = System.Windows.Forms.Appearance.Button;
            this.rdZoomIn.Enabled = false;
            this.rdZoomIn.Location = new System.Drawing.Point(8, 471);
            this.rdZoomIn.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.rdZoomIn.Name = "rdZoomIn";
            this.rdZoomIn.Size = new System.Drawing.Size(72, 20);
            this.rdZoomIn.TabIndex = 22;
            this.rdZoomIn.Text = "Zoom In";
            this.rdZoomIn.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.rdZoomIn.CheckedChanged += new System.EventHandler(this.RdZoomIn_CheckedChanged);
            // 
            // rdZoomOut
            // 
            this.rdZoomOut.Appearance = System.Windows.Forms.Appearance.Button;
            this.rdZoomOut.Enabled = false;
            this.rdZoomOut.Location = new System.Drawing.Point(88, 473);
            this.rdZoomOut.Name = "rdZoomOut";
            this.rdZoomOut.Size = new System.Drawing.Size(72, 20);
            this.rdZoomOut.TabIndex = 23;
            this.rdZoomOut.Text = "Zoom Out";
            this.rdZoomOut.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.rdZoomOut.CheckedChanged += new System.EventHandler(this.RdZoomOut_CheckedChanged);
            // 
            // rdPan
            // 
            this.rdPan.Appearance = System.Windows.Forms.Appearance.Button;
            this.rdPan.Enabled = false;
            this.rdPan.Location = new System.Drawing.Point(170, 471);
            this.rdPan.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.rdPan.Name = "rdPan";
            this.rdPan.Size = new System.Drawing.Size(72, 20);
            this.rdPan.TabIndex = 24;
            this.rdPan.Text = "Pan";
            this.rdPan.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.rdPan.CheckedChanged += new System.EventHandler(this.RdPan_CheckedChanged);
            // 
            // rdSelectPt
            // 
            this.rdSelectPt.Appearance = System.Windows.Forms.Appearance.Button;
            this.rdSelectPt.Enabled = false;
            this.rdSelectPt.Location = new System.Drawing.Point(251, 471);
            this.rdSelectPt.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.rdSelectPt.Name = "rdSelectPt";
            this.rdSelectPt.Size = new System.Drawing.Size(84, 20);
            this.rdSelectPt.TabIndex = 25;
            this.rdSelectPt.Text = "Select Points";
            this.rdSelectPt.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.rdSelectPt.CheckedChanged += new System.EventHandler(this.RdSelectPt_CheckedChanged);
            // 
            // btnOk
            // 
            this.btnOk.Location = new System.Drawing.Point(681, 498);
            this.btnOk.Name = "btnOk";
            this.btnOk.Size = new System.Drawing.Size(75, 23);
            this.btnOk.TabIndex = 17;
            this.btnOk.Text = "Ok";
            this.btnOk.UseVisualStyleBackColor = true;
            this.btnOk.Click += new System.EventHandler(this.BtnOk_Click);
            // 
            // btnCancel
            // 
            this.btnCancel.Location = new System.Drawing.Point(569, 498);
            this.btnCancel.Name = "btnCancel";
            this.btnCancel.Size = new System.Drawing.Size(75, 23);
            this.btnCancel.TabIndex = 18;
            this.btnCancel.Text = "Cancel";
            this.btnCancel.UseVisualStyleBackColor = true;
            this.btnCancel.Click += new System.EventHandler(this.BtnCancel_Click);
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.Label6);
            this.groupBox1.Controls.Add(this.Label4);
            this.groupBox1.Controls.Add(this.pt1Y);
            this.groupBox1.Controls.Add(this.pt1Lat);
            this.groupBox1.Controls.Add(this.Label8);
            this.groupBox1.Controls.Add(this.pt1Long);
            this.groupBox1.Controls.Add(this.Label1);
            this.groupBox1.Controls.Add(this.Label7);
            this.groupBox1.Controls.Add(this.pt1X);
            this.groupBox1.Controls.Add(this.Label5);
            this.groupBox1.Location = new System.Drawing.Point(499, 68);
            this.groupBox1.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Padding = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.groupBox1.Size = new System.Drawing.Size(182, 168);
            this.groupBox1.TabIndex = 0;
            this.groupBox1.TabStop = false;
            this.groupBox1.Text = "First Point";
            // 
            // groupBox2
            // 
            this.groupBox2.Controls.Add(this.Label3);
            this.groupBox2.Controls.Add(this.Label9);
            this.groupBox2.Controls.Add(this.pt2Y);
            this.groupBox2.Controls.Add(this.pt2Lat);
            this.groupBox2.Controls.Add(this.pt2Long);
            this.groupBox2.Controls.Add(this.Label11);
            this.groupBox2.Controls.Add(this.pt2X);
            this.groupBox2.Controls.Add(this.Label13);
            this.groupBox2.Controls.Add(this.Label16);
            this.groupBox2.Controls.Add(this.Label18);
            this.groupBox2.Location = new System.Drawing.Point(686, 68);
            this.groupBox2.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.groupBox2.Name = "groupBox2";
            this.groupBox2.Padding = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.groupBox2.Size = new System.Drawing.Size(182, 168);
            this.groupBox2.TabIndex = 1;
            this.groupBox2.TabStop = false;
            this.groupBox2.Text = "Second Point";
            // 
            // groupBox3
            // 
            this.groupBox3.Controls.Add(this.Label14);
            this.groupBox3.Controls.Add(this.Label15);
            this.groupBox3.Controls.Add(this.pt3Y);
            this.groupBox3.Controls.Add(this.pt3Lat);
            this.groupBox3.Controls.Add(this.pt3Long);
            this.groupBox3.Controls.Add(this.Label17);
            this.groupBox3.Controls.Add(this.pt3X);
            this.groupBox3.Controls.Add(this.Label19);
            this.groupBox3.Controls.Add(this.Label10);
            this.groupBox3.Controls.Add(this.Label12);
            this.groupBox3.Location = new System.Drawing.Point(499, 268);
            this.groupBox3.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.groupBox3.Name = "groupBox3";
            this.groupBox3.Padding = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.groupBox3.Size = new System.Drawing.Size(182, 168);
            this.groupBox3.TabIndex = 2;
            this.groupBox3.TabStop = false;
            this.groupBox3.Text = "Point Three";
            // 
            // mapControl1
            // 
            this.mapControl1.AllowDrop = true;
            this.mapControl1.AnimationOnZooming = MW5.Api.Enums.AutoToggle.Auto;
            this.mapControl1.BackgroundColor = System.Drawing.Color.White;
            this.mapControl1.CurrentScale = 12.873164141655238D;
            this.mapControl1.CurrentZoom = -1;
            this.mapControl1.ExpandLayersOnAdding = true;
            this.mapControl1.ExtentHistory = 20;
            this.mapControl1.ExtentPad = 0.02D;
          //  envelope1.Tag = "";
          //  this.mapControl1.Extents = envelope1;
            this.mapControl1.GrabProjectionFromData = true;
            this.mapControl1.InertiaOnPanning = MW5.Api.Enums.AutoToggle.Auto;
            this.mapControl1.KnownExtents = MW5.Api.Enums.KnownExtents.None;
            this.mapControl1.Latitude = 0F;
            this.mapControl1.Location = new System.Drawing.Point(10, 55);
            this.mapControl1.Longitude = 0F;
            this.mapControl1.MapCursor = MW5.Api.Enums.MapCursor.ZoomIn;
            this.mapControl1.MapProjection = MW5.Api.Enums.MapProjection.None;
            this.mapControl1.MapUnits = MW5.Api.Enums.LengthUnits.Meters;
            this.mapControl1.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.mapControl1.MouseWheelSpeed = 0.5D;
            this.mapControl1.Name = "mapControl1";
   //         spatialReference1.Tag = "";
   //         this.mapControl1.Projection = spatialReference1;
            this.mapControl1.ResizeBehavior = MW5.Api.Enums.ResizeBehavior.Classic;
            this.mapControl1.ReuseTileBuffer = true;
            this.mapControl1.ScalebarUnits = MW5.Api.Enums.ScalebarUnits.GoogleStyle;
            this.mapControl1.ScalebarVisible = true;
            this.mapControl1.ShowCoordinates = MW5.Api.Enums.CoordinatesDisplay.Auto;
            this.mapControl1.ShowCoordinatesFormat = MW5.Api.Enums.AngleFormat.Degrees;
            this.mapControl1.ShowRedrawTime = false;
            this.mapControl1.ShowVersionNumber = false;
            this.mapControl1.Size = new System.Drawing.Size(481, 410);
            this.mapControl1.SystemCursor = MW5.Api.Enums.SystemCursor.MapDefault;
            this.mapControl1.TabIndex = 3;
            this.mapControl1.Tag = "";
            this.mapControl1.TileProvider = MW5.Api.Enums.TileProvider.OpenStreetMap;
            this.mapControl1.UdCursorHandle = 5570600;
            this.mapControl1.UseSeamlessPan = false;
            this.mapControl1.ZoomBehavior = MW5.Api.Enums.ZoomBehavior.UseTileLevels;
            this.mapControl1.ZoomBoxStyle = MW5.Api.Enums.ZoomBoxStyle.Blue;
            this.mapControl1.ZoomPercent = 0.3D;
            this.mapControl1.FileDropped += new System.EventHandler<MW5.Api.Events.FileDroppedEventArgs>(this.MapControl1_FileDropped);
            this.mapControl1.MouseDown += new System.EventHandler<System.Windows.Forms.MouseEventArgs>(this.MapControl1_MouseDown);
            // 
            // menuStrip1
            // 
            this.menuStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.fileToolStripMenuItem,
            this.helpToolStripMenuItem});
            this.menuStrip1.Location = new System.Drawing.Point(0, 0);
            this.menuStrip1.Name = "menuStrip1";
            this.menuStrip1.Size = new System.Drawing.Size(873, 24);
            this.menuStrip1.TabIndex = 26;
            this.menuStrip1.Text = "menuStrip1";
            // 
            // fileToolStripMenuItem
            // 
            this.fileToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.openToolStripMenuItem,
            this.toolStripSeparator,
            this.toolStripSeparator2,
            this.exitToolStripMenuItem});
            this.fileToolStripMenuItem.Name = "fileToolStripMenuItem";
            this.fileToolStripMenuItem.Size = new System.Drawing.Size(37, 20);
            this.fileToolStripMenuItem.Text = "&File";
            // 
            // openToolStripMenuItem
            // 
            this.openToolStripMenuItem.Image = ((System.Drawing.Image)(resources.GetObject("openToolStripMenuItem.Image")));
            this.openToolStripMenuItem.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.openToolStripMenuItem.Name = "openToolStripMenuItem";
            this.openToolStripMenuItem.ShortcutKeys = ((System.Windows.Forms.Keys)((System.Windows.Forms.Keys.Control | System.Windows.Forms.Keys.O)));
            this.openToolStripMenuItem.Size = new System.Drawing.Size(180, 22);
            this.openToolStripMenuItem.Text = "&Open";
            this.openToolStripMenuItem.Click += new System.EventHandler(this.openToolStripMenuItem_Click);
            // 
            // toolStripSeparator
            // 
            this.toolStripSeparator.Name = "toolStripSeparator";
            this.toolStripSeparator.Size = new System.Drawing.Size(177, 6);
            // 
            // toolStripSeparator2
            // 
            this.toolStripSeparator2.Name = "toolStripSeparator2";
            this.toolStripSeparator2.Size = new System.Drawing.Size(177, 6);
            // 
            // exitToolStripMenuItem
            // 
            this.exitToolStripMenuItem.Name = "exitToolStripMenuItem";
            this.exitToolStripMenuItem.Size = new System.Drawing.Size(180, 22);
            this.exitToolStripMenuItem.Text = "E&xit";
            this.exitToolStripMenuItem.Click += new System.EventHandler(this.exitToolStripMenuItem_Click);
            // 
            // helpToolStripMenuItem
            // 
            this.helpToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripSeparator5,
            this.aboutToolStripMenuItem});
            this.helpToolStripMenuItem.Name = "helpToolStripMenuItem";
            this.helpToolStripMenuItem.Size = new System.Drawing.Size(44, 20);
            this.helpToolStripMenuItem.Text = "&Help";
            // 
            // toolStripSeparator5
            // 
            this.toolStripSeparator5.Name = "toolStripSeparator5";
            this.toolStripSeparator5.Size = new System.Drawing.Size(177, 6);
            // 
            // aboutToolStripMenuItem
            // 
            this.aboutToolStripMenuItem.Name = "aboutToolStripMenuItem";
            this.aboutToolStripMenuItem.Size = new System.Drawing.Size(180, 22);
            this.aboutToolStripMenuItem.Text = "&About...";
            this.aboutToolStripMenuItem.Click += new System.EventHandler(this.aboutToolStripMenuItem_Click);
            // 
            // UserControl2
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.btnCancel);
            this.Controls.Add(this.btnOk);
            this.Controls.Add(this.rdSelectPt);
            this.Controls.Add(this.rdPan);
            this.Controls.Add(this.rdZoomOut);
            this.Controls.Add(this.rdZoomIn);
            this.Controls.Add(this.LinkLabel1);
            this.Controls.Add(this.Button4);
            this.Controls.Add(this.Button2);
            this.Controls.Add(this.Button1);
            this.Controls.Add(this.chbAutoRectify);
            this.Controls.Add(this.Button3);
            this.Controls.Add(this.Label2);
            this.Controls.Add(this.groupBox3);
            this.Controls.Add(this.groupBox2);
            this.Controls.Add(this.groupBox1);
            this.Controls.Add(this.mapControl1);
            this.Controls.Add(this.menuStrip1);
            this.Margin = new System.Windows.Forms.Padding(4, 3, 4, 3);
            this.Name = "UserControl2";
            this.Size = new System.Drawing.Size(873, 524);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            this.groupBox2.ResumeLayout(false);
            this.groupBox2.PerformLayout();
            this.groupBox3.ResumeLayout(false);
            this.groupBox3.PerformLayout();
            this.menuStrip1.ResumeLayout(false);
            this.menuStrip1.PerformLayout();
            this.ResumeLayout(false);
            this.PerformLayout();

        }
        #endregion


        private System.Windows.Forms.Label Label1;
        private System.Windows.Forms.Label Label2;
        private System.Windows.Forms.Label Label4;
        private System.Windows.Forms.Label Label5;
        private System.Windows.Forms.Label Label6;
        private System.Windows.Forms.Label Label7;
        private System.Windows.Forms.Label Label8;
        private System.Windows.Forms.Label Label3;
        private System.Windows.Forms.Label Label9;
        private System.Windows.Forms.Label Label11;
        private System.Windows.Forms.Label Label13;
        private System.Windows.Forms.Label Label14;
        private System.Windows.Forms.Label Label15;
        private System.Windows.Forms.Label Label17;
        private System.Windows.Forms.Label Label19;
        private System.Windows.Forms.Button Button3;
        private System.Windows.Forms.CheckBox chbAutoRectify;
        private System.Windows.Forms.Button Button2;
        private System.Windows.Forms.Button Button1;
        private System.Windows.Forms.Button Button4;
        private System.Windows.Forms.TextBox pt1X;
        private System.Windows.Forms.TextBox pt1Y;
        private System.Windows.Forms.TextBox pt1Long;
        private System.Windows.Forms.TextBox pt1Lat;
        private System.Windows.Forms.TextBox pt2Y;
        private System.Windows.Forms.TextBox pt2Lat;
        private System.Windows.Forms.TextBox pt2Long;
        private System.Windows.Forms.TextBox pt2X;
        private System.Windows.Forms.TextBox pt3Y;
        private System.Windows.Forms.TextBox pt3Lat;
        private System.Windows.Forms.TextBox pt3Long;
        private System.Windows.Forms.TextBox pt3X;
        private System.Windows.Forms.LinkLabel LinkLabel1;
        private System.Windows.Forms.Label Label10;
        private System.Windows.Forms.Label Label12;
        private System.Windows.Forms.Label Label16;
        private System.Windows.Forms.Label Label18;
        private System.Windows.Forms.RadioButton rdZoomIn;
        private System.Windows.Forms.RadioButton rdZoomOut;
        private System.Windows.Forms.RadioButton rdPan;
        private System.Windows.Forms.RadioButton rdSelectPt;
        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.GroupBox groupBox2;
        private System.Windows.Forms.GroupBox groupBox3;
        private MW5.Api.Map.MapControl mapControl1;
        public System.Windows.Forms.Button btnOk;
        public System.Windows.Forms.Button btnCancel;
        private System.Windows.Forms.MenuStrip menuStrip1;
        private System.Windows.Forms.ToolStripMenuItem fileToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem openToolStripMenuItem;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator2;
        private System.Windows.Forms.ToolStripMenuItem exitToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem helpToolStripMenuItem;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator5;
        private System.Windows.Forms.ToolStripMenuItem aboutToolStripMenuItem;
    }
}
