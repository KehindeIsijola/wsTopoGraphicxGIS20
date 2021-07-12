#pragma once

#include "../../../Descriptor.h"
#include "ILineDecoration.h"
#include "../../Points/Symbols/Symbol.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/9/2009 4:53:01 PM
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
		/// LineDecoration
		/// </summary>
		[Serializable]
		public ref class LineDecoration : Descriptor, ILineDecoration
		{
			#pragma region Private Variables

		private:
			IPointSymbolizer ^_symbol;
			bool _flipFirst = false;
			bool _flipAll = false;
			bool _rotateWithLine = false;
			int _numSymbols = 0;
			double _offset = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LineDecoration
			/// </summary>
		public:
			LineDecoration();

			#pragma endregion

			#pragma region Methods



			/// <summary>
			/// Given the points on this line decoration, this will cycle through and handle
			/// the drawing as dictated by this decoration.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="path"></param>
			/// <param name="scaleWidth">The double scale width for controling markers</param>
			virtual void Draw(Graphics ^g, GraphicsPath ^path, double scaleWidth) sealed;



		private:
			value class DecorationSpot
			{
			public:
				PointF ^Position;
				PointF ^Before;
				PointF ^After;
			};

			/// <summary>
			/// Given the current point, this uses the vector pointing to the next point in the line
			/// to determine the direction of "left" and applies the offset in that direction.
			/// </summary>
			/// <param name="point"></param>
			/// <param name="nextPoint"></param>
			/// <returns></returns>
		private:
			PointF ^GetOffset(PointF ^point, PointF ^nextPoint);

			static DecorationSpot GetPosition(array<PointF^> ^points, double pathLength, int start, int end);

			static double GetLength(array<PointF^> ^points, int start, int end);

			static void DrawImage(Graphics ^g, PointF ^center, Image ^image);

			static void FlipAngle(float %angle);


			// Given a the start point and end point, find the angle
			static float GetAngle(PointF ^start, PointF ^end);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the decorative symbol
			/// </summary>
		public:
			[Serialize("Symbol")]
			property IPointSymbolizer ^Symbol
			{
				virtual IPointSymbolizer ^get() sealed;
				virtual void set(IPointSymbolizer ^value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean that, if true, flips the first symbol in relation
			/// to the direction of the line.
			/// </summary>
			[Serialize("FlipFirst")]
			property bool FlipFirst
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean that, if true, reverses all of the symbols
			/// </summary>
			[Serialize("FlipAll")]
			property bool FlipAll
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean that, if true, will cause the symbol to
			/// be rotated according to the direction of the line.  Arrows
			/// at the ends, for instance, will point along the direction of
			/// the line, regardless of the direction of the line.
			/// </summary>
			[Serialize("RotateWithLine")]
			property bool RotateWithLine
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the number of symbols that should be drawn on each
			/// line.  (not each segment).
			/// </summary>
			[Serialize("NumSymbols")]
			property int NumSymbols
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}

			/// <summary>
			/// Gets or sets the offset distance measured to the left of the line in pixels.
			/// </summary>
			[Serialize("Offset")]
			property double Offset
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}


			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Handles the creation of random content for the LineDecoration.
			/// </summary>
			/// <param name="generator">The Random class that generates random numbers</param>
		protected:
			virtual void OnRandomize(Random ^generator) override;

			#pragma endregion

		};
	}
}
