#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/24/2008 7:00:40 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Text;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// A drop down coded by
		/// </summary>
		private ref class ColorDropDown : System::Windows::Forms::ComboBox
		{



		private:
			Array ^_colors;
			Pen ^_boxPen;
			Brush ^_backBrush;
			Brush ^_foreBrush;

			/// <summary>
			/// Creates a dropdown with known colors populated in it
			/// </summary>
		public:
			virtual ~ColorDropDown()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ColorDropDown()
			{
				this->DisposeObject(false);
			}

		public:
			ColorDropDown();


			/// <summary>
			/// Disposes stuff
			/// </summary>
			/// <param name="disposing"></param>
		private:
			void DisposeObject(bool disposing);

			/// <summary>
			/// Basically still allow this to be affected in code, but remove it from the designer stuff
			/// </summary>
		public:
			[Browsable(false)]
			property DrawMode ^DrawMode
			{
				DrawMode ^get() new;
				void set(DrawMode ^value) new;
			}

			/// <summary>
			/// Gets or sets the currently selected color from this dropdown control
			/// </summary>
			property Color ^Value
			{
				Color ^get();
				void set(Color ^value);

			}

			/// <summary>
			/// Basically still allow this to be affected in code, but remove it from the designer stuff
			/// </summary>
			[Browsable(false)]
			property ComboBoxStyle ^DropDownStyle
			{
				ComboBoxStyle ^get() new;
				void set(ComboBoxStyle ^value) new;
			}

			/// <summary>
			/// Prevents flicker .. or possibly does nothing.. I'm not sure.
			/// </summary>
			/// <param name="pevent">PaintEventArgs</param>
		protected:
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// Actually handles the drawing of a single item
			/// </summary>
			/// <param name="e">DrawItemEventArgs</param>
			virtual void OnDrawItem(DrawItemEventArgs ^e) override;

		private:
			void InitializeComponent();


		};
	}
}
