#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in Fall 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//Main Contributor to Most of the Functionality by Kandasamy Prasanna, in 09/11/09
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms::Attributes;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// This is a default form to use to display the attributes.
		/// </summary>
		public ref class AttributeDialog : System::Windows::Forms::Form
		{
			#pragma region Events

			/// <summary>
			/// Occurs whenever the user selects, de-selects or in any way updates the row selections
			/// </summary>
		public:
			event EventHandler ^SelectionChanged;

			/// <summary>
			/// Occurs whenever the user click SelectioinZoom button.
			/// </summary>
			event EventHandler ^SelectioinZoom;


			/// <summary>
			/// occurs whenever the user click RefreshMap button.
			/// </summary>
			event EventHandler ^RefreshMap;

			/// <summary>
			/// This will fire when user press ZoomToShapeBeingEdited button.
			/// </summary>
			event EventHandler ^ZoomToShapeBeingEdited;

			#pragma endregion

			#pragma region Private Variables

			#pragma region Windows Form Designer generated code

		private:
			Panel ^panel1;
			System::Windows::Forms::Button ^btnClose;
			System::Windows::Forms::Button ^btnApply;
			System::Windows::Forms::MenuStrip ^menuStrip1;
			System::Windows::Forms::ToolStripMenuItem ^mnuEdit;
			System::Windows::Forms::ToolStripMenuItem ^mnuView;
			System::Windows::Forms::ToolStripMenuItem ^mnuSelection;
			System::Windows::Forms::ToolStripMenuItem ^mnuTools;
			System::Windows::Forms::Panel ^panel2;
			System::Windows::Forms::ToolStrip ^toolStrip;
			System::Windows::Forms::ToolStripButton ^tsbtnZoomToSelected;
			System::Windows::Forms::ToolStripButton ^tsbtnShowSelected;
			System::Windows::Forms::ToolStripButton ^tsbtnImportFieldsFromDBF;
			System::Windows::Forms::ToolStripButton ^tsbtnFieldCalculator;
			System::Windows::Forms::ToolStripButton ^tsbtnRefreshMap;
			System::Windows::Forms::ToolStripButton ^tsbtnRefresh;
			System::Windows::Forms::ToolStripButton ^tsbtnQuery;
			System::Windows::Forms::DataGridView ^dataGridView1;
			System::Windows::Forms::ProgressBar ^progressBar;
			System::Windows::Forms::Label ^lblUpdateTable;
			System::ComponentModel::IContainer ^components = nullptr;
			bool _ignoreSelectionChanged = false;
			ToolStripMenuItem ^addFieldToolStripMenuItem;
			ToolStripMenuItem ^removeFieldToolStripMenuItem;
			ToolStripMenuItem ^renameFieldToolStripMenuItem;
			ToolStripMenuItem ^showOnlySelectedShapesToolStripMenuItem;
			ToolStripMenuItem ^zoomToSelectedShapesToolStripMenuItem;
			ToolStripMenuItem ^zoomToShapeBeingEditedToolStripMenuItem;
			ToolStripMenuItem ^flashSelectedShapesToolStripMenuItem;
			ToolStripMenuItem ^queryToolStripMenuItem;
			ToolStripMenuItem ^selectAllToolStripMenuItem;
			ToolStripMenuItem ^selectNoneToolStripMenuItem;
			ToolStripMenuItem ^invertSelectionToolStripMenuItem;
			ToolStripMenuItem ^exportSelectedFeaturesToolStripMenuItem;
			ToolStripMenuItem ^findToolStripMenuItem;
			ToolStripMenuItem ^replaceToolStripMenuItem;
			ToolStripMenuItem ^importFieldDefinitionsFromDBFToolStripMenuItem;
			ToolStripMenuItem ^fieldCalculatorToolToolStripMenuItem;
			ToolStripMenuItem ^generateOrUpdateMWShapeIDFieldsToolStripMenuItem;
			ToolStripMenuItem ^copyShapeIDsToSpecifiedFieldToolStripMenuItem;
			Label ^lblSelectedNumber;
			Label ^lblFilePath;

			#pragma endregion

			IFeatureLayer ^_ifeatureLayer;
			bool _showSelectedRows = false;
			int _index = 0;
			IFeatureSet ^_fs;

			#pragma endregion


			#pragma region Constructors

			/// <summary>
			/// constructor for a form to show the attributes
			/// </summary>
		public:
			virtual ~AttributeDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!AttributeDialog()
			{
				this->DisposeObject(false);
			}

		public:
			AttributeDialog();

			/// <summary>
			/// Constructs a new frmAttributeTable, but allows for the table to select rows
			/// that have been selected on the map.
			/// </summary>
			/// <param name="parentLayer">The parent layer where selections are being handled.</param>
			AttributeDialog(IFeatureLayer ^parentLayer);

		private:
			void Configure();

			void SelectedFeaturesChanged(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();





			#pragma endregion


			#pragma region Methods


			/// <summary>
			/// This assumes that the datarows displayed correspond to features in the data table.
			/// </summary>
			/// <param name="features"></param>
		public:
			void SelectFeatures(IEnumerable<IFeature^> ^features);

			/// <summary>
			/// This will update the Label of Selected Number of rows.
			/// </summary>
			/// <param name="numRows"></param>
			void DisplaySelectedRowNumberLable(int numRows);

			/// <summary>
			/// This will update the Label of File path.
			/// </summary>
			/// <param name="file"></param>
			void DisplayFilePathLable(String ^file);

			/// <summary>
			/// It will select all rows in the datagridView
			/// </summary>
			void SellectAllRow();

			#pragma endregion


			#pragma region properties

			/// <summary>
			/// Gets or sets the ShowSelectedRows for the ShowSelectedRows display.
			/// </summary>
			property bool ShowSelectedRows
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the datasource for the data grid view.
			/// </summary>
			property Object ^DataSource
			{
				Object ^get();
				void set(Object ^value);
			}

			/// <summary>
			/// Gets the DataGridViewSelectedRowCollection of selected rows.  The row indices are
			/// 1 based instead of zero based, so be sure to subtract one before matching with a feature.
			/// </summary>
			property DataGridViewSelectedRowCollection ^Selection
			{
				DataGridViewSelectedRowCollection ^get();
			}

			/// <summary>
			/// Gets or sets the boolean that controls whether or not this form will throw an
			/// event during the selection changed process.
			/// </summary>
			property bool IgnoreSelectionChanged
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// get or set current row index in DataGridView
			/// </summary>
			property int CurrentIndexRow
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// set or get the relavant full featureset
			/// </summary>
			property IFeatureSet ^FeatureSetData
			{
				void set(IFeatureSet ^value);
				IFeatureSet ^get();
			}

			#pragma endregion



			#pragma region Event Handlers

		private:
			void button1_click(Object ^sender, EventArgs ^e);

			void dataGridView1_SelectionChanged(Object ^sender, EventArgs ^e);

			void tsbtnQuery_Click(Object ^sender, EventArgs ^e);

			void tsbtnRefresh_Click(Object ^sender, EventArgs ^e);

			void tsbtnRefreshMap_Click(Object ^sender, EventArgs ^e);

			void tsbtnFieldCalculator_Click(Object ^sender, EventArgs ^e);

			void tsbtnImportFieldsFromDBF_Click(Object ^sender, EventArgs ^e);

			void tsbtnShowSelected_Click(Object ^sender, EventArgs ^e);

			void btnApply_Click(Object ^sender, EventArgs ^e);

			void tsbtnZoomToSelected_Click(Object ^sender, EventArgs ^e);
			#pragma endregion


			#pragma region Protected Methods

			/// <summary>
			/// Occurs during closing and causes the map to ignore any further changes to the selection.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnClosing(CancelEventArgs ^e) override;

			/// <summary>
			/// Fires the SelectionChanged event whenver the selection on this dialog has been altered
			/// </summary>
			virtual void OnSelectionChanged();

			/// <summary>
			/// Fires the SelectioinZoom event whenver the selectionZoom button click
			/// </summary>
			virtual void OnSelectioinZoom();


			/// <summary>
			/// Fires the OnRefreshMap event whenver the RefreshMap button click
			/// </summary>
			virtual void OnRefreshMap();


			/// <summary>
			/// Fires the OnFieldCalculation event whenver the zoomToShapeBeingEdited menu click
			/// </summary>
			virtual void OnzoomToShapeBeingEdited();

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);


			#pragma endregion

			#pragma region ToolStripMenuItem_Click Events

			void addFieldToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void removeFieldToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void renameFieldToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void showOnlySelectedShapesToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void zoomToSelectedShapesToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void zoomToShapeBeingEditedToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void flashSelectedShapesToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void queryToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void selectAllToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void selectNoneToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void invertSelectionToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void findToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void exportSelectedFeaturesToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void replaceToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void importFieldDefinitionsFromDBFToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void fieldCalculatorToolToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void generateOrUpdateMWShapeIDFieldsToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			void copyShapeIDsToSpecifiedFieldToolStripMenuItem_Click(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Private function used by Click events

			void SelectedShowRow();


			void FieldCalculationEexcute();

			void attributeCal_NewFieldAdded(Object ^sender, EventArgs ^e);


			void ApplyClickedButton();

			void RefreshDataGridView();

			bool ImportFieldsFromDbf();



			bool QueryExe();

			bool CreateNewColumn();

			void SelectAll();

			void SelectNone();

			void InvertSelection();

			/// <summary>
			/// Will find the string in the dataGridView (Search Operation)
			/// </summary>
			/// <param name="exp"></param>
			/// <returns></returns>
			bool FindString(String ^exp);


			/// <summary>
			/// Will find the string in the dataGridView and replace
			/// </summary>
			/// <param name="exp">Find expression string</param>
			/// <param name="expReplace">replace expression string</param>
			/// <returns></returns>
			bool ReplaceString(String ^exp, String ^expReplace);

			/// <summary>
			/// This will copy the FID of features to given column
			/// </summary>
			/// <param name="field"></param>
			/// <param name="isNewField"></param>
			/// <returns></returns>
			bool CopyFid(String ^field, bool isNewField);

			#pragma endregion


		};
	}
}
