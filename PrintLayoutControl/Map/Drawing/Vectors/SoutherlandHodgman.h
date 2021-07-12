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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/17/2009 3:33:10 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// DoutherlandHodgmanClipper
		/// </summary>
		public ref class SoutherlandHodgman sealed abstract
		{
		private:
			static Rectangle ^DrawingBounds = gcnew Rectangle(-32000, -32000, 64000, 64000);
			static constexpr int BoundRight = 0;
			static constexpr int BoundTop = 1;
			static constexpr int BoundLeft = 2;
			static constexpr int BoundBottom = 3;
			static constexpr int X = 0;
			static constexpr int Y = 1;

			/// <summary>
			/// Calculates the Southerland-Hodgman clip using the actual drawing coordinates.
			/// This hopefully will be much faster than NTS which seems unncessarilly slow to calculate.
			/// http://www.codeguru.com/cpp/misc/misc/graphics/article.php/c8965
			/// </summary>
			/// <param name="points"></param>
			/// <returns>A modified list of points that has been clipped to the drawing bounds</returns>
		public:
			static List<System::Drawing::PointF^> ^Clip(List<System::Drawing::PointF^> ^points);

		private:
			static List<System::Drawing::PointF^> ^ClipDirection(List<System::Drawing::PointF^> ^points, int direction);

			static bool IsInside(System::Drawing::PointF ^point, int direction);

			static System::Drawing::PointF ^BoundIntersection(System::Drawing::PointF ^start, System::Drawing::PointF ^end, int direction);


			/// <summary>
			/// Calculates the Southerland-Hodgman clip using the actual drawing coordinates.
			/// This specific overload works with arrays of doubles instead of System.Drawing.PointF structures.
			/// This hopefully will be much faster than NTS which seems unncessarilly slow to calculate.
			/// http://www.codeguru.com/cpp/misc/misc/graphics/article.php/c8965
			/// </summary>
			/// <param name="vertexValues">The list of arrays of doubles where the X index is 0 and the Y index is 1.</param>
			/// <returns>A modified list of points that has been clipped to the drawing bounds</returns>
		public:
			static List<array<double>^> ^Clip(List<array<double>^> ^vertexValues);

		private:
			static List<array<double>^> ^ClipDirection(List<array<double>^> ^points, int direction);

			static bool IsInside(array<double> ^point, int direction);

			static array<double> ^BoundIntersection(array<double> ^start, array<double> ^end, int direction);


		};
	}
}
