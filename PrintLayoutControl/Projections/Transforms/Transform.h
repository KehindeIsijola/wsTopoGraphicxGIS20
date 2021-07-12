#pragma once

#include "ITransform.h"
#include "KnownTransforms.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class ProjectionInfo; } }
//namespace TopoGraphicxGIS { namespace Projections { ref class ITransform; } }
namespace TopoGraphicxGIS { namespace Projections { ref class Factors; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// The original content was ported from the C language from the 4.6 version of Proj4 libraries. 
// Frank Warmerdam has released the full content of that version under the MIT license which is
// recognized as being approximately equivalent to public domain.  The original work was done 
// mostly by Gerald Evenden.  The latest versions of the C libraries can be obtained here:
// http://trac.osgeo.org/proj/
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/23/2009 9:33:11 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;


namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// TransverseMercator is a class allowing the transverse mercator transform as transcribed
		/// from the 4.6 version of the Proj4 library (pj_tmerc.c)
		/// </summary>
		public ref class Transform : ITransform
		{

			#pragma region Private Variables

			/// <summary>
			/// For transforms that distinguish between polar, oblique and equitorial modes
			/// </summary>
		protected:
			enum class Modes
			{
				/// <summary>
				/// North Pole
				/// </summary>
				NorthPole = 0,
				/// <summary>
				/// South Pole
				/// </summary>
				SouthPole = 1,
				/// <summary>
				/// Equitorial
				/// </summary>
				Equitorial = 2,
				/// <summary>
				/// Oblique
				/// </summary>
				Oblique = 3
			};


			/// <summary>
			/// Pi/2
			/// </summary>
		protected:
			static constexpr double HalfPi = 1.5707963267948966; //= Math.PI/2;
			/// <summary>
			/// Math.Pi / 4
			/// </summary>
			static constexpr double FortPi = 0.78539816339744833; //= Math.PI/4;
			/// <summary>
			/// 2 * Math.Pi
			/// </summary>
			static constexpr double TwoPi = Math::PI * 2;
			/// <summary>
			/// 1E-10
			/// </summary>
			static constexpr double EPS10 = 1E-10;
			/// <summary>
			/// Analytic Hk
			/// </summary>
			static constexpr int IsAnalHk = 4;
			/// <summary>
			/// Analytic Conv
			/// </summary>
			static constexpr int IsAnalConv = 10;
			/// <summary>
			/// Analytic Xl Yl
			/// </summary>
			static constexpr int IsAnalXlYl = 1;
			/// <summary>
			/// Analytic Xp Yp 
			/// </summary>
			static constexpr int IsAnalXpYp = 2;
			/// <summary>
			/// Radians to Degrees
			/// </summary>
			static constexpr double RadToDeg = 57.29577951308232;
			/// <summary>
			/// Degrees to Radians
			/// </summary>
			static constexpr double DegToRad = .0174532925199432958;

			/// <summary>
			/// The major axis
			/// </summary>
			double A = 0;

			/// <summary>
			/// 1/a
			/// </summary>
			double Ra = 0;

			/// <summary>
			/// 1 - e^2;
			/// </summary>
			double OneEs = 0;

			/// <summary>
			/// 1/OneEs
			/// </summary>
			double ROneEs = 0;

			/// <summary>
			/// Eccentricity
			/// </summary>
			double E = 0;

			/// <summary>
			/// True if the spheroid is flattened
			/// </summary>
			bool IsElliptical = false;

			/// <summary>
			/// Eccentricity Squared
			/// </summary>
			double Es = 0; // eccentricity squared

			/// <summary>
			/// Central Latitude
			/// </summary>
			double Phi0 = 0; // central latitude

			/// <summary>
			/// Central Longitude
			/// </summary>
			double Lam0 = 0; // central longitude

			/// <summary>
			/// False Easting
			/// </summary>
			double X0 = 0; // easting

			/// <summary>
			/// False Northing
			/// </summary>
			double Y0 = 0; // northing

			/// <summary>
			/// Scaling Factor
			/// </summary>
			double K0 = 0; // scaling factor

			/// <summary>
			/// Scaling to meter
			/// </summary>
			double ToMeter = 0; // cartesian scaling

			/// <summary>
			/// Scaling from meter
			/// </summary>
			double FromMeter = 0; // cartesian scaling from meter

			/// <summary>
			/// The integer index representing lambda values in arrays representing geodetic coordinates
			/// </summary>
			static constexpr int Lambda = 0;
			/// <summary>
			/// The integer index representing phi values in arrays representing geodetic coordinates
			/// </summary>
			static constexpr int Phi = 1;
			/// <summary>
			/// The integer index representing X values in arrays representing linear coordinates
			/// </summary>
			static constexpr int X = 0;
			/// <summary>
			/// The integer index representing Y values in arrays representing linear coordinates
			/// </summary>
			static constexpr int Y = 1;

			/// <summary>
			/// The integer index representing real values in arrays representing complex numbers
			/// </summary>
			static constexpr int R = 0;
			/// <summary>
			/// The integer index representing immaginary values in arrays representing complex numbers
			/// </summary>
			static constexpr int I = 1;

		private:
			String ^_esriName;
			String ^_proj4Name;
			array<String^> ^_proj4Aliases;
			#pragma endregion

			#pragma region Constructors



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Initializes the parameters from the projection info
			/// </summary>
			/// <param name="proj">The projection information used to control this transform</param>
		public:
			virtual void Init(ProjectionInfo ^proj) sealed;

			/// <summary>
			/// Uses an enumeration to generate a new instance of a known transform class
			/// </summary>
			/// <param name="value">The member of the KnownTransforms to instantiate</param>
			/// <returns>A new ITransform interface representing the specific transform</returns>
			static ITransform ^FromKnownTransform(KnownTransforms value);

			/// <summary>
			/// Transforms all the coordinates by cycling through them in a loop, 
			/// transforming each one.  Only the 0 and 1 values of each coordinate will be 
			/// transformed, higher dimensional values will be copied.
			/// </summary>
			virtual void Forward(array<array<double>^> ^points, int startIndex, int numPoints) sealed;

			/// <summary>
			/// Transforms all the coordinates by cycling through them in a loop, 
			/// transforming each one.  Only the 0 and 1 values of each coordinate will be 
			/// transformed, higher dimensional values will be copied.
			/// </summary>
			virtual void Inverse(array<array<double>^> ^points, int startIndex, int numPoints) sealed;

			/// <summary>
			/// Transforms a single coordinate, so that specific coordinates can be chosen
			/// </summary>
			/// <param name="lp"></param>
			/// <returns></returns>
			array<double> ^Forward(array<double> ^lp);


			/// <summary>
			/// Transforms a single coordinate, so that specific coordinates can be chosen
			/// </summary>
			/// <param name="xy"></param>
			/// <returns></returns>
			array<double> ^Inverse(array<double> ^xy);

			/// <summary>
			/// Special factor calculations for a factors calculation
			/// </summary>
			/// <param name="lp">lambda-phi</param>
			/// <param name="p">The projection</param>
			/// <param name="fac">The Factors</param>
			virtual void Special(array<double> ^lp, ProjectionInfo ^p, Factors ^fac) sealed;

			/// <summary>
			/// Allows for some custom code during a process method
			/// </summary>
			/// <param name="lp">lambda-phi</param>
			/// <param name="p">The projection coordinate system information</param>
			/// <param name="fac">The Factors</param>
		protected:
			virtual void OnSpecial(array<double> ^lp, ProjectionInfo ^p, Factors ^fac);

			#pragma endregion


			#pragma region Properties



			/// <summary>
			/// Gets or sets the string name of this projection as it appears in .prj files and
			/// ESRI wkt.  This can also be several names separated by a semicolon.
			/// </summary>
		public:
			property String ^Name
			{
				virtual String ^get() sealed;
			protected:
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the string name of this projection as it should appear in proj4 strings.
			/// This can also be several names deliminated by a semicolon.
			/// </summary>
			property String ^Proj4Name
			{
				virtual String ^get() sealed;
			protected:
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets a list of optional aliases that can be used in the place of the Proj4Name.
			/// This will only be used during reading, and will not be used during writing.
			/// </summary>
			property array<String^> ^Proj4Aliases
			{
				virtual array<String^> ^get() sealed;
			protected:
				virtual void set(array<String^> ^value) sealed;
			}

			#pragma endregion

			#pragma region Protected methods

			/// <summary>
			/// Initializes the transform using the parameters from the specified coordinate system information
			/// </summary>
			/// <param name="projInfo">A ProjectionInfo class contains all the standard and custom parameters needed to initialize this transform</param>
		protected:
			virtual void OnInit(ProjectionInfo ^projInfo);

			/// <summary>
			/// Transforms cartesian x, y to geodetic lambda, phi
			/// </summary>
			/// <param name="lp">in -> the lambda, phi coordinates</param>
			/// <param name="xy">out -> the cartesian x, y</param>
			virtual void OnForward(array<double> ^lp, array<double> ^xy);

			/// <summary>
			/// The inverse transform from linear units to geodetic units
			/// </summary>
			/// <param name="xy">The double values for the input x and y values stored in an array</param>
			/// <param name="lp">The double values for the output lambda and phi values stored in an array</param>
			virtual void OnInverse(array<double> ^xy, array<double> ^lp);



			#pragma endregion


			#pragma region ICloneable Members

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
		public:
			virtual Object ^Clone() sealed;

			/// <summary>
			/// This allows for custom behavior to override the base behavior
			/// </summary>
			/// <param name="duplicate"></param>
		protected:
			virtual void OnCopy(Transform ^duplicate);

			#pragma endregion
		};
	}
}
