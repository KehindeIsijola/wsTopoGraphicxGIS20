#pragma once
#include "/TopoGraphicxGIS20/Geometries/Coordinate.h"
#include "/TopoGraphicxGIS20/Geometries/Envelope.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/7/2008 10:21:05 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// IClient
		/// </summary>
		public interface class IMapView
		{

			#pragma region Methods

			/// <summary>
			/// Converts a single point location into an equivalent geographic coordinate
			/// </summary>
			/// <param name="position">The client coordiante relative to the map control</param>
			/// <returns>The geogrpahic ICoordinate interface</returns>
			Coordinate ^PixelToProj(System::Drawing::Point position);


			/// <summary>
			/// Converts a rectangle in pixel coordinates relative to the map control into
			/// a geographic envelope.
			/// </summary>
			/// <param name="rect">The rectangle to convert</param>
			/// <returns>An IEnvelope interface</returns>
			Envelope ^PixelToProj(Rectangle ^rect);

			/// <summary>
			/// Converts a single geographic location into the equivalent point on the 
			/// screen relative to the top left corner of the map.
			/// </summary>
			/// <param name="location">The geographic position to transform</param>
			/// <returns>A System.Drawing.Point with the new location.</returns>
			System::Drawing::Point ^ProjToPixel(Coordinate ^location);

			/// <summary>
			/// Converts a single geographic envelope into an equivalent Rectangle
			/// as it would be drawn on the screen.
			/// </summary>
			/// <param name="env">The geographic IEnvelope</param>
			/// <returns>A System.Drawing.Rectangle</returns>
			Rectangle ^ProjToPixel(Envelope ^env);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the geographic extents to show in the view.
			/// </summary>
			property Envelope ^Extents
			{
				Envelope ^get(); 
				void set(Envelope ^value);
			}

			#pragma endregion


		};
	}
}
