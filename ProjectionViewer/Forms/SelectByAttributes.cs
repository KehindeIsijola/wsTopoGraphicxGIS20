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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/10/2009 9:45:17 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Text;
using System.Windows.Forms;
using MapWindow.Data;
using MapWindow.Drawing;
using MapWindow.Components;
using System.Collections;
using System.Linq;

namespace MapWindow.Forms
{
    /// <summary>
    /// SelectByAttributes
    /// </summary>
    public class SelectByAttributes : Form
    {
        private Label lblLayer;
        private ComboBox cmbLayers;
        private Label lblMethod;
        private ComboBox cmbMethod;
        private Button btnOk;
        private Button btnApply;

        #region Private Variables

        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        private IFrame _mapFrame;
        private ToolTip ttHelp;
        private Button btnClose;
        private SQLQueryControl sqlQueryControl1;
        private IFeatureLayer _activeLayer;

        #endregion


        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            this.lblLayer = new System.Windows.Forms.Label();
            this.cmbLayers = new System.Windows.Forms.ComboBox();
            this.lblMethod = new System.Windows.Forms.Label();
            this.cmbMethod = new System.Windows.Forms.ComboBox();
            this.btnOk = new System.Windows.Forms.Button();
            this.btnApply = new System.Windows.Forms.Button();
            this.ttHelp = new System.Windows.Forms.ToolTip(this.components);
            this.btnClose = new System.Windows.Forms.Button();
            this.sqlQueryControl1 = new MapWindow.Components.SQLQueryControl();
            this.SuspendLayout();
            // 
            // lblLayer
            // 
            this.lblLayer.AutoSize = true;
            this.lblLayer.Location = new System.Drawing.Point(12, 15);
            this.lblLayer.Name = "lblLayer";
            this.lblLayer.Size = new System.Drawing.Size(36, 13);
            this.lblLayer.TabIndex = 0;
            this.lblLayer.Text = "&Layer:";
            // 
            // cmbLayers
            // 
            this.cmbLayers.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left)
                        | System.Windows.Forms.AnchorStyles.Right)));
            this.cmbLayers.FormattingEnabled = true;
            this.cmbLayers.Location = new System.Drawing.Point(80, 12);
            this.cmbLayers.Name = "cmbLayers";
            this.cmbLayers.Size = new System.Drawing.Size(308, 21);
            this.cmbLayers.TabIndex = 1;
            this.ttHelp.SetToolTip(this.cmbLayers, "Choose a FeatureLayer to modify the selection of");
            this.cmbLayers.SelectedIndexChanged += new System.EventHandler(this.cmbLayers_SelectedIndexChanged);
            // 
            // lblMethod
            // 
            this.lblMethod.AutoSize = true;
            this.lblMethod.Location = new System.Drawing.Point(12, 42);
            this.lblMethod.Name = "lblMethod";
            this.lblMethod.Size = new System.Drawing.Size(46, 13);
            this.lblMethod.TabIndex = 2;
            this.lblMethod.Text = "&Method:";
            // 
            // cmbMethod
            // 
            this.cmbMethod.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left)
                        | System.Windows.Forms.AnchorStyles.Right)));
            this.cmbMethod.FormattingEnabled = true;
            this.cmbMethod.Items.AddRange(new object[] {
            "Create a new selection",
            "Append to the exsiting selection",
            "Remove from the existing selection",
            "Select from the existing selection"});
            this.cmbMethod.Location = new System.Drawing.Point(80, 39);
            this.cmbMethod.Name = "cmbMethod";
            this.cmbMethod.Size = new System.Drawing.Size(308, 21);
            this.cmbMethod.TabIndex = 3;
            this.ttHelp.SetToolTip(this.cmbMethod, "Choose a method of altering the attributes");
            // 
            // btnOk
            // 
            this.btnOk.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.btnOk.Location = new System.Drawing.Point(151, 410);
            this.btnOk.Name = "btnOk";
            this.btnOk.Size = new System.Drawing.Size(75, 23);
            this.btnOk.TabIndex = 5;
            this.btnOk.Text = "OK";
            this.btnOk.UseVisualStyleBackColor = true;
            this.btnOk.Click += new System.EventHandler(this.btnOk_Click);
            // 
            // btnApply
            // 
            this.btnApply.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.btnApply.Location = new System.Drawing.Point(313, 410);
            this.btnApply.Name = "btnApply";
            this.btnApply.Size = new System.Drawing.Size(75, 23);
            this.btnApply.TabIndex = 7;
            this.btnApply.Text = "&Apply";
            this.btnApply.UseVisualStyleBackColor = true;
            this.btnApply.Click += new System.EventHandler(this.btnApply_Click);
            // 
            // btnClose
            // 
            this.btnClose.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.btnClose.DialogResult = System.Windows.Forms.DialogResult.Cancel;
            this.btnClose.Location = new System.Drawing.Point(232, 410);
            this.btnClose.Name = "btnClose";
            this.btnClose.Size = new System.Drawing.Size(75, 23);
            this.btnClose.TabIndex = 6;
            this.btnClose.Text = "Close";
            this.btnClose.UseVisualStyleBackColor = true;
            this.btnClose.Click += new System.EventHandler(this.btnClose_Click);
            // 
            // sqlQueryControl1
            // 
            this.sqlQueryControl1.ExpressionText = "";
            this.sqlQueryControl1.Location = new System.Drawing.Point(15, 66);
            this.sqlQueryControl1.Name = "sqlQueryControl1";
            this.sqlQueryControl1.Size = new System.Drawing.Size(368, 338);
            this.sqlQueryControl1.TabIndex = 4;
            this.sqlQueryControl1.Table = null;
            // 
            // SelectByAttributes
            // 
            this.AcceptButton = this.btnOk;
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.CancelButton = this.btnClose;
            this.ClientSize = new System.Drawing.Size(400, 445);
            this.Controls.Add(this.sqlQueryControl1);
            this.Controls.Add(this.btnClose);
            this.Controls.Add(this.btnApply);
            this.Controls.Add(this.btnOk);
            this.Controls.Add(this.cmbMethod);
            this.Controls.Add(this.lblMethod);
            this.Controls.Add(this.cmbLayers);
            this.Controls.Add(this.lblLayer);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.HelpButton = true;
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.MinimumSize = new System.Drawing.Size(355, 465);
            this.Name = "SelectByAttributes";
            this.ShowIcon = false;
            this.Text = "Select By Attributes";
            this.ResumeLayout(false);
            this.PerformLayout();

        }

      
        #endregion

        #region Constructors

        /// <summary>
        /// Creates a new instance of SelectByAttributes
        /// </summary>
        public SelectByAttributes()
        {
            InitializeComponent();
            Configure();
        }

        /// <summary>
        /// Creates a new instance of SelectByAttributes
        /// </summary>
        /// <param name="mapFrame">the MapFrame containing the layers</param>
        public SelectByAttributes(IFrame mapFrame)
        {
            _mapFrame = mapFrame;
            InitializeComponent();
            Configure();
        }

        private void Configure()
        {
            DataTable dt = new DataTable();
            dt.Columns.Add("Name", typeof(string));
            dt.Columns.Add("Value", typeof(IFeatureLayer));

            foreach(ILayer layer in _mapFrame.Layers)
            {
                IFeatureLayer fl = layer as IFeatureLayer;
                if (fl != null)
                {
                    DataRow dr = dt.NewRow();
                    dr["Name"] = fl.LegendText;
                    dr["Value"] = fl;
                    dt.Rows.Add(dr);
                }
            }
            cmbLayers.DataSource = dt;
            cmbLayers.DisplayMember = "Name";
            cmbLayers.ValueMember = "Value";
            cmbMethod.SelectedIndex = 0;
            if(cmbLayers.Items.Count > 0) cmbLayers.SelectedIndex = 0;
     
            
        }


        #endregion

        #region Methods

        #endregion

        #region Properties

        /// <summary>
        /// Gets or sets the map frame to use for this control
        /// </summary>
        public IFrame MapFrame
        {
            get { return _mapFrame; }
            set 
            { 
                _mapFrame = value;
                Configure();
            }
        }

        #endregion

        #region Events

        #endregion

        #region Event Handlers

        #endregion

        #region Private Functions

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

        private void cmbLayers_SelectedIndexChanged(object sender, EventArgs e)
        {
            DataRowView drv = cmbLayers.SelectedValue as DataRowView;
            if (drv != null)
            {
                _activeLayer = drv.Row["Value"] as IFeatureLayer;
            }
            else
            {
                _activeLayer = cmbLayers.SelectedValue as IFeatureLayer;
            }
            if (_activeLayer != null) sqlQueryControl1.Table = _activeLayer.DataSet.DataTable;
        }

        private void btnApply_Click(object sender, EventArgs e)
        {
            ApplyFilter();
        }

        private void ApplyFilter()
        {
            string filter = sqlQueryControl1.ExpressionText;
            if (_activeLayer != null)
            {
                try
                {
                    _activeLayer.SelectByAttribute(filter, GetSelectMode());
                }
                catch 
                {
                    MessageBox.Show("There was an error attempty to apply this expression.");
                }
            }
        }


        ModifySelectionModes GetSelectMode()
        {
            switch (cmbMethod.SelectedIndex)
            {
                case 0: return ModifySelectionModes.Replace;
                case 1: return ModifySelectionModes.Append;
                case 2: return ModifySelectionModes.Subtract;
                case 3: return ModifySelectionModes.SelectFrom;
            }
            return ModifySelectionModes.Replace;
        }

        private void btnOk_Click(object sender, EventArgs e)
        {
            ApplyFilter();
            Close();
        }

        private void btnClose_Click(object sender, EventArgs e)
        {
            Close();
        }

       

       


      
        
        

    }
}