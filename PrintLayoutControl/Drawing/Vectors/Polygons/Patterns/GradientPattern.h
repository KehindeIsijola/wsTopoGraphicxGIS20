#pragma once

#include "IGradientPattern.h"
#include "Pattern.h"
#include "GradientTypes.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/21/2009 12:37:32 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// GradientPattern
		/// </summary>
		public ref class GradientPattern : Pattern, IGradientPattern
		{
			#pragma region Private Variables


		private:
			double _angle = 0;
			GradientTypes _gradientType = safe_cast<GradientTypes>(0);
			array<float> ^_positions;
			array<Color^> ^_colors;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GradientPattern
			/// </summary>
		public:
			GradientPattern();

			/// <summary>
			/// Creates a new instance of a Gradient Pattern using the specified colors
			/// </summary>
			/// <param name="startColor"></param>
			/// <param name="endColor"></param>
			GradientPattern(Color ^startColor, Color ^endColor);

			/// <summary>
			/// Creates a new instance of a Gradient Pattern using the specified colors and angle
			/// </summary>
			/// <param name="startColor">The start color</param>
			/// <param name="endColor">The end color</param>
			/// <param name="angle">The direction of the gradient, measured in degrees clockwise from the x-axis</param>
			GradientPattern(Color ^startColor, Color ^endColor, double angle);

			/// <summary>
			/// Creates a new instance of a Gradient Pattern using the specified colors and angle
			/// </summary>
			/// <param name="startColor">The start color</param>
			/// <param name="endColor">The end color</param>
			/// <param name="angle">The direction of the gradient, measured in degrees clockwise from the x-axis</param>
			/// <param name="style">Controls how the gradient is drawn</param>
			GradientPattern(Color ^startColor, Color ^endColor, double angle, GradientTypes style);


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets a color that can be used to represent this pattern.  In some cases, a color is not
			/// possible, in which case, this returns Gray.
			/// </summary>
			/// <returns>A single System.Color that can be used to represent this pattern.</returns>
			virtual Color ^GetFillColor() override;

			/// <summary>
			/// Sets the fill color, keeping the approximate gradiant RGB changes the same, but adjusting
			/// the mean color to the specifeid color.
			/// </summary>
			/// <param name="color">The mean color to apply.</param>
			virtual void SetFillColor(Color ^color) override;

		private:
			static int ByteSize(int value);

			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the angle for the gradient pattern.
			/// </summary>
		public:
			[Serialize("Angle")]
			property double Angle
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}

			/// <summary>
			/// Gets or sets the end color
			/// </summary>
			[Serialize("Colors")]
			property array<Color^> ^Colors
			{
				virtual array<Color^> ^get() sealed;
				virtual void set(array<Color^> ^value) sealed;
			}


			/// <summary>
			/// Gets or sets the start color
			/// </summary>
			[Serialize("Positions")]
			property array<float> ^Positions
			{
				virtual array<float> ^get() sealed;
				virtual void set(array<float> ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the gradient type
			/// </summary>
			[Serialize("GradientTypes")]
			property GradientTypes GradientType
			{
				virtual GradientTypes get() sealed;
				virtual void set(GradientTypes value) sealed;
			}



			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Handles the drawing code for linear gradient paths.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="gp"></param>
			virtual void FillPath(Graphics ^g, GraphicsPath ^gp) override;

			#pragma endregion

		};
	}
}
