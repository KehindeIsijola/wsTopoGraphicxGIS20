#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created in 09/15/09.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//  Name               Date                Comments
// ---------------------------------------------------------------------------------------------
// Ted Dunsford     |  9/19/2009    |  Added some xml comments
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// This will Pop when user want to rename the field
		/// </summary>
		public ref class ReNameField : System::Windows::Forms::Form
		{
		private:
			initonly List<String^> ^_field = gcnew List<String^>();
			array<String^> ^_compinationName = {"",""};

			/// <summary>
			/// get or set ResultCombination
			/// </summary>
		public:
			virtual ~ReNameField()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ReNameField()
			{
				this->DisposeObject(false);
			}

		public:
			property array<String^> ^ResultCombination
			{
				void set(array<String^> ^value);
				array<String^> ^get();
			}
			/// <summary>
			/// Constructs a new instance of the form for renaming a field
			/// </summary>
			ReNameField();

			/// <summary>
			/// Creates a new instance of the form for renaming a field
			/// </summary>
			/// <param name="field"></param>
			ReNameField(List<String^> ^field);

		private:
			void btnCancel_Click(Object ^sender, EventArgs ^e);

			void btnOK_Click(Object ^sender, EventArgs ^e);



			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			#pragma endregion

			System::Windows::Forms::Label ^lblField;
			System::Windows::Forms::ComboBox ^cmbField;
			System::Windows::Forms::Label ^lblName;
			System::Windows::Forms::TextBox ^txtName;
			System::Windows::Forms::Button ^btnCancel;
			System::Windows::Forms::Button ^btnOK;
		};
	}
}
