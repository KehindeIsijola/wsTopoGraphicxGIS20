#pragma once

using namespace System;

#include "../Components/Map.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class IMap; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/5/2008 2:38:20 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// MouseArgs
		/// </summary>
		public ref class GeoMouseArgs : MouseEventArgs
		{
			#pragma region Private Variables

		private:
			Coordinate ^_geographicLocation;
			IMap ^_map;
			bool _handled = false;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of MouseArgs
			/// </summary>
			/// <param name="e"></param>
			/// <param name="inMap"></param>
		public:
			GeoMouseArgs(MouseEventArgs ^e, IMap ^inMap);

			#pragma endregion

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the position of the Mouse Event in geographic coordinates
			/// </summary>
			property Coordinate ^GeographicLocation
			{
				Coordinate ^get();
			protected:
				void set(Coordinate ^value);
			}

			/// <summary>
			/// Gets a simple interface for the map where these events were generated
			/// </summary>
			property IMap ^Map
			{
				IMap ^get();
			protected:
				void set(IMap ^value);
			}

			/// <summary>
			/// Gets or sets a handled.  If this is set to true, then the mouse event is considered to
			/// be handled and will not be passed to any other functions in the stack.
			/// </summary>
			property bool Handled
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion



		};
	}
}
