#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ColorDropDown; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/20/2008 10:54:05 AM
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
		/// ColorBox
		/// </summary>
		[DefaultEvent("SelectedItemChanged"), DefaultProperty("Value"), ToolboxBitmap(ColorBox::typeid, "UserControl.ico")]
		public ref class ColorBox : UserControl
		{

			#pragma region Events

			/// <summary>
			/// Occurs when the selected color has been changed in the drop-down
			/// </summary>
		public:
			event EventHandler ^SelectedItemChanged;


			#pragma endregion

		private:
			Label ^lblColor;
			ColorDropDown ^cddColor;
			Button ^cmdShowDialog;


			#pragma region Private Variables

			/// <summary> 
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ColorBox
			/// </summary>
		public:
			virtual ~ColorBox()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ColorBox()
			{
				this->DisposeObject(false);
			}

		public:
			ColorBox();

		private:
			void cddColor_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Methods

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the selected color
			/// </summary>
		public:
			[Category("Appearance"), Description("Gets or sets the selected color")]
			property Color ^Value
			{
				Color ^get();
				void set(Color ^value);

			}

			/// <summary>
			/// Gets or sets the text for the label portion
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the text for the label portion")]
			property String ^LabelText
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or set the font for the label portion of the component.
			/// </summary>
			[Category("Appearance"), Description("Gets or set the font for the label portion of the component.")]
			property Font ^Font
			{
				Font ^get() new;
				void set(Font ^value) new;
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
