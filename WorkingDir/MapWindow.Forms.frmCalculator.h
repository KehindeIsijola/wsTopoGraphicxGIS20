#pragma once

#include <string>
#include <vector>
#include "stringhelper.h"

namespace MapWindow
{
	namespace Forms
	{
		class frmCalculator
		{
			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer *components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		public:
			virtual ~frmCalculator()
			{
				this->Dispose(true);

				delete components;
				delete lblFieldTitle;
				delete lstBoxFunctions;
				delete lblFunctions;
				delete btnClaculate;
				delete btnClose;
				delete btnPlus;
				delete btnDivide;
				delete btnMultiply;
				delete btnMinus;
				delete lblDestinationFieldTitle;
				delete comDestFieldComboBox;
				delete lblAssignment;
				delete rtxtComputaion;
				delete linkLabel1;
				delete lblComputaion;
				delete lstViewFields;
			}

		private:
			void Dispose(bool disposing);

	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			void lstBoxFunctions_DoubleClick(std::any sender, System::EventArgs *e);

			void lstViewFields_DoubleClick(std::any sender, System::EventArgs *e);

	//		#endregion

			System::Windows::Forms::Label *lblFieldTitle;
			System::Windows::Forms::ListBox *lstBoxFunctions;
			System::Windows::Forms::Label *lblFunctions;
			System::Windows::Forms::Button *btnClaculate;
			System::Windows::Forms::Button *btnClose;
			System::Windows::Forms::Button *btnPlus;
			System::Windows::Forms::Button *btnDivide;
			System::Windows::Forms::Button *btnMultiply;
			System::Windows::Forms::Button *btnMinus;
			System::Windows::Forms::Label *lblDestinationFieldTitle;
			System::Windows::Forms::ComboBox *comDestFieldComboBox;
			System::Windows::Forms::Label *lblAssignment;
			System::Windows::Forms::RichTextBox *rtxtComputaion;
			System::Windows::Forms::LinkLabel *linkLabel1;
			System::Windows::Forms::Label *lblComputaion;
			System::Windows::Forms::ListView *lstViewFields;
		};
	}
}
