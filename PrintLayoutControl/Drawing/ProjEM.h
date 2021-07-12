#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IProj; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/21/2009 5:05:56 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Extension methods for the IProj interface
		/// </summary>
		public ref class ProjEM sealed abstract
		{

			#pragma region Methods

			/// <summary>
			/// Converts a single point location into an equivalent geographic coordinate
			/// </summary>
			/// <param name="self">This IProj</param>
			/// <param name="position">The client coordiante relative to the map control</param>
			/// <returns>The geogrpahic ICoordinate interface</returns>
		public:
			static Coordinate ^PixelToProj(IProj ^self, System::Drawing::Point ^position);

			/// <summary>
			/// Converts a rectangle in pixel coordinates relative to the map control into
			/// a geographic envelope.
			/// </summary>
			/// <param name="self">This IProj</param>
			/// <param name="rect">The rectangle to convert</param>
			/// <returns>An IEnvelope interface</returns>
			static IEnvelope ^PixelToProj(IProj ^self, Rectangle ^rect);

			/// <summary>
			/// Projects all of the rectangles int the specified list of rectangles into geographic regions.
			/// </summary>
			/// <param name="self">This IProj</param>
			/// <param name="clipRects">The clip rectangles</param>
			/// <returns>A List of IEnvelope geographic bounds that correspond to the specified clip rectangles.</returns>
			static List<IEnvelope^> ^PixelToProj(IProj ^self, List<Rectangle^> ^clipRects);

			/// <summary>
			/// Converts a single geographic location into the equivalent point on the 
			/// screen relative to the top left corner of the map.
			/// </summary>
			/// <param name="self">This IProj</param>
			/// <param name="location">The geographic position to transform</param>
			/// <returns>A System.Drawing.Point with the new location.</returns>
			static System::Drawing::Point ^ProjToPixel(IProj ^self, Coordinate ^location);

			/// <summary>
			/// Converts a single geographic envelope into an equivalent Rectangle
			/// as it would be drawn on the screen.
			/// </summary>
			/// <param name="self">This IProj</param>
			/// <param name="env">The geographic IEnvelope</param>
			/// <returns>A System.Drawing.Rectangle</returns>
			static Rectangle ^ProjToPixel(IProj ^self, IEnvelope ^env);

			/// <summary>
			/// Translates all of the geographic regions, forming an equivalent list of rectangles.
			/// </summary>
			/// <param name="self">This IProj</param>
			/// <param name="regions">The list of geographic regions to project</param>
			/// <returns>A list of pixel rectangles that describe the specified region</returns>
			static List<Rectangle^> ^ProjToPixel(IProj ^self, List<IEnvelope^> ^regions);

			/// <summary>
			/// Calculates an integer length distance in pixels that corresponds to the double
			/// length specified in the image.
			/// </summary>
			/// <param name="self">The IProj that this describes</param>
			/// <param name="distance">The double distance to obtain in pixels</param>
			/// <returns>The integer distance in pixels</returns>
			static double ProjToPixel(IProj ^self, double distance);



			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
