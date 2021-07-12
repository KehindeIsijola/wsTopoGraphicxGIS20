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
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created in 09/21/09.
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
		namespace Attributes
		{
			/// <summary>
			/// SelectField class
			/// </summary>
			public ref class SelectField : System::Windows::Forms::Form
			{
			private:
				initonly List<String^> ^_field = gcnew List<String^>();
				String ^_fieldName;

				#pragma region Properties

				/// <summary>
				/// get Field Name
				/// </summary>
			public:
				virtual ~SelectField()
				{
					this->DisposeObject(true);
				}

			private protected:
				!SelectField()
				{
					this->DisposeObject(false);
				}

			public:
				property String ^FieldName
				{
					String ^get();
				}

				#pragma endregion

				/// <summary>
				/// Required designer variable.
				/// </summary>
			private:
				System::ComponentModel::IContainer ^components = nullptr;

				/// <summary>
				/// Clean up any resources being used.
				/// </summary>
				/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
				void DisposeObject(bool disposing);
				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of a SelectField
				/// </summary>
			public:
				SelectField();

				/// <summary>
				/// Creates a new instance of a SelectField
				/// </summary>
				/// <param name="field"></param>
				SelectField(List<String^> ^field);

				#pragma endregion


			private:
				System::Windows::Forms::Label ^lblField;
				System::Windows::Forms::ComboBox ^cmbField;
				System::Windows::Forms::Label ^lblName;
				System::Windows::Forms::TextBox ^txtName;
				System::Windows::Forms::Button ^btnCancel;
				System::Windows::Forms::Button ^btnOK;

				#pragma region Windows Form Designer generated code

				/// <summary>
				/// Required method for Designer support - do not modify
				/// the contents of this method with the code editor.
				/// </summary>
				void InitializeComponent();

				#pragma endregion

				void btnOK_Click(Object ^sender, EventArgs ^e);

				void btnCancel_Click(Object ^sender, EventArgs ^e);
			};
		}
	}
}
