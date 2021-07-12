#pragma once

using namespace System;

#include "ISimplePattern.h"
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/19/2009 1:15:47 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// SimplePattern
		/// </summary>
		public ref class SimplePattern : Pattern, ISimplePattern
		{
			#pragma region Private Variables

		private:
			Color ^_fillColor;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SimplePattern
			/// </summary>
		public:
			SimplePattern();

			/// <summary>
			/// Creates a new SimplePattern with the specified fill color
			/// </summary>
			/// <param name="fillColor">The fill color to use for this simple pattern</param>
			SimplePattern(Color ^fillColor);

		private:
			void Configure(Color ^fillColor);


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets the fill color
			/// </summary>
			/// <returns></returns>
		public:
			virtual Color ^GetFillColor() override;

			/// <summary>
			/// Sets the fill color
			/// </summary>
			/// <param name="color"></param>
			virtual void SetFillColor(Color ^color) override;

			/// <summary>
			/// Fills the path
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics device to draw to</param>
			/// <param name="gp">The System.Drawing.GraphicsPath to fill using this pattern</param>
			virtual void FillPath(Graphics ^g, System::Drawing::Drawing2D::GraphicsPath ^gp) override;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets solid Color used for filling this pattern.
			/// </summary>
			[Description("Gets or sets solid Color used for filling this pattern.")]
			[Serialize("FillColor")]
			property Color ^FillColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}

			/// <summary>
			/// Sets the opacity of this simple pattern by modifying the alpha channel of the fill color.
			/// </summary>
			[Description("Sets the opacity of this simple pattern by modifying the alpha channel of the fill color.")]
			[Serialize("Opacity")]
			property float Opacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			#pragma endregion


		};
	}
}
