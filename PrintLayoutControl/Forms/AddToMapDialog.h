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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/5/2009 1:29:17 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// AddToMapDialog
		/// </summary>
		public ref class AddToMapDialog : System::Windows::Forms::Form
		{
		private:
			RadioButton ^radYes;
			Label ^lblExport;
			RadioButton ^radNo;
			Button ^btnOK;
			Button ^Cancel;

			#pragma region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;



			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~AddToMapDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!AddToMapDialog()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of AddToMapDialog
			/// </summary>
		public:
			AddToMapDialog();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Boolean, true if a new layer should be loaded from the recently exported data.
			/// </summary>
			property bool AddLayer
			{
				bool get();
			}

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers

			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			#pragma endregion

			void btnOK_Click(Object ^sender, EventArgs ^e);

			void Cancel_Click(Object ^sender, EventArgs ^e);
		};
	}
}
