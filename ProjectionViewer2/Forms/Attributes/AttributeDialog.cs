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
// The Initial Developer of this Original Code is Ted Dunsford. Created in Fall 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//Main Contributor to Most of the Functionality by Kandasamy Prasanna, in 09/11/09
//********************************************************************************************************
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Windows.Forms;
using MapWindow.Data;
using MapWindow.Drawing;
using MapWindow.Forms.Attributes;

namespace MapWindow.Forms
{
    /// <summary>
    /// This is a default form to use to display the attributes.
    /// </summary>
    public class AttributeDialog : Form
    {
        #region Events

        /// <summary>
        /// Occurs whenever the user selects, de-selects or in any way updates the row selections
        /// </summary>
        public event EventHandler SelectionChanged;

        /// <summary>
        /// Occurs whenever the user click SelectioinZoom button.
        /// </summary>
        public event EventHandler SelectioinZoom;

        
        /// <summary>
        /// occurs whenever the user click RefreshMap button.
        /// </summary>
        public event EventHandler RefreshMap;

        /// <summary>
        /// This will fire when user press ZoomToShapeBeingEdited button.
        /// </summary>
        public event EventHandler ZoomToShapeBeingEdited;

        #endregion

        #region Private Variables

        #region Windows Form Designer generated code

        private Panel panel1;
        private System.Windows.Forms.Button btnClose;
        private System.Windows.Forms.Button btnApply;
        private System.Windows.Forms.MenuStrip menuStrip1;
        private System.Windows.Forms.ToolStripMenuItem mnuEdit;
        private System.Windows.Forms.ToolStripMenuItem mnuView;
        private System.Windows.Forms.ToolStripMenuItem mnuSelection;
        private System.Windows.Forms.ToolStripMenuItem mnuTools;
        private System.Windows.Forms.Panel panel2;
        private System.Windows.Forms.ToolStrip toolStrip;
        private System.Windows.Forms.ToolStripButton tsbtnZoomToSelected;
        private System.Windows.Forms.ToolStripButton tsbtnShowSelected;
        private System.Windows.Forms.ToolStripButton tsbtnImportFieldsFromDBF;
        private System.Windows.Forms.ToolStripButton tsbtnFieldCalculator;
        private System.Windows.Forms.ToolStripButton tsbtnRefreshMap;
        private System.Windows.Forms.ToolStripButton tsbtnRefresh;
        private System.Windows.Forms.ToolStripButton tsbtnQuery;
        private System.Windows.Forms.DataGridView dataGridView1;
        private System.Windows.Forms.ProgressBar progressBar;
        private System.Windows.Forms.Label lblUpdateTable;
        private System.ComponentModel.IContainer components = null;
        private bool _ignoreSelectionChanged = false;
        private ToolStripMenuItem addFieldToolStripMenuItem;
        private ToolStripMenuItem removeFieldToolStripMenuItem;
        private ToolStripMenuItem renameFieldToolStripMenuItem;
        private ToolStripMenuItem showOnlySelectedShapesToolStripMenuItem;
        private ToolStripMenuItem zoomToSelectedShapesToolStripMenuItem;
        private ToolStripMenuItem zoomToShapeBeingEditedToolStripMenuItem;
        private ToolStripMenuItem flashSelectedShapesToolStripMenuItem;
        private ToolStripMenuItem queryToolStripMenuItem;
        private ToolStripMenuItem selectAllToolStripMenuItem;
        private ToolStripMenuItem selectNoneToolStripMenuItem;
        private ToolStripMenuItem invertSelectionToolStripMenuItem;
        private ToolStripMenuItem exportSelectedFeaturesToolStripMenuItem;
        private ToolStripMenuItem findToolStripMenuItem;
        private ToolStripMenuItem replaceToolStripMenuItem;
        private ToolStripMenuItem importFieldDefinitionsFromDBFToolStripMenuItem;
        private ToolStripMenuItem fieldCalculatorToolToolStripMenuItem;
        private ToolStripMenuItem generateOrUpdateMWShapeIDFieldsToolStripMenuItem;
        private ToolStripMenuItem copyShapeIDsToSpecifiedFieldToolStripMenuItem;
        private Label lblSelectedNumber;
        private Label lblFilePath;

        #endregion

        private IFeatureLayer _ifeatureLayer;
        private bool _showSelectedRows;
        private int _index;
        private IFeatureSet _fs;
       
        #endregion


        #region Constructors

        /// <summary>
        /// constructor for a form to show the attributes
        /// </summary>
        public AttributeDialog()
        {
            InitializeComponent();
            Configure();
        }

        /// <summary>
        /// Constructs a new frmAttributeTable, but allows for the table to select rows
        /// that have been selected on the map.
        /// </summary>
        /// <param name="parentLayer">The parent layer where selections are being handled.</param>
        public AttributeDialog(IFeatureLayer parentLayer)
        {
            _ifeatureLayer = parentLayer;
            parentLayer.SelectedFeatures.Changed += SelectedFeaturesChanged;
            InitializeComponent();
            Configure();
        }

        private void Configure()
        {
            dataGridView1.Font = new Font("Arial Unicode MS", 10, FontStyle.Regular);
        }

        void SelectedFeaturesChanged(object sender, EventArgs e)
        {
            if (_ignoreSelectionChanged) return;
            IFilterCollection fc = sender as IFilterCollection;

            List<int> rows = new List<int>();
            if (fc != null)
            {
                foreach (IFeature f in fc)
                {
                    rows.Add(f.FID);
                }
            }
            _ignoreSelectionChanged = true;
            dataGridView1.ClearSelection();

            foreach (int row in rows)
            {
                dataGridView1.Rows[row].Selected = true;
                dataGridView1.FirstDisplayedScrollingRowIndex = row;
            }
            DisplaySelectedRowNumberLable(rows.Count);
            dataGridView1.Refresh();
            _ignoreSelectionChanged = false;
        }

        #endregion

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(AttributeDialog));
            this.panel1 = new System.Windows.Forms.Panel();
            this.btnClose = new System.Windows.Forms.Button();
            this.btnApply = new System.Windows.Forms.Button();
            this.progressBar = new System.Windows.Forms.ProgressBar();
            this.lblUpdateTable = new System.Windows.Forms.Label();
            this.menuStrip1 = new System.Windows.Forms.MenuStrip();
            this.mnuEdit = new System.Windows.Forms.ToolStripMenuItem();
            this.addFieldToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.removeFieldToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.renameFieldToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.mnuView = new System.Windows.Forms.ToolStripMenuItem();
            this.showOnlySelectedShapesToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.zoomToSelectedShapesToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.zoomToShapeBeingEditedToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.flashSelectedShapesToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.mnuSelection = new System.Windows.Forms.ToolStripMenuItem();
            this.queryToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.selectAllToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.selectNoneToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.invertSelectionToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.exportSelectedFeaturesToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.mnuTools = new System.Windows.Forms.ToolStripMenuItem();
            this.findToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.replaceToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.importFieldDefinitionsFromDBFToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.fieldCalculatorToolToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.generateOrUpdateMWShapeIDFieldsToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.copyShapeIDsToSpecifiedFieldToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.panel2 = new System.Windows.Forms.Panel();
            this.lblFilePath = new System.Windows.Forms.Label();
            this.lblSelectedNumber = new System.Windows.Forms.Label();
            this.toolStrip = new System.Windows.Forms.ToolStrip();
            this.tsbtnZoomToSelected = new System.Windows.Forms.ToolStripButton();
            this.tsbtnShowSelected = new System.Windows.Forms.ToolStripButton();
            this.tsbtnImportFieldsFromDBF = new System.Windows.Forms.ToolStripButton();
            this.tsbtnFieldCalculator = new System.Windows.Forms.ToolStripButton();
            this.tsbtnRefreshMap = new System.Windows.Forms.ToolStripButton();
            this.tsbtnRefresh = new System.Windows.Forms.ToolStripButton();
            this.tsbtnQuery = new System.Windows.Forms.ToolStripButton();
            this.dataGridView1 = new System.Windows.Forms.DataGridView();
            this.panel1.SuspendLayout();
            this.menuStrip1.SuspendLayout();
            this.panel2.SuspendLayout();
            this.toolStrip.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView1)).BeginInit();
            this.SuspendLayout();
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.btnClose);
            this.panel1.Controls.Add(this.btnApply);
            this.panel1.Controls.Add(this.progressBar);
            this.panel1.Controls.Add(this.lblUpdateTable);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Bottom;
            this.panel1.Location = new System.Drawing.Point(0, 439);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(597, 49);
            this.panel1.TabIndex = 1;
            // 
            // btnClose
            // 
            this.btnClose.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.btnClose.Location = new System.Drawing.Point(510, 14);
            this.btnClose.Name = "btnClose";
            this.btnClose.Size = new System.Drawing.Size(75, 23);
            this.btnClose.TabIndex = 0;
            this.btnClose.Text = "&Close";
            this.btnClose.UseVisualStyleBackColor = true;
            this.btnClose.Click += new System.EventHandler(this.button1_click);
            // 
            // btnApply
            // 
            this.btnApply.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
            this.btnApply.Location = new System.Drawing.Point(400, 14);
            this.btnApply.Name = "btnApply";
            this.btnApply.Size = new System.Drawing.Size(75, 23);
            this.btnApply.TabIndex = 5;
            this.btnApply.Text = "&Apply";
            this.btnApply.UseVisualStyleBackColor = true;
            this.btnApply.Click += new System.EventHandler(this.btnApply_Click);
            // 
            // progressBar
            // 
            this.progressBar.Location = new System.Drawing.Point(111, 14);
            this.progressBar.Name = "progressBar";
            this.progressBar.Size = new System.Drawing.Size(219, 25);
            this.progressBar.TabIndex = 6;
            // 
            // lblUpdateTable
            // 
            this.lblUpdateTable.AutoSize = true;
            this.lblUpdateTable.Location = new System.Drawing.Point(20, 14);
            this.lblUpdateTable.Name = "lblUpdateTable";
            this.lblUpdateTable.Size = new System.Drawing.Size(69, 13);
            this.lblUpdateTable.TabIndex = 7;
            this.lblUpdateTable.Text = "UpdateTable";
            // 
            // menuStrip1
            // 
            this.menuStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.mnuEdit,
            this.mnuView,
            this.mnuSelection,
            this.mnuTools});
            this.menuStrip1.Location = new System.Drawing.Point(0, 0);
            this.menuStrip1.Name = "menuStrip1";
            this.menuStrip1.Size = new System.Drawing.Size(597, 24);
            this.menuStrip1.TabIndex = 2;
            this.menuStrip1.Text = "menuStrip1";
            // 
            // mnuEdit
            // 
            this.mnuEdit.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.addFieldToolStripMenuItem,
            this.removeFieldToolStripMenuItem,
            this.renameFieldToolStripMenuItem});
            this.mnuEdit.Name = "mnuEdit";
            this.mnuEdit.Size = new System.Drawing.Size(39, 20);
            this.mnuEdit.Text = "Edit";
            // 
            // addFieldToolStripMenuItem
            // 
            this.addFieldToolStripMenuItem.Name = "addFieldToolStripMenuItem";
            this.addFieldToolStripMenuItem.Size = new System.Drawing.Size(145, 22);
            this.addFieldToolStripMenuItem.Text = "Add Field";
            this.addFieldToolStripMenuItem.Click += new System.EventHandler(this.addFieldToolStripMenuItem_Click);
            // 
            // removeFieldToolStripMenuItem
            // 
            this.removeFieldToolStripMenuItem.Name = "removeFieldToolStripMenuItem";
            this.removeFieldToolStripMenuItem.Size = new System.Drawing.Size(145, 22);
            this.removeFieldToolStripMenuItem.Text = "Remove Field";
            this.removeFieldToolStripMenuItem.Click += new System.EventHandler(this.removeFieldToolStripMenuItem_Click);
            // 
            // renameFieldToolStripMenuItem
            // 
            this.renameFieldToolStripMenuItem.Name = "renameFieldToolStripMenuItem";
            this.renameFieldToolStripMenuItem.Size = new System.Drawing.Size(145, 22);
            this.renameFieldToolStripMenuItem.Text = "Rename Field";
            this.renameFieldToolStripMenuItem.Click += new System.EventHandler(this.renameFieldToolStripMenuItem_Click);
            // 
            // mnuView
            // 
            this.mnuView.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.showOnlySelectedShapesToolStripMenuItem,
            this.zoomToSelectedShapesToolStripMenuItem,
            this.zoomToShapeBeingEditedToolStripMenuItem,
            this.flashSelectedShapesToolStripMenuItem});
            this.mnuView.Name = "mnuView";
            this.mnuView.Size = new System.Drawing.Size(44, 20);
            this.mnuView.Text = "View";
            // 
            // showOnlySelectedShapesToolStripMenuItem
            // 
            this.showOnlySelectedShapesToolStripMenuItem.Name = "showOnlySelectedShapesToolStripMenuItem";
            this.showOnlySelectedShapesToolStripMenuItem.Size = new System.Drawing.Size(224, 22);
            this.showOnlySelectedShapesToolStripMenuItem.Text = "Show only Selected Shapes";
            this.showOnlySelectedShapesToolStripMenuItem.Click += new System.EventHandler(this.showOnlySelectedShapesToolStripMenuItem_Click);
            // 
            // zoomToSelectedShapesToolStripMenuItem
            // 
            this.zoomToSelectedShapesToolStripMenuItem.Name = "zoomToSelectedShapesToolStripMenuItem";
            this.zoomToSelectedShapesToolStripMenuItem.Size = new System.Drawing.Size(224, 22);
            this.zoomToSelectedShapesToolStripMenuItem.Text = "Zoom to Selected Shapes";
            this.zoomToSelectedShapesToolStripMenuItem.Click += new System.EventHandler(this.zoomToSelectedShapesToolStripMenuItem_Click);
            // 
            // zoomToShapeBeingEditedToolStripMenuItem
            // 
            this.zoomToShapeBeingEditedToolStripMenuItem.Name = "zoomToShapeBeingEditedToolStripMenuItem";
            this.zoomToShapeBeingEditedToolStripMenuItem.Size = new System.Drawing.Size(224, 22);
            this.zoomToShapeBeingEditedToolStripMenuItem.Text = "Zoom to Shape Being Edited";
            this.zoomToShapeBeingEditedToolStripMenuItem.Click += new System.EventHandler(this.zoomToShapeBeingEditedToolStripMenuItem_Click);
            // 
            // flashSelectedShapesToolStripMenuItem
            // 
            this.flashSelectedShapesToolStripMenuItem.Enabled = false;
            this.flashSelectedShapesToolStripMenuItem.Name = "flashSelectedShapesToolStripMenuItem";
            this.flashSelectedShapesToolStripMenuItem.Size = new System.Drawing.Size(224, 22);
            this.flashSelectedShapesToolStripMenuItem.Text = "Flash Selected Shapes";
            this.flashSelectedShapesToolStripMenuItem.Click += new System.EventHandler(this.flashSelectedShapesToolStripMenuItem_Click);
            // 
            // mnuSelection
            // 
            this.mnuSelection.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.queryToolStripMenuItem,
            this.selectAllToolStripMenuItem,
            this.selectNoneToolStripMenuItem,
            this.invertSelectionToolStripMenuItem,
            this.exportSelectedFeaturesToolStripMenuItem});
            this.mnuSelection.Name = "mnuSelection";
            this.mnuSelection.Size = new System.Drawing.Size(67, 20);
            this.mnuSelection.Text = "Selection";
            // 
            // queryToolStripMenuItem
            // 
            this.queryToolStripMenuItem.Name = "queryToolStripMenuItem";
            this.queryToolStripMenuItem.ShortcutKeys = System.Windows.Forms.Keys.F6;
            this.queryToolStripMenuItem.Size = new System.Drawing.Size(201, 22);
            this.queryToolStripMenuItem.Text = "Query";
            this.queryToolStripMenuItem.Click += new System.EventHandler(this.queryToolStripMenuItem_Click);
            // 
            // selectAllToolStripMenuItem
            // 
            this.selectAllToolStripMenuItem.Name = "selectAllToolStripMenuItem";
            this.selectAllToolStripMenuItem.Size = new System.Drawing.Size(201, 22);
            this.selectAllToolStripMenuItem.Text = "Select All";
            this.selectAllToolStripMenuItem.Click += new System.EventHandler(this.selectAllToolStripMenuItem_Click);
            // 
            // selectNoneToolStripMenuItem
            // 
            this.selectNoneToolStripMenuItem.Name = "selectNoneToolStripMenuItem";
            this.selectNoneToolStripMenuItem.Size = new System.Drawing.Size(201, 22);
            this.selectNoneToolStripMenuItem.Text = "Select None";
            this.selectNoneToolStripMenuItem.Click += new System.EventHandler(this.selectNoneToolStripMenuItem_Click);
            // 
            // invertSelectionToolStripMenuItem
            // 
            this.invertSelectionToolStripMenuItem.Name = "invertSelectionToolStripMenuItem";
            this.invertSelectionToolStripMenuItem.Size = new System.Drawing.Size(201, 22);
            this.invertSelectionToolStripMenuItem.Text = "Invert Selection";
            this.invertSelectionToolStripMenuItem.Click += new System.EventHandler(this.invertSelectionToolStripMenuItem_Click);
            // 
            // exportSelectedFeaturesToolStripMenuItem
            // 
            this.exportSelectedFeaturesToolStripMenuItem.Name = "exportSelectedFeaturesToolStripMenuItem";
            this.exportSelectedFeaturesToolStripMenuItem.Size = new System.Drawing.Size(201, 22);
            this.exportSelectedFeaturesToolStripMenuItem.Text = "Export Selected Features";
            this.exportSelectedFeaturesToolStripMenuItem.Click += new System.EventHandler(this.exportSelectedFeaturesToolStripMenuItem_Click);
            // 
            // mnuTools
            // 
            this.mnuTools.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.findToolStripMenuItem,
            this.replaceToolStripMenuItem,
            this.importFieldDefinitionsFromDBFToolStripMenuItem,
            this.fieldCalculatorToolToolStripMenuItem,
            this.generateOrUpdateMWShapeIDFieldsToolStripMenuItem,
            this.copyShapeIDsToSpecifiedFieldToolStripMenuItem});
            this.mnuTools.Name = "mnuTools";
            this.mnuTools.Size = new System.Drawing.Size(48, 20);
            this.mnuTools.Text = "Tools";
            // 
            // findToolStripMenuItem
            // 
            this.findToolStripMenuItem.Name = "findToolStripMenuItem";
            this.findToolStripMenuItem.Size = new System.Drawing.Size(277, 22);
            this.findToolStripMenuItem.Text = "Find";
            this.findToolStripMenuItem.Click += new System.EventHandler(this.findToolStripMenuItem_Click);
            // 
            // replaceToolStripMenuItem
            // 
            this.replaceToolStripMenuItem.Name = "replaceToolStripMenuItem";
            this.replaceToolStripMenuItem.Size = new System.Drawing.Size(277, 22);
            this.replaceToolStripMenuItem.Text = "Replace";
            this.replaceToolStripMenuItem.Click += new System.EventHandler(this.replaceToolStripMenuItem_Click);
            // 
            // importFieldDefinitionsFromDBFToolStripMenuItem
            // 
            this.importFieldDefinitionsFromDBFToolStripMenuItem.Name = "importFieldDefinitionsFromDBFToolStripMenuItem";
            this.importFieldDefinitionsFromDBFToolStripMenuItem.Size = new System.Drawing.Size(277, 22);
            this.importFieldDefinitionsFromDBFToolStripMenuItem.Text = "Append Field Definitions from DBF";
            this.importFieldDefinitionsFromDBFToolStripMenuItem.Click += new System.EventHandler(this.importFieldDefinitionsFromDBFToolStripMenuItem_Click);
            // 
            // fieldCalculatorToolToolStripMenuItem
            // 
            this.fieldCalculatorToolToolStripMenuItem.Name = "fieldCalculatorToolToolStripMenuItem";
            this.fieldCalculatorToolToolStripMenuItem.Size = new System.Drawing.Size(277, 22);
            this.fieldCalculatorToolToolStripMenuItem.Text = "Field Calculator Tool";
            this.fieldCalculatorToolToolStripMenuItem.Click += new System.EventHandler(this.fieldCalculatorToolToolStripMenuItem_Click);
            // 
            // generateOrUpdateMWShapeIDFieldsToolStripMenuItem
            // 
            this.generateOrUpdateMWShapeIDFieldsToolStripMenuItem.Enabled = false;
            this.generateOrUpdateMWShapeIDFieldsToolStripMenuItem.Name = "generateOrUpdateMWShapeIDFieldsToolStripMenuItem";
            this.generateOrUpdateMWShapeIDFieldsToolStripMenuItem.Size = new System.Drawing.Size(277, 22);
            this.generateOrUpdateMWShapeIDFieldsToolStripMenuItem.Text = "Generate or Update MWShapeID Fields";
            this.generateOrUpdateMWShapeIDFieldsToolStripMenuItem.Click += new System.EventHandler(this.generateOrUpdateMWShapeIDFieldsToolStripMenuItem_Click);
            // 
            // copyShapeIDsToSpecifiedFieldToolStripMenuItem
            // 
            this.copyShapeIDsToSpecifiedFieldToolStripMenuItem.Name = "copyShapeIDsToSpecifiedFieldToolStripMenuItem";
            this.copyShapeIDsToSpecifiedFieldToolStripMenuItem.Size = new System.Drawing.Size(277, 22);
            this.copyShapeIDsToSpecifiedFieldToolStripMenuItem.Text = "Copy Shape IDs to Specified Field...";
            this.copyShapeIDsToSpecifiedFieldToolStripMenuItem.Click += new System.EventHandler(this.copyShapeIDsToSpecifiedFieldToolStripMenuItem_Click);
            // 
            // panel2
            // 
            this.panel2.Controls.Add(this.lblFilePath);
            this.panel2.Controls.Add(this.lblSelectedNumber);
            this.panel2.Controls.Add(this.toolStrip);
            this.panel2.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel2.Location = new System.Drawing.Point(0, 24);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(597, 69);
            this.panel2.TabIndex = 3;
            // 
            // lblFilePath
            // 
            this.lblFilePath.AutoSize = true;
            this.lblFilePath.Font = new System.Drawing.Font("Microsoft Sans Serif", 9.75F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.lblFilePath.Location = new System.Drawing.Point(3, 51);
            this.lblFilePath.Name = "lblFilePath";
            this.lblFilePath.Size = new System.Drawing.Size(70, 16);
            this.lblFilePath.TabIndex = 10;
            this.lblFilePath.Text = "File Name";
            // 
            // lblSelectedNumber
            // 
            this.lblSelectedNumber.AutoSize = true;
            this.lblSelectedNumber.Font = new System.Drawing.Font("Microsoft Sans Serif", 9F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.lblSelectedNumber.Location = new System.Drawing.Point(3, 25);
            this.lblSelectedNumber.Name = "lblSelectedNumber";
            this.lblSelectedNumber.Size = new System.Drawing.Size(93, 15);
            this.lblSelectedNumber.TabIndex = 9;
            this.lblSelectedNumber.Text = "0 Row Selected";
            // 
            // toolStrip
            // 
            this.toolStrip.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.tsbtnZoomToSelected,
            this.tsbtnShowSelected,
            this.tsbtnImportFieldsFromDBF,
            this.tsbtnFieldCalculator,
            this.tsbtnRefreshMap,
            this.tsbtnRefresh,
            this.tsbtnQuery});
            this.toolStrip.Location = new System.Drawing.Point(0, 0);
            this.toolStrip.Name = "toolStrip";
            this.toolStrip.Size = new System.Drawing.Size(597, 25);
            this.toolStrip.TabIndex = 8;
            this.toolStrip.Text = "ToolStrip";
            // 
            // tsbtnZoomToSelected
            // 
            this.tsbtnZoomToSelected.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.tsbtnZoomToSelected.Image = global::MapWindow.Properties.Resources.zoom;
            this.tsbtnZoomToSelected.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.tsbtnZoomToSelected.Name = "tsbtnZoomToSelected";
            this.tsbtnZoomToSelected.Size = new System.Drawing.Size(23, 22);
            this.tsbtnZoomToSelected.Text = "ZoomToSelected";
            this.tsbtnZoomToSelected.Click += new System.EventHandler(this.tsbtnZoomToSelected_Click);
            // 
            // tsbtnShowSelected
            // 
            this.tsbtnShowSelected.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.tsbtnShowSelected.Image = global::MapWindow.Properties.Resources.table_edit;
            this.tsbtnShowSelected.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.tsbtnShowSelected.Name = "tsbtnShowSelected";
            this.tsbtnShowSelected.Size = new System.Drawing.Size(23, 22);
            this.tsbtnShowSelected.Text = "ShowSelected";
            this.tsbtnShowSelected.Click += new System.EventHandler(this.tsbtnShowSelected_Click);
            // 
            // tsbtnImportFieldsFromDBF
            // 
            this.tsbtnImportFieldsFromDBF.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.tsbtnImportFieldsFromDBF.Image = global::MapWindow.Properties.Resources.down;
            this.tsbtnImportFieldsFromDBF.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.tsbtnImportFieldsFromDBF.Name = "tsbtnImportFieldsFromDBF";
            this.tsbtnImportFieldsFromDBF.Size = new System.Drawing.Size(23, 22);
            this.tsbtnImportFieldsFromDBF.Text = "AppendFieldsFromDBF";
            this.tsbtnImportFieldsFromDBF.Click += new System.EventHandler(this.tsbtnImportFieldsFromDBF_Click);
            // 
            // tsbtnFieldCalculator
            // 
            this.tsbtnFieldCalculator.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.tsbtnFieldCalculator.Image = global::MapWindow.Properties.Resources.calculator;
            this.tsbtnFieldCalculator.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.tsbtnFieldCalculator.Name = "tsbtnFieldCalculator";
            this.tsbtnFieldCalculator.Size = new System.Drawing.Size(23, 22);
            this.tsbtnFieldCalculator.Text = "FieldCalculator";
            this.tsbtnFieldCalculator.Click += new System.EventHandler(this.tsbtnFieldCalculator_Click);
            // 
            // tsbtnRefreshMap
            // 
            this.tsbtnRefreshMap.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.tsbtnRefreshMap.Image = global::MapWindow.Properties.Resources.color_scheme;
            this.tsbtnRefreshMap.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.tsbtnRefreshMap.Name = "tsbtnRefreshMap";
            this.tsbtnRefreshMap.Size = new System.Drawing.Size(23, 22);
            this.tsbtnRefreshMap.Text = "Refresh coloring scheme";
            this.tsbtnRefreshMap.Click += new System.EventHandler(this.tsbtnRefreshMap_Click);
            // 
            // tsbtnRefresh
            // 
            this.tsbtnRefresh.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.tsbtnRefresh.Image = global::MapWindow.Properties.Resources.refresh;
            this.tsbtnRefresh.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.tsbtnRefresh.Name = "tsbtnRefresh";
            this.tsbtnRefresh.Size = new System.Drawing.Size(23, 22);
            this.tsbtnRefresh.Text = "Refresh Records to original";
            this.tsbtnRefresh.Click += new System.EventHandler(this.tsbtnRefresh_Click);
            // 
            // tsbtnQuery
            // 
            this.tsbtnQuery.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.tsbtnQuery.Image = global::MapWindow.Properties.Resources.script;
            this.tsbtnQuery.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.tsbtnQuery.Name = "tsbtnQuery";
            this.tsbtnQuery.Size = new System.Drawing.Size(23, 22);
            this.tsbtnQuery.Text = "Query";
            this.tsbtnQuery.Click += new System.EventHandler(this.tsbtnQuery_Click);
            // 
            // dataGridView1
            // 
            this.dataGridView1.AllowUserToResizeRows = false;
            this.dataGridView1.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.AutoSize;
            this.dataGridView1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.dataGridView1.Location = new System.Drawing.Point(0, 93);
            this.dataGridView1.Name = "dataGridView1";
            this.dataGridView1.Size = new System.Drawing.Size(597, 346);
            this.dataGridView1.TabIndex = 4;
            this.dataGridView1.SelectionChanged += new System.EventHandler(this.dataGridView1_SelectionChanged);
            // 
            // AttributeDialog
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(597, 488);
            this.Controls.Add(this.dataGridView1);
            this.Controls.Add(this.panel2);
            this.Controls.Add(this.panel1);
            this.Controls.Add(this.menuStrip1);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.MainMenuStrip = this.menuStrip1;
            this.Name = "AttributeDialog";
            this.StartPosition = System.Windows.Forms.FormStartPosition.Manual;
            this.Text = "Attribute Table Editor";
            this.panel1.ResumeLayout(false);
            this.panel1.PerformLayout();
            this.menuStrip1.ResumeLayout(false);
            this.menuStrip1.PerformLayout();
            this.panel2.ResumeLayout(false);
            this.panel2.PerformLayout();
            this.toolStrip.ResumeLayout(false);
            this.toolStrip.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView1)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

        }





        #endregion


        #region Methods


        /// <summary>
        /// This assumes that the datarows displayed correspond to features in the data table.
        /// </summary>
        /// <param name="features"></param>
        public void SelectFeatures(IEnumerable<IFeature> features)
        {
            // Prevent infinite recursion by checking to ensure that the update did not originate from here.
            if (_ignoreSelectionChanged) return;
            List<int> rows = new List<int>();
            foreach (IFeature f in features)
            {
                rows.Add(f.FID);
            }
            _ignoreSelectionChanged = true;
            dataGridView1.ClearSelection();
            foreach (int row in rows)
            {
                //dataGridView1.SelectedRows[row].Selected = true;
                //It should be full row of collectiion
                dataGridView1.Rows[row].Selected = true;
                dataGridView1.FirstDisplayedScrollingRowIndex = row;
                
            }
            DisplaySelectedRowNumberLable(rows.Count);
            dataGridView1.Refresh();
            _ignoreSelectionChanged = false;
        }

        /// <summary>
        /// This will update the Label of Selected Number of rows.
        /// </summary>
        /// <param name="numRows"></param>
        public void DisplaySelectedRowNumberLable(int numRows)
        {
            lblSelectedNumber.Text = (numRows + " of " + (dataGridView1.RowCount-1) + " Slected");
        }

        /// <summary>
        /// This will update the Label of File path.
        /// </summary>
        /// <param name="file"></param>
        public void DisplayFilePathLable(string file)
        {
            lblFilePath.Text = file;
        }

        /// <summary>
        /// It will select all rows in the datagridView
        /// </summary>
        public void SellectAllRow()
        {
            // Prevent infinite recursion by checking to ensure that the update did not originate from here.
            if (_ignoreSelectionChanged) return;
            _ignoreSelectionChanged = false;
            SelectAll();
            OnSelectionChanged();
        }

        #endregion


        #region properties

        /// <summary>
        /// Gets or sets the ShowSelectedRows for the ShowSelectedRows display.
        /// </summary>
        public bool ShowSelectedRows
        {
            get { return _showSelectedRows; }
            set { _showSelectedRows = value; }
        }

        /// <summary>
        /// Gets or sets the datasource for the data grid view.
        /// </summary>
        public object DataSource
        {
            get
            {
                return dataGridView1.DataSource;
            }
            set
            {
                dataGridView1.DataSource = value;
            }
        }

        /// <summary>
        /// Gets the DataGridViewSelectedRowCollection of selected rows.  The row indices are
        /// 1 based instead of zero based, so be sure to subtract one before matching with a feature.
        /// </summary>
        public DataGridViewSelectedRowCollection Selection
        {
            get { return dataGridView1.SelectedRows; }
        }

        /// <summary>
        /// Gets or sets the boolean that controls whether or not this form will throw an
        /// event during the selection changed process.
        /// </summary>
        public bool IgnoreSelectionChanged
        {
            get { return _ignoreSelectionChanged; }
            set { _ignoreSelectionChanged = value; }
        }

        /// <summary>
        /// get or set current row index in DataGridView
        /// </summary>
        public int CurrentIndexRow
        {
            get { return _index; }
            set { _index = value; }
        }

        /// <summary>
        /// set or get the relavant full featureset
        /// </summary>
        public IFeatureSet FeatureSetData
        {
            set { _fs = value; }
            get { return _fs; }
        }

        #endregion



        #region Event Handlers

        private void button1_click(object sender, EventArgs e)
        {
            if(MessageBox.Show("Would you like to save the changes?","Conformation",MessageBoxButtons.YesNo,MessageBoxIcon.Question)==DialogResult.Yes)
                ApplyClickedButton();
            Hide();
        }

        void dataGridView1_SelectionChanged(object sender, EventArgs e)
        {
            OnSelectionChanged();
        }

        void tsbtnQuery_Click(object sender, EventArgs e)
        {
            if (QueryExe() == false)
                MessageBox.Show("Could not Execute the Query");
        }

        void tsbtnRefresh_Click(object sender, EventArgs e)
        {
            RefreshDataGridView();
        }

        void tsbtnRefreshMap_Click(object sender, EventArgs e)
        {
            OnRefreshMap();
        }

        void tsbtnFieldCalculator_Click(object sender, EventArgs e)
        {
            FieldCalculationEexcute();
        }

        void tsbtnImportFieldsFromDBF_Click(object sender, EventArgs e)
        {
            if (ImportFieldsFromDbf() == false)
                MessageBox.Show("Could not Import Colum fields");
        }

        void tsbtnShowSelected_Click(object sender, EventArgs e)
        {
            if (_showSelectedRows == false)
                _showSelectedRows = true;
            else
                _showSelectedRows = false;

            SelectedShowRow();
        }

        void btnApply_Click(object sender, EventArgs e)
        {
            ApplyClickedButton();
        }

        void tsbtnZoomToSelected_Click(object sender, EventArgs e)
        {
            OnSelectioinZoom();
        }
        #endregion


        #region Protected Methods

        /// <summary>
        /// Occurs during closing and causes the map to ignore any further changes to the selection.
        /// </summary>
        /// <param name="e"></param>
        protected override void OnClosing(CancelEventArgs e)
        {
            _ignoreSelectionChanged = true;
            base.OnClosing(e);
        }

        /// <summary>
        /// Fires the SelectionChanged event whenver the selection on this dialog has been altered
        /// </summary>
        protected virtual void OnSelectionChanged()
        {
            if (_ignoreSelectionChanged) return;
            _ignoreSelectionChanged = true;
            if (SelectionChanged != null)
                SelectionChanged(this, new EventArgs());
            _ignoreSelectionChanged = false;
        }

        /// <summary>
        /// Fires the SelectioinZoom event whenver the selectionZoom button click
        /// </summary>
        protected virtual void OnSelectioinZoom()
        {
            if (_ignoreSelectionChanged) return;
            _ignoreSelectionChanged = true;
            //if (tsbtnZoomToSelected.Click != null) 
            SelectioinZoom(this, new EventArgs());
            _ignoreSelectionChanged = false;
        }


        /// <summary>
        /// Fires the OnRefreshMap event whenver the RefreshMap button click
        /// </summary>
        protected virtual void OnRefreshMap()
        {
            if (_ignoreSelectionChanged) return;
            _ignoreSelectionChanged = true;

            //Call the event Handeler
            RefreshMap(this, new EventArgs());
            _ignoreSelectionChanged = false;
        }


        /// <summary>
        /// Fires the OnFieldCalculation event whenver the zoomToShapeBeingEdited menu click
        /// </summary>
        protected virtual void OnzoomToShapeBeingEdited()
        {
            if (_ignoreSelectionChanged) return;
            _ignoreSelectionChanged = true;

            //Call the event Handeler

            ZoomToShapeBeingEdited(this, new EventArgs());
            _ignoreSelectionChanged = false;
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

        #region ToolStripMenuItem_Click Events

        private void addFieldToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (CreateNewColumn() == false)
                MessageBox.Show("Could not create new field");
        }

        private void removeFieldToolStripMenuItem_Click(object sender, EventArgs e)
        {
            List<string> field = new List<string>();
            List<string> selectedField = new List<string>();

            //collect the field
            DataTable dt = dataGridView1.DataSource as DataTable;
            if (dt == null) return;
            foreach (DataColumn dc in dt.Columns)
                field.Add(dc.ToString());
            frmDeleteField frmDel = new frmDeleteField(field);
            if (frmDel.ShowDialog() == DialogResult.OK)
            {
                if (MessageBox.Show(MessageStrings.RemoveFields, MessageStrings.Confirm, MessageBoxButtons.YesNo, MessageBoxIcon.Question) == DialogResult.Yes)
                    selectedField = frmDel.SelectedFieldIdList;
            }
            foreach (string fi in selectedField)
                dt.Columns.Remove(fi);
        }

        private void renameFieldToolStripMenuItem_Click(object sender, EventArgs e)
        {
            //collect the field
            List<string> field = new List<string>();
            DataTable dt = dataGridView1.DataSource as DataTable;
            if (dt == null) return;
            foreach (DataColumn dc in dt.Columns)
                field.Add(dc.ToString());

            ReNameField reNameField = new ReNameField(field);
            if (reNameField.ShowDialog() != DialogResult.OK) return;
            int index = dt.Columns.IndexOf(reNameField.ResultCombination[0]);
            dt.Columns[index].ColumnName = reNameField.ResultCombination[1];//rename column
        }

        private void showOnlySelectedShapesToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (_showSelectedRows == false)
                _showSelectedRows = true;
            else
                _showSelectedRows = false;

            SelectedShowRow();
        }

        private void zoomToSelectedShapesToolStripMenuItem_Click(object sender, EventArgs e)
        {
            OnSelectioinZoom();
        }

        private void zoomToShapeBeingEditedToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (dataGridView1.CurrentRow == null) return;
            _index = dataGridView1.CurrentRow.Index;//get current curser point
            OnzoomToShapeBeingEdited();
        }

        private void flashSelectedShapesToolStripMenuItem_Click(object sender, EventArgs e)
        {

        }

        private void queryToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (QueryExe() == false)
                MessageBox.Show(MessageStrings.CouldNotExecuteQuery);
        }

        private void selectAllToolStripMenuItem_Click(object sender, EventArgs e)
        {
            SelectAll();
            OnSelectionChanged();
        }

        private void selectNoneToolStripMenuItem_Click(object sender, EventArgs e)
        {
            SelectNone();
            OnSelectionChanged();
        }

        private void invertSelectionToolStripMenuItem_Click(object sender, EventArgs e)
        {
            InvertSelection();
            OnSelectionChanged();
        }

        private void findToolStripMenuItem_Click(object sender, EventArgs e)
        {
            InputBox inbox = new InputBox(MessageStrings.EnterFindString, MessageStrings.Find);
            if (inbox.ShowDialog() != DialogResult.OK) return;
           
            string exp = inbox.Result;
            if (exp == null) return;
            if (FindString(exp) == false)
                MessageBox.Show(MessageStrings.NoMatch);

        }

        private void exportSelectedFeaturesToolStripMenuItem_Click(object sender, EventArgs e)
        {
            DataGridViewSelectedRowCollection selectedRow = dataGridView1.SelectedRows;
            IFeatureSet tempFs = new FeatureSet();
            if (selectedRow.Count == 0) return; //no row selected
            SaveFileDialog sdlg = new SaveFileDialog();
            sdlg.Filter = "Rich Text Files (*.shp )|*.SHP";
            if (sdlg.ShowDialog() == DialogResult.OK)
            {
                foreach (DataGridViewRow dgRow in selectedRow)
                    tempFs.Features.Add(_fs.Features[dgRow.Index]);
                tempFs.SaveAs(sdlg.FileName, true);
            }
        }

        private void replaceToolStripMenuItem_Click(object sender, EventArgs e)
        {
            Replace frmReplace = new Replace();
            if (frmReplace.ShowDialog() != DialogResult.OK) return;
            string findString = frmReplace.FindString;
            string replaceString = frmReplace.ReplaceString;
            if (ReplaceString(findString, replaceString) == false)
                MessageBox.Show(MessageStrings.CouldNotFindReplace);
        }

        private void importFieldDefinitionsFromDBFToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (ImportFieldsFromDbf() == false)
                MessageBox.Show(MessageStrings.FieldImportFailed);
        }

        private void fieldCalculatorToolToolStripMenuItem_Click(object sender, EventArgs e)
        {
            FieldCalculationEexcute();
        }

        private void generateOrUpdateMWShapeIDFieldsToolStripMenuItem_Click(object sender, EventArgs e)
        {

        }

        private void copyShapeIDsToSpecifiedFieldToolStripMenuItem_Click(object sender, EventArgs e)
        {
            List<string> field = new List<string>();
            DataTable dt = dataGridView1.DataSource as DataTable;
            bool IsNew = false;
            string fieldName;
            if (dt == null) return;
            foreach (DataColumn dc in dt.Columns)
                field.Add(dc.ToString());
            SelectField frmSeFie = new SelectField(field);
            if (frmSeFie.ShowDialog() == DialogResult.OK)
            {
                fieldName = frmSeFie.FieldName;
                int index = _fs.DataTable.Columns.IndexOf(frmSeFie.FieldName);
                if (index == -1)
                    IsNew = true;
                if(CopyFid(fieldName,IsNew)==false)
                    MessageBox.Show("Could not copy FID");
            }
        }

        #endregion

        #region Private function used by Click events

        private void SelectedShowRow()
        {
            DataGridViewSelectedRowCollection dtgSelectedRows = dataGridView1.SelectedRows;//take the selected rows

                if (_showSelectedRows)
                {
                    if (dtgSelectedRows.Count == 0)
                        return;

                    DataTable dt = new DataTable();
                    int noOfCol = _fs.DataTable.Columns.Count;
                    //Add all column header
                    for (int i = 0; i < noOfCol; i++)
                    {
                        DataColumn dtcol = new DataColumn(_fs.DataTable.Columns[i].ToString(), _fs.DataTable.Columns[i].DataType);
                        dt.Columns.Add(dtcol);
                    }

                    //Add all the selected rows
                    foreach (DataGridViewRow row in dtgSelectedRows)
                    {
                        //Create new datarow that match to the table.
                        DataRow dr = dt.NewRow();
                        //Add all the cloum field to that particular dataRow
                        for (int i = 0; i < noOfCol; i++)
                        {
                            dr[i] = _fs.DataTable.Rows[row.Index].ItemArray[i];
                        }
                        dt.Rows.Add(dr);
                    }
                    dataGridView1.DataSource = dt;
                }
                else
                {
                    dataGridView1.DataSource = _fs.DataTable;
                    dataGridView1.ClearSelection();
                }
        }


        private void FieldCalculationEexcute()
        {
            AttributeCalculator attributeCal = new AttributeCalculator();
            attributeCal.Show();
            attributeCal.FeatureSet = _fs;
            List<string> fieldList = new List<string>();
            foreach (DataColumn dataCol in _fs.DataTable.Columns)
                fieldList.Add(dataCol.ToString());

            attributeCal.LoadTableField(fieldList);//Load all fields
            attributeCal.NewFieldAdded += attributeCal_NewFieldAdded;//when user click new field to put the calulated values.

        }

        void attributeCal_NewFieldAdded(object sender, EventArgs e)
        {
            AttributeCalculator attributeCal = sender as AttributeCalculator;
            if (attributeCal != null) _fs = attributeCal.FeatureSet;
        }


        private void ApplyClickedButton()
        {
            DataTable dt = dataGridView1.DataSource as DataTable;
            if (dt == null) return;
            int noOfCol = dt.Columns.Count;

            //Add all column header
            for (int i = 0; i < dt.Columns.Count; i++)
            {
                DataColumn dtcol = new DataColumn(dt.Columns[i].ToString(), dt.Columns[i].DataType);

                if (_fs.DataTable.Columns.Contains(dtcol.ColumnName) == false)//Do not copy if already exist
                    _fs.DataTable.Columns.Add(dtcol);
            }

            //Add all the records
            for(int r=0;r<dt.Rows.Count;r++)
            {
                //Create new datarow that match to the table.
                DataRow dr = _fs.DataTable.NewRow();
                //Add all the cloum field to that particular dataRow
                for (int i = 0; i < noOfCol; i++)
                {
                    _fs.DataTable.Rows[r][i] = dt.Rows[r].ItemArray[i];
                }
            }

            if (noOfCol == 0)
            {
                MessageBox.Show(MessageStrings.NoRowInTable);
                return;
            }
            _fs.Save();
            return;
        }

        private void RefreshDataGridView()
        {
            if (_fs.DataTable != null)
            {
                _fs.FillAttributes();
            }
            else
                return;
            dataGridView1.DataSource = _fs.DataTable;
            return;
        }

        private bool ImportFieldsFromDbf()
        {
            OpenFileDialog dlg = new OpenFileDialog();
            dlg.Filter = "Rich Text Files (*.dbf)|*.DBF";
            FeatureSet fs = new FeatureSet();
            FeatureSet fsTemp = new FeatureSet();
            fsTemp.CopyFeatures(_fs, true);
            if (dlg.ShowDialog() != DialogResult.OK)
                return false;
            string shapeFilePath2 = dlg.FileName;
            int count = shapeFilePath2.Length;
            shapeFilePath2 = shapeFilePath2.Remove(count - 4, 4);//remove the extension of the file
            shapeFilePath2 = shapeFilePath2 + ".shp";//add 
            fs.Open(shapeFilePath2);
            //fs.FillAttributes();//No need to fill since we take only schema.

            int noOfCol = fs.DataTable.Columns.Count;
            //Add all column header
            for (int i = 0; i < noOfCol; i++)
            {
                DataColumn dtcol = new DataColumn(fs.DataTable.Columns[i].ColumnName, fs.DataTable.Columns[i].DataType);
                if (fsTemp.DataTable.Columns.Contains(fs.DataTable.Columns[i].ColumnName) == false)
                    fsTemp.DataTable.Columns.Add(dtcol);
            }
            dataGridView1.DataSource = fsTemp.DataTable;
            return true;
        }



        private bool QueryExe()
        {
          
            QueryDialog sqlFrm = new QueryDialog();
            sqlFrm.Table = _fs.DataTable;//Set table
            List<IFeature> resultFetureList = new List<IFeature>();
            resultFetureList.Clear();
            string resultExpresion = null;
            if (sqlFrm.ShowDialog() == DialogResult.OK)
            {
                resultExpresion = sqlFrm.Expression;//get experession
            }
            if (resultExpresion != null)
            {
                Cursor.Current = Cursors.WaitCursor;
                resultFetureList = _fs.SelectByAttribute(resultExpresion);//execute expression
                Cursor.Current = Cursors.Default;

                //Progress bar setting
                progressBar.Visible = true;
                progressBar.Minimum = 0;
                progressBar.Maximum = resultFetureList.Count;
                progressBar.Value = 1;
                progressBar.Step = 1;

                dataGridView1.ClearSelection();
                foreach (IFeature f in resultFetureList)
                {
                    dataGridView1.Rows[f.FID].Selected = true;
                    progressBar.PerformStep();
                }
                OnSelectionChanged();
                dataGridView1.Refresh();
            }
            else
                return false;

            return true;
        }

        private bool CreateNewColumn()
        {
            AddNewColum addCol = new AddNewColum();
            DataTable dt = dataGridView1.DataSource as DataTable;
            if (dt == null) return false;
            if (addCol.ShowDialog() != DialogResult.OK) return false;
            dt.Columns.Add(addCol.Name, addCol.Type);
            
            return true;
        }

        private void SelectAll()
        {
            if (_ignoreSelectionChanged) return;

            _ignoreSelectionChanged = true;
            for (int i = 0; i < dataGridView1.RowCount - 1; i++)
            {
                dataGridView1.Rows[i].Selected = true;
            }
            _ignoreSelectionChanged = false;
        }

        private void SelectNone()
        {
            if (_ignoreSelectionChanged) return;

            _ignoreSelectionChanged = true;
            for (int i = 0; i < dataGridView1.RowCount - 1; i++)
            {
                if (dataGridView1.Rows[i].Selected)
                    dataGridView1.Rows[i].Selected = false;
            }
            _ignoreSelectionChanged = false;
        }

        private void InvertSelection()
        {
            if (_ignoreSelectionChanged) return;

            _ignoreSelectionChanged = true;
            for (int i = 0; i < dataGridView1.RowCount - 1; i++)
            {
                if (dataGridView1.Rows[i].Selected)
                    dataGridView1.Rows[i].Selected = false;
                else
                    dataGridView1.Rows[i].Selected = true;
            }
            _ignoreSelectionChanged = false;
        }

        /// <summary>
        /// Will find the string in the dataGridView (Search Operation)
        /// </summary>
        /// <param name="exp"></param>
        /// <returns></returns>
        private bool FindString(string exp)
        {

            if (exp == null) return false;
            exp.Trim();
            exp = exp.ToLower();
            bool rowFiended = false;
            string dgExp;
            int numRow = dataGridView1.RowCount;
            int numCol = dataGridView1.ColumnCount;
            progressBar.Visible = true;
            progressBar.Minimum = 0;
            progressBar.Maximum = numRow - 1;
            progressBar.Value = 1;
            progressBar.Step = 1;

            int category;
            if (exp.IndexOf("*", 0) == 0)//stating with "*"
            {
                category = 1;
                exp = exp.Remove(0, 1);
            }
            else if (exp.IndexOf("*", exp.Length - 1) == exp.Length - 1)//ending with "*"
            {
                category = 2;
                exp = exp.Remove(exp.Length - 1, 1);
            }
            else//take as normal case
                category = 0;

            for (int r = 0; r < numRow; r++)
            {
                //******Progress Bar
                progressBar.PerformStep();

                for (int c = 0; c < numCol; c++)
                {
                    if (dataGridView1[c, r].Value == null) continue;
                    dgExp = dataGridView1[c, r].Value.ToString();//cell value
                    dgExp = dgExp.ToLower();
                    if (category == 1)//stating with "*"
                    {
                        if (dgExp.EndsWith(exp))//check it occur at the end
                        {
                            dataGridView1.Rows[r].Selected = true;
                            rowFiended = true;
                        }
                    }
                    else if (category == 2)//ending with "*"
                    {
                        if (dgExp.StartsWith(exp))//check it occur at the begining
                        {
                            dataGridView1.Rows[r].Selected = true;
                            rowFiended = true;
                        }
                    }
                    else//take as normal case
                    {
                        if (dgExp == exp)//check it occur exacly same work
                        {
                            dataGridView1.Rows[r].Selected = true;
                            rowFiended = true;
                        }
                    }
                }
            }
            OnSelectionChanged();
            dataGridView1.Refresh();
            return rowFiended;

        }


        /// <summary>
        /// Will find the string in the dataGridView and replace
        /// </summary>
        /// <param name="exp">Find expression string</param>
        /// <param name="expReplace">replace expression string</param>
        /// <returns></returns>
        private bool ReplaceString(string exp, string expReplace)
        {
            if (exp == null) return false;
            exp.Trim();
            exp = exp.ToLower();
            bool rowFiended = false;
            string dgExp;
            int numRow = dataGridView1.RowCount;
            int numCol = dataGridView1.ColumnCount;
            progressBar.Visible = true;
            progressBar.Minimum = 0;
            progressBar.Maximum = numRow - 1;
            progressBar.Value = 1;
            progressBar.Step = 1;

            int category;
            if (exp.IndexOf("*", 0) == 0)//stating with "*"
            {
                category = 1;
                exp = exp.Remove(0, 1);
            }
            else if (exp.IndexOf("*", exp.Length - 1) == exp.Length - 1)//ending with "*"
            {
                category = 2;
                exp = exp.Remove(exp.Length - 1, 1);
            }
            else//take as normal case
                category = 0;

            for (int r = 0; r < numRow; r++)
            {
                //******Progress Bar
                progressBar.PerformStep();

                for (int c = 0; c < numCol; c++)
                {
                    if (dataGridView1[c, r].Value == null) continue;
                    dgExp = dataGridView1[c, r].Value.ToString();//cell value
                    dgExp = dgExp.ToLower();
                    bool itemReplaced = false;
                    if (category == 1)//stating with "*"
                    {
                        if (dgExp.EndsWith(exp))//check it occur at the end
                        {
                            dataGridView1.Rows[r].Selected = true;
                            rowFiended = true;
                            itemReplaced = true;
                        }
                    }
                    else if (category == 2)//ending with "*"
                    {
                        if (dgExp.StartsWith(exp))//check it occur at the begining
                        {
                            dataGridView1.Rows[r].Selected = true;
                            rowFiended = true;
                            itemReplaced = true;
                        }
                    }
                    else//take as normal case
                    {
                        if (dgExp == exp)//check it occur exacly same work
                        {
                            dataGridView1.Rows[r].Selected = true;
                            rowFiended = true;
                            itemReplaced = true;
                        }
                    }
                    //Replace the values
                    if (itemReplaced)
                    {
                        if (dataGridView1[c, r].ValueType == typeof(string))
                            dataGridView1[c, r].Value = expReplace;
                        else if (dataGridView1[c, r].ValueType == typeof(double))
                            dataGridView1[c, r].Value = Convert.ToDouble(expReplace);
                        else if (dataGridView1[c, r].ValueType == typeof(int))
                            dataGridView1[c, r].Value = Convert.ToInt32(expReplace);
                        else
                        {
                            MessageBox.Show("Unfamilier datatype to replace");
                            return false;
                        }
                    }
                }
            }
            OnSelectionChanged();
            dataGridView1.Refresh();
            return rowFiended;
        }

        /// <summary>
        /// This will copy the FID of features to given column
        /// </summary>
        /// <param name="field"></param>
        /// <param name="isNewField"></param>
        /// <returns></returns>
        private bool CopyFid(string field, bool isNewField)
        {
            if (field == null) return false;
            int colIndex = -1;
            if (isNewField == true) //create now field
            {
                DataTable dt = dataGridView1.DataSource as DataTable;
                dt.Columns.Add(field, typeof(int));
                dataGridView1.DataSource = dt;
                colIndex = _fs.DataTable.Columns.Count - 1;
                
            }
            else
            {
                foreach (DataColumn dtCol in _fs.DataTable.Columns)//Take Column Index
                {
                    if (field == dtCol.ColumnName)
                        colIndex = dtCol.Ordinal;
                }
                if (colIndex == -1)
                {
                    MessageBox.Show("Could not find the field in datagrid colums");
                    return false;
                }
            }

            for (int i = 0; i < _fs.DataTable.Rows.Count; i++)//assign the values
                dataGridView1[colIndex, i].Value = i;

            return true;
        }

        #endregion


    }
}