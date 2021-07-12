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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/30/2009 11:29:27 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//Kandasamy Prasanna: contribute to modify the Execute Button in 09/17/2009
//
//********************************************************************************************************
using namespace System;
using namespace System::Data;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// This will load to get query from user
		/// </summary>
		public ref class QueryDialog : System::Windows::Forms::Form
		{
		   #pragma region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			#pragma endregion

		private:
			Panel ^panel1;
			Button ^btnCancel;
			SQLQueryControl ^sqlQueryControl1;
			Button ^btnExecute;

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
			virtual ~QueryDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!QueryDialog()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
		public:
			QueryDialog();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the string expression.  Setting this will set the initial
			/// text content in the dialog.
			/// </summary>
			property String ^Expression
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the DataTable that hte expression dialog uses.
			/// </summary>
			property DataTable ^Table
			{
				DataTable ^get();
				void set(DataTable ^value);
			}

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers


		private:
			void btnCancel_Click(Object ^sender, EventArgs ^e);

			void btnExecute_Click(Object ^sender, EventArgs ^e);


			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnApplyChanges();

			#pragma endregion



		};
	}
}
