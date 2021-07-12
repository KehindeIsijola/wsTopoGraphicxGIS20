#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <vector>
#include <any>
#include "stringhelper.h"
#include "tangible_event.h"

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
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Forms::Attributes;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// This is a default form to use to display the attributes.
		/// </summary>
		class AttributeDialog : public System::Windows::Forms::Form
		{
	//		#region Events

			/// <summary>
			/// Occurs whenever the user selects, de-selects or in any way updates the row selections
			/// </summary>
		public:
			TangibleEvent<EventHandler> *SelectionChanged = new TangibleEvent<EventHandler>();

			/// <summary>
			/// Occurs whenever the user click SelectioinZoom button.
			/// </summary>
			TangibleEvent<EventHandler> *SelectioinZoom = new TangibleEvent<EventHandler>();


			/// <summary>
			/// occurs whenever the user click RefreshMap button.
			/// </summary>
			TangibleEvent<EventHandler> *RefreshMap = new TangibleEvent<EventHandler>();

			/// <summary>
			/// This will fire when user press ZoomToShapeBeingEdited button.
			/// </summary>
			TangibleEvent<EventHandler> *ZoomToShapeBeingEdited = new TangibleEvent<EventHandler>();

	//		#endregion

	//		#region Private Variables

	//		#region Windows Form Designer generated code

		private:
			Panel *panel1;
			System::Windows::Forms::Button *btnClose;
			System::Windows::Forms::Button *btnApply;
			System::Windows::Forms::MenuStrip *menuStrip1;
			System::Windows::Forms::ToolStripMenuItem *mnuEdit;
			System::Windows::Forms::ToolStripMenuItem *mnuView;
			System::Windows::Forms::ToolStripMenuItem *mnuSelection;
			System::Windows::Forms::ToolStripMenuItem *mnuTools;
			System::Windows::Forms::Panel *panel2;
			System::Windows::Forms::ToolStrip *toolStrip;
			System::Windows::Forms::ToolStripButton *tsbtnZoomToSelected;
			System::Windows::Forms::ToolStripButton *tsbtnShowSelected;
			System::Windows::Forms::ToolStripButton *tsbtnImportFieldsFromDBF;
			System::Windows::Forms::ToolStripButton *tsbtnFieldCalculator;
			System::Windows::Forms::ToolStripButton *tsbtnRefreshMap;
			System::Windows::Forms::ToolStripButton *tsbtnRefresh;
			System::Windows::Forms::ToolStripButton *tsbtnQuery;
			System::Windows::Forms::DataGridView *dataGridView1;
			System::Windows::Forms::ProgressBar *progressBar;
			System::Windows::Forms::Label *lblUpdateTable;
			System::ComponentModel::IContainer *components = nullptr;
			bool _ignoreSelectionChanged = false;
			ToolStripMenuItem *addFieldToolStripMenuItem;
			ToolStripMenuItem *removeFieldToolStripMenuItem;
			ToolStripMenuItem *renameFieldToolStripMenuItem;
			ToolStripMenuItem *showOnlySelectedShapesToolStripMenuItem;
			ToolStripMenuItem *zoomToSelectedShapesToolStripMenuItem;
			ToolStripMenuItem *zoomToShapeBeingEditedToolStripMenuItem;
			ToolStripMenuItem *flashSelectedShapesToolStripMenuItem;
			ToolStripMenuItem *queryToolStripMenuItem;
			ToolStripMenuItem *selectAllToolStripMenuItem;
			ToolStripMenuItem *selectNoneToolStripMenuItem;
			ToolStripMenuItem *invertSelectionToolStripMenuItem;
			ToolStripMenuItem *exportSelectedFeaturesToolStripMenuItem;
			ToolStripMenuItem *findToolStripMenuItem;
			ToolStripMenuItem *replaceToolStripMenuItem;
			ToolStripMenuItem *importFieldDefinitionsFromDBFToolStripMenuItem;
			ToolStripMenuItem *fieldCalculatorToolToolStripMenuItem;
			ToolStripMenuItem *generateOrUpdateMWShapeIDFieldsToolStripMenuItem;
			ToolStripMenuItem *copyShapeIDsToSpecifiedFieldToolStripMenuItem;
			Label *lblSelectedNumber;
			Label *lblFilePath;

	//		#endregion

			IFeatureLayer *_ifeatureLayer;
			bool _showSelectedRows = false;
			int _index = 0;
			IFeatureSet *_fs;

	//		#endregion


	//		#region Constructors

			/// <summary>
			/// constructor for a form to show the attributes
			/// </summary>
		public:
			virtual ~AttributeDialog()
			{
				this->Dispose(true);

				delete panel1;
				delete btnClose;
				delete btnApply;
				delete menuStrip1;
				delete mnuEdit;
				delete mnuView;
				delete mnuSelection;
				delete mnuTools;
				delete panel2;
				delete toolStrip;
				delete tsbtnZoomToSelected;
				delete tsbtnShowSelected;
				delete tsbtnImportFieldsFromDBF;
				delete tsbtnFieldCalculator;
				delete tsbtnRefreshMap;
				delete tsbtnRefresh;
				delete tsbtnQuery;
				delete dataGridView1;
				delete progressBar;
				delete lblUpdateTable;
				delete components;
				delete addFieldToolStripMenuItem;
				delete removeFieldToolStripMenuItem;
				delete renameFieldToolStripMenuItem;
				delete showOnlySelectedShapesToolStripMenuItem;
				delete zoomToSelectedShapesToolStripMenuItem;
				delete zoomToShapeBeingEditedToolStripMenuItem;
				delete flashSelectedShapesToolStripMenuItem;
				delete queryToolStripMenuItem;
				delete selectAllToolStripMenuItem;
				delete selectNoneToolStripMenuItem;
				delete invertSelectionToolStripMenuItem;
				delete exportSelectedFeaturesToolStripMenuItem;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
