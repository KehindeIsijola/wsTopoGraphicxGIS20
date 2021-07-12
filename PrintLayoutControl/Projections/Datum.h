#pragma once


//#include "/TopoGraphicxGIS20/PrintLayoutControl/Drawing/Descriptor.h"
#include "IEsriString.h"
#include "DatumTypes.h"
#include "Proj4Datums.h"
#include "Spheroid.h"
//#include "Proj4Ellipsoids.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Projections { ref class Spheroid; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/13/2009 3:27:36 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// Datum
		/// </summary>
		public ref class Datum : Descriptor, IEsriString
		{
		private:
			static constexpr double SecToRad = 4.84813681109535993589914102357e-6;

			#pragma region Private Variables



			String ^_name;
			TopoGraphicxGIS::Projections::Spheroid ^_spheroid;
			array<double> ^_toWGS84;
			DatumTypes _datumtype = safe_cast<DatumTypes>(0);
			String ^_description;
			array<String^> ^_nadGrids;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Datum
			/// </summary>
		public:
			Datum();

			/// <summary>
			/// uses a string name of a standard datum to create a new instance of the Datum class
			/// </summary>
			/// <param name="standardDatum">The string name of the datum to use</param>
			Datum(String ^standardDatum);

			/// <summary>
			/// Uses a Proj4Datums enumeration in order to specify a known datum to
			/// define the spheroid and to WGS calculation method and parameters
			/// </summary>
			/// <param name="standardDatum">The Proj4Datums enumeration specifying the known datum</param>
			Datum(Proj4Datums standardDatum);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Compares two datums to see if they are actually describing the same thing and
			/// therefore don't need to be transformed.
			/// </summary>
			/// <param name="otherDatum">The other datum to compare against</param>
			/// <returns>The boolean result of the operation.</returns>
			bool Matches(Datum ^otherDatum);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the name of the datum defining the spherical characteristics of the model of the earth
			/// </summary>
			property String ^Name
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// The spheroid of the earth, defining the maximal radius and the flattening factor
			/// </summary>
			property TopoGraphicxGIS::Projections::Spheroid ^Spheroid
			{
				TopoGraphicxGIS::Projections::Spheroid ^get();
				void set(TopoGraphicxGIS::Projections::Spheroid ^value);
			}

			/// <summary>
			/// Gets or sets the set of double parameters, (this can either be 3 or 7 parameters)
			/// used to transform this 
			/// </summary>
			property array<double> ^ToWGS84
			{
				array<double> ^get();
				void set(array<double> ^value);
			}

			/// <summary>
			/// Gets or sets the datum type, which clarifies how to perform transforms to WGS84
			/// </summary>
			property DatumTypes DatumType
			{
				DatumTypes get();
				void set(DatumTypes value);
			}

			/// <summary>
			/// Gets or sets an english description for this datum
			/// </summary>
			property String ^Description
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the array of string nadGrid
			/// </summary>
			property array<String^> ^NadGrids
			{
				array<String^> ^get();
				void set(array<String^> ^value);
			}

			#pragma endregion




			#pragma region IEsriString Members

			/// <summary>
			/// Creates an esri well known text string for the datum part of the string
			/// </summary>
			/// <returns>The datum portion of the esri well known text</returns>
			virtual String ^ToEsriString() sealed;

			/// <summary>
			/// parses the datum from the esri string
			/// </summary>
			/// <param name="esriString">The string to parse values from</param>
			virtual void ReadEsriString(String ^esriString) sealed;

		private:
			void AssignStandardDatum(String ^datumName);

			/// <summary>
			/// Reads the proj4 parameters and parses out the ones that control the 
			/// datum.
			/// </summary>
			/// <param name="parameters"></param>
			/// <remarks>Originally ported from pj_datum_set.c</remarks>
		public:
			void ReadProj4Params(Dictionary<String^, String^> ^parameters);

			#pragma endregion
		};
	}
}
