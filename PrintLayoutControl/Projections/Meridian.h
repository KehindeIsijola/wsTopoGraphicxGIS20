#pragma once

#include "IEsriString.h"
#include "Proj4Meridians.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Drawing/Descriptor.h"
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/13/2009 12:39:34 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Drawing;
//using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// Meridian
		/// </summary>
		public ref class Meridian : Descriptor, IEsriString
		{
			#pragma region Private Variables

		private:
			String ^_name;
			double _longitude = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Meridian
			/// </summary>
		public:
			Meridian();

			/// <summary>
			/// Generates a custom meridian given a name and a longitude
			/// </summary>
			/// <param name="longitude">The longitude to use</param>
			/// <param name="name">The string name for this meridian</param>
			Meridian(double longitude, String ^name);

			/// <summary>
			/// Creates a new meridian from one of the known, proj4 meridian locations.
			/// Presumably the longitudes here correspond to various standard meridians
			/// rather than some arbitrary longitudes of capital cities.
			/// </summary>
			/// <param name="standardMeridian">One of the enumerations listed</param>
			Meridian(Proj4Meridians standardMeridian);

			/// <summary>
			/// Creates a new meridian from one of the known, proj4 meridian locations.
			/// </summary>
			/// <param name="standardMeridianName">The string name of the meridian to use</param>
			Meridian(String ^standardMeridianName);

		private:
			void AssignMeridian(Proj4Meridians standardMeridian);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Attempts to parse the parameters in order to read the meridian
			/// </summary>
			/// <param name="parameters"></param>
		public:
			void ReadProj4Parameters(Dictionary<String^, String^> ^parameters);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the string name
			/// </summary>
			property String ^Name
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the longitude where the prime meridian for this geographic coordinate occurs.
			/// </summary>
			property double Longitude
			{
				double get();
				void set(double value);
			}

			#pragma endregion




			#pragma region IEsriString Members

			/// <summary>
			/// Writes the longitude and prime meridian content to the esri string
			/// </summary>
			/// <returns>A string that is formatted for an esri prj file</returns>
			virtual String ^ToEsriString() sealed;

			/// <summary>
			/// Reads content from an esri string, learning information about the prime meridian
			/// </summary>
			/// <param name="esriString"></param>
			virtual void ReadEsriString(String ^esriString) sealed;

			#pragma endregion
		};
	}
}
