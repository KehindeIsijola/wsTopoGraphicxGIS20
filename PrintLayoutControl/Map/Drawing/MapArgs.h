#pragma once
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Envelope.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Drawing/IProj.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/21/2009 2:17:16 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;
//using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// GeoArgs
		/// </summary>
		public ref class MapArgs : EventArgs, IProj
		{
			#pragma region Private Variables

		private:
			System::Drawing::Rectangle ^_bufferRectangle;
			Envelope ^_bufferEnvelope;
			Graphics ^_graphics;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoArgs
			/// </summary>
		public:
			MapArgs(System::Drawing::Rectangle ^bufferRectangle, Envelope ^bufferEnvelope);

			/// <summary>
			/// Creates a new MapArgs, where the device is also specified, overriding the default buffering behavior.
			/// </summary>
			/// <param name="bufferRectangle"></param>
			/// <param name="bufferEnvelope"></param>
			/// <param name="g"></param>
			MapArgs(System::Drawing::Rectangle ^bufferRectangle, Envelope ^bufferEnvelope, Graphics ^g);

			#pragma endregion




			#pragma region Properties

			/// <summary>
			/// Gets the rectangle dimensions of what the buffer should be in pixels
			/// </summary>
			property System::Drawing::Rectangle ^ImageRectangle
			{
				virtual System::Drawing::Rectangle ^get();
			}

			/// <summary>
			/// Gets the geographic bounds of the content of the buffer.
			/// </summary>
			property IEnvelope ^GeographicExtents
			{
				virtual IEnvelope ^get();
			}

			/// <summary>
			/// An optional parameter that specifies a device to use instead of the normal buffers.
			/// </summary>
			property Graphics ^Device
			{
				Graphics ^get();
			}

			/// <summary>
			/// Gets the dX
			/// </summary>
			property double Dx
			{
				double get();
			}

			/// <summary>
			/// Gets the double valued
			/// </summary>
			property double Dy
			{
				double get();
			}

			/// <summary>
			/// Gets the minimum X value
			/// </summary>
			property double MinX
			{
				double get();
			}

			/// <summary>
			/// Gets the maximum Y value
			/// </summary>
			property double MaxY
			{
				double get();
			}



			#pragma endregion



		};
	}
}
