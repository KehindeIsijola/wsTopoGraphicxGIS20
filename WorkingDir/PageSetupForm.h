#pragma once

#include <string>
#include <any>
#include "floating_point_to_integer.h"

//********************************************************************************************************
// Product Name: MapWindow.PageSetupForm
// Description:  The MapWindow PageSetupForm used to setup printing layouts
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
// The Original Code is MapWindow.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Aug, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Name                 |    Date    |  Commments
// ---------------------|------------|--------------------------------------------------------------------
// Ted Dunsford         | 8/28/2009  | Cleaned up some code using re-sharper
//********************************************************************************************************


namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// A dialog that allows users to modify the size of the layout paper and margins
		/// </summary>
		class PageSetupForm : public System::Windows::Forms::Form
		{

		private:
			PrinterSettings *const _printerSettings;
			double _left = 0;
			double _top = 0;
			double _right = 0;
			double _bottom = 0;
			GroupBox *_groupBox2;
			RadioButton *_rdbLandscape;
			RadioButton *_rdbPortrait;




			///<summary>
			/// Creates a new instance of the Page Setup Form
			///</summary>
			///<param name="settings"></param>
		public:
			virtual ~PageSetupForm()
			{
				this->Dispose(true);

				delete _printerSettings;
				delete _groupBox2;
				delete _rdbLandscape;
				delete _rdbPortrait;
				delete components;
				delete Cancel_Button;
				delete OK_Button;
				delete GroupBox1;
				delete txtBoxBottom;
				delete txtBoxTop;
				delete txtBoxLeft;
				delete Label5;
				delete txtBoxRight;
				delete Label3;
				delete Label6;
				delete Label4;
				delete lblPaperDimension;
				delete Label2;
				delete Label1;
				delete ComboPaperSizes;
			}

			PageSetupForm(PrinterSettings *settings);

		private:
			void UpdatePaperSize();

			void ComboPaperSizes_SelectedIndexChanged(std::any sender, EventArgs *e);

			void rdbLandscape_CheckedChanged(std::any sender, EventArgs *e);

			void rdbPortrait_CheckedChanged(std::any sender, EventArgs *e);


			void txtBoxRight_Leave(std::any sender, EventArgs *e);

			void txtBoxLeft_Leave(std::any sender, EventArgs *e);

			void txtBoxTop_Leave(std::any sender, EventArgs *e);

			void txtBoxBottom_Leave(std::any sender, EventArgs *e);

			/// <summary>
			/// Takes a string and returns true if it can be converted to a double
			/// </summary>
			/// <param name="input"></param>
			/// <returns></returns>
			static bool IsValidMargin(const std::wstring &input);

			/// <summary>
			/// Sets the printerSettings to the new settings and sets the result to OK
			/// </summary>
		public:
			void OK_Button_Click(std::any sender, EventArgs *e);

			/// <summary>
			/// Disgards the settings and sets dialogresult to cancel
			/// </summary>
		private:
			void Cancel_Button_Click(std::any sender, EventArgs *e);

	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void Dispose(bool disposing);

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

		public:
			System::Windows::Forms::Button *Cancel_Button;
			System::Windows::Forms::Button *OK_Button;
			System::Windows::Forms::GroupBox *GroupBox1;
			System::Windows::Forms::TextBox *txtBoxBottom;
			System::Windows::Forms::TextBox *txtBoxTop;
			System::Windows::Forms::TextBox *txtBoxLeft;
			System::Windows::Forms::Label *Label5;
			System::Windows::Forms::TextBox *txtBoxRight;
			System::Windows::Forms::Label *Label3;
			System::Windows::Forms::Label *Label6;
			System::Windows::Forms::Label *Label4;
			System::Windows::Forms::Label *lblPaperDimension;
			System::Windows::Forms::Label *Label2;
			System::Windows::Forms::Label *Label1;
			System::Windows::Forms::ComboBox *ComboPaperSizes;

	//		#endregion

		};
	}
}
