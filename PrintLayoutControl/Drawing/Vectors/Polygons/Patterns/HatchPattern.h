#pragma once

using namespace System;

#include "IHatchPattern.h"
#include "Pattern.h"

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
// The Initial Developer of this Original Code is Brian Marchionni. Created 9/06/2009
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// HatchPattern
		/// </summary>
		public ref class HatchPattern : Pattern, IHatchPattern
		{
			#pragma region Private Variables

		private:
			HatchStyle ^_hatchStyle;
			Color ^_foreColor;
			Color ^_backColor;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of HatchPattern
			/// </summary>
		public:
			HatchPattern();

			/// <summary>
			/// Creates a new HatchPattern with the specified image
			/// </summary>
			/// <param name="style">The hatch style to use</param>
			///<param name="foreColor">the forecolor to use</param>
			///<param name="backColor">the background color to use</param>
			HatchPattern(HatchStyle ^style, Color ^foreColor, Color ^backColor);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Instructs the drawing code to fill the specified path with the specified pattern
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics device to draw to</param>
			/// <param name="gp">The System.Drawing.Drawing2D.GraphicsPath to fill</param>
			virtual void FillPath(Graphics ^g, GraphicsPath ^gp) override;

			/// <summary>
			/// Gets the forecolor
			/// </summary>
			/// <returns></returns>
			virtual Color ^GetFillColor() override;

			/// <summary>
			/// Sets the foreColor to the specified color
			/// </summary>
			/// <param name="color"></param>
			virtual void SetFillColor(Color ^color) override;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the hatch style
			/// </summary>
			[Serialize("HatchStyle")]
			property HatchStyle ^HatchStyle
			{
			  virtual HatchStyle ^get() sealed;
			  virtual void set(HatchStyle ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the fore color of the hatch pattern
			/// </summary>
			[Serialize("ForeColor")]
			property Color ^ForeColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}

			/// <summary>
			/// Sets the opacity of this simple pattern by modifying the alpha channel of the fill color.
			/// </summary>
			[Serialize("ForeColorOpacity")]
			property float ForeColorOpacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets or sets the background color of the hatch pattern
			/// </summary>
			[Serialize("BackColor")]
			property Color ^BackColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}

			/// <summary>
			/// Sets the opacity of this simple pattern by modifying the alpha channel of the fill color.
			/// </summary>
			[Serialize("BackColorOpacity")]
			property float BackColorOpacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			#pragma endregion

		};
	}
}
