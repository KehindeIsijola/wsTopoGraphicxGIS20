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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/27/2009 10:07:34 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using System;
using System.Data;
using System.Windows.Forms;
using MapWindow.Components;
using MapWindow.Drawing;


namespace MapWindow.Forms.Symbology
{
    /// <summary>
    /// StatisticalBreaksDialog
    /// </summary>
    public class StatisticalBreaksDialog : Form
    {
        

        private Panel panel1;
        private Components.BreakSliderGraph breakSliderGraph1;
        private Button btnOK;
        private Button btnCancel;
        private CheckBox chkShowMean;
        private CheckBox chkShowStd;
        private NumericUpDown nudColumns;
        private Label label1;
        private CheckBox chkLog;
        private ComboBox cmbInterval;
        private Label label2;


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
            this.btnOK = new System.Windows.Forms.Button();
            this.btnCancel = new System.Windows.Forms.Button();
            this.chkShowMean = new System.Windows.Forms.CheckBox();
            this.chkShowStd = new System.Windows.Forms.CheckBox();
            this.nudColumns = new System.Windows.Forms.NumericUpDown();
            this.label1 = new System.Windows.Forms.Label();
            this.chkLog = new System.Windows.Forms.CheckBox();
            this.breakSliderGraph1 = new MapWindow.Components.BreakSliderGraph();
            this.cmbInterval = new System.Windows.Forms.ComboBox();
            this.label2 = new System.Windows.Forms.Label();
            this.panel1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.nudColumns)).BeginInit();
            this.SuspendLayout();
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.btnOK);
            this.panel1.Controls.Add(this.btnCancel);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Bottom;
            this.panel1.Location = new System.Drawing.Point(0, 468);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(650, 41);
            this.panel1.TabIndex = 0;
            // 
            // btnOK
            // 
            this.btnOK.DialogResult = System.Windows.Forms.DialogResult.OK;
            this.btnOK.Location = new System.Drawing.Point(498, 9);
            this.btnOK.Name = "btnOK";
            this.btnOK.Size = new System.Drawing.Size(75, 23);
            this.btnOK.TabIndex = 1;
            this.btnOK.Text = "OK";
            this.btnOK.UseVisualStyleBackColor = true;
            // 
            // btnCancel
            // 
            this.btnCancel.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.btnCancel.DialogResult = System.Windows.Forms.DialogResult.Cancel;
            this.btnCancel.Location = new System.Drawing.Point(563, 9);
            this.btnCancel.Name = "btnCancel";
            this.btnCancel.Size = new System.Drawing.Size(75, 23);
            this.btnCancel.TabIndex = 0;
            this.btnCancel.Text = "Cancel";
            this.btnCancel.UseVisualStyleBackColor = true;
            // 
            // chkShowMean
            // 
            this.chkShowMean.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Left)));
            this.chkShowMean.AutoSize = true;
            this.chkShowMean.Location = new System.Drawing.Point(233, 433);
            this.chkShowMean.Name = "chkShowMean";
            this.chkShowMean.Size = new System.Drawing.Size(83, 17);
            this.chkShowMean.TabIndex = 2;
            this.chkShowMean.Text = "Show Mean";
            this.chkShowMean.UseVisualStyleBackColor = true;
            this.chkShowMean.CheckedChanged += new System.EventHandler(this.chkShowMean_CheckedChanged);
            // 
            // chkShowStd
            // 
            this.chkShowStd.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Left)));
            this.chkShowStd.AutoSize = true;
            this.chkShowStd.Location = new System.Drawing.Point(15, 433);
            this.chkShowStd.Name = "chkShowStd";
            this.chkShowStd.Size = new System.Drawing.Size(147, 17);
            this.chkShowStd.TabIndex = 3;
            this.chkShowStd.Text = "Show Standard Deviation";
            this.chkShowStd.UseVisualStyleBackColor = true;
            this.chkShowStd.CheckedChanged += new System.EventHandler(this.chkShowStd_CheckedChanged);
            // 
            // nudColumns
            // 
            this.nudColumns.Increment = new decimal(new int[] {
            10,
            0,
            0,
            0});
            this.nudColumns.Location = new System.Drawing.Point(65, 65);
            this.nudColumns.Maximum = new decimal(new int[] {
            1000,
            0,
            0,
            0});
            this.nudColumns.Minimum = new decimal(new int[] {
            10,
            0,
            0,
            0});
            this.nudColumns.Name = "nudColumns";
            this.nudColumns.Size = new System.Drawing.Size(67, 20);
            this.nudColumns.TabIndex = 4;
            this.nudColumns.Value = new decimal(new int[] {
            100,
            0,
            0,
            0});
            this.nudColumns.ValueChanged += new System.EventHandler(this.nudColumns_ValueChanged);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(12, 65);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(47, 13);
            this.label1.TabIndex = 5;
            this.label1.Text = "Columns";
            // 
            // chkLog
            // 
            this.chkLog.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Left)));
            this.chkLog.AutoSize = true;
            this.chkLog.Location = new System.Drawing.Point(384, 431);
            this.chkLog.Name = "chkLog";
            this.chkLog.Size = new System.Drawing.Size(74, 17);
            this.chkLog.TabIndex = 6;
            this.chkLog.Text = "Log Scale";
            this.chkLog.UseVisualStyleBackColor = true;
            this.chkLog.CheckedChanged += new System.EventHandler(this.chkLog_CheckedChanged);
            // 
            // breakSliderGraph1
            // 
            this.breakSliderGraph1.Anchor = ((System.Windows.Forms.AnchorStyles)((((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Bottom)
                        | System.Windows.Forms.AnchorStyles.Left)
                        | System.Windows.Forms.AnchorStyles.Right)));
            this.breakSliderGraph1.BackColor = System.Drawing.Color.White;
            this.breakSliderGraph1.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
            this.breakSliderGraph1.BreakColor = System.Drawing.Color.Blue;
            this.breakSliderGraph1.BreakSelectedColor = System.Drawing.Color.Red;
            this.breakSliderGraph1.FontColor = System.Drawing.Color.Black;
            this.breakSliderGraph1.Location = new System.Drawing.Point(12, 91);
            this.breakSliderGraph1.LogY = false;
            this.breakSliderGraph1.MaximumSampleSize = 10000;
            this.breakSliderGraph1.MinHeight = 20;
            this.breakSliderGraph1.Name = "breakSliderGraph1";
            this.breakSliderGraph1.NumColumns = 100;
            this.breakSliderGraph1.Scheme = null;
            this.breakSliderGraph1.ShowMean = false;
            this.breakSliderGraph1.ShowStandardDeviation = false;
            this.breakSliderGraph1.Size = new System.Drawing.Size(464, 334);
            this.breakSliderGraph1.TabIndex = 1;
            this.breakSliderGraph1.Text = "breakSliderGraph1";
            this.breakSliderGraph1.Title = null;
            this.breakSliderGraph1.TitleColor = System.Drawing.Color.Black;
            this.breakSliderGraph1.TitleFont = new System.Drawing.Font("Arial", 20F, System.Drawing.FontStyle.Bold);
            // 
            // cmbInterval
            // 
            this.cmbInterval.FormattingEnabled = true;
            this.cmbInterval.Location = new System.Drawing.Point(102, 26);
            this.cmbInterval.Name = "cmbInterval";
            this.cmbInterval.Size = new System.Drawing.Size(121, 21);
            this.cmbInterval.TabIndex = 7;
            this.cmbInterval.SelectedIndexChanged += new System.EventHandler(this.cmbInterval_SelectedIndexChanged);
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(12, 29);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(84, 13);
            this.label2.TabIndex = 8;
            this.label2.Text = "Interval Method:";
            // 
            // StatisticalBreaksDialog
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(650, 509);
            this.Controls.Add(this.label2);
            this.Controls.Add(this.cmbInterval);
            this.Controls.Add(this.chkLog);
            this.Controls.Add(this.label1);
            this.Controls.Add(this.nudColumns);
            this.Controls.Add(this.chkShowStd);
            this.Controls.Add(this.chkShowMean);
            this.Controls.Add(this.breakSliderGraph1);
            this.Controls.Add(this.panel1);
            this.Name = "StatisticalBreaksDialog";
            this.ShowIcon = false;
            this.ShowInTaskbar = false;
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "Statistical Breaks";
            this.Load += new System.EventHandler(this.StatisticalBreaksDialog_Load);
            this.panel1.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.nudColumns)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        #region Constructors

        /// <summary>
        /// Creates a new instance of CollectionPropertyGrid
        /// </summary>
        public StatisticalBreaksDialog()
        {
            InitializeComponent();
        }

        #endregion

        #region Methods

        #endregion

        #region Properties
        /// <summary>
        /// Gets or sets the string field name to apply statistics to
        /// </summary>
        public string FieldName
        {
            get { return breakSliderGraph1.Fieldname; }
            set { breakSliderGraph1.Fieldname = value; }
        }

       

        /// <summary>
        /// Gets or sets the normalization field to apply statistics to.
        /// </summary>
        public string NormalizationField
        {
            get { return breakSliderGraph1.NormalizationField; }
            set { breakSliderGraph1.NormalizationField = value; }
        }

        /// <summary>
        /// Gets or sets the table that has the data row values to use for statistics.
        /// </summary>
        public DataTable Table
        {
            get { return breakSliderGraph1.Table; }
            set { breakSliderGraph1.Table = value; }
        }

        /// <summary>
        /// Gets or sets the feature scheme to use for coloring and existing break positions
        /// </summary>
        public IFeatureScheme Scheme
        {
            get { return breakSliderGraph1.Scheme; }
            set { breakSliderGraph1.Scheme = value; }
        }

        /// <summary>
        /// Gets or sets the title for the graph
        /// </summary>
        public string Title
        {
            get { return breakSliderGraph1.Title; }
            set { breakSliderGraph1.Title = value; }
        }

        #endregion

        #region Events

        #endregion

        #region Event Handlers

      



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

  

        #endregion

        private void chkShowStd_CheckedChanged(object sender, EventArgs e)
        {
            breakSliderGraph1.ShowStandardDeviation = chkShowStd.Checked;
        }

        private void chkShowMean_CheckedChanged(object sender, EventArgs e)
        {
            breakSliderGraph1.ShowMean = chkShowMean.Checked;
        }

        private void nudColumns_ValueChanged(object sender, EventArgs e)
        {
            breakSliderGraph1.NumColumns = (int)nudColumns.Value;
        }

        private void chkLog_CheckedChanged(object sender, EventArgs e)
        {
            breakSliderGraph1.LogY = chkLog.Checked;
        }

        private void StatisticalBreaksDialog_Load(object sender, EventArgs e)
        {
            Array methods = Enum.GetValues(typeof (IntervalMethods));
            cmbInterval.Items.Clear();
            foreach (object method in methods)
            {
                cmbInterval.Items.Add(method);
            }
            cmbInterval.SelectedItem = IntervalMethods.EqualInterval;

        }

        private void cmbInterval_SelectedIndexChanged(object sender, EventArgs e)
        {
            breakSliderGraph1.IntervalMethod = ((IntervalMethods) cmbInterval.SelectedItem);
            breakSliderGraph1.ResetBreaks();
            breakSliderGraph1.Invalidate();
        }

       






    }
}