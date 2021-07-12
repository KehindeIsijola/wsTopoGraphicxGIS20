#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include <any>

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
using namespace MapWindow::Drawing;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// ExportFeature
		/// </summary>
		class AddCustomSymbolDialog : public System::Windows::Forms::Form
		{
		private:
			Button *_btnCancel;
			Button *_btnOk;
			Label *_lblName;
			Label *_lblCategory;
			ComboBox *_cmbSymbolCategory;
			TextBox *_txtSymbolName;

	//		#region Private Variables



			const std::vector<std::wstring> _categories = std::vector<std::wstring>();
			IFeatureSymbolizer *const _symbolizer;
			CustomSymbolizer *_customSymbolizer;

	//		#endregion


	//		#region Windows Form Designer generated code
			/// <summary>
			/// Required designer variable.
			/// </summary>
		protected:
			System::ComponentModel::IContainer *components;

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~AddCustomSymbolDialog()
			{
				this->Dispose(true);

				delete _btnCancel;
				delete _btnOk;
				delete _lblName;
				delete _lblCategory;
				delete _cmbSymbolCategory;
				delete _txtSymbolName;
				delete _symbolizer;
				delete _customSymbolizer;
				delete components;
			}

		private:
			void InitializeComponent();

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// This looks like a function created by Mr. Jiri and not commented on.
			/// </summary>
			/// <param name="symbolCategories"></param>
			/// <param name="symbolizer"></param>
		public:
			AddCustomSymbolDialog(std::vector<std::wstring> &symbolCategories, IFeatureSymbolizer *symbolizer);

	//		#endregion

	//		#region Methods

	//		#endregion

	//		#region Properties

			/// <summary>
			/// The custom symbolizer edited by this form
			/// </summary>
			CustomSymbolizer *getCustomSymbolizer() const;

	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers

	//		#endregion

	//		#region Private Functions

		private:
			void UpdateCategories();

			/// <summary>
			/// Creates the new custom symbolizer with the specified name and category
			/// </summary>
			/// <returns>the custom symbolizer</returns>
			CustomSymbolizer *CreateCustomSymbolizer();

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void Dispose(bool disposing);

	//		#endregion


			void btnOK_Click(std::any sender, EventArgs *e);

			void btnCancel_Click(std::any sender, EventArgs *e);



		};
	}
}
