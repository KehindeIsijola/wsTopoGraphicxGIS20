#pragma once

#include <string>
#include <vector>
#include <any>

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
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
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created in 09/21/09.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//  Name               Date                Comments
// ---------------------------------------------------------------------------------------------
// Ted Dunsford     |  9/19/2009    |  Added some xml comments
//********************************************************************************************************

namespace MapWindow
{
	namespace Forms
	{
		namespace Attributes
		{
			/// <summary>
			/// SelectField class
			/// </summary>
			class SelectField : public System::Windows::Forms::Form
			{
			private:
				const std::vector<std::wstring> _field = std::vector<std::wstring>();
				std::wstring _fieldName;

		//		#region Properties

				/// <summary>
				/// get Field Name
				/// </summary>
			public:
				virtual ~SelectField()
				{
					this->Dispose(true);

					delete components;
					delete lblField;
					delete cmbField;
					delete lblName;
					delete txtName;
					delete btnCancel;
					delete btnOK;
				}

				std::wstring getFieldName() const;

		//		#endregion

				/// <summary>
				/// Required designer variable.
				/// </summary>
			private:
				System::ComponentModel::IContainer *components = nullptr;

				/// <summary>
				/// Clean up any resources being used.
				/// </summary>
				/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
				void Dispose(bool disposing);
		//		#region Constructors

				/// <summary>
				/// Creates a new instance of a SelectField
				/// </summary>
			public:
				SelectField();

				/// <summary>
				/// Creates a new instance of a SelectField
				/// </summary>
				/// <param name="field"></param>
				SelectField(std::vector<std::wstring> &field);

		//		#endregion


			private:
				System::Windows::Forms::Label *lblField;
				System::Windows::Forms::ComboBox *cmbField;
				System::Windows::Forms::Label *lblName;
				System::Windows::Forms::TextBox *txtName;
				System::Windows::Forms::Button *btnCancel;
				System::Windows::Forms::Button *btnOK;

		//		#region Windows Form Designer generated code

				/// <summary>
				/// Required method for Designer support - do not modify
				/// the contents of this method with the code editor.
				/// </summary>
				void InitializeComponent();

		//		#endregion

				void btnOK_Click(std::any sender, EventArgs *e);

				void btnCancel_Click(std::any sender, EventArgs *e);
			};
		}
	}
}
