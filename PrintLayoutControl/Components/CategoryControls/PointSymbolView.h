#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/5/2009 3:04:50 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// PointSymbolView
		/// </summary>
		public ref class PointSymbolView : Control
		{
			#pragma region Private Variables

		private:
			IPointSymbolizer ^_symbolizer;
			BorderStyle ^_borderStyle;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointSymbolView
			/// </summary>
		public:
			PointSymbolView();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Draws the point symbol in the view
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clip"></param>
		protected:
			virtual void OnDraw(Graphics ^g, Rectangle ^clip);

			/// <summary>
			/// prevents flicker by preventing the white background being drawn here
			/// </summary>
			/// <param name="pevent"></param>
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// Custom drawing
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbolizer being drawn in this view.
			/// </summary>
		public:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IPointSymbolizer ^Symbolizer
			{
				IPointSymbolizer ^get();
				void set(IPointSymbolizer ^value);
			}

			/// <summary>
			/// Gets or sets the way that the border of this control will be drawn.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the way that the border of this control will be drawn.")]
			property BorderStyle ^BorderStyle
			{
				BorderStyle ^get();
				void set(BorderStyle ^value);
			}




			#pragma endregion



		};
	}
}
