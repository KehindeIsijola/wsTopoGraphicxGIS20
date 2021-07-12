#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/21/2009 3:34:26 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// Creates a new instance of the SQLQueryControl
		/// </summary>
		[ToolboxBitmap(SQLQueryControl::typeid, "UserControl.ico")]
		public ref class SQLQueryControl : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the text in the expression textbox has changed.
			/// </summary>
		public:
			event EventHandler ^ExpressionTextChanged;

			#pragma endregion

		private:
			DataTable ^_table;
			ToolTip ^ttHelp;
			Button ^btnNull;
			Button ^btnNotNull;

			/// <summary> 
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;


			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~SQLQueryControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!SQLQueryControl()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			void rtbFilterText_TextChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Gets or sets the string expression text
			/// </summary>
		public:
			property String ^ExpressionText
			{
				String ^get();
				void set(String ^value);
			}

		private:
			void lbxUniqueValues_DoubleClick(Object ^sender, EventArgs ^e);

			#pragma endregion

			System::Windows::Forms::Label ^lblMax;
			System::Windows::Forms::Label ^lblMin;
			System::Windows::Forms::Label ^label2;
			System::Windows::Forms::Label ^label1;
			System::Windows::Forms::Label ^lblFields;
			System::Windows::Forms::Label ^lblUniqueValues;
			System::Windows::Forms::Label ^lblSelectPrecursor;
			System::Windows::Forms::RichTextBox ^rtbFilterText;
			System::Windows::Forms::Button ^btnGetUniqueValues;
			System::Windows::Forms::Button ^btnNot;
			System::Windows::Forms::Button ^btnParenthasis;
			System::Windows::Forms::Button ^btnAsterix;
			System::Windows::Forms::Button ^btnOr;
			System::Windows::Forms::Button ^btnLessThanOrEqual;
			System::Windows::Forms::Button ^btnLessThan;
			System::Windows::Forms::Button ^btnAnd;
			System::Windows::Forms::Button ^btnGreaterThanOrEqual;
			System::Windows::Forms::Button ^btnGreaterThan;
			System::Windows::Forms::Button ^btnLike;
			System::Windows::Forms::Button ^btnNotEqual;
			System::Windows::Forms::Button ^btnEquals;
			System::Windows::Forms::ListBox ^lbxUniqueValues;
			System::Windows::Forms::ListBox ^lbxFields;

			/// <summary>
			/// Creates a new instance of the control with no fields specified.
			/// </summary>
		public:
			SQLQueryControl();

			/// <summary>
			/// Creates a new instance of the control, specifying the data table to use.
			/// </summary>
			/// <param name="table"></param>
			SQLQueryControl(DataTable ^table);

			/// <summary>
			/// Gets or sets the data table for this control. Setting this will
			/// automatically update the fields shown in the list.
			/// </summary>
			property DataTable ^Table
			{
				DataTable ^get();
				void set(DataTable ^value);
			}

		private:
			void UpdateFields();

			/// <summary>
			/// Gets or sets the string that appears in the filter text.
			/// </summary>
		public:
			property String ^Text
			{
				virtual String ^get() override;
				virtual void set(String ^value) override;
			}

			#pragma region Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			#pragma endregion 

			#pragma region Event Handlers

			void lbxFields_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void btnGetUniqueValues_Click(Object ^sender, EventArgs ^e);

			void btnEquals_Click(Object ^sender, EventArgs ^e);

			void btnNotEqual_Click(Object ^sender, EventArgs ^e);

			void btnLike_Click(Object ^sender, EventArgs ^e);

			void btnGreaterThan_Click(Object ^sender, EventArgs ^e);

			void btnGreaterThanOrEqual_Click(Object ^sender, EventArgs ^e);

			void btnAnd_Click(Object ^sender, EventArgs ^e);

			void btnLessThan_Click(Object ^sender, EventArgs ^e);

			void btnLessThanOrEqual_Click(Object ^sender, EventArgs ^e);

			void btnOr_Click(Object ^sender, EventArgs ^e);

			void btnAsterix_Click(Object ^sender, EventArgs ^e);

			void btnParenthasis_Click(Object ^sender, EventArgs ^e);

			void btnNot_Click(Object ^sender, EventArgs ^e);

			void lbxFields_DoubleClick(Object ^sender, EventArgs ^e);

			void btnNull_Click(Object ^sender, EventArgs ^e);



			#pragma endregion

			void btnNotNull_Click(Object ^sender, EventArgs ^e);


		};
	}
}
