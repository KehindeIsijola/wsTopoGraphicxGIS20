#pragma once

#include <string>
#include <vector>
#include <any>
#include <typeinfo>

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
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created in 09/11/09.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// Presumably a class for adding a new column to the attribute table editor
		/// </summary>
		class AddNewColum : public System::Windows::Forms::Form
		{
			/// <summary>
			/// This form will display when the user want to add new fiels in the table
			/// </summary>
			/// 
		private:
			std::wstring _name;
			std::type_info _type;
			int _size = 0;

	//		#region properties
			/// <summary>
			/// set or get the Name of the field.
			/// </summary>
		public:
			virtual ~AddNewColum()
			{
				this->Dispose(true);

				delete components;
				delete lblName;
				delete lblType;
				delete lblSize;
				delete txtName;
				delete cmbType;
				delete nudSize;
				delete dialogButtons1;
			}

			void setName(const std::wstring &value);
			std::wstring getName() const;

			/// <summary>
			/// set or get the type of the field.
			/// </summary>
			void setType(const std::type_info &value);
			std::type_info getType() const;

			/// <summary>
			/// set or get the size of the field.
			/// </summary>
			void setSize(int value);
			int getSize() const;
	//		#endregion

			/// <summary>
			/// A public constructor for creating a new column
			/// </summary>
			AddNewColum();


		private:
			void btnOk_Click(std::any sender, EventArgs *e);

			void btnCancel_Click(std::any sender, EventArgs *e);


			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void Dispose(bool disposing);

	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

	//		#endregion

			System::Windows::Forms::Label *lblName;
			System::Windows::Forms::Label *lblType;
			System::Windows::Forms::Label *lblSize;
			System::Windows::Forms::TextBox *txtName;
			System::Windows::Forms::ComboBox *cmbType;
			System::Windows::Forms::NumericUpDown *nudSize;
			MapWindow::Components::DialogButtons *dialogButtons1;
		};
	}
}
