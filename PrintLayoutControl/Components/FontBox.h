#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/20/2008 9:29:29 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// FontBox
		/// </summary>
		[DefaultProperty("Value"), ToolboxBitmap(FontBox::typeid, "UserControl.ico")]
		public ref class FontBox : UserControl
		{
		private:
			Label ^lblFont;
			TextBox ^txtFont;
			Button ^cmdShowDialog;
			Font ^_value;
			FontDialog ^_fontDialog;

			#pragma region Private Variables

			/// <summary> 
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FontBox
			/// </summary>
		public:
			virtual ~FontBox()
			{
				this->DisposeObject(true);
			}

		private protected:
			!FontBox()
			{
				this->DisposeObject(false);
			}

		public:
			FontBox();

			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the font that this control should be using.
			/// </summary>
		public:
			property Font ^Value
			{
				Font ^get();
				void set(Font ^value);
			}

			/// <summary>
			/// Gets or sets the label text for this control.
			/// </summary>
			[Category("Text"), Description("Gets or sets the label text for this control.")]
			property String ^LabelText
			{
				String ^get();
				void set(String ^value);
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			#pragma endregion

			void cmdShowDialog_Click(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Changes the starting location of the color drop down based on the current text.
			/// </summary>
			void Reset();


		};
	}
}
