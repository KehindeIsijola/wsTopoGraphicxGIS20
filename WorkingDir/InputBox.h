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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/29/2008 3:48:03 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// frmInputBox
		/// </summary>
		class InputBox : public System::Windows::Forms::Form
		{


	//		#region Private Variables

		private:
			Label *lblMessageText;
			TextBox *txtInput;
			Button *cmdOk;
			Button *cmdCancel;

			ValidationTypes *_validation;



			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;

	//		#endregion


	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~InputBox()
			{
				this->Dispose(true);

				delete lblMessageText;
				delete txtInput;
				delete cmdOk;
				delete cmdCancel;
				delete _validation;
				delete components;
			}

		private:
			void InitializeComponent();

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
		public:
			InputBox();

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="text">Sets the text of the message to show.</param>
			InputBox(const std::wstring &text);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			InputBox(const std::wstring &text, const std::wstring &caption);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			/// <param name="validation">A MapWindow.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			InputBox(const std::wstring &text, const std::wstring &caption, ValidationTypes *validation);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			/// <param name="validation">A MapWindow.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			/// <param name="icon">Specifies an icon to appear on this messagebox.</param>
			InputBox(const std::wstring &text, const std::wstring &caption, ValidationTypes *validation, Icon *icon);



			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="owner">Specifies the Form to set as the owner of this dialog.</param>
			/// <param name="text">Sets the text of the message to show.</param>
			InputBox(Form *owner, const std::wstring &text);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="owner">Specifies the Form  to set as the owner of this dialog.</param>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			InputBox(Form *owner, const std::wstring &text, const std::wstring &caption);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="owner">Specifies the Form to set as the owner of this dialog.</param>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			/// <param name="validation">A MapWindow.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			InputBox(Form *owner, const std::wstring &text, const std::wstring &caption, ValidationTypes *validation);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="owner">Specifies the Form to set as the owner of this dialog.</param>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			/// <param name="validation">A MapWindow.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			/// <param name="icon">Specifies an icon to appear on this messagebox.</param>
			InputBox(Form *owner, const std::wstring &text, const std::wstring &caption, ValidationTypes *validation, Icon *icon);

	//		#endregion

	//		#region Methods

	//		#endregion

	//		#region Properties

			/// <summary>
			/// The string result that was entered for this text box.
			/// </summary>
			std::wstring getResult() const;

			/// <summary>
			/// Gets or sets the type of validation to force on the value before the OK option is permitted.
			/// </summary>
			ValidationTypes *getValidation() const;
			void setValidation(ValidationTypes *value);

	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers

	//		#endregion

	//		#region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void Dispose(bool disposing);

	//		#endregion

			void cmdCancel_Click(std::any sender, EventArgs *e);

			void cmdOk_Click(std::any sender, EventArgs *e);


		};
	}
}
