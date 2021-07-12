#pragma once

using namespace System;

#include "IEsriString.h"
#include "Meridian.h"
#include "AngularUnit.h"
#include "GeographicInfo.h"
#include "Datum.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class Datum; } }
namespace TopoGraphicxGIS { namespace Projections { ref class Meridian; } }
namespace TopoGraphicxGIS { namespace Projections { ref class AngularUnit; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/13/2009 10:00:36 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// GeographicInfo
		/// </summary>
		public ref class GeographicInfo : Descriptor, IEsriString
		{
			#pragma region Private Variables

		private:
			String ^_name;
			TopoGraphicxGIS::Projections::Datum ^_datum;
			TopoGraphicxGIS::Projections::Meridian ^_meridian;
			AngularUnit ^_unit;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeographicInfo
			/// </summary>
		public:
			GeographicInfo();

			#pragma endregion

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the datum
			/// eg: D_WGS_1984
			/// </summary>
			property TopoGraphicxGIS::Projections::Datum ^Datum
			{
				TopoGraphicxGIS::Projections::Datum ^get();
				void set(TopoGraphicxGIS::Projections::Datum ^value);
			}

			/// <summary>
			/// Gets or sets the prime meridian longitude of the 0 mark, relative to Greenwitch 
			/// </summary>
			property TopoGraphicxGIS::Projections::Meridian ^Meridian
			{
				TopoGraphicxGIS::Projections::Meridian ^get();
				void set(TopoGraphicxGIS::Projections::Meridian ^value);
			}

			/// <summary>
			/// Gets or sets the geographic coordinate system name
			/// eg: GCS_WGS_1984
			/// </summary>
			property String ^Name
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the units
			/// </summary>
			property AngularUnit ^Unit
			{
				AngularUnit ^get();
				void set(AngularUnit ^value);
			}


			#pragma endregion




			#pragma region IEsriString Members

			/// <summary>
			/// Generates an esri string from the information in this geographic info class, including the name, datum, meridian, and unit.
			/// </summary>
			/// <returns></returns>
			virtual String ^ToEsriString() sealed;

			/// <summary>
			/// Reads an esri string in order to parse the datum, meridian and unit as well as the name.
			/// </summary>
			/// <param name="esriString">The string to parse</param>
			virtual void ReadEsriString(String ^esriString) sealed;

			/// <summary>
			/// Reads in parameters from the proj4 string that control the datum and prime meridian
			/// </summary>
			/// <param name="parameters">The dictionary of all the parameter names and values in string form</param>
			void ReadProj4Parameters(Dictionary<String^, String^> ^parameters);

			#pragma endregion
		};
	}
}
