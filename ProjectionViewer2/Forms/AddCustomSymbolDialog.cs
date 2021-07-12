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
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/26/2009 12:49:10 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************
using System;
using System.Collections.Generic;
using System.Windows.Forms;
using MapWindow.Drawing;

namespace MapWindow.Forms
{
    /// <summary>
    /// ExportFeature
    /// </summary>
    public class AddCustomSymbolDialog : Form
    {
        private Button _btnCancel;
        private Button _btnOk;
        private Label _lblName;
        private Label _lblCategory;
        private ComboBox _cmbSymbolCategory;
        private TextBox _txtSymbolName;

        #region Private Variables

        

        private readonly List<string> _categories = new List<string>();
        private readonly IFeatureSymbolizer _symbolizer;
        private CustomSymbolizer _customSymbolizer;

        #endregion


        #region Windows Form Designer generated code
        /// <summary>
        /// Required designer variable.
        /// </summary>
        protected System.ComponentModel.IContainer components;

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this._btnCancel = new System.Windows.Forms.Button();
            this._btnOk = new System.Windows.Forms.Button();
            this._lblName = new System.Windows.Forms.Label();
            this._lblCategory = new System.Windows.Forms.Label();
            this._cmbSymbolCategory = new System.Windows.Forms.ComboBox();
            this._txtSymbolName = new System.Windows.Forms.TextBox();
            this.SuspendLayout();
            // 
            // _btnCancel
            // 
            this._btnCancel.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this._btnCancel.DialogResult = System.Windows.Forms.DialogResult.Cancel;
            this._btnCancel.Location = new System.Drawing.Point(91, 121);
            this._btnCancel.Name = "_btnCancel";
            this._btnCancel.Size = new System.Drawing.Size(52, 24);
            this._btnCancel.TabIndex = 5;
            this._btnCancel.Text = "Cancel";
            this._btnCancel.UseVisualStyleBackColor = true;
            this._btnCancel.Click += new System.EventHandler(this.btnCancel_Click);
            // 
            // btnOK
            // 
            this._btnOk.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this._btnOk.DialogResult = System.Windows.Forms.DialogResult.OK;
            this._btnOk.Location = new System.Drawing.Point(149, 121);
            this._btnOk.Name = "_btnOk";
            this._btnOk.Size = new System.Drawing.Size(52, 24);
            this._btnOk.TabIndex = 6;
            this._btnOk.Text = "&Ok";
            this._btnOk.UseVisualStyleBackColor = true;
            this._btnOk.Click += new System.EventHandler(this.btnOK_Click);
            // 
            // lblName
            // 
            this._lblName.AutoSize = true;
            this._lblName.Location = new System.Drawing.Point(12, 12);
            this._lblName.Name = "_lblName";
            this._lblName.Size = new System.Drawing.Size(72, 13);
            this._lblName.TabIndex = 7;
            this._lblName.Text = "Symbol Name";
            // 
            // lblCategory
            // 
            this._lblCategory.AutoSize = true;
            this._lblCategory.Location = new System.Drawing.Point(12, 65);
            this._lblCategory.Name = "_lblCategory";
            this._lblCategory.Size = new System.Drawing.Size(110, 13);
            this._lblCategory.TabIndex = 8;
            this._lblCategory.Text = "Map Symbol Category";
            // 
            // cmbSymbolCategory
            // 
            this._cmbSymbolCategory.FormattingEnabled = true;
            this._cmbSymbolCategory.Location = new System.Drawing.Point(15, 81);
            this._cmbSymbolCategory.Name = "_cmbSymbolCategory";
            this._cmbSymbolCategory.Size = new System.Drawing.Size(186, 21);
            this._cmbSymbolCategory.TabIndex = 9;
            // 
            // txtSymbolName
            // 
            this._txtSymbolName.Location = new System.Drawing.Point(15, 28);
            this._txtSymbolName.Name = "_txtSymbolName";
            this._txtSymbolName.Size = new System.Drawing.Size(186, 20);
            this._txtSymbolName.TabIndex = 10;
            // 
            // AddCustomSymbolDialog
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(214, 156);
            this.Controls.Add(this._txtSymbolName);
            this.Controls.Add(this._cmbSymbolCategory);
            this.Controls.Add(this._lblCategory);
            this.Controls.Add(this._lblName);
            this.Controls.Add(this._btnOk);
            this.Controls.Add(this._btnCancel);
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.MinimumSize = new System.Drawing.Size(193, 171);
            this.Name = "AddCustomSymbolDialog";
            this.ShowIcon = false;
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "Add to Custom Symbols";
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        #region Constructors

        /// <summary>
        /// This looks like a function created by Mr. Jiri and not commented on.
        /// </summary>
        /// <param name="symbolCategories"></param>
        /// <param name="symbolizer"></param>
        public AddCustomSymbolDialog(List<string> symbolCategories, IFeatureSymbolizer symbolizer)
        {
            InitializeComponent();
            _symbolizer = symbolizer;
            _categories = symbolCategories;

            UpdateCategories();

        }

        #endregion

        #region Methods

        #endregion

        #region Properties

        /// <summary>
        /// The custom symbolizer edited by this form
        /// </summary>
        public CustomSymbolizer CustomSymbolizer
        {
            get { return _customSymbolizer; }
        }

        #endregion

        #region Events

        #endregion

        #region Event Handlers

        #endregion

        #region Private Functions

        private void UpdateCategories()
        {
            //the default new category will be called 'My Symbols'.
            if (!_categories.Contains("My Symbols"))
            {
                _categories.Insert(0, "My Symbols");
            }
            
            _cmbSymbolCategory.SuspendLayout();
            _cmbSymbolCategory.Items.Clear();
            foreach (string cat in _categories)
            {
                _cmbSymbolCategory.Items.Add(cat);
            }
            _cmbSymbolCategory.SelectedIndex = 0;
            _cmbSymbolCategory.ResumeLayout();
        }

        /// <summary>
        /// Creates the new custom symbolizer with the specified name and category
        /// </summary>
        /// <returns>the custom symbolizer</returns>
        private CustomSymbolizer CreateCustomSymbolizer()
        {
            CustomSymbolizer custSym = null;
            if (_symbolizer is PointSymbolizer)
            {
                custSym = new CustomPointSymbolizer();
            }
            else if (_symbolizer is LineSymbolizer)
            {
                custSym = new CustomLineSymbolizer();
            }
            else if (_symbolizer is PolygonSymbolizer)
            {
                custSym = new CustomPolygonSymbolizer();
            }
            if (custSym != null)
            {
                custSym.Symbolizer = _symbolizer;
                custSym.Name = _txtSymbolName.Text;
                custSym.Category = _cmbSymbolCategory.Text;
                return custSym;
            }
            return null;
        }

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


        private void btnOK_Click(object sender, EventArgs e)
        {
            //creates the new custom symbolizer
            CustomSymbolizer newCustSym = CreateCustomSymbolizer();
            if (newCustSym != null)
            {
                _customSymbolizer = newCustSym;
            }
            
            Close();
        }

        private void btnCancel_Click(object sender, EventArgs e)
        {
            Close();
        }

        
       
    }
}