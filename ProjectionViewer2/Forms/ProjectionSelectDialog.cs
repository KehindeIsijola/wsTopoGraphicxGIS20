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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/18/2009 3:45:39 PM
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
    /// ProjectionSelectDialog
    /// </summary>
    public class ProjectionSelectDialog : Form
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
        private ComboBox cmbMajorCategory;
        private ComboBox cmbMinorCategory;
        private GroupBox grpType;
        private RadioButton radGeographic;
        private RadioButton radProjected;

        private ProjectionInfo _selectedCoordinateSystem;
        private Button button1;

        #region Private Variables

        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;



        #endregion


        #region Windows Form Designer generated code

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
            this.cmbMajorCategory = new System.Windows.Forms.ComboBox();
            this.cmbMinorCategory = new System.Windows.Forms.ComboBox();
            this.grpType = new System.Windows.Forms.GroupBox();
            this.radGeographic = new System.Windows.Forms.RadioButton();
            this.radProjected = new System.Windows.Forms.RadioButton();
            this.button1 = new System.Windows.Forms.Button();
            this.panel1.SuspendLayout();
            this.grpType.SuspendLayout();
            this.SuspendLayout();
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.btnApply);
            this.panel1.Controls.Add(this.btnCancel);
            this.panel1.Controls.Add(this.cmdOk);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Bottom;
            this.panel1.Location = new System.Drawing.Point(0, 201);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(258, 42);
            this.panel1.TabIndex = 4;
            // 
            // btnApply
            // 
            this.btnApply.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.btnApply.Location = new System.Drawing.Point(171, 7);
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
            this.btnCancel.Location = new System.Drawing.Point(90, 7);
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
            this.cmdOk.Location = new System.Drawing.Point(9, 7);
            this.cmdOk.Name = "cmdOk";
            this.cmdOk.Size = new System.Drawing.Size(75, 23);
            this.cmdOk.TabIndex = 0;
            this.cmdOk.Text = "OK";
            this.cmdOk.UseVisualStyleBackColor = true;
            this.cmdOk.Click += new System.EventHandler(this.cmdOk_Click);
            // 
            // cmbMajorCategory
            // 
            this.cmbMajorCategory.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left)
                        | System.Windows.Forms.AnchorStyles.Right)));
            this.cmbMajorCategory.FormattingEnabled = true;
            this.cmbMajorCategory.Location = new System.Drawing.Point(7, 108);
            this.cmbMajorCategory.Name = "cmbMajorCategory";
            this.cmbMajorCategory.Size = new System.Drawing.Size(242, 21);
            this.cmbMajorCategory.TabIndex = 1;
            this.cmbMajorCategory.SelectedIndexChanged += new System.EventHandler(this.cmbMajorCategory_SelectedIndexChanged);
            // 
            // cmbMinorCategory
            // 
            this.cmbMinorCategory.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left)
                        | System.Windows.Forms.AnchorStyles.Right)));
            this.cmbMinorCategory.FormattingEnabled = true;
            this.cmbMinorCategory.Location = new System.Drawing.Point(7, 135);
            this.cmbMinorCategory.Name = "cmbMinorCategory";
            this.cmbMinorCategory.Size = new System.Drawing.Size(243, 21);
            this.cmbMinorCategory.TabIndex = 2;
            // 
            // grpType
            // 
            this.grpType.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left)
                        | System.Windows.Forms.AnchorStyles.Right)));
            this.grpType.Controls.Add(this.radGeographic);
            this.grpType.Controls.Add(this.radProjected);
            this.grpType.Location = new System.Drawing.Point(12, 15);
            this.grpType.Name = "grpType";
            this.grpType.Size = new System.Drawing.Size(236, 74);
            this.grpType.TabIndex = 0;
            this.grpType.TabStop = false;
            this.grpType.Text = "Projection Type";
            // 
            // radGeographic
            // 
            this.radGeographic.AutoSize = true;
            this.radGeographic.Location = new System.Drawing.Point(24, 44);
            this.radGeographic.Name = "radGeographic";
            this.radGeographic.Size = new System.Drawing.Size(80, 17);
            this.radGeographic.TabIndex = 1;
            this.radGeographic.Text = "&Geographic";
            this.radGeographic.UseVisualStyleBackColor = true;
            // 
            // radProjected
            // 
            this.radProjected.AutoSize = true;
            this.radProjected.Checked = true;
            this.radProjected.Location = new System.Drawing.Point(24, 21);
            this.radProjected.Name = "radProjected";
            this.radProjected.Size = new System.Drawing.Size(70, 17);
            this.radProjected.TabIndex = 0;
            this.radProjected.TabStop = true;
            this.radProjected.Text = "&Projected";
            this.radProjected.UseVisualStyleBackColor = true;
            this.radProjected.CheckedChanged += new System.EventHandler(this.radProjected_CheckedChanged);
            // 
            // button1
            // 
            this.button1.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left)
                        | System.Windows.Forms.AnchorStyles.Right)));
            this.button1.Location = new System.Drawing.Point(6, 162);
            this.button1.Name = "button1";
            this.button1.Size = new System.Drawing.Size(244, 28);
            this.button1.TabIndex = 3;
            this.button1.Text = "&Custom";
            this.button1.UseVisualStyleBackColor = true;
            // 
            // ProjectionSelectDialog
            // 
            this.AcceptButton = this.cmdOk;
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.CancelButton = this.btnCancel;
            this.ClientSize = new System.Drawing.Size(258, 243);
            this.Controls.Add(this.button1);
            this.Controls.Add(this.grpType);
            this.Controls.Add(this.cmbMinorCategory);
            this.Controls.Add(this.cmbMajorCategory);
            this.Controls.Add(this.panel1);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.HelpButton = true;
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "ProjectionSelectDialog";
            this.ShowIcon = false;
            this.ShowInTaskbar = false;
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "Select a Projection";
            this.Load += new System.EventHandler(this.ProjectionSelectDialog_Load);
            this.panel1.ResumeLayout(false);
            this.grpType.ResumeLayout(false);
            this.grpType.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        #region Constructors

        /// <summary>
        /// Creates a new instance of CollectionPropertyGrid
        /// </summary>
        public ProjectionSelectDialog()
        {
            InitializeComponent();
            LoadMajorCategories();
            LoadMinorCategories();
        }

        #endregion

        #region Methods

        #endregion

        #region Properties

        /// <summary>
        /// Gets or sets the currently chosen coordinate system
        /// </summary>
        public ProjectionInfo SelectedCoordinateSystem
        {
            get { return _selectedCoordinateSystem; }
            set { _selectedCoordinateSystem = value; }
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

        private void ProjectionSelectDialog_Load(object sender, EventArgs e)
        {
            LoadMajorCategories();
            
        }

        private void radProjected_CheckedChanged(object sender, EventArgs e)
        {
            LoadMajorCategories();
            
        }

        private void LoadMajorCategories()
        {
            if(radProjected.Checked)
            {
                cmbMajorCategory.SuspendLayout();
                cmbMajorCategory.Items.Clear();
                string[] names = KnownCoordinateSystems.Projected.Names;
                foreach (string name in names)
                {
                    cmbMajorCategory.Items.Add(name);
                }
                cmbMajorCategory.SelectedIndex = 0;
                cmbMajorCategory.ResumeLayout();
            }
            else
            {
                cmbMajorCategory.SuspendLayout();
                cmbMajorCategory.Items.Clear();
                string[] names = KnownCoordinateSystems.Geographic.Names;
                foreach (string name in names)
                {
                    cmbMajorCategory.Items.Add(name);
                }
                cmbMajorCategory.SelectedIndex = 0;
                cmbMajorCategory.ResumeLayout();
            }
        }

        private void LoadMinorCategories()
        {
            if (radProjected.Checked)
            {
                CoordinateSystemCategory c = KnownCoordinateSystems.Projected.GetCategory((string) cmbMajorCategory.SelectedItem);
                if (c == null) return;
                cmbMinorCategory.SuspendLayout();
                cmbMinorCategory.Items.Clear();
                string[] names = c.Names;
                foreach (string name in names)
                {
                    cmbMinorCategory.Items.Add(name);
                }
                cmbMinorCategory.SelectedIndex = 0;
                _selectedCoordinateSystem = c.GetProjection(names[0]);
                cmbMinorCategory.ResumeLayout();
            }
            else
            {
                CoordinateSystemCategory c = KnownCoordinateSystems.Geographic.GetCategory((string)cmbMajorCategory.SelectedItem);
                cmbMinorCategory.SuspendLayout();
                cmbMinorCategory.Items.Clear();
                string[] names = c.Names;
                foreach (string name in names)
                {
                    cmbMinorCategory.Items.Add(name);
                }
                cmbMinorCategory.SelectedIndex = 0;
                _selectedCoordinateSystem = c.GetProjection(names[0]);
                cmbMinorCategory.ResumeLayout();
            }
        }

        private void cmbMajorCategory_SelectedIndexChanged(object sender, EventArgs e)
        {
            LoadMinorCategories();
        }

        
      







    }
}