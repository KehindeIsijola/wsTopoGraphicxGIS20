#pragma once

#include "ICartographicStroke.h"
#include "SimpleStroke.h"
#include "../../../Enums.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineDecoration; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/9/2009 3:42:59 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// CartographicStroke
		/// </summary>
		[Serializable, XmlRoot("CartographicStroke")]
		public ref class CartographicStroke : SimpleStroke, ICartographicStroke
		{
			#pragma region Private Variables

		private:
			array<float> ^_compondArray;
			DashCap ^_dashCap;
			array<float> ^_dashPattern;
			LineCap ^_startCap;
			LineCap ^_endCap;
			ICopyList<ILineDecoration^> ^_decorations;
			array<bool> ^_dashButtons;
			array<bool> ^_compoundButtons;
			LineJoinTypes _joinType = safe_cast<LineJoinTypes>(0);
			float _offset = 0;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CartographicStroke
			/// </summary>
		public:
			CartographicStroke();

			/// <summary>
			/// Getnerates a cartographic stroke of the specified color
			/// </summary>
			/// <param name="color"></param>
			CartographicStroke(Color ^color);

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods





			/// <summary>
			/// Creates a pen for drawing the non-decorative portion of the line.
			/// </summary>
			///<param name="scaleWidth">The base width in pixels that is equivalent to a width of 1</param>
			/// <returns>A new Pen</returns>
		public:
			virtual Pen ^ToPen(double scaleWidth) override;

			/// <summary>
			/// Draws the actual path, overriding the base behavior to include markers.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="path"></param>
			/// <param name="scaleWidth"></param>
			virtual void DrawPath(Graphics ^g, GraphicsPath ^path, double scaleWidth) override;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets an array of floating point values ranging from 0 to 1 that
			/// indicate the start and end point for where the line should draw.
			/// </summary>
			[XmlIgnore]
			property array<float> ^CompoundArray
			{
				virtual array<float> ^get() sealed;
				virtual void set(array<float> ^value) sealed;
			}

			/// <summary>
			/// gets or sets the DashCap for both the start and end caps of the dashes
			/// </summary>
			[Serialize("DashCap")]
			property DashCap ^DashCap
			{
				virtual DashCap ^get() sealed;
				virtual void set(DashCap ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the DashPattern as an array of floating point values from 0 to 1
			/// </summary>
			[XmlIgnore]
			property array<float> ^DashPattern
			{
				virtual array<float> ^get() sealed;
				virtual void set(array<float> ^value) sealed;
			}


			/// <summary>
			/// Gets or sets the line decoration that describes symbols that should
			/// be drawn along the line as decoration.
			/// </summary>
			[Serialize("Decorations")]
			property ICopyList<ILineDecoration^> ^Decorations
			{
				virtual ICopyList<ILineDecoration^> ^get() sealed;
				virtual void set(ICopyList<ILineDecoration^> ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the line cap for both the start and end of the line
			/// </summary>
			[Serialize("EndCap")]
			property LineCap ^EndCap
			{
				virtual LineCap ^get() sealed;
				virtual void set(LineCap ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the OGC line characteristic that controls how connected segments
			/// are drawn where they come together.
			/// </summary>
			[Serialize("JoinType")]
			property LineJoinTypes JoinType
			{
				virtual LineJoinTypes get() sealed;
				virtual void set(LineJoinTypes value) sealed;
			}



			/// <summary>
			/// Gets or sets the line cap for both the start and end of the line
			/// </summary>
			[Serialize("LineCap")]
			property LineCap ^StartCap
			{
				virtual LineCap ^get() sealed;
				virtual void set(LineCap ^value) sealed;
			}

			/// <summary>
			/// This is a cached version of the horizontal pattern that should appear in the custom dash control.
			/// This is only used if DashStyle is set to custom, and only controls the pattern control,
			/// and does not directly affect the drawing pen.
			/// </summary>
			property array<bool> ^DashButtons
			{
				virtual array<bool> ^get() sealed;
				virtual void set(array<bool> ^value) sealed;
			}

			/// <summary>
			/// This is a cached version of the vertical pattern that should appear in the custom dash control.
			/// This is only used if DashStyle is set to custom, and only controls the pattern control,
			/// and does not directly affect the drawing pen.
			/// </summary>
			property array<bool> ^CompoundButtons
			{
				virtual array<bool> ^get() sealed;
				virtual void set(array<bool> ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the floating poing offset (in pixels) for the line to be drawn to the left of
			/// the original line.  (Internally, this will modify the width and compound array for the 
			/// actual pen being used, as Pens do not support an offset property).
			/// </summary>
			[Serialize("Offset")]
			property float Offset
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			#pragma endregion


			#pragma region Protected Methods

			/// <summary>
			/// Handles the randomization of the cartographic properties of this stroke.
			/// </summary>
			/// <param name="generator">The random class that generates the random numbers</param>
		protected:
			virtual void OnRandomize(Random ^generator) override;

			#pragma endregion


		};
	}
}
