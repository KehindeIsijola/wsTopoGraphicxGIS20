namespace MW5.Api
{

    partial class ProjectionControl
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
            this.components = new System.ComponentModel.Container();
            MW5.Api.Concrete.Envelope envelope1 = new MW5.Api.Concrete.Envelope();
            MW5.Api.Concrete.SpatialReference spatialReference1 = new MW5.Api.Concrete.SpatialReference();
            this.splitContainer1 = new System.Windows.Forms.SplitContainer();
            this.splitContainer2 = new System.Windows.Forms.SplitContainer();
            this.projectionMap1 = new MW5.Projections.Controls.ProjectionMap();
            this.projectionTextBox1 = new MW5.Projections.Controls.ProjectionTextBox();
            this.projectionTreeView1 = new MW5.Projections.Controls.ProjectionTreeView();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).BeginInit();
            this.splitContainer1.Panel1.SuspendLayout();
            this.splitContainer1.Panel2.SuspendLayout();
            this.splitContainer1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer2)).BeginInit();
            this.splitContainer2.Panel1.SuspendLayout();
            this.splitContainer2.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.projectionTreeView1)).BeginInit();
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
            this.splitContainer1.Panel1.Controls.Add(this.projectionTreeView1);
            // 
            // splitContainer1.Panel2
            // 
            this.splitContainer1.Panel2.Controls.Add(this.splitContainer2);
            this.splitContainer1.Size = new System.Drawing.Size(725, 536);
            this.splitContainer1.SplitterDistance = 343;
            this.splitContainer1.TabIndex = 0;
            // 
            // splitContainer2
            // 
            this.splitContainer2.Dock = System.Windows.Forms.DockStyle.Fill;
            this.splitContainer2.Location = new System.Drawing.Point(0, 0);
            this.splitContainer2.Name = "splitContainer2";
            // 
            // splitContainer2.Panel1
            // 
            this.splitContainer2.Panel1.Controls.Add(this.projectionMap1);
            this.splitContainer2.Panel1.Controls.Add(this.projectionTextBox1);
            this.splitContainer2.Size = new System.Drawing.Size(378, 536);
            this.splitContainer2.SplitterDistance = 333;
            this.splitContainer2.TabIndex = 0;
            // 
            // projectionMap1
            // 
            this.projectionMap1.AllowDrop = true;
            this.projectionMap1.AnimationOnZooming = MW5.Api.Enums.AutoToggle.Auto;
            this.projectionMap1.BackgroundColor = System.Drawing.Color.White;
            this.projectionMap1.CurrentScale = 30.959959760680849D;
            this.projectionMap1.CurrentZoom = -1;
            this.projectionMap1.ExpandLayersOnAdding = true;
            this.projectionMap1.ExtentHistory = 20;
            this.projectionMap1.ExtentPad = 0.02D;
            envelope1.Tag = "";
            this.projectionMap1.Extents = envelope1;
            this.projectionMap1.GrabProjectionFromData = true;
            this.projectionMap1.InertiaOnPanning = MW5.Api.Enums.AutoToggle.Auto;
            this.projectionMap1.KnownExtents = MW5.Api.Enums.KnownExtents.None;
            this.projectionMap1.Latitude = 0F;
            this.projectionMap1.Location = new System.Drawing.Point(3, 20);
            this.projectionMap1.Longitude = 0F;
            this.projectionMap1.MapCursor = MW5.Api.Enums.MapCursor.ZoomIn;
            this.projectionMap1.MapProjection = MW5.Api.Enums.MapProjection.None;
            this.projectionMap1.MapUnits = MW5.Api.Enums.LengthUnits.Meters;
            this.projectionMap1.MouseWheelSpeed = 0.5D;
            this.projectionMap1.Name = "projectionMap1";
            spatialReference1.Tag = "";
            this.projectionMap1.Projection = spatialReference1;
            this.projectionMap1.ResizeBehavior = MW5.Api.Enums.ResizeBehavior.Classic;
            this.projectionMap1.ReuseTileBuffer = true;
            this.projectionMap1.ScalebarUnits = MW5.Api.Enums.ScalebarUnits.GoogleStyle;
            this.projectionMap1.ScalebarVisible = true;
            this.projectionMap1.ShowCoordinates = MW5.Api.Enums.CoordinatesDisplay.Auto;
            this.projectionMap1.ShowCoordinatesFormat = MW5.Api.Enums.AngleFormat.Degrees;
            this.projectionMap1.ShowRedrawTime = false;
            this.projectionMap1.ShowVersionNumber = false;
            this.projectionMap1.Size = new System.Drawing.Size(315, 284);
            this.projectionMap1.SystemCursor = MW5.Api.Enums.SystemCursor.MapDefault;
            this.projectionMap1.TabIndex = 1;
            this.projectionMap1.Tag = "";
            this.projectionMap1.TileProvider = MW5.Api.Enums.TileProvider.OpenStreetMap;
            this.projectionMap1.UdCursorHandle = 6619250;
            this.projectionMap1.UseSeamlessPan = false;
            this.projectionMap1.ZoomBehavior = MW5.Api.Enums.ZoomBehavior.UseTileLevels;
            this.projectionMap1.ZoomBoxStyle = MW5.Api.Enums.ZoomBoxStyle.Blue;
            this.projectionMap1.ZoomPercent = 0.3D;
            // 
            // projectionTextBox1
            // 
            this.projectionTextBox1.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F);
            this.projectionTextBox1.Location = new System.Drawing.Point(3, 310);
            this.projectionTextBox1.Name = "projectionTextBox1";
            this.projectionTextBox1.Size = new System.Drawing.Size(318, 184);
            this.projectionTextBox1.TabIndex = 0;
            this.projectionTextBox1.Text = "";
            // 
            // projectionTreeView1
            // 
            this.projectionTreeView1.ApplyStyle = true;
            this.projectionTreeView1.BeforeTouchSize = new System.Drawing.Size(327, 490);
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
            this.projectionTreeView1.InactiveSelectedNodeForeColor = System.Drawing.SystemColors.ControlText;
            this.projectionTreeView1.Location = new System.Drawing.Point(3, 20);
            this.projectionTreeView1.MetroColor = System.Drawing.Color.FromArgb(((int)(((byte)(22)))), ((int)(((byte)(165)))), ((int)(((byte)(220)))));
            this.projectionTreeView1.Name = "projectionTreeView1";
            this.projectionTreeView1.SelectedNodeForeColor = System.Drawing.SystemColors.HighlightText;
            this.projectionTreeView1.ShowSuperTooltip = true;
            this.projectionTreeView1.Size = new System.Drawing.Size(327, 490);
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
            // 
            // ProjectionControl
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.splitContainer1);
            this.Name = "ProjectionControl";
            this.Size = new System.Drawing.Size(725, 536);
            this.splitContainer1.Panel1.ResumeLayout(false);
            this.splitContainer1.Panel2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).EndInit();
            this.splitContainer1.ResumeLayout(false);
            this.splitContainer2.Panel1.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer2)).EndInit();
            this.splitContainer2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.projectionTreeView1)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.SplitContainer splitContainer1;
        private System.Windows.Forms.SplitContainer splitContainer2;
        private Projections.Controls.ProjectionTextBox projectionTextBox1;
        private Projections.Controls.ProjectionMap projectionMap1;
        private Projections.Controls.ProjectionTreeView projectionTreeView1;
 //       private MW5.Api.Concrete.Envelope envelope1;
 //       private MW5.Api.Concrete.SpatialReference spatialReference1;
    }
}
