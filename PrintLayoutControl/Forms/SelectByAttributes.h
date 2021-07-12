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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/10/2009 9:45:17 AM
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
using namespace System::Collections;
using namespace System::Linq;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// SelectByAttributes
		/// </summary>
		public ref class SelectByAttributes : System::Windows::Forms::Form
		{
		private:
			Label ^lblLayer;
			ComboBox ^cmbLayers;
			Label ^lblMethod;
			ComboBox ^cmbMethod;
			Button ^btnOk;
			Button ^btnApply;

			#pragma region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			IFrame ^_mapFrame;
			ToolTip ^ttHelp;
			Button ^btnClose;
			SQLQueryControl ^sqlQueryControl1;
			IFeatureLayer ^_activeLayer;

			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~SelectByAttributes()
			{
				this->DisposeObject(true);
			}

		private protected:
			!SelectByAttributes()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SelectByAttributes
			/// </summary>
		public:
			SelectByAttributes();

			/// <summary>
			/// Creates a new instance of SelectByAttributes
			/// </summary>
			/// <param name="mapFrame">the MapFrame containing the layers</param>
			SelectByAttributes(IFrame ^mapFrame);

		private:
			void Configure();


			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the map frame to use for this control
			/// </summary>
		public:
			property IFrame ^MapFrame
			{
				IFrame ^get();
				void set(IFrame ^value);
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

			void cmbLayers_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void btnApply_Click(Object ^sender, EventArgs ^e);

			void ApplyFilter();


			ModifySelectionModes ^GetSelectMode();

			void btnOk_Click(Object ^sender, EventArgs ^e);

			void btnClose_Click(Object ^sender, EventArgs ^e);










		};
	}
}
