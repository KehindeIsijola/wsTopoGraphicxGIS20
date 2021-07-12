#pragma once

#include "Zones.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/25/2008 9:45:35 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
namespace TopoGraphicxGIS
{
	namespace GeoMap
	{

		/// <summary>
		/// ZoneEventArgs
		/// </summary>
		public ref class ZoneEventArgs : EventArgs
		{
			#pragma region Private Variables


		private:
			Zones _zone = safe_cast<Zones>(0);


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ZoneEventArgs
			/// </summary>
		public:
			ZoneEventArgs(Zones inZone);

			#pragma endregion



			#pragma region Properties

			/// <summary>
			/// Gets the zone for thiz event
			/// </summary>
			property Zones Zone
			{
				Zones get();
			protected:
				void set(Zones value);
			}


			#pragma endregion



		};
	}
}
