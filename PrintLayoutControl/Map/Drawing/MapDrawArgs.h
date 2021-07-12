#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class MapArgs; } }
//namespace TopoGraphicxGIS { namespace Map { ref class IMapFrame; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/1/2008 12:50:00 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// DrawArgs contains the parameters necessary for 2D drawing
		/// </summary>
		public ref class MapDrawArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			MapArgs ^_geoGraphics;
			Graphics ^_graphics;
			System::Drawing::Rectangle ^_clipRectangle;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DrawArgs
			/// </summary>
		public:
			MapDrawArgs(Graphics ^inGraphics, System::Drawing::Rectangle ^clipRectangle, IMapFrame ^inMapFrame);

			/// <summary>
			/// Creates a new instance of GeoDrawArgs
			/// </summary>
			/// <param name="inGraphics"></param>
			/// <param name="clipRectangle"></param>
			/// <param name="inGeoGraphics"></param>
			MapDrawArgs(Graphics ^inGraphics, System::Drawing::Rectangle ^clipRectangle, MapArgs ^inGeoGraphics);


			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets a Graphics object that is useful for drawing in client coordinates.  Coordinates
			/// should be specified as though they were drawn to the client rectangle, even if
			/// a clip rectangle is specified.
			/// </summary>
			property Graphics ^Graphics
			{
				virtual System::Drawing::Graphics ^get();
			protected:
				virtual void set(System::Drawing::Graphics ^value);
			}

			/// <summary>
			/// Gets a GeoGraphics wrapper that makes it easy to draw things in geographic coordinates.
			/// </summary>
			property MapArgs ^GeoGraphics
			{
				virtual MapArgs ^get();
			protected:
				virtual void set(MapArgs ^value);
			}


			/// <summary>
			/// Gets the clip rectangle that defines the area on the region in client coordinates where drawing is taking place.
			/// </summary>
			property System::Drawing::Rectangle ^ClipRectangle
			{
				virtual System::Drawing::Rectangle ^get();
				virtual void set(System::Drawing::Rectangle ^value);
			}




			#pragma endregion



		};
	}
}
