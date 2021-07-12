namespace ProjectionViewer
{
    partial class ProjectionForm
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
        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            MW5.Api.Concrete.Envelope envelope2 = new MW5.Api.Concrete.Envelope();
           // MW5.Api.Concrete.SpatialReference spatialReference2 = new MW5.Api.Concrete.SpatialReference();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(ProjectionForm));
            this.btnUpdateAreas = new System.Windows.Forms.Button();
            this.splitContainer1 = new System.Windows.Forms.SplitContainer();
            this.projectionTreeView1 = new MW5.Projections.Controls.ProjectionTreeView();
            this.splitContainer2 = new System.Windows.Forms.SplitContainer();
            this.projectionMap1 = new MW5.Projections.Controls.ProjectionMap();
            this.panel1 = new System.Windows.Forms.Panel();
            this.panel2 = new System.Windows.Forms.Panel();
            this.projectionTextBox1 = new MW5.Projections.Controls.ProjectionTextBox();
            this.btnSetExtents = new System.Windows.Forms.Button();
            this.toolStrip1 = new System.Windows.Forms.ToolStrip();
            this.btnZoomIn = new System.Windows.Forms.ToolStripButton();
            this.btnZoomOut = new System.Windows.Forms.ToolStripButton();
            this.btnPan = new System.Windows.Forms.ToolStripButton();
            this.toolStripSeparator1 = new System.Windows.Forms.ToolStripSeparator();
            this.btnSelect = new System.Windows.Forms.ToolStripButton();
            this.btnClearExtents = new System.Windows.Forms.ToolStripButton();
            this.toolStripSeparator2 = new System.Windows.Forms.ToolStripSeparator();
            this.btnFillCountryByArea = new System.Windows.Forms.ToolStripButton();
            this.statusStrip1 = new System.Windows.Forms.StatusStrip();
            this.lblPosition = new System.Windows.Forms.ToolStripStatusLabel();
            this.lblViewBounds = new System.Windows.Forms.ToolStripStatusLabel();
            this.lblSelection = new System.Windows.Forms.ToolStripStatusLabel();
            this.lblGCS = new System.Windows.Forms.ToolStripStatusLabel();
            this.lblPCS = new System.Windows.Forms.ToolStripStatusLabel();
            this.lblEpsgCode = new System.Windows.Forms.ToolStripStatusLabel();
            this.btnOk = new System.Windows.Forms.Button();
            this.btnCancel = new System.Windows.Forms.Button();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).BeginInit();
            this.splitContainer1.Panel1.SuspendLayout();
            this.splitContainer1.Panel2.SuspendLayout();
            this.splitContainer1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.projectionTreeView1)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer2)).BeginInit();
            this.splitContainer2.Panel1.SuspendLayout();
            this.splitContainer2.Panel2.SuspendLayout();
            this.splitContainer2.SuspendLayout();
            this.panel1.SuspendLayout();
            this.panel2.SuspendLayout();
            this.toolStrip1.SuspendLayout();
            this.statusStrip1.SuspendLayout();
            this.SuspendLayout();
            // 
            // btnUpdateAreas
            // 
            this.btnUpdateAreas.Location = new System.Drawing.Point(793, 406);
            this.btnUpdateAreas.Name = "btnUpdateAreas";
            this.btnUpdateAreas.Size = new System.Drawing.Size(90, 26);
            this.btnUpdateAreas.TabIndex = 6;
            this.btnUpdateAreas.Text = "Update Areas";
            this.btnUpdateAreas.UseVisualStyleBackColor = true;
            this.btnUpdateAreas.Visible = false;
            // 
            // splitContainer1
            // 
            this.splitContainer1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.splitContainer1.Location = new System.Drawing.Point(0, 25);
            this.splitContainer1.Name = "splitContainer1";
            // 
            // splitContainer1.Panel1
            // 
            this.splitContainer1.Panel1.Controls.Add(this.projectionTreeView1);
            // 
            // splitContainer1.Panel2
            // 
            this.splitContainer1.Panel2.Controls.Add(this.splitContainer2);
            this.splitContainer1.Size = new System.Drawing.Size(670, 356);
            this.splitContainer1.SplitterDistance = 410;
            this.splitContainer1.TabIndex = 14;
            // 
            // projectionTreeView1
            // 
            this.projectionTreeView1.ApplyStyle = true;
            this.projectionTreeView1.BeforeTouchSize = new System.Drawing.Size(414, 389);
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
            this.projectionTreeView1.Location = new System.Drawing.Point(3, 3);
            this.projectionTreeView1.MetroColor = System.Drawing.Color.FromArgb(((int)(((byte)(22)))), ((int)(((byte)(165)))), ((int)(((byte)(220)))));
            this.projectionTreeView1.Name = "projectionTreeView1";
            this.projectionTreeView1.ShowFocusRect = true;
            this.projectionTreeView1.ShowSuperTooltip = true;
            this.projectionTreeView1.Size = new System.Drawing.Size(414, 389);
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
            this.projectionTreeView1.CoordinateSystemSelected += new System.EventHandler<MW5.Projections.Controls.CoordinateSystemEventArgs>(this.ProjectionTreeView1_CoordinateSystemSelected);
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
            this.splitContainer2.Panel1.Controls.Add(this.projectionMap1);
            // 
            // splitContainer2.Panel2
            // 
            this.splitContainer2.Panel2.Controls.Add(this.panel1);
            this.splitContainer2.Size = new System.Drawing.Size(256, 356);
            this.splitContainer2.SplitterDistance = 223;
            this.splitContainer2.TabIndex = 15;
            // 
            // projectionMap1
            // 
            this.projectionMap1.AllowDrop = true;
            this.projectionMap1.AnimationOnZooming = MW5.Api.Enums.AutoToggle.Auto;
            this.projectionMap1.BackgroundColor = System.Drawing.Color.White;
            this.projectionMap1.CurrentScale = 295829355.15281969D;
            this.projectionMap1.CurrentZoom = 1;
            this.projectionMap1.ExpandLayersOnAdding = true;
            this.projectionMap1.ExtentHistory = 20;
            this.projectionMap1.ExtentPad = 0.02D;
            envelope2.Tag = "";
            //this.projectionMap1.Extents = envelope2;
            this.projectionMap1.GrabProjectionFromData = true;
            this.projectionMap1.InertiaOnPanning = MW5.Api.Enums.AutoToggle.Auto;
            this.projectionMap1.KnownExtents = MW5.Api.Enums.KnownExtents.None;
            this.projectionMap1.Latitude = 38.17556F;
            this.projectionMap1.Location = new System.Drawing.Point(4, 16);
            this.projectionMap1.Longitude = -95.85063F;
            this.projectionMap1.MapCursor = MW5.Api.Enums.MapCursor.ZoomIn;
            this.projectionMap1.MapProjection = MW5.Api.Enums.MapProjection.GoogleMercator;
            this.projectionMap1.MapUnits = MW5.Api.Enums.LengthUnits.Meters;
            this.projectionMap1.MouseWheelSpeed = 0.5D;
            this.projectionMap1.Name = "projectionMap1";
          //  spatialReference2.Tag = "";
         //   this.projectionMap1.Projection = spatialReference2;
            this.projectionMap1.ResizeBehavior = MW5.Api.Enums.ResizeBehavior.Classic;
            this.projectionMap1.ReuseTileBuffer = true;
            this.projectionMap1.ScalebarUnits = MW5.Api.Enums.ScalebarUnits.GoogleStyle;
            this.projectionMap1.ScalebarVisible = true;
            this.projectionMap1.ShowCoordinates = MW5.Api.Enums.CoordinatesDisplay.Auto;
            this.projectionMap1.ShowCoordinatesFormat = MW5.Api.Enums.AngleFormat.Degrees;
            this.projectionMap1.ShowRedrawTime = false;
            this.projectionMap1.ShowVersionNumber = false;
            this.projectionMap1.Size = new System.Drawing.Size(254, 229);
            this.projectionMap1.SystemCursor = MW5.Api.Enums.SystemCursor.MapDefault;
            this.projectionMap1.TabIndex = 0;
            this.projectionMap1.Tag = "";
            this.projectionMap1.TileProvider = MW5.Api.Enums.TileProvider.OpenStreetMap;
            this.projectionMap1.UdCursorHandle = 0;
            this.projectionMap1.UseSeamlessPan = false;
            this.projectionMap1.ZoomBehavior = MW5.Api.Enums.ZoomBehavior.UseTileLevels;
            this.projectionMap1.ZoomBoxStyle = MW5.Api.Enums.ZoomBoxStyle.Blue;
            this.projectionMap1.ZoomPercent = 0.3D;
            this.projectionMap1.SelectBoxFinal += new System.EventHandler<MW5.Api.Events.SelectBoxFinalEventArgs>(this.ProjectionMap1_SelectBoxFinal);
            this.projectionMap1.MouseMove += new System.EventHandler<System.Windows.Forms.MouseEventArgs>(this.ProjectionMap1_MouseMove);
            // 
            // panel1
            // 
            this.panel1.AutoSize = true;
            this.panel1.Controls.Add(this.panel2);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel1.Location = new System.Drawing.Point(0, 0);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(256, 129);
            this.panel1.TabIndex = 14;
            // 
            // panel2
            // 
            this.panel2.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.panel2.Controls.Add(this.projectionTextBox1);
            this.panel2.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel2.Location = new System.Drawing.Point(0, 0);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(256, 129);
            this.panel2.TabIndex = 1;
            // 
            // projectionTextBox1
            // 
            this.projectionTextBox1.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F);
            this.projectionTextBox1.Location = new System.Drawing.Point(3, 2);
            this.projectionTextBox1.Name = "projectionTextBox1";
            this.projectionTextBox1.Size = new System.Drawing.Size(254, 136);
            this.projectionTextBox1.TabIndex = 0;
            this.projectionTextBox1.Text = "";
            // 
            // btnSetExtents
            // 
            this.btnSetExtents.Location = new System.Drawing.Point(793, 374);
            this.btnSetExtents.Name = "btnSetExtents";
            this.btnSetExtents.Size = new System.Drawing.Size(77, 26);
            this.btnSetExtents.TabIndex = 14;
            this.btnSetExtents.Text = "Limit extents";
            this.btnSetExtents.UseVisualStyleBackColor = true;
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
            this.toolStrip1.Size = new System.Drawing.Size(670, 25);
            this.toolStrip1.TabIndex = 15;
            this.toolStrip1.Text = "toolStrip1";
            // 
            // btnZoomIn
            // 
            this.btnZoomIn.Checked = true;
            this.btnZoomIn.CheckState = System.Windows.Forms.CheckState.Checked;
            this.btnZoomIn.ImageScaling = System.Windows.Forms.ToolStripItemImageScaling.None;
            this.btnZoomIn.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnZoomIn.Name = "btnZoomIn";
            this.btnZoomIn.Size = new System.Drawing.Size(56, 22);
            this.btnZoomIn.Text = "Zoom in";
            this.btnZoomIn.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageAboveText;
            // 
            // btnZoomOut
            // 
            this.btnZoomOut.ImageScaling = System.Windows.Forms.ToolStripItemImageScaling.None;
            this.btnZoomOut.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnZoomOut.Name = "btnZoomOut";
            this.btnZoomOut.Size = new System.Drawing.Size(64, 22);
            this.btnZoomOut.Text = "Zoom out";
            this.btnZoomOut.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageAboveText;
            // 
            // btnPan
            // 
            this.btnPan.ImageScaling = System.Windows.Forms.ToolStripItemImageScaling.None;
            this.btnPan.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnPan.Name = "btnPan";
            this.btnPan.Size = new System.Drawing.Size(58, 22);
            this.btnPan.Text = "Pan map";
            this.btnPan.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageAboveText;
            // 
            // toolStripSeparator1
            // 
            this.toolStripSeparator1.Name = "toolStripSeparator1";
            this.toolStripSeparator1.Size = new System.Drawing.Size(6, 25);
            // 
            // btnSelect
            // 
            this.btnSelect.ImageScaling = System.Windows.Forms.ToolStripItemImageScaling.None;
            this.btnSelect.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnSelect.Name = "btnSelect";
            this.btnSelect.Size = new System.Drawing.Size(70, 22);
            this.btnSelect.Text = "Set bounds";
            this.btnSelect.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageAboveText;
            // 
            // btnClearExtents
            // 
            this.btnClearExtents.ImageScaling = System.Windows.Forms.ToolStripItemImageScaling.None;
            this.btnClearExtents.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnClearExtents.Name = "btnClearExtents";
            this.btnClearExtents.Size = new System.Drawing.Size(81, 22);
            this.btnClearExtents.Text = "Clear bounds";
            this.btnClearExtents.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageAboveText;
            // 
            // toolStripSeparator2
            // 
            this.toolStripSeparator2.Name = "toolStripSeparator2";
            this.toolStripSeparator2.Size = new System.Drawing.Size(6, 25);
            // 
            // btnFillCountryByArea
            // 
            this.btnFillCountryByArea.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Text;
            this.btnFillCountryByArea.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnFillCountryByArea.Name = "btnFillCountryByArea";
            this.btnFillCountryByArea.Size = new System.Drawing.Size(115, 22);
            this.btnFillCountryByArea.Text = "Fill Area by Country";
            this.btnFillCountryByArea.Visible = false;
            // 
            // statusStrip1
            // 
            this.statusStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.lblPosition,
            this.lblViewBounds,
            this.lblSelection,
            this.lblGCS,
            this.lblPCS,
            this.lblEpsgCode});
            this.statusStrip1.Location = new System.Drawing.Point(0, 381);
            this.statusStrip1.Name = "statusStrip1";
            this.statusStrip1.Size = new System.Drawing.Size(670, 24);
            this.statusStrip1.TabIndex = 16;
            this.statusStrip1.Text = "statusStrip1";
            // 
            // lblPosition
            // 
            this.lblPosition.BorderSides = System.Windows.Forms.ToolStripStatusLabelBorderSides.Right;
            this.lblPosition.BorderStyle = System.Windows.Forms.Border3DStyle.Etched;
            this.lblPosition.Name = "lblPosition";
            this.lblPosition.Size = new System.Drawing.Size(77, 19);
            this.lblPosition.Text = "X=0.0; Y=0.0";
            // 
            // lblViewBounds
            // 
            this.lblViewBounds.Name = "lblViewBounds";
            this.lblViewBounds.Size = new System.Drawing.Size(75, 19);
            this.lblViewBounds.Text = "ViewBounds:";
            this.lblViewBounds.Visible = false;
            // 
            // lblSelection
            // 
            this.lblSelection.BorderSides = System.Windows.Forms.ToolStripStatusLabelBorderSides.Left;
            this.lblSelection.BorderStyle = System.Windows.Forms.Border3DStyle.Etched;
            this.lblSelection.Name = "lblSelection";
            this.lblSelection.Size = new System.Drawing.Size(105, 19);
            this.lblSelection.Text = "Selection bounds:";
            this.lblSelection.Visible = false;
            // 
            // lblGCS
            // 
            this.lblGCS.BorderSides = System.Windows.Forms.ToolStripStatusLabelBorderSides.Right;
            this.lblGCS.BorderStyle = System.Windows.Forms.Border3DStyle.Etched;
            this.lblGCS.Name = "lblGCS";
            this.lblGCS.Size = new System.Drawing.Size(70, 19);
            this.lblGCS.Text = "GCS count:";
            // 
            // lblPCS
            // 
            this.lblPCS.BorderSides = System.Windows.Forms.ToolStripStatusLabelBorderSides.Right;
            this.lblPCS.BorderStyle = System.Windows.Forms.Border3DStyle.Etched;
            this.lblPCS.Name = "lblPCS";
            this.lblPCS.Size = new System.Drawing.Size(69, 19);
            this.lblPCS.Text = "PCS count:";
            // 
            // lblEpsgCode
            // 
            this.lblEpsgCode.Name = "lblEpsgCode";
            this.lblEpsgCode.Size = new System.Drawing.Size(63, 19);
            this.lblEpsgCode.Text = "Epsg Code";
            // 
            // btnOk
            // 
            this.btnOk.Location = new System.Drawing.Point(599, 12);
            this.btnOk.Name = "btnOk";
            this.btnOk.Size = new System.Drawing.Size(75, 23);
            this.btnOk.TabIndex = 17;
            this.btnOk.Text = "Ok";
            this.btnOk.UseVisualStyleBackColor = true;
            this.btnOk.Click += new System.EventHandler(this.BtnOk_Click);
            // 
            // btnCancel
            // 
            this.btnCancel.Location = new System.Drawing.Point(499, 12);
            this.btnCancel.Name = "btnCancel";
            this.btnCancel.Size = new System.Drawing.Size(75, 23);
            this.btnCancel.TabIndex = 18;
            this.btnCancel.Text = "Cancel";
            this.btnCancel.UseVisualStyleBackColor = true;
            this.btnCancel.Click += new System.EventHandler(this.BtnCancel_Click);
            // 
            // ProjectionForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(670, 405);
            this.Controls.Add(this.btnCancel);
            this.Controls.Add(this.btnOk);
            this.Controls.Add(this.btnUpdateAreas);
            this.Controls.Add(this.splitContainer1);
            this.Controls.Add(this.btnSetExtents);
            this.Controls.Add(this.toolStrip1);
            this.Controls.Add(this.statusStrip1);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Name = "ProjectionForm";
            this.Text = "EPSG Coordinate System Reference";
            this.splitContainer1.Panel1.ResumeLayout(false);
            this.splitContainer1.Panel2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).EndInit();
            this.splitContainer1.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.projectionTreeView1)).EndInit();
            this.splitContainer2.Panel1.ResumeLayout(false);
            this.splitContainer2.Panel2.ResumeLayout(false);
            this.splitContainer2.Panel2.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer2)).EndInit();
            this.splitContainer2.ResumeLayout(false);
            this.panel1.ResumeLayout(false);
            this.panel2.ResumeLayout(false);
            this.toolStrip1.ResumeLayout(false);
            this.toolStrip1.PerformLayout();
            this.statusStrip1.ResumeLayout(false);
            this.statusStrip1.PerformLayout();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.Button btnUpdateAreas;
        private System.Windows.Forms.SplitContainer splitContainer1;
        private System.Windows.Forms.Panel panel1;
        private System.Windows.Forms.Button btnSetExtents;
        private System.Windows.Forms.SplitContainer splitContainer2;
        private System.Windows.Forms.ToolStrip toolStrip1;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator1;
        private System.Windows.Forms.ToolStripButton btnZoomIn;
        private System.Windows.Forms.ToolStripButton btnZoomOut;
        private System.Windows.Forms.ToolStripButton btnPan;
        private System.Windows.Forms.ToolStripButton btnSelect;
        private System.Windows.Forms.ToolStripButton btnClearExtents;
        private System.Windows.Forms.StatusStrip statusStrip1;
        private System.Windows.Forms.ToolStripStatusLabel lblPosition;
        public System.Windows.Forms.ToolStripStatusLabel lblGCS;
        public System.Windows.Forms.ToolStripStatusLabel lblPCS;
        private System.Windows.Forms.ToolStripStatusLabel lblViewBounds;
        private System.Windows.Forms.ToolStripStatusLabel lblSelection;
        public System.Windows.Forms.ToolStripStatusLabel lblEpsgCode;
        private System.Windows.Forms.Panel panel2;
        private System.Windows.Forms.ToolStripButton btnFillCountryByArea;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator2;
        public System.Windows.Forms.Button btnOk;
        public System.Windows.Forms.Button btnCancel;
        private MW5.Projections.Controls.ProjectionTreeView projectionTreeView1;
        private MW5.Projections.Controls.ProjectionTextBox projectionTextBox1;
        private MW5.Projections.Controls.ProjectionMap projectionMap1;

        #endregion
    }
}