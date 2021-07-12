#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include <any>
#include "tangible_event.h"

//********************************************************************************************************
// Product Name: MapWindow.Forms.dll Alpha
// Description:  The basic module for MapWindow.Forms version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.Forms.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/18/2009 9:06:46 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace MapWindow::Drawing;

namespace MapWindow
{
	namespace Forms
	{


		/// <summary>
		/// Initial dialog for selecting a predefined line symbol
		/// </summary>
		class LineSymbolDialog : public System::Windows::Forms::Form
		{
	//		#region Events

			/// <summary>
			/// Fires an event indicating that changes should be applied.
			/// </summary>
		public:
			TangibleEvent<EventHandler> *ChangesApplied = new TangibleEvent<EventHandler>();

	//		#endregion


	//		#region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer *components = nullptr;

			ILineSymbolizer *_symbolizer;
			ILineSymbolizer *_symbolizer2;
			ILineSymbolizer *_original;
			std::vector<std::wstring> _categories;

			Label *lblSymbologyType;
			Label *lblPredefinedSymbol;
			Label *lblSymbolPreview;
			Button *btnSymbolDetails;
			Components::SymbolPreview *symbolPreview1;
			Components::PredefinedLineSymbolControl *predefinedLineSymbolControl1;
			MapWindow::Components::DialogButtons *dialogButtons1;
			ComboBox *cmbCategories;


	//		#endregion


	//		#region Constructors

			/// <summary>
			/// Creates a new instance of DetailedLineSymbolDialog
			/// </summary>
		public:
			virtual ~LineSymbolDialog()
			{
				this->Dispose(true);

				delete components;
				delete _symbolizer;
				delete _symbolizer2;
				delete _original;
				delete lblSymbologyType;
				delete lblPredefinedSymbol;
				delete lblSymbolPreview;
				delete btnSymbolDetails;
				delete symbolPreview1;
				delete predefinedLineSymbolControl1;
				delete dialogButtons1;
				delete cmbCategories;
			}

			LineSymbolDialog();

			/// <summary>
			/// Creates a new Detailed Line Symbol Dialog
			/// </summary>
			/// <param name="symbolizer"></param>
			LineSymbolDialog(ILineSymbolizer *symbolizer);

		private:
			void Configure();

	//		#endregion


	//		#region Windows Form Designer generated code

			void InitializeComponent();

	//		#endregion


	//		#region Event Handlers



			void predefinedSymbolControl_SymbolSelected(std::any sender, EventArgs *e);

			void SymbolPreview_DoubleClick(std::any sender, EventArgs *e);

			void predefinedLineSymbolControl1_DoubleClick(std::any sender, EventArgs *e);

			void btnSymbolDetails_Click(std::any sender, EventArgs *e);

			void btnApply_Click(std::any sender, EventArgs *e);

			void btnOK_Click(std::any sender, EventArgs *e);

			void btnCancel_Click(std::any sender, EventArgs *e);

			void cmbCategories_SelectedIndexChanged(std::any sender, EventArgs *e);

			//when the user clicks 'Add to custom symbols' on the details dialog
			void detailsDialog_AddToCustomSymbols(std::any sender, LineSymbolizerEventArgs *e);

			void detailsDialog_ChangesApplied(std::any sender, EventArgs *e);

	//		#endregion


	//		#region Methods

			void UpdatePreview();

			void UpdatePreview(IFeatureSymbolizer *symbolizer);

			/// <summary>
			/// Shows the 'Symbol Details' dialog
			/// </summary>
			void ShowDetailsDialog();


			//this loads the default symbols and initializes the control
			//as well as the available categories
			void LoadDefaultSymbols();

			void UpdateCategories();

	//		#endregion


	//		#region Properties



	//		#endregion


	//		#region Protected Methods

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			void OnApplyChanges();

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void Dispose(bool disposing);


	//		#endregion

		};
	}
}
