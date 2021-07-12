#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Forms.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Forms version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Forms.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/18/2009 9:06:46 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// Initial dialog for selecting a predefined line symbol
		/// </summary>
		public ref class LineSymbolDialog : System::Windows::Forms::Form
		{
			#pragma region Events

			/// <summary>
			/// Fires an event indicating that changes should be applied.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			#pragma endregion


			#pragma region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer ^components = nullptr;

			ILineSymbolizer ^_symbolizer;
			ILineSymbolizer ^_symbolizer2;
			ILineSymbolizer ^_original;
			List<String^> ^_categories;

			Label ^lblSymbologyType;
			Label ^lblPredefinedSymbol;
			Label ^lblSymbolPreview;
			Button ^btnSymbolDetails;
			Components::SymbolPreview ^symbolPreview1;
			Components::PredefinedLineSymbolControl ^predefinedLineSymbolControl1;
			TopoGraphicxGIS::Components::DialogButtons ^dialogButtons1;
			ComboBox ^cmbCategories;


			#pragma endregion


			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DetailedLineSymbolDialog
			/// </summary>
		public:
			virtual ~LineSymbolDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!LineSymbolDialog()
			{
				this->DisposeObject(false);
			}

		public:
			LineSymbolDialog();

			/// <summary>
			/// Creates a new Detailed Line Symbol Dialog
			/// </summary>
			/// <param name="symbolizer"></param>
			LineSymbolDialog(ILineSymbolizer ^symbolizer);

		private:
			void Configure();

			#pragma endregion


			#pragma region Windows Form Designer generated code

			void InitializeComponent();

			#pragma endregion


			#pragma region Event Handlers



			void predefinedSymbolControl_SymbolSelected(Object ^sender, EventArgs ^e);

			void SymbolPreview_DoubleClick(Object ^sender, EventArgs ^e);

			void predefinedLineSymbolControl1_DoubleClick(Object ^sender, EventArgs ^e);

			void btnSymbolDetails_Click(Object ^sender, EventArgs ^e);

			void btnApply_Click(Object ^sender, EventArgs ^e);

			void btnOK_Click(Object ^sender, EventArgs ^e);

			void btnCancel_Click(Object ^sender, EventArgs ^e);

			void cmbCategories_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			//when the user clicks 'Add to custom symbols' on the details dialog
			void detailsDialog_AddToCustomSymbols(Object ^sender, LineSymbolizerEventArgs ^e);

			void detailsDialog_ChangesApplied(Object ^sender, EventArgs ^e);

			#pragma endregion


			#pragma region Methods

			void UpdatePreview();

			void UpdatePreview(IFeatureSymbolizer ^symbolizer);

			/// <summary>
			/// Shows the 'Symbol Details' dialog
			/// </summary>
			void ShowDetailsDialog();


			//this loads the default symbols and initializes the control
			//as well as the available categories
			void LoadDefaultSymbols();

			void UpdateCategories();

			#pragma endregion


			#pragma region Properties



			#pragma endregion


			#pragma region Protected Methods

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
			void DisposeObject(bool disposing);


			#pragma endregion

		};
	}
}
