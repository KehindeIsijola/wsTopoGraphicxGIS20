//********************************************************************************************************
// Product Name: MapWindow.Forms.LayoutForm
// Description:  A form that shows the mapwindow layout
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is by Brian Marchionni Aug 2009
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************

using System;
using System.Windows.Forms;

namespace MapWindow.Forms
{
    /// <summary>
    /// This is the primary form where the print layout content is organized before printing
    /// </summary>
    public class LayoutForm : Form
    {

        private ToolStripContainer _toolStripContainer1;
        private SplitContainer _splitContainer1;
        private Layout.LayoutPropertyGrid _layoutPropertyGrid1;
        private SplitContainer _splitContainer2;
        private Layout.LayoutDocToolStrip _layoutDocToolStrip1;
        private Layout.LayoutControl _layoutControl1;
        private Layout.LayoutListBox _layoutListBox1;
        private Layout.LayoutMenuStrip _layoutMenuStrip1;
        private Layout.LayoutInsertToolStrip _layoutInsertToolStrip1;
        private Layout.LayoutZoomToolStrip _layoutZoomToolStrip1;
        private Layout.LayoutMapToolStrip _layoutMapToolStrip1;

        /// <summary>
        /// Default constructor for creating a new instance of hte Layout form
        /// </summary>
        public LayoutForm()
        {
            InitializeComponent();
        }

        /// <summary>
        /// Gets or sets the map that will be used in the layout
        /// </summary>
        public Map.Map MapControl
        {
            get { return _layoutControl1.MapControl; }
            set { _layoutControl1.MapControl = value; }
        }

        #region Windows Form Designer generated code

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

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(LayoutForm));
            this._toolStripContainer1 = new System.Windows.Forms.ToolStripContainer();
            this._splitContainer1 = new System.Windows.Forms.SplitContainer();
            this._layoutControl1 = new MapWindow.Layout.LayoutControl();
            this._layoutDocToolStrip1 = new MapWindow.Layout.LayoutDocToolStrip();
            this._layoutInsertToolStrip1 = new MapWindow.Layout.LayoutInsertToolStrip();
            this._layoutListBox1 = new MapWindow.Layout.LayoutListBox();
            this._layoutMapToolStrip1 = new MapWindow.Layout.LayoutMapToolStrip();
            this._layoutMenuStrip1 = new MapWindow.Layout.LayoutMenuStrip();
            this._layoutPropertyGrid1 = new MapWindow.Layout.LayoutPropertyGrid();
            this._layoutZoomToolStrip1 = new MapWindow.Layout.LayoutZoomToolStrip();
            this._splitContainer2 = new System.Windows.Forms.SplitContainer();
            this._toolStripContainer1.ContentPanel.SuspendLayout();
            this._toolStripContainer1.TopToolStripPanel.SuspendLayout();
            this._toolStripContainer1.SuspendLayout();
            this._splitContainer1.Panel1.SuspendLayout();
            this._splitContainer1.Panel2.SuspendLayout();
            this._splitContainer1.SuspendLayout();
            this._splitContainer2.Panel1.SuspendLayout();
            this._splitContainer2.Panel2.SuspendLayout();
            this._splitContainer2.SuspendLayout();
            this.SuspendLayout();
            // 
            // _toolStripContainer1
            // 
            // 
            // _toolStripContainer1.ContentPanel
            // 
            this._toolStripContainer1.ContentPanel.Controls.Add(this._splitContainer1);
            this._toolStripContainer1.ContentPanel.Size = new System.Drawing.Size(744, 498);
            this._toolStripContainer1.Dock = System.Windows.Forms.DockStyle.Fill;
            this._toolStripContainer1.Location = new System.Drawing.Point(0, 24);
            this._toolStripContainer1.Name = "_toolStripContainer1";
            this._toolStripContainer1.Size = new System.Drawing.Size(744, 523);
            this._toolStripContainer1.TabIndex = 0;
            this._toolStripContainer1.Text = "toolStripContainer1";
            // 
            // _toolStripContainer1.TopToolStripPanel
            // 
            this._toolStripContainer1.TopToolStripPanel.Controls.Add(this._layoutDocToolStrip1);
            this._toolStripContainer1.TopToolStripPanel.Controls.Add(this._layoutInsertToolStrip1);
            this._toolStripContainer1.TopToolStripPanel.Controls.Add(this._layoutZoomToolStrip1);
            this._toolStripContainer1.TopToolStripPanel.Controls.Add(this._layoutMapToolStrip1);
            // 
            // _splitContainer1
            // 
            this._splitContainer1.Dock = System.Windows.Forms.DockStyle.Fill;
            this._splitContainer1.Location = new System.Drawing.Point(0, 0);
            this._splitContainer1.Name = "_splitContainer1";
            // 
            // _splitContainer1.Panel1
            // 
            this._splitContainer1.Panel1.Controls.Add(this._layoutControl1);
            this._splitContainer1.Panel1MinSize = 100;
            // 
            // _splitContainer1.Panel2
            // 
            this._splitContainer1.Panel2.Controls.Add(this._splitContainer2);
            this._splitContainer1.Panel2MinSize = 100;
            this._splitContainer1.Size = new System.Drawing.Size(744, 498);
            this._splitContainer1.SplitterDistance = 540;
            this._splitContainer1.TabIndex = 0;
            // 
            // _layoutControl1
            // 
            this._layoutControl1.Cursor = System.Windows.Forms.Cursors.Default;
            this._layoutControl1.Dock = System.Windows.Forms.DockStyle.Fill;
            this._layoutControl1.DrawingQuality = System.Drawing.Drawing2D.SmoothingMode.HighQuality;
            this._layoutControl1.Filename = "";
            this._layoutControl1.LayoutDocToolStrip = this._layoutDocToolStrip1;
            this._layoutControl1.LayoutInsertToolStrip = this._layoutInsertToolStrip1;
            this._layoutControl1.LayoutListBox = this._layoutListBox1;
            this._layoutControl1.LayoutMapToolStrip = this._layoutMapToolStrip1;
            this._layoutControl1.LayoutMenuStrip = this._layoutMenuStrip1;
            this._layoutControl1.LayoutPropertyGrip = this._layoutPropertyGrid1;
            this._layoutControl1.LayoutZoomToolStrip = this._layoutZoomToolStrip1;
            this._layoutControl1.Location = new System.Drawing.Point(0, 0);
            this._layoutControl1.MapControl = null;
            this._layoutControl1.MapPanMode = false;
            this._layoutControl1.Name = "_layoutControl1";
            this._layoutControl1.ShowMargin = false;
            this._layoutControl1.Size = new System.Drawing.Size(540, 498);
            this._layoutControl1.TabIndex = 0;
            this._layoutControl1.Zoom = 0.3541667F;
            this._layoutControl1.FilenameChanged += new System.EventHandler(this.layoutControl1_FilenameChanged);
            // 
            // _layoutDocToolStrip1
            // 
            this._layoutDocToolStrip1.Dock = System.Windows.Forms.DockStyle.None;
            this._layoutDocToolStrip1.LayoutControl = this._layoutControl1;
            this._layoutDocToolStrip1.Location = new System.Drawing.Point(3, 0);
            this._layoutDocToolStrip1.Name = "_layoutDocToolStrip1";
            this._layoutDocToolStrip1.Size = new System.Drawing.Size(131, 25);
            this._layoutDocToolStrip1.TabIndex = 1;
            this._layoutDocToolStrip1.Text = "layoutDocToolStrip1";
            // 
            // _layoutInsertToolStrip1
            // 
            this._layoutInsertToolStrip1.Dock = System.Windows.Forms.DockStyle.None;
            this._layoutInsertToolStrip1.LayoutControl = this._layoutControl1;
            this._layoutInsertToolStrip1.Location = new System.Drawing.Point(134, 0);
            this._layoutInsertToolStrip1.Name = "_layoutInsertToolStrip1";
            this._layoutInsertToolStrip1.Size = new System.Drawing.Size(171, 25);
            this._layoutInsertToolStrip1.TabIndex = 2;
            // 
            // _layoutListBox1
            // 
            this._layoutListBox1.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this._layoutListBox1.Dock = System.Windows.Forms.DockStyle.Fill;
            this._layoutListBox1.LayoutControl = this._layoutControl1;
            this._layoutListBox1.Location = new System.Drawing.Point(0, 0);
            this._layoutListBox1.Name = "_layoutListBox1";
            this._layoutListBox1.Size = new System.Drawing.Size(200, 221);
            this._layoutListBox1.TabIndex = 0;
            // 
            // _layoutMapToolStrip1
            // 
            this._layoutMapToolStrip1.Dock = System.Windows.Forms.DockStyle.None;
            this._layoutMapToolStrip1.Enabled = false;
            this._layoutMapToolStrip1.LayoutControl = this._layoutControl1;
            this._layoutMapToolStrip1.Location = new System.Drawing.Point(469, 0);
            this._layoutMapToolStrip1.Name = "_layoutMapToolStrip1";
            this._layoutMapToolStrip1.Size = new System.Drawing.Size(125, 25);
            this._layoutMapToolStrip1.TabIndex = 4;
            // 
            // _layoutMenuStrip1
            // 
            this._layoutMenuStrip1.LayoutControl = this._layoutControl1;
            this._layoutMenuStrip1.Location = new System.Drawing.Point(0, 0);
            this._layoutMenuStrip1.Name = "_layoutMenuStrip1";
            this._layoutMenuStrip1.Size = new System.Drawing.Size(744, 24);
            this._layoutMenuStrip1.TabIndex = 1;
            this._layoutMenuStrip1.Text = "layoutMenuStrip1";
            this._layoutMenuStrip1.CloseClicked += new System.EventHandler(this.layoutMenuStrip1_CloseClicked);
            // 
            // _layoutPropertyGrid1
            // 
            this._layoutPropertyGrid1.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this._layoutPropertyGrid1.Dock = System.Windows.Forms.DockStyle.Fill;
            this._layoutPropertyGrid1.LayoutControl = this._layoutControl1;
            this._layoutPropertyGrid1.Location = new System.Drawing.Point(0, 0);
            this._layoutPropertyGrid1.Name = "_layoutPropertyGrid1";
            this._layoutPropertyGrid1.Size = new System.Drawing.Size(200, 273);
            this._layoutPropertyGrid1.TabIndex = 0;
            // 
            // _layoutZoomToolStrip1
            // 
            this._layoutZoomToolStrip1.Dock = System.Windows.Forms.DockStyle.None;
            this._layoutZoomToolStrip1.LayoutControl = this._layoutControl1;
            this._layoutZoomToolStrip1.Location = new System.Drawing.Point(309, 0);
            this._layoutZoomToolStrip1.Name = "_layoutZoomToolStrip1";
            this._layoutZoomToolStrip1.Size = new System.Drawing.Size(156, 25);
            this._layoutZoomToolStrip1.TabIndex = 3;
            // 
            // _splitContainer2
            // 
            this._splitContainer2.Dock = System.Windows.Forms.DockStyle.Fill;
            this._splitContainer2.Location = new System.Drawing.Point(0, 0);
            this._splitContainer2.Name = "_splitContainer2";
            this._splitContainer2.Orientation = System.Windows.Forms.Orientation.Horizontal;
            // 
            // _splitContainer2.Panel1
            // 
            this._splitContainer2.Panel1.Controls.Add(this._layoutListBox1);
            this._splitContainer2.Panel1MinSize = 100;
            // 
            // _splitContainer2.Panel2
            // 
            this._splitContainer2.Panel2.Controls.Add(this._layoutPropertyGrid1);
            this._splitContainer2.Panel2MinSize = 100;
            this._splitContainer2.Size = new System.Drawing.Size(200, 498);
            this._splitContainer2.SplitterDistance = 221;
            this._splitContainer2.TabIndex = 0;
            // 
            // LayoutForm
            // 
            this.ClientSize = new System.Drawing.Size(744, 547);
            this.Controls.Add(this._toolStripContainer1);
            this.Controls.Add(this._layoutMenuStrip1);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.MinimumSize = new System.Drawing.Size(450, 350);
            this.Name = "LayoutForm";
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "MapWindow Print Layout";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.LayoutForm_FormClosing);
            this._toolStripContainer1.ContentPanel.ResumeLayout(false);
            this._toolStripContainer1.TopToolStripPanel.ResumeLayout(false);
            this._toolStripContainer1.TopToolStripPanel.PerformLayout();
            this._toolStripContainer1.ResumeLayout(false);
            this._toolStripContainer1.PerformLayout();
            this._splitContainer1.Panel1.ResumeLayout(false);
            this._splitContainer1.Panel2.ResumeLayout(false);
            this._splitContainer1.ResumeLayout(false);
            this._splitContainer2.Panel1.ResumeLayout(false);
            this._splitContainer2.Panel2.ResumeLayout(false);
            this._splitContainer2.ResumeLayout(false);
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        void layoutMenuStrip1_CloseClicked(object sender, EventArgs e)
        {
            this.Close();
        }

        void LayoutForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            _layoutControl1.ClearLayout();
        }

        void layoutControl1_FilenameChanged(object sender, EventArgs e)
        {
            if (this._layoutControl1.Filename.Length > 0) 
                this.Text = "MapWindow Print Layout - " + System.IO.Path.GetFileName(this._layoutControl1.Filename);
            else
                this.Text = "MapWindow Print Layout";
        }

        #endregion
    }
}
