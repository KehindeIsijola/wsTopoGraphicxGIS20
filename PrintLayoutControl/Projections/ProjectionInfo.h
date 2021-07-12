#pragma once

#include "IEsriString.h"
#include "Transforms/Transform.h"
#include "GeographicInfo.h"
#include "LinearUnit.h"
#include "Transforms/TransformManager.h"
#include "Transforms/LongLat.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Drawing/Descriptor.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class GeographicInfo; } }
namespace TopoGraphicxGIS { namespace Projections { ref class LinearUnit; } }
//namespace TopoGraphicxGIS { namespace Projections { ref class ITransform; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/13/2009 4:47:12 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// Parameters
		/// </summary>
		public ref class ProjectionInfo : Descriptor, IEsriString
		{
			#pragma region Private Variables


		private:
			String ^_name;
			TopoGraphicxGIS::Projections::GeographicInfo ^_geographicInfo;
			Nullable<double> _falseEasting;
			Nullable<double> _falseNorthing;
			Nullable<double> _centralMeridian;
			Nullable<double> _scaleFactor;
			Nullable<double> _latitudeOfOrigin;
			Nullable<double> _standardParallel1;
			Nullable<double> _standardParallel2;
			Nullable<double> _longitudeOf1st;
			Nullable<double> _longitudeOf2nd;
			LinearUnit ^_unit;
			bool _south = false;
			Nullable<int> _zone;
			bool _isGeocentric = false;
			bool _isLatLon = false;
			bool _geoc = false;
			bool _over = false;
			bool _nodefs = false;
			ITransform ^_transform;
			Dictionary<String^, String^> ^_parameters; // any extra parameters.

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Parameters
			/// </summary>
		public:
			ProjectionInfo();

			/// <summary>
			/// Creates a new projection and automaticalyl reads in the proj4 string
			/// </summary>
			/// <param name="proj4String">THe proj4String to read in while defining the projection</param>
			ProjectionInfo(String ^proj4String);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Open a given prj filename
			/// </summary>
			/// <param name="prjFilename"></param>
			void Open(String ^prjFilename);

			/// <summary>
			/// Exports this projection info by saving it to a *.prj file.
			/// </summary>
			/// <param name="prjFilename">The prj file to save to</param>
			void SaveAs(String ^prjFilename);

			/// <summary>
			/// Gets the lambda 0, or central meridian, in radial coordinates
			/// </summary>
			/// <returns></returns>
			double GetLam0();

			/// <summary>
			/// Gets the phi 0 or latitude of origin in radial coordinates
			/// </summary>
			/// <returns></returns>
			double GetPhi0();

			/// <summary>
			/// Gets the lat_1 parameter multiplied by radians
			/// </summary>
			/// <returns></returns>
			double GetPhi1();

			/// <summary>
			/// Gets the lat_2 parameter multiplied by radians
			/// </summary>
			/// <returns></returns>
			double GetPhi2();

			/// <summary>
			/// Gets the lon_1 parameter in radians
			/// </summary>
			/// <returns></returns>
			double GetLam1();

			/// <summary>
			/// Gets the lon_2 parameter in radians
			/// </summary>
			/// <returns></returns>
			double GetLam2();



			/// <summary>
			/// Obtains the double valued parameter if it is found and can be parsed to a double.
			/// </summary>
			/// <param name="parameterName">The name of the parameter to return as a double value.</param>
			/// <returns>The double valued parameter of the specified name, or zero.</returns>
			double ParamD(String ^parameterName);

			/// <summary>
			/// Obtains the double valued parameter after converting from degrees to radians.
			/// </summary>
			/// <param name="parameterName">The name of the parameter to read</param>
			/// <returns>The double valued parameter in radians.</returns>
			double ParamR(String ^parameterName);

			/// <summary>
			/// Obtains the integer valued parameter if it is found and can be parsed to an integer
			/// </summary>
			/// <param name="parameterName">The string name of the parameter to find</param>
			/// <returns>An integer value representing the parameter if it was found.</returns>
			int ParamI(String ^parameterName);

			/// <summary>
			/// Sets the lambda 0, or central meridian in radial coordinates
			/// </summary>
			/// <param name="value"></param>
			void SetLam0(double value);


			/// <summary>
			/// Sets the phi 0 or latitude of origin in radial coordinates
			/// </summary>
			/// <param name="value"></param>
			void SetPhi0(double value);




			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the name of this projection information
			/// </summary>
			property String ^Name
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			///  The geographic information
			/// </summary>
			property TopoGraphicxGIS::Projections::GeographicInfo ^GeographicInfo
			{
				TopoGraphicxGIS::Projections::GeographicInfo ^get();
				void set(TopoGraphicxGIS::Projections::GeographicInfo ^value);
			}

			/// <summary>
			/// The false easting for this coordinate system
			/// </summary>
			property Nullable<double> FalseEasting
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}

			/// <summary>
			/// The false northing for this coordinate system
			/// </summary>
			property Nullable<double> FalseNorthing
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}

			/// <summary>
			/// The horizontal 0 point in geographic terms
			/// </summary>
			property Nullable<double> CentralMeridian
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}

			/// <summary>
			/// The scale factor for this coordinate system
			/// </summary>
			property double ScaleFactor
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// The zero point in geographic terms
			/// </summary>
			property Nullable<double> LatitudeOfOrigin
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}

			/// <summary>
			/// The line of latitude where the scale information is preserved.
			/// </summary>
			property Nullable<double> StandardParallel1
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}

			/// <summary>
			/// 
			/// </summary>
			property Nullable<double> StandardParallel2
			{
				Nullable<double> get();
				void set(Nullable<double> value);
			}

			/// <summary>
			/// The unit being used for measurements.
			/// </summary>
			property LinearUnit ^Unit
			{
				LinearUnit ^get();
				void set(LinearUnit ^value);
			}



			/// <summary>
			/// Gets or sets a boolean indicating whether this projection applies to the
			/// southern coordinate system or not.
			/// </summary>
			property bool IsSouth
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the integer zone parameter if it is specified.
			/// </summary>
			property Nullable<int> Zone
			{
				Nullable<int> get();
				void set(Nullable<int> value);
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether or not this
			/// projection is geocentric.
			/// </summary>
			property bool IsGeocentric
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// True if this coordinate system is expressed only using geographic coordinates
			/// </summary>
			property bool IsLatLon
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the transform that converts between geodetic coordinates and projected coordinates.
			/// </summary>
			property ITransform ^Transform
			{
				ITransform ^get();
				void set(ITransform ^value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating a geocentric latitude parameter
			/// </summary>
			property bool Geoc
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean for the over-ranging flag
			/// </summary>
			property bool Over
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the parameters, including special parameters, stored by 
			/// the string names.
			/// </summary>
			property Dictionary<String^, String^> ^Parameters
			{
				Dictionary<String^, String^> ^get();
				void set(Dictionary<String^, String^> ^value);
			}

			#pragma endregion




			#pragma region IEsriString Members

			/// <summary>
			/// Expresses the entire projection as the ESRI well known text format that can be found in .prj files
			/// </summary>
			/// <returns>The generated string</returns>
			virtual String ^ToEsriString() sealed;

			/// <summary>
			/// Attempts to generate a new proj4 string based on the current projection parameters,
			/// regardless of whether they were read from a proj4 file or from an esri projection file.
			/// </summary>
			/// <returns></returns>
			String ^ToProj4String();
		private:
			void UpdateParam(String ^name, String ^value);


			void UpdateParam(String ^name, bool value);

			void UpdateParam(String ^name, Nullable<double> value);


			/// <summary>
			/// Attempts to parse known parameters from the set of proj4 parameters
			/// </summary>
			/// <param name="proj4string"></param>
		public:
			void ReadProj4String(String ^proj4string);
			/// <summary>
			/// A boolean that indicates whether the proj4 parameter "nodefs" appears.
			/// </summary>
			property bool NoDefs
			{
				bool get();
				void set(bool value);
			}
			/// <summary>
			/// Parses the entire projection from an esri string.  In some cases, this will have
			/// default projection information since only geographic information is obtained.
			/// </summary>
			/// <param name="esriString">The ESRI string to parse</param>
			virtual void ReadEsriString(String ^esriString) sealed;

		private:
			static Nullable<double> GetParameter(String ^name, String ^esriString);

			#pragma endregion
		};
	}
}
