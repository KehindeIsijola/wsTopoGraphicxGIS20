namespace EPSG_Reference
{

    partial class UserControl1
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

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(UserControl1));
            MW5.Api.Concrete.SpatialReference spatialReference1 = new MW5.Api.Concrete.SpatialReference();
            this.splitContainer1 = new System.Windows.Forms.SplitContainer();
            this.statusStrip1 = new System.Windows.Forms.StatusStrip();
            this.lblPosition = new System.Windows.Forms.ToolStripStatusLabel();
            this.lblViewBounds = new System.Windows.Forms.ToolStripStatusLabel();
            this.lblSelection = new System.Windows.Forms.ToolStripStatusLabel();
            this.lblGCS = new System.Windows.Forms.ToolStripStatusLabel();
            this.lblPCS = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStrip1 = new System.Windows.Forms.ToolStrip();
            this.btnZoomIn = new System.Windows.Forms.ToolStripButton();
            this.btnZoomOut = new System.Windows.Forms.ToolStripButton();
            this.btnPan = new System.Windows.Forms.ToolStripButton();
            this.toolStripSeparator1 = new System.Windows.Forms.ToolStripSeparator();
            this.btnSelect = new System.Windows.Forms.ToolStripButton();
            this.btnClearExtents = new System.Windows.Forms.ToolStripButton();
            this.toolStripSeparator2 = new System.Windows.Forms.ToolStripSeparator();
            this.btnFillCountryByArea = new System.Windows.Forms.ToolStripButton();
            this.axMap1 = new MW5.Projections.Controls.ProjectionMap();
            this.splitContainer2 = new System.Windows.Forms.SplitContainer();
            this.projectionTreeView1 = new MW5.Projections.Controls.ProjectionTreeView();
            this.panel1 = new System.Windows.Forms.Panel();
            this.panel2 = new System.Windows.Forms.Panel();
            this.textBox1 = new MW5.Projections.Controls.ProjectionTextBox();
            this.BtnOk = new System.Windows.Forms.Button();
            this.BtnCancel = new System.Windows.Forms.Button();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).BeginInit();
            this.splitContainer1.Panel1.SuspendLayout();
            this.splitContainer1.Panel2.SuspendLayout();
            this.splitContainer1.SuspendLayout();
            this.statusStrip1.SuspendLayout();
            this.toolStrip1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer2)).BeginInit();
            this.splitContainer2.Panel1.SuspendLayout();
            this.splitContainer2.Panel2.SuspendLayout();
            this.splitContainer2.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.projectionTreeView1)).BeginInit();
            this.panel1.SuspendLayout();
            this.panel2.SuspendLayout();
            this.SuspendLayout();
            // 
            // splitContainer1
            // 
            this.splitContainer1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.splitContainer1.Location = new System.Drawing.Point(0, 0);
            this.splitContainer1.Name = "splitContainer1";
            // 
            // splitContainer1.Panel1
            // 
            this.splitContainer1.Panel1.Controls.Add(this.BtnCancel);
            this.splitContainer1.Panel1.Controls.Add(this.BtnOk);
            this.splitContainer1.Panel1.Controls.Add(this.statusStrip1);
            this.splitContainer1.Panel1.Controls.Add(this.toolStrip1);
            this.splitContainer1.Panel1.Controls.Add(this.axMap1);
            // 
            // splitContainer1.Panel2
            // 
            this.splitContainer1.Panel2.Controls.Add(this.splitContainer2);
            this.splitContainer1.Size = new System.Drawing.Size(686, 444);
            this.splitContainer1.SplitterDistance = 491;
            this.splitContainer1.TabIndex = 14;
            // 
            // statusStrip1
            // 
            this.statusStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.lblPosition,
            this.lblViewBounds,
            this.lblSelection,
            this.lblGCS,
            this.lblPCS});
            this.statusStrip1.Location = new System.Drawing.Point(0, 422);
            this.statusStrip1.Name = "statusStrip1";
            this.statusStrip1.Size = new System.Drawing.Size(491, 22);
            this.statusStrip1.TabIndex = 16;
            this.statusStrip1.Text = "statusStrip1";
            // 
            // lblPosition
            // 
            this.lblPosition.Name = "lblPosition";
            this.lblPosition.Size = new System.Drawing.Size(50, 17);
            this.lblPosition.Text = "Position";
            // 
            // lblViewBounds
            // 
            this.lblViewBounds.Name = "lblViewBounds";
            this.lblViewBounds.Size = new System.Drawing.Size(72, 17);
            this.lblViewBounds.Text = "ViewBounds";
            // 
            // lblSelection
            // 
            this.lblSelection.Name = "lblSelection";
            this.lblSelection.Size = new System.Drawing.Size(55, 17);
            this.lblSelection.Text = "Selection";
            // 
            // lblGCS
            // 
            this.lblGCS.Name = "lblGCS";
            this.lblGCS.Size = new System.Drawing.Size(29, 17);
            this.lblGCS.Text = "GCS";
            // 
            // lblPCS
            // 
            this.lblPCS.Name = "lblPCS";
            this.lblPCS.Size = new System.Drawing.Size(28, 17);
            this.lblPCS.Text = "PCS";
            // 
            // toolStrip1
            // 
            this.toolStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.btnZoomIn,
            this.btnZoomOut,
            this.btnPan,
            this.toolStripSeparator1,
            this.btnSelect,
            this.btnClearExtents,
            this.toolStripSeparator2,
            this.btnFillCountryByArea});
            this.toolStrip1.Location = new System.Drawing.Point(0, 0);
            this.toolStrip1.Name = "toolStrip1";
            this.toolStrip1.Size = new System.Drawing.Size(491, 25);
            this.toolStrip1.TabIndex = 15;
            this.toolStrip1.Text = "toolStrip1";
            this.toolStrip1.ItemClicked += new System.Windows.Forms.ToolStripItemClickedEventHandler(this.toolStrip1_ItemClicked);
            // 
            // btnZoomIn
            // 
            this.btnZoomIn.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.btnZoomIn.Image = global::EPSG_Reference.Properties.Resources.zoom_outNew;
            this.btnZoomIn.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnZoomIn.Name = "btnZoomIn";
            this.btnZoomIn.Size = new System.Drawing.Size(23, 22);
            this.btnZoomIn.Text = "ZoomIn";
            // 
            // btnZoomOut
            // 
            this.btnZoomOut.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.btnZoomOut.Image = global::EPSG_Reference.Properties.Resources.zoom_inNew;
            this.btnZoomOut.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnZoomOut.Name = "btnZoomOut";
            this.btnZoomOut.Size = new System.Drawing.Size(23, 22);
            this.btnZoomOut.Text = "ZoomOut";
            // 
            // btnPan
            // 
            this.btnPan.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.btnPan.Image = global::EPSG_Reference.Properties.Resources.pan;
            this.btnPan.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnPan.Name = "btnPan";
            this.btnPan.Size = new System.Drawing.Size(23, 22);
            this.btnPan.Text = "Pan";
            // 
            // toolStripSeparator1
            // 
            this.toolStripSeparator1.Name = "toolStripSeparator1";
            this.toolStripSeparator1.Size = new System.Drawing.Size(6, 25);
            // 
            // btnSelect
            // 
            this.btnSelect.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.btnSelect.Image = global::EPSG_Reference.Properties.Resources.zoom_selectionNew;
            this.btnSelect.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnSelect.Name = "btnSelect";
            this.btnSelect.Size = new System.Drawing.Size(23, 22);
            this.btnSelect.Text = "Select";
            // 
            // btnClearExtents
            // 
            this.btnClearExtents.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.btnClearExtents.Image = global::EPSG_Reference.Properties.Resources.zoom_extentNew1;
            this.btnClearExtents.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnClearExtents.Name = "btnClearExtents";
            this.btnClearExtents.Size = new System.Drawing.Size(23, 22);
            this.btnClearExtents.Text = "ClearExtents";
            // 
            // toolStripSeparator2
            // 
            this.toolStripSeparator2.Name = "toolStripSeparator2";
            this.toolStripSeparator2.Size = new System.Drawing.Size(6, 25);
            // 
            // btnFillCountryByArea
            // 
            this.btnFillCountryByArea.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.btnFillCountryByArea.Image = ((System.Drawing.Image)(resources.GetObject("btnFillCountryByArea.Image")));
            this.btnFillCountryByArea.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnFillCountryByArea.Name = "btnFillCountryByArea";
            this.btnFillCountryByArea.Size = new System.Drawing.Size(23, 22);
            this.btnFillCountryByArea.Text = "FillCountryByArea";
            this.btnFillCountryByArea.Click += new System.EventHandler(this.btnFillCountryByArea_Click);
            // 
            // axMap1
            // 
            this.axMap1.AllowDrop = true;
            this.axMap1.AnimationOnZooming = MW5.Api.Enums.AutoToggle.Auto;
            this.axMap1.BackgroundColor = System.Drawing.Color.White;
            this.axMap1.CurrentScale = 7.2354929909230048D;
            this.axMap1.CurrentZoom = -1;
            this.axMap1.ExtentHistory = 20;
            this.axMap1.ExtentPad = 0.02D;
            this.axMap1.GrabProjectionFromData = true;
            this.axMap1.InertiaOnPanning = MW5.Api.Enums.AutoToggle.Auto;
            this.axMap1.KnownExtents = MW5.Api.Enums.KnownExtents.None;
            this.axMap1.Latitude = 0F;
            this.axMap1.Location = new System.Drawing.Point(24, 31);
            this.axMap1.Longitude = 0F;
            this.axMap1.MapCursor = MW5.Api.Enums.MapCursor.ZoomIn;
            this.axMap1.MapProjection = MW5.Api.Enums.MapProjection.None;
            this.axMap1.MapUnits = MW5.Api.Enums.LengthUnits.Meters;
            this.axMap1.MouseWheelSpeed = 0.5D;
            this.axMap1.Name = "axMap1";
            spatialReference1.Tag = "";
            this.axMap1.Projection = spatialReference1;
            this.axMap1.ResizeBehavior = MW5.Api.Enums.ResizeBehavior.Classic;
            this.axMap1.ReuseTileBuffer = true;
            this.axMap1.ScalebarUnits = MW5.Api.Enums.ScalebarUnits.GoogleStyle;
            this.axMap1.ScalebarVisible = true;
            this.axMap1.ShowCoordinates = MW5.Api.Enums.CoordinatesDisplay.Auto;
            this.axMap1.ShowCoordinatesFormat = MW5.Api.Enums.AngleFormat.Degrees;
            this.axMap1.ShowRedrawTime = false;
            this.axMap1.ShowVersionNumber = false;
            this.axMap1.Size = new System.Drawing.Size(433, 348);
            this.axMap1.SystemCursor = MW5.Api.Enums.SystemCursor.MapDefault;
            this.axMap1.TabIndex = 0;
            this.axMap1.Tag = "";
            this.axMap1.TileProvider = MW5.Api.Enums.TileProvider.OpenStreetMap;
            this.axMap1.UdCursorHandle = 0;
            this.axMap1.UseSeamlessPan = false;
            this.axMap1.ZoomBehavior = MW5.Api.Enums.ZoomBehavior.UseTileLevels;
            this.axMap1.ZoomBoxStyle = MW5.Api.Enums.ZoomBoxStyle.Blue;
            this.axMap1.ZoomPercent = 0.3D;
            this.axMap1.SelectBoxFinal += new System.EventHandler<MW5.Api.Events.SelectBoxFinalEventArgs>(this.axMap1_SelectBoxFinal);
            this.axMap1.MouseMove += new System.EventHandler<System.Windows.Forms.MouseEventArgs>(this.axMap1_MouseMove);
            // 
            // splitContainer2
            // 
            this.splitContainer2.Dock = System.Windows.Forms.DockStyle.Fill;
            this.splitContainer2.Location = new System.Drawing.Point(0, 0);
            this.splitContainer2.Name = "splitContainer2";
            this.splitContainer2.Orientation = System.Windows.Forms.Orientation.Horizontal;
            // 
            // splitContainer2.Panel1
            // 
            this.splitContainer2.Panel1.Controls.Add(this.projectionTreeView1);
            // 
            // splitContainer2.Panel2
            // 
            this.splitContainer2.Panel2.Controls.Add(this.panel1);
            this.splitContainer2.Size = new System.Drawing.Size(191, 444);
            this.splitContainer2.SplitterDistance = 278;
            this.splitContainer2.TabIndex = 15;
            // 
            // projectionTreeView1
            // 
            this.projectionTreeView1.ApplyStyle = true;
            this.projectionTreeView1.BeforeTouchSize = new System.Drawing.Size(189, 265);
            this.projectionTreeView1.CanSelectDisabledNode = false;
            // 
            // 
            // 
            this.projectionTreeView1.HelpTextControl.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.projectionTreeView1.HelpTextControl.Location = new System.Drawing.Point(0, 0);
            this.projectionTreeView1.HelpTextControl.Name = "helpText";
            this.projectionTreeView1.HelpTextControl.Size = new System.Drawing.Size(49, 15);
            this.projectionTreeView1.HelpTextControl.TabIndex = 0;
            this.projectionTreeView1.HelpTextControl.Text = "help text";
            this.projectionTreeView1.HideSelection = false;
            this.projectionTreeView1.Location = new System.Drawing.Point(0, 0);
            this.projectionTreeView1.MetroColor = System.Drawing.Color.FromArgb(((int)(((byte)(22)))), ((int)(((byte)(165)))), ((int)(((byte)(220)))));
            this.projectionTreeView1.Name = "projectionTreeView1";
            this.projectionTreeView1.ShowFocusRect = true;
            this.projectionTreeView1.ShowSuperTooltip = true;
            this.projectionTreeView1.Size = new System.Drawing.Size(189, 265);
            this.projectionTreeView1.TabIndex = 0;
            this.projectionTreeView1.Text = "projectionTreeView1";
            // 
            // 
            // 
            this.projectionTreeView1.ToolTipControl.BackColor = System.Drawing.SystemColors.Info;
            this.projectionTreeView1.ToolTipControl.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.projectionTreeView1.ToolTipControl.Location = new System.Drawing.Point(0, 0);
            this.projectionTreeView1.ToolTipControl.Name = "toolTip";
            this.projectionTreeView1.ToolTipControl.Size = new System.Drawing.Size(41, 15);
            this.projectionTreeView1.ToolTipControl.TabIndex = 1;
            this.projectionTreeView1.ToolTipControl.Text = "toolTip";
            this.projectionTreeView1.ToolTipDuration = 0;
            this.projectionTreeView1.CoordinateSystemSelected += new System.EventHandler<MW5.Projections.Controls.CoordinateSystemEventArgs>(this.projectionTreeView1_CoordinateSystemSelected);
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.panel2);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel1.Location = new System.Drawing.Point(0, 0);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(191, 162);
            this.panel1.TabIndex = 14;
            // 
            // panel2
            // 
            this.panel2.Controls.Add(this.textBox1);
            this.panel2.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel2.Location = new System.Drawing.Point(0, 0);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(191, 162);
            this.panel2.TabIndex = 1;
            // 
            // textBox1
            // 
            this.textBox1.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F);
            this.textBox1.Location = new System.Drawing.Point(3, 2);
            this.textBox1.Name = "textBox1";
            this.textBox1.Size = new System.Drawing.Size(183, 147);
            this.textBox1.TabIndex = 0;
            this.textBox1.Text = "";
            // 
            // BtnOk
            // 
            this.BtnOk.Location = new System.Drawing.Point(324, 396);
            this.BtnOk.Name = "BtnOk";
            this.BtnOk.Size = new System.Drawing.Size(75, 23);
            this.BtnOk.TabIndex = 17;
            this.BtnOk.Text = "OK";
            this.BtnOk.UseVisualStyleBackColor = true;
            this.BtnOk.Click += new System.EventHandler(this.BtnOk_Click);
            // 
            // BtnCancel
            // 
            this.BtnCancel.Location = new System.Drawing.Point(226, 396);
            this.BtnCancel.Name = "BtnCancel";
            this.BtnCancel.Size = new System.Drawing.Size(75, 23);
            this.BtnCancel.TabIndex = 18;
            this.BtnCancel.Text = "Cancel";
            this.BtnCancel.UseVisualStyleBackColor = true;
            this.BtnCancel.Click += new System.EventHandler(this.BtnCancel_Click);
            // 
            // UserControl1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.splitContainer1);
            this.Name = "UserControl1";
            this.Size = new System.Drawing.Size(686, 444);
            this.splitContainer1.Panel1.ResumeLayout(false);
            this.splitContainer1.Panel1.PerformLayout();
            this.splitContainer1.Panel2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).EndInit();
            this.splitContainer1.ResumeLayout(false);
            this.statusStrip1.ResumeLayout(false);
            this.statusStrip1.PerformLayout();
            this.toolStrip1.ResumeLayout(false);
            this.toolStrip1.PerformLayout();
            this.splitContainer2.Panel1.ResumeLayout(false);
            this.splitContainer2.Panel2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer2)).EndInit();
            this.splitContainer2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.projectionTreeView1)).EndInit();
            this.panel1.ResumeLayout(false);
            this.panel2.ResumeLayout(false);
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.SplitContainer splitContainer1;
        private System.Windows.Forms.SplitContainer splitContainer2;
        private System.Windows.Forms.Panel panel2;
        private System.Windows.Forms.Panel panel1;
        private MW5.Projections.Controls.ProjectionMap axMap1;
        private MW5.Projections.Controls.ProjectionTreeView projectionTreeView1;
        private System.Windows.Forms.StatusStrip statusStrip1;
        private System.Windows.Forms.ToolStrip toolStrip1;
        private System.Windows.Forms.ToolStripButton btnZoomIn;
        private System.Windows.Forms.ToolStripButton btnZoomOut;
        private System.Windows.Forms.ToolStripButton btnPan;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator1;
        private System.Windows.Forms.ToolStripButton btnSelect;
        private System.Windows.Forms.ToolStripButton btnClearExtents;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator2;
        private System.Windows.Forms.ToolStripButton btnFillCountryByArea;
        private System.Windows.Forms.ToolStripStatusLabel lblPosition;
        private System.Windows.Forms.ToolStripStatusLabel lblViewBounds;
        private System.Windows.Forms.ToolStripStatusLabel lblSelection;
        private System.Windows.Forms.ToolStripStatusLabel lblGCS;
        private System.Windows.Forms.ToolStripStatusLabel lblPCS;
        private MW5.Projections.Controls.ProjectionTextBox textBox1;
        public System.Windows.Forms.Button BtnOk;
        public System.Windows.Forms.Button BtnCancel;
    }
}