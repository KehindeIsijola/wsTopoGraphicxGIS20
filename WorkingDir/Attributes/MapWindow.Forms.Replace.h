#pragma once

#include <string>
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
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created in 09/17/09.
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
		/// <summary>
		/// This form diplay to user to find perticular value or string in DataGridView and replace.
		/// </summary>
		class Replace : public System::Windows::Forms::Form
		{
	//		#region Variable

		private:
			std::wstring _find;
			std::wstring _replace;

			/// <summary>
			/// get the Find String 
			/// </summary>
		public:
			virtual ~Replace()
			{
				this->Dispose(true);

				delete components;
				delete label1;
				delete label2;
				delete txtReplace;
				delete btnCancel;
				delete btnOK;
				delete txtFind;
			}

				//set { _find = value; }
			std::wstring getFindString() const;

			/// <summary>
			/// get the ReplaceString
			/// </summary>
				//set { _replace = value; }
			std::wstring getReplaceString() const;

	//		#endregion

			/// <summary>
			/// Creates a new instance of the replace form.
			/// </summary>
			Replace();

		private:
			void btnCancel_Click(std::any sender, EventArgs *e);

			void btnOK_Click(std::any sender, EventArgs *e);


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

			System::Windows::Forms::Label *label1;
			System::Windows::Forms::Label *label2;
			System::Windows::Forms::TextBox *txtReplace;
			System::Windows::Forms::Button *btnCancel;
			System::Windows::Forms::Button *btnOK;
			System::Windows::Forms::TextBox *txtFind;
		};
	}
}
