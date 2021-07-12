#pragma once

#include <string>
#include <any>

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core assembly for the MapWindow 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created 09/18/2009
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//    
//  Name               Date                Comments
// ---------------------------------------------------------------------------------------------
// Ted Dunsford     |  9/19/2009    |  Added some xml comments
//********************************************************************************************************


namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// This form is strictly designed to show some helpful information about using a calculator.
		/// </summary>
		class CalculatorUserGuide : public System::Windows::Forms::Form
		{
			/// <summary>
			/// Creates a new instance of the calculator user guide form.
			/// </summary>
		public:
			virtual ~CalculatorUserGuide()
			{
				this->Dispose(true);

				delete components;
				delete richTextBox1;
				delete label1;
				delete btnClose;
			}

			CalculatorUserGuide();

		private:
			void CalculatorUserGuide_Load(std::any sender, EventArgs *e);

			void btnClose_Click(std::any sender, EventArgs *e);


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

			System::Windows::Forms::RichTextBox *richTextBox1;
			System::Windows::Forms::Label *label1;
			System::Windows::Forms::Button *btnClose;
		};
	}
}
