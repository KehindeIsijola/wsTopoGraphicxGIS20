#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core assembly for the TopoGraphicxGIS 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/26/2009 12:49:10 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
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
		/// ExportFeature
		/// </summary>
		public ref class AddCustomSymbolDialog : System::Windows::Forms::Form
		{
		private:
			Button ^_btnCancel;
			Button ^_btnOk;
			Label ^_lblName;
			Label ^_lblCategory;
			ComboBox ^_cmbSymbolCategory;
			TextBox ^_txtSymbolName;

			#pragma region Private Variables



			initonly List<String^> ^_categories = gcnew List<String^>();
			initonly IFeatureSymbolizer ^_symbolizer;
			CustomSymbolizer ^_customSymbolizer;

			#pragma endregion


			#pragma region Windows Form Designer generated code
			/// <summary>
			/// Required designer variable.
			/// </summary>
		protected:
			System::ComponentModel::IContainer ^components;

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~AddCustomSymbolDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!AddCustomSymbolDialog()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// This looks like a function created by Mr. Jiri and not commented on.
			/// </summary>
			/// <param name="symbolCategories"></param>
			/// <param name="symbolizer"></param>
		public:
			AddCustomSymbolDialog(List<String^> ^symbolCategories, IFeatureSymbolizer ^symbolizer);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// The custom symbolizer edited by this form
			/// </summary>
			property CustomSymbolizer ^CustomSymbolizer
			{
				CustomSymbolizer ^get();
			}

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers

			#pragma endregion

			#pragma region Private Functions

		private:
			void UpdateCategories();

			/// <summary>
			/// Creates the new custom symbolizer with the specified name and category
			/// </summary>
			/// <returns>the custom symbolizer</returns>
			CustomSymbolizer ^CreateCustomSymbolizer();

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			#pragma endregion


			void btnOK_Click(Object ^sender, EventArgs ^e);

			void btnCancel_Click(Object ^sender, EventArgs ^e);



		};
	}
}
