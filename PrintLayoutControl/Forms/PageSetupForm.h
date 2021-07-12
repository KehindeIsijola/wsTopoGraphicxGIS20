#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.PageSetupForm
// Description:  The TopoGraphicxGIS PageSetupForm used to setup printing layouts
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
// The Original Code is TopoGraphicxGIS.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Aug, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Name                 |    Date    |  Commments
// ---------------------|------------|--------------------------------------------------------------------
// Ted Dunsford         | 8/28/2009  | Cleaned up some code using re-sharper
//********************************************************************************************************

using namespace System;
using namespace System::Drawing::Printing;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// A dialog that allows users to modify the size of the layout paper and margins
		/// </summary>
		public ref class PageSetupForm : System::Windows::Forms::Form
		{

		private:
			initonly PrinterSettings ^_printerSettings;
			Double _left = nullptr;
			Double _top = nullptr;
			Double _right = nullptr;
			Double _bottom = nullptr;
			GroupBox ^_groupBox2;
			RadioButton ^_rdbLandscape;
			RadioButton ^_rdbPortrait;




			///<summary>
			/// Creates a new instance of the Page Setup Form
			///</summary>
			///<param name="settings"></param>
		public:
			virtual ~PageSetupForm()
			{
				this->DisposeObject(true);
			}

		private protected:
			!PageSetupForm()
			{
				this->DisposeObject(false);
			}

		public:
			PageSetupForm(PrinterSettings ^settings);

		private:
			void UpdatePaperSize();

			void ComboPaperSizes_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void rdbLandscape_CheckedChanged(Object ^sender, EventArgs ^e);

			void rdbPortrait_CheckedChanged(Object ^sender, EventArgs ^e);


			void txtBoxRight_Leave(Object ^sender, EventArgs ^e);

			void txtBoxLeft_Leave(Object ^sender, EventArgs ^e);

			void txtBoxTop_Leave(Object ^sender, EventArgs ^e);

			void txtBoxBottom_Leave(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Takes a string and returns true if it can be converted to a double
			/// </summary>
			/// <param name="input"></param>
			/// <returns></returns>
			static bool IsValidMargin(String ^input);

			/// <summary>
			/// Sets the printerSettings to the new settings and sets the result to OK
			/// </summary>
		public:
			void OK_Button_Click(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Disgards the settings and sets dialogresult to cancel
			/// </summary>
		private:
			void Cancel_Button_Click(Object ^sender, EventArgs ^e);

			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

		internal:
			System::Windows::Forms::Button ^Cancel_Button;
			System::Windows::Forms::Button ^OK_Button;
			System::Windows::Forms::GroupBox ^GroupBox1;
			System::Windows::Forms::TextBox ^txtBoxBottom;
			System::Windows::Forms::TextBox ^txtBoxTop;
			System::Windows::Forms::TextBox ^txtBoxLeft;
			System::Windows::Forms::Label ^Label5;
			System::Windows::Forms::TextBox ^txtBoxRight;
			System::Windows::Forms::Label ^Label3;
			System::Windows::Forms::Label ^Label6;
			System::Windows::Forms::Label ^Label4;
			System::Windows::Forms::Label ^lblPaperDimension;
			System::Windows::Forms::Label ^Label2;
			System::Windows::Forms::Label ^Label1;
			System::Windows::Forms::ComboBox ^ComboPaperSizes;

			#pragma endregion

		};
	}
}
