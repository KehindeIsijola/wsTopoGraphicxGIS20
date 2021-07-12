#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class Spheroid; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/24/2009 10:11:03 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;


namespace TopoGraphicxGIS
{
	namespace Projections
	{

		/*
		* Reference...
		* ============
		* Wenzel, H.-G.(1985): Hochaufl�sende Kugelfunktionsmodelle f�r
		* das Gravitationspotential der Erde. Wiss. Arb. Univ. Hannover
		* Nr. 137, p. 130-131.
	
		* Programmed by GGA- Leibniz-Institue of Applied Geophysics
		*               Stilleweg 2
		*               D-30655 Hannover
		*               Federal Republic of Germany
		*               Internet: www.gga-hannover.de
		*
		*               Hannover, March 1999, April 2004.
		*               see also: comments in statements
		* remarks:
		* Mathematically exact and because of symmetry of rotation-ellipsoid,
		* each point (X,Y,Z) has at least two solutions (Latitude1,Longitude1,Height1) and
		* (Latitude2,Longitude2,Height2). Is point=(0.,0.,Z) (P=0.), so you get even
		* four solutions,	every two symmetrical to the semi-minor axis.
		* Here Height1 and Height2 have at least a difference in order of
		* radius of curvature (e.g. (0,0,b)=> (90.,0.,0.) or (-90.,0.,-2b);
		* (a+100.)*(sqrt(2.)/2.,sqrt(2.)/2.,0.) => (0.,45.,100.) or
		* (0.,225.,-(2a+100.))).
		* The algorithm always computes (Latitude,Longitude) with smallest |Height|.
		* For normal computations, that means |Height|<10000.m, algorithm normally
		* converges after to 2-3 steps!!!
		* But if |Height| has the amount of length of ellipsoid's axis
		* (e.g. -6300000.m),	algorithm needs about 15 steps.
		*/
		/// <summary>
		/// Wenzel, H.-G.(1985): Hochaufl�sende Kugelfunktionsmodelle f�r
		/// das Gravitationspotential der Erde. Wiss. Arb. Univ. Hannover
		/// Nr. 137, p. 130-131.
		/// </summary>
		public ref class GeocentricGeodetic
		{
			/* local defintions and variables */
			/* end-criterium of loop, accuracy of sin(Latitude) */
		private:
			static constexpr double genau = 1E-12;
			static constexpr double genau2 = genau * genau;
			static constexpr double PiOver2 = Math::PI / 2;
			static constexpr int maxiter = 30;

			initonly double _a;
			initonly double _b;
			initonly double _a2;
			initonly double _b2;
			initonly double _e2;
			initonly double _ep2;


			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeocentricGeodetic
			/// </summary>
		public:
			GeocentricGeodetic(Spheroid ^gi);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Converts lon, lat, height to x, y, z where lon and lat are in radians and everything else is meters
			/// </summary>
			/// <param name="points"></param>
			/// <param name="startIndex"></param>
			/// <param name="numPoints"></param>
			void GeodeticToGeocentric(array<array<double>^> ^points, int startIndex, int numPoints);

		private:
			array<double> ^GeodeticToGeocentric(array<double> ^point);

			/// <summary>
			/// Converts x, y, z to lon, lat, height
			/// </summary>
			/// <param name="points"></param>
			/// <param name="startIndex"></param>
			/// <param name="numPoints"></param>
		public:
			void GeocentricToGeodetic(array<array<double>^> ^points, int startIndex, int numPoints);

			/// <summary>
			/// Converts geocentric x, y, z coords to geodetic lon, lat, h
			/// </summary>
			/// <param name="point"></param>
			/// <returns></returns>
		private:
			array<double> ^GeocentricToGeodetic(array<double> ^point);


			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
