#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core assembly for the TopoGraphicxGIS 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/29/2008 3:48:03 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;

using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// frmInputBox
		/// </summary>
		public ref class InputBox : System::Windows::Forms::Form
		{


			#pragma region Private Variables

		private:
			Label ^lblMessageText;
			TextBox ^txtInput;
			Button ^cmdOk;
			Button ^cmdCancel;

			ValidationTypes ^_validation;



			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~InputBox()
			{
				this->DisposeObject(true);
			}

		private protected:
			!InputBox()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
		public:
			InputBox();

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="text">Sets the text of the message to show.</param>
			InputBox(String ^text);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			InputBox(String ^text, String ^caption);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			/// <param name="validation">A TopoGraphicxGIS.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			InputBox(String ^text, String ^caption, ValidationTypes ^validation);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			/// <param name="validation">A TopoGraphicxGIS.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			/// <param name="icon">Specifies an icon to appear on this messagebox.</param>
			InputBox(String ^text, String ^caption, ValidationTypes ^validation, Icon ^icon);



			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="owner">Specifies the Form to set as the owner of this dialog.</param>
			/// <param name="text">Sets the text of the message to show.</param>
			InputBox(Form ^owner, String ^text);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="owner">Specifies the Form  to set as the owner of this dialog.</param>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			InputBox(Form ^owner, String ^text, String ^caption);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="owner">Specifies the Form to set as the owner of this dialog.</param>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			/// <param name="validation">A TopoGraphicxGIS.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			InputBox(Form ^owner, String ^text, String ^caption, ValidationTypes ^validation);

			/// <summary>
			/// Creates a new instance of frmInputBox
			/// </summary>
			/// <param name="owner">Specifies the Form to set as the owner of this dialog.</param>
			/// <param name="text">The string message to show.</param>
			/// <param name="caption">The string caption to allow.</param>
			/// <param name="validation">A TopoGraphicxGIS.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			/// <param name="icon">Specifies an icon to appear on this messagebox.</param>
			InputBox(Form ^owner, String ^text, String ^caption, ValidationTypes ^validation, Icon ^icon);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// The string result that was entered for this text box.
			/// </summary>
			property String ^Result
			{
				String ^get();
			}

			/// <summary>
			/// Gets or sets the type of validation to force on the value before the OK option is permitted.
			/// </summary>
			property ValidationTypes ^Validation
			{
				ValidationTypes ^get();
				void set(ValidationTypes ^value);
			}

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers

			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			#pragma endregion

			void cmdCancel_Click(Object ^sender, EventArgs ^e);

			void cmdOk_Click(Object ^sender, EventArgs ^e);


		};
	}
}
