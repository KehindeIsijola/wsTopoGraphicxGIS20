//********************************************************************************************************
// Product Name: MapWindow.Layout.LayoutListBox
// Description:  Shows a list of all the items in the layout control
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll Version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/28/2009 4:23:05 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Data;
using System.Linq;
using System.Text;
using System.Windows.Forms;
using System.Drawing.Drawing2D;
using MapWindow.Layout.Elements;

namespace MapWindow.Layout
{
    /// <summary>
    /// This is designed to automatically have add, subtract, up and down arrows for working with a simple collection of items.
    /// </summary>
    public class LayoutListBox : UserControl
    {

        #region ---------------- Class Variables

        //Internal Variables
        private ListBox _lbxItems;
        private Panel _btnPanel;
        private Button _btnDown;
        private Button _btnUp;
        private Button _btnRemove;
        private Panel _listPanel;
        private LayoutControl _layoutControl;
        private bool _suppressSelectionChange;

        // Required designer variable.
        private System.ComponentModel.IContainer components = null;

        #endregion

        #region ---------------- Properties

        /// <summary>
        /// Gets or sets the layoutControl
        /// </summary>
        [Browsable(false)]
        public LayoutControl LayoutControl
        {
            get { return _layoutControl; }
            set 
            {
                if (value == null) return;
                _layoutControl = value;
                _layoutControl.SelectionChanged += new EventHandler(_layoutControl_SelectionChanged);
                _layoutControl.ElementsChanged += new EventHandler(_layoutControl_ElementsChanged);
                RefreshList();
            }
        }

        #endregion

        #region ---------------- Constructors

        /// <summary>
        /// Creates a new instance of the Collection Control
        /// </summary>
        public LayoutListBox()
        {
            InitializeComponent();
            _suppressSelectionChange = false;
            _lbxItems.DrawItem += new DrawItemEventHandler(lbxItems_DrawItem);
        }

        #endregion

        #region ---------------- Drawing Code

        void lbxItems_DrawItem(object sender, DrawItemEventArgs e)
        {
            if (e.Index == -1) return;
            Rectangle outer = new Rectangle(e.Bounds.X, e.Bounds.Y, e.Bounds.Width, e.Bounds.Height);
            SolidBrush textBrush;
            if ((e.State & DrawItemState.Selected) == DrawItemState.Selected)
            {
                e.Graphics.FillRectangle(SystemBrushes.Highlight, outer);
                textBrush = new SolidBrush(Color.White);
            }
            else
            {
                textBrush = new SolidBrush(Color.Black);
                e.Graphics.FillRectangle(Brushes.White, outer);
            }
            Rectangle thumbRect = new Rectangle(outer.X + 3, outer.Y + 3, 32
                , 32);
            e.Graphics.FillRectangle(Brushes.White, thumbRect);
            if ((_lbxItems.Items[e.Index] as LayoutElement).ThumbNail != null)
                e.Graphics.DrawImage((_lbxItems.Items[e.Index] as LayoutElement).ThumbNail, thumbRect);
            thumbRect.X--; thumbRect.Y--; thumbRect.Width++; thumbRect.Height++;
            e.Graphics.DrawRectangle(Pens.Black, thumbRect);

            SizeF TextSize = e.Graphics.MeasureString((_lbxItems.Items[e.Index] as LayoutElement).Name, this.Font);
            Rectangle textRectangle = new Rectangle(outer.X + 40, outer.Y, outer.Width - 40, outer.Height);
            StringFormat drawFormat = new StringFormat();
            drawFormat.Alignment = StringAlignment.Near;
            drawFormat.FormatFlags = StringFormatFlags.NoWrap;
            drawFormat.LineAlignment = StringAlignment.Center;
            drawFormat.Trimming = StringTrimming.EllipsisCharacter;
            e.Graphics.DrawString((_lbxItems.Items[e.Index] as LayoutElement).Name, this.Font, textBrush, textRectangle, drawFormat);
            
            //Little clean up code
            drawFormat.Dispose();
            textBrush.Dispose();
        }

        #endregion

        #region ---------------- Component Designer generated code

        /// <summary> 
        /// Required method for Designer support - do not modify 
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this._lbxItems = new System.Windows.Forms.ListBox();
            this._btnPanel = new System.Windows.Forms.Panel();
            this._btnDown = new System.Windows.Forms.Button();
            this._btnUp = new System.Windows.Forms.Button();
            this._btnRemove = new System.Windows.Forms.Button();
            this._listPanel = new System.Windows.Forms.Panel();
            this._btnPanel.SuspendLayout();
            this._listPanel.SuspendLayout();
            this.SuspendLayout();
            // 
            // _lbxItems
            // 
            this._lbxItems.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this._lbxItems.Dock = System.Windows.Forms.DockStyle.Fill;
            this._lbxItems.DrawMode = System.Windows.Forms.DrawMode.OwnerDrawFixed;
            this._lbxItems.FormattingEnabled = true;
            this._lbxItems.ItemHeight = 38;
            this._lbxItems.Location = new System.Drawing.Point(0, 0);
            this._lbxItems.Name = "_lbxItems";
            this._lbxItems.SelectionMode = System.Windows.Forms.SelectionMode.MultiExtended;
            this._lbxItems.Size = new System.Drawing.Size(108, 228);
            this._lbxItems.TabIndex = 0;
            this._lbxItems.SelectedIndexChanged += new System.EventHandler(this.lbxItems_SelectedIndexChanged);
            // 
            // _btnPanel
            // 
            this._btnPanel.Controls.Add(this._btnDown);
            this._btnPanel.Controls.Add(this._btnUp);
            this._btnPanel.Controls.Add(this._btnRemove);
            this._btnPanel.Dock = System.Windows.Forms.DockStyle.Bottom;
            this._btnPanel.Location = new System.Drawing.Point(0, 232);
            this._btnPanel.Name = "_btnPanel";
            this._btnPanel.Size = new System.Drawing.Size(108, 32);
            this._btnPanel.TabIndex = 1;
            // 
            // _btnDown
            // 
            this._btnDown.Image = global::MapWindow.Images.down;
            this._btnDown.Location = new System.Drawing.Point(32, 3);
            this._btnDown.Name = "_btnDown";
            this._btnDown.Size = new System.Drawing.Size(26, 26);
            this._btnDown.TabIndex = 3;
            this._btnDown.UseVisualStyleBackColor = true;
            this._btnDown.Click += new System.EventHandler(this.btnDown_Click);
            // 
            // _btnUp
            // 
            this._btnUp.Image = global::MapWindow.Images.up;
            this._btnUp.Location = new System.Drawing.Point(3, 3);
            this._btnUp.Name = "_btnUp";
            this._btnUp.Size = new System.Drawing.Size(26, 26);
            this._btnUp.TabIndex = 2;
            this._btnUp.UseVisualStyleBackColor = true;
            this._btnUp.Click += new System.EventHandler(this.btnUp_Click);
            // 
            // _btnRemove
            // 
            this._btnRemove.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Right)));
            this._btnRemove.Image = global::MapWindow.Images.mnuLayerClear;
            this._btnRemove.Location = new System.Drawing.Point(79, 3);
            this._btnRemove.Name = "_btnRemove";
            this._btnRemove.Size = new System.Drawing.Size(26, 26);
            this._btnRemove.TabIndex = 1;
            this._btnRemove.UseVisualStyleBackColor = true;
            this._btnRemove.Click += new System.EventHandler(this.btnRemove_Click);
            // 
            // _listPanel
            // 
            this._listPanel.BackColor = System.Drawing.Color.White;
            this._listPanel.Controls.Add(this._lbxItems);
            this._listPanel.Dock = System.Windows.Forms.DockStyle.Fill;
            this._listPanel.Location = new System.Drawing.Point(0, 0);
            this._listPanel.Name = "_listPanel";
            this._listPanel.Size = new System.Drawing.Size(108, 232);
            this._listPanel.TabIndex = 2;
            // 
            // LayoutListBox
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this._listPanel);
            this.Controls.Add(this._btnPanel);
            this.Name = "LayoutListBox";
            this.Size = new System.Drawing.Size(108, 264);
            this.KeyUp += new System.Windows.Forms.KeyEventHandler(this.LayoutListBox_KeyUp);
            this._btnPanel.ResumeLayout(false);
            this._listPanel.ResumeLayout(false);
            this.ResumeLayout(false);

        }

        #endregion

        #region ---------------- Public Methods

        /// <summary>
        /// Refreshes the items in the list to accuratly reflect the current collection
        /// </summary>
        public void RefreshList()
        {
            _lbxItems.SuspendLayout();

            //We clear the old list
            _lbxItems.Items.Clear();

            //Updates the list of elements
            foreach (LayoutElement le in _layoutControl.LayoutElements.ToArray())
            {
                _lbxItems.Items.Add(le);
                le.ThumbnailChanged += new EventHandler(le_ThumbnailChanged);
            }
            
            //Updates the selection list            
            foreach (LayoutElement le in _layoutControl.SelectedLayoutElements.ToArray())
                _lbxItems.SelectedItems.Add(le);

            _lbxItems.ResumeLayout();
        }

        #endregion

        #region ---------------- Event Handlers

        void le_ThumbnailChanged(object sender, EventArgs e)
        {
            _lbxItems.Invalidate();
        }

        void _layoutControl_ElementsChanged(object sender, EventArgs e)
        {
            if (_suppressSelectionChange == true) return;
            _suppressSelectionChange = true;
            RefreshList();
            _suppressSelectionChange = false;
        }

        void _layoutControl_SelectionChanged(object sender, EventArgs e)
        {
            if (_suppressSelectionChange == true) return;
            _suppressSelectionChange = true;
            RefreshList();
            _suppressSelectionChange = false;
        }

        void lbxItems_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (_suppressSelectionChange == true) return;
            _suppressSelectionChange = true;
            _layoutControl.SuspendLayout();
            _layoutControl.ClearSelection();
            _layoutControl.AddToSelection(new List<LayoutElement>(_lbxItems.SelectedItems.OfType<LayoutElement>()));
            _layoutControl.ResumeLayout();
            _suppressSelectionChange = false;
        }

        private void btnDown_Click(object sender, EventArgs e)
        {
            _layoutControl.MoveSelectionDown();
        }

        private void btnUp_Click(object sender, EventArgs e)
        {
            _layoutControl.MoveSelectionUp();
        }

        private void btnRemove_Click(object sender, EventArgs e)
        {
            _layoutControl.DeleteSelected();
        }

        void LayoutListBox_KeyUp(object sender, KeyEventArgs e)
        {
            switch (e.KeyCode)
            {
                case Keys.Delete:
                    _layoutControl.DeleteSelected();
                    break;
                case Keys.F5:
                    _layoutControl.RefreshElements();
                    break;
                default:
                    break;
            }
        }

        #endregion

        #region ---------------- Protected Methods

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

    }
}
