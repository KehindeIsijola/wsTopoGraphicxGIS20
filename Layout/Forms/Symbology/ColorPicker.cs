//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created February 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
// 9/21/09: Chris Wilson - aligned controls, removed min/max buttons, added help button, border
//          now fixeddialog, showontaskbar set to false
//********************************************************************************************************
using System;
using System.ComponentModel;
using System.Drawing;
using System.Windows.Forms;
using MapWindow.Drawing;
using MapWindow.Main;
namespace MapWindow.Forms
{
    /// <summary>
    /// A form for selecting colors
    /// </summary>
    public class ColorPicker : Form
    {
        #region Events

        /// <summary>
        /// Occurs when the Apply button is pressed, implying to set the changes using the current colorbreak.
        /// </summary>
        public event EventHandler ChangesApplied;

        #endregion

        #region Private Variables

       

        // Designer variables
        private GroupBox grpPreview;
        private Label lblPreview;
        private Components.mwStatusStrip mwStatusStrip1;
        private ToolStripStatusLabel statusText;
        private ToolStripProgressBar statusProgress;
        private Components.GradientControl grdSlider;
        private MapWindow.Components.DialogButtons dialogButtons1;
        private TableLayoutPanel tableLayoutPanel1;
        private HelpProvider helpProvider1;

        private readonly IColorCategory _rasterCategory;

        #endregion

        #region Constructors

        /// <summary>
        /// Creates a new instance of this form.
        /// </summary>
        public ColorPicker()
        {
            InitializeComponent();
            _rasterCategory = null; // this will be reset afterwards, but clear it in case we aren't calling with info.
            dialogButtons1.OkClicked += BtnOkClick;
            dialogButtons1.CancelClicked += BtnCancelClick;
            lblPreview.Paint += LblPreviewPaint;
            grdSlider.GradientChanged += GrdSliderGradientChanged;
           
        }

        void GrdSliderGradientChanged(object sender, EventArgs e)
        {
            lblPreview.Invalidate();
        }

        /// <summary>
        /// Constructs a new instance and sets it up for a specific color break
        /// </summary>
        /// <param name="rasterCategory"></param>
        public ColorPicker(IColorCategory rasterCategory)
            : this()
        {
            grdSlider.MinimumColor = rasterCategory.LowColor;
            grdSlider.MaximumColor = rasterCategory.HighColor;
            _rasterCategory = rasterCategory;
            lblPreview.Invalidate();
        }
        /// <summary>
        /// Constructs a new instance and sets up the colors, but won;t allow
        /// </summary>
        /// <param name="startColor"></param>
        /// <param name="endColor"></param>
        public ColorPicker(Color startColor, Color endColor)
            : this()
        {
            grdSlider.MinimumColor = startColor;
            grdSlider.MaximumColor = endColor;
            _rasterCategory = null;
            lblPreview.Invalidate();
        }

       

        #endregion



       

       

        #region Windows Form Designer generated code

        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(ColorPicker));
            this.grpPreview = new System.Windows.Forms.GroupBox();
            this.lblPreview = new System.Windows.Forms.Label();
            this.dialogButtons1 = new MapWindow.Components.DialogButtons();
            this.grdSlider = new MapWindow.Components.GradientControl();
            this.mwStatusStrip1 = new MapWindow.Components.mwStatusStrip();
            this.statusText = new System.Windows.Forms.ToolStripStatusLabel();
            this.statusProgress = new System.Windows.Forms.ToolStripProgressBar();
            this.tableLayoutPanel1 = new System.Windows.Forms.TableLayoutPanel();
            this.helpProvider1 = new System.Windows.Forms.HelpProvider();
            this.grpPreview.SuspendLayout();
            this.mwStatusStrip1.SuspendLayout();
            this.tableLayoutPanel1.SuspendLayout();
            this.SuspendLayout();
            // 
            // grpPreview
            // 
            this.grpPreview.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.grpPreview.Controls.Add(this.lblPreview);
            this.grpPreview.Font = new System.Drawing.Font("Tahoma", 8.25F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.helpProvider1.SetHelpString(this.grpPreview, "This displays a preview of the selected colors");
            this.grpPreview.Location = new System.Drawing.Point(37, 3);
            this.grpPreview.Name = "grpPreview";
            this.helpProvider1.SetShowHelp(this.grpPreview, true);
            this.grpPreview.Size = new System.Drawing.Size(185, 78);
            this.grpPreview.TabIndex = 3;
            this.grpPreview.TabStop = false;
            this.grpPreview.Text = "Preview";
            // 
            // lblPreview
            // 
            this.lblPreview.BackColor = System.Drawing.Color.White;
            this.lblPreview.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
            this.lblPreview.Location = new System.Drawing.Point(15, 26);
            this.lblPreview.Name = "lblPreview";
            this.lblPreview.Size = new System.Drawing.Size(154, 38);
            this.lblPreview.TabIndex = 0;
            // 
            // dialogButtons1
            // 
            this.dialogButtons1.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.dialogButtons1.AutoSize = true;
            this.dialogButtons1.Location = new System.Drawing.Point(8, 197);
            this.dialogButtons1.Name = "dialogButtons1";
            this.dialogButtons1.Size = new System.Drawing.Size(244, 30);
            this.dialogButtons1.TabIndex = 9;
            // 
            // grdSlider
            // 
            this.grdSlider.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.grdSlider.AutoSize = true;
            this.grdSlider.EndValue = 0.8F;
            this.helpProvider1.SetHelpString(this.grdSlider, "Specify the starting and ending colors of the gradient by sliding the two bars le" +
                    "ft and right");
            this.grdSlider.Location = new System.Drawing.Point(28, 87);
            this.grdSlider.MaximumColor = System.Drawing.Color.Blue;
            this.grdSlider.MinimumColor = System.Drawing.Color.Lime;
            this.grdSlider.Name = "grdSlider";
            this.helpProvider1.SetShowHelp(this.grdSlider, true);
            this.grdSlider.Size = new System.Drawing.Size(203, 103);
            this.grdSlider.SlidersEnabled = true;
            this.grdSlider.StartValue = 0.2F;
            this.grdSlider.TabIndex = 8;
            // 
            // mwStatusStrip1
            // 
            this.mwStatusStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.statusText,
            this.statusProgress});
            this.mwStatusStrip1.Location = new System.Drawing.Point(0, 232);
            this.mwStatusStrip1.Name = "mwStatusStrip1";
            this.mwStatusStrip1.Size = new System.Drawing.Size(260, 22);
            this.mwStatusStrip1.TabIndex = 7;
            this.mwStatusStrip1.Text = "mwStatusStrip1";
            // 
            // statusText
            // 
            this.statusText.Name = "statusText";
            this.statusText.Size = new System.Drawing.Size(143, 17);
            this.statusText.Spring = true;
            this.statusText.Text = "Ready.";
            // 
            // statusProgress
            // 
            this.statusProgress.Name = "statusProgress";
            this.statusProgress.Size = new System.Drawing.Size(100, 16);
            // 
            // tableLayoutPanel1
            // 
            this.tableLayoutPanel1.ColumnCount = 1;
            this.tableLayoutPanel1.ColumnStyles.Add(new System.Windows.Forms.ColumnStyle(System.Windows.Forms.SizeType.Percent, 100F));
            this.tableLayoutPanel1.Controls.Add(this.dialogButtons1, 0, 2);
            this.tableLayoutPanel1.Controls.Add(this.grdSlider, 0, 1);
            this.tableLayoutPanel1.Controls.Add(this.grpPreview, 0, 0);
            this.tableLayoutPanel1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.tableLayoutPanel1.Location = new System.Drawing.Point(0, 0);
            this.tableLayoutPanel1.Name = "tableLayoutPanel1";
            this.tableLayoutPanel1.RowCount = 3;
            this.tableLayoutPanel1.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.tableLayoutPanel1.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.tableLayoutPanel1.RowStyles.Add(new System.Windows.Forms.RowStyle());
            this.tableLayoutPanel1.Size = new System.Drawing.Size(260, 232);
            this.tableLayoutPanel1.TabIndex = 10;
            // 
            // ColorPicker
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(260, 254);
            this.Controls.Add(this.tableLayoutPanel1);
            this.Controls.Add(this.mwStatusStrip1);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.HelpButton = true;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "ColorPicker";
            this.ShowInTaskbar = false;
            this.Text = "Choose Colors";
            this.grpPreview.ResumeLayout(false);
            this.mwStatusStrip1.ResumeLayout(false);
            this.mwStatusStrip1.PerformLayout();
            this.tableLayoutPanel1.ResumeLayout(false);
            this.tableLayoutPanel1.PerformLayout();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

       
       

        

        

       
       

        #region Properties

        /// <summary>
        /// Gets or sets the start color for this dialog
        /// </summary>
        [Category("Appearance"),Description("Gets or sets the start color for this dialog")]
        public Color LowColor
        {
            get { return grdSlider.MinimumColor; }
            set 
            {
                grdSlider.MinimumColor = value;
                if (Visible) lblPreview.Invalidate();
            }
        }

        /// <summary>
        /// Gets or sets the end color for this dialog
        /// </summary>
        [Category("Appearance"), Description("Gets or sets the end color for this dialog")]
        public Color HighColor
        {
            get { return grdSlider.MaximumColor; }
            set 
            {
                grdSlider.MaximumColor = value;
                if (Visible) lblPreview.Invalidate();
            }
        }

        /// <summary>
        /// Gets the IProgressHandler version of the status bar on this form
        /// </summary>
        public IProgressHandler ProgressHandler
        {
            get
            {
                return mwStatusStrip1;
            }

        }

        #endregion

        #region Event Handlers

        void BtnCancelClick(object sender, EventArgs e)
        {
            DialogResult = DialogResult.Cancel;
            Close();
        }

        void BtnOkClick(object sender, EventArgs e)
        {
            DialogResult = DialogResult.OK;
            if (_rasterCategory != null)
            {
                _rasterCategory.LowColor = grdSlider.MinimumColor;
                _rasterCategory.HighColor = grdSlider.MaximumColor;
            }
            Close();
        }

        void LblPreviewPaint(object sender, PaintEventArgs e)
        {
        
            UpdatePreview(e);
        }

        #endregion


        #region Private Methods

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

        private void UpdatePreview(PaintEventArgs e)
        {
            Graphics g = e.Graphics;
            if(grdSlider == null || lblPreview == null) return;
            System.Drawing.Drawing2D.LinearGradientBrush br = new System.Drawing.Drawing2D.LinearGradientBrush(lblPreview.ClientRectangle, grdSlider.MinimumColor, grdSlider.MaximumColor, System.Drawing.Drawing2D.LinearGradientMode.Horizontal);
            g.FillRectangle(br, e.ClipRectangle);
            br.Dispose();

        }


        #endregion

        private void btnApply_Click(object sender, EventArgs e)
        {
            OnChangesApplied();
        }

        /// <summary>
        /// Fires the ChangesApplied event
        /// </summary>
        protected virtual void OnChangesApplied()
        {
            if (ChangesApplied != null)
            {
                ChangesApplied(this, new EventArgs());
            }
        }

     


    }
}