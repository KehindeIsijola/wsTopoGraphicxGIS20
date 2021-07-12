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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/5/2009 12:49:10 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// ExportFeature
		/// </summary>
		public ref class ExportFeature : System::Windows::Forms::Form
		{
		private:
			ComboBox ^cmbFeatureSpecification;
			Label ^label1;
			Label ^label2;
			TextBox ^txtOutput;
			Button ^btnBrowse;
			Button ^btnCancel;
			Button ^btnOK;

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
			virtual ~ExportFeature()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ExportFeature()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ExportFeature
			/// </summary>
		public:
			ExportFeature();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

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

			void btnBrowse_Click(Object ^sender, EventArgs ^e);

			void btnOK_Click(Object ^sender, EventArgs ^e);

			void btnCancel_Click(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Gets the zero based integer index
			/// </summary>
		public:
			property int FeaturesIndex
			{
				int get();
			}

			/// <summary>
			/// Gets or sets the string filename.  Setting this will not actually use this value,
			/// but will make up a new value based on the entered value.
			/// </summary>
			property String ^Filename
			{
				String ^get();
				void set(String ^value);
			}

		};
	}
}
