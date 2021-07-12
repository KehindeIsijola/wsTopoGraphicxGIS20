#pragma once

#include "IEsriString.h"
#include "Proj4Ellipsoids.h"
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/13/2009 10:09:16 AM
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
		/// Spheroid (Defaults to WGS84)
		/// </summary>
		public ref class Spheroid : Descriptor, IEsriString
		{

			#pragma region Private Variables

		private:
			String ^_name;
			double _equatorialRadius = 0;
			double _polarRadius = 0;
			Proj4Ellipsoids _knownEllipsoid = safe_cast<Proj4Ellipsoids>(0);
			Dictionary<Proj4Ellipsoids, String^> ^_proj4Names;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Spheroid
			/// </summary>
		public:
			Spheroid();

			/// <summary>
			/// Creates a new spheroid using an the equatorial radius in meters and
			/// a flattening coefficient that is the inverse flattening factor.
			/// eg. for WGS84 (6378137.0, 298.257223563)
			/// </summary>
			/// <param name="equatorialRadius">The semi-major axis</param>
			/// <param name="inverseFlattening">The inverse of the flattening factor</param>
			Spheroid(double equatorialRadius, double inverseFlattening);


			/// <summary>
			/// For perfect spheres, you just need to specify one radius, which will be 
			/// applied to both radii.  You can then directly change the polar or 
			/// equatorial radius if necessary using the properties.
			/// </summary>
			/// <param name="radius">The radius of the sphere</param>
			Spheroid(double radius);

			/// <summary>
			/// The ellps parameter in a proj4 string will only work with certain
			/// pre-defined spheroids, enumerated in the Proj4Ellipsoids enumeration.
			/// Custom spheroids can be specified but will use the a and b parameters
			/// when creating a proj4 parameter instead of using the ellps parameter.
			/// </summary>
			/// <param name="knownEllipse">Any of several predefined geographic ellipses</param>
			Spheroid(Proj4Ellipsoids knownEllipse);

			/// <summary>
			/// Given the proj4 code, this will set the radii correctly.
			/// </summary>
			/// <param name="proj4Ellips"></param>
			Spheroid(String ^proj4Ellips);

		private:
			void AssignKnownEllipsoid(Proj4Ellipsoids knownEllipse);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Calculates the flattening factor, (a - b) / a.  
			/// </summary>
			/// <returns></returns>
		public:
			double FlatteningFactor();

			/// <summary>
			/// Uses the current known ellipsoid to return a code name for the proj4 string if possible.
			/// Otherwise, this returns the radial parameters a and b.
			/// </summary>
			/// <returns></returns>
			String ^GetProj4String();

			/// <summary>
			/// Calculates the eccentrity according to e = sqrt(2f - f^2) where f is the flattening factor.
			/// </summary>
			/// <returns></returns>
			double Eccentricity();

			/// <summary>
			/// Calculates the square of eccentricity according to es = (2f - f^2) where f is the flattening factor.
			/// </summary>
			/// <returns></returns>
			double EccentricitySquared();

			/// <summary>
			/// Calculates the inverse of the flattening factor, commonly saved to ESRI projections,
			/// or else provided as the "rf" parameter for Proj4 strings.  This is simply calculated
			/// as a / (a - b) where a is the semi-major axis and b is the semi-minor axis.
			/// </summary>
			/// <returns></returns>
			double GetInverseFlattening();

			/// <summary>
			/// Each of the enumerated known ellipsoids is encoded by an ellps parameter specified by 
			/// the corresponding string value.  Ellipsoids that are not found here or are specified
			/// as "Custom" in the enuemration will be replaced with an 'a' and a 'b' parameter instead.
			/// </summary>
			property Dictionary<Proj4Ellipsoids, String^> ^Proj4Names
			{
				Dictionary<Proj4Ellipsoids, String^> ^get();
			}

			/// <summary>
			/// Gets a boolean that is true if the spheroid has been flattened.
			/// </summary>
			/// <returns>Boolean, true if the spheroid is oblate (or flattened)</returns>
			bool IsOblate();

		private:
			void AddNames();


			/// <summary>
			/// Sets the value by using the current semi-major axis (Equatorial Radius) in order to 
			/// calculate the semi-minor axis (Polar Radius).
			/// </summary>
		public:
			void SetInverseFlattening(double value);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the string name of the spheroid.
			/// e.g.: WGS_1984
			/// </summary>
			property String ^Name
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// A spheroid is a pole flattened (oblate) sphere, with the radii of two axes being equal and longer
			/// than the third.  This is the radial measure of one of these major axes in meters.
			/// e.g. 6,378,137 for WGS 84
			/// </summary>
			property double EquatorialRadius
			{
				double get();
				void set(double value);
			}



			/// <summary>
			/// A spheroid is a pole flattened (oblate) sphere, with the radii of two axes being equal and longer
			/// than the third.  This is the radial measure of the smaller polar axis in meters.  One option is
			/// to specify this directly, but it can also be calculated using the major axis and the flattening factor.
			/// </summary>
			property double PolarRadius
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// 
			/// </summary>
			property Proj4Ellipsoids KnownEllipsoid
			{
				Proj4Ellipsoids get();
				void set(Proj4Ellipsoids value);
			}


			#pragma endregion




			#pragma region IEsriString Members

			/// <summary>
			/// Converts the spheroid parameters into a valid esri expression that uses the semi-major axis
			/// and the reciprocal flattening factor
			/// </summary>
			/// <returns></returns>
			virtual String ^ToEsriString() sealed;

			/// <summary>
			/// Reads the ESRI string to define the spheroid, which controls how flattened the earth's radius is
			/// </summary>
			/// <param name="esriString"></param>
			virtual void ReadEsriString(String ^esriString) sealed;



			#pragma endregion


		};
	}
}
