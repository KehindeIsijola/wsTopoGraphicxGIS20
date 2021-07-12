#pragma once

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
// The original content was ported from the C language from the 4.6 version of Proj4 libraries. 
// Frank Warmerdam has released the full content of that version under the MIT license which is
// recognized as being approximately equivalent to public domain.  The original work was done 
// mostly by Gerald Evenden.  The latest versions of the C libraries can be obtained here:
// http://trac.osgeo.org/proj/
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/31/2009 3:38:45 PM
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
		/// Proj  contains frequently used static helper methods for doing projection calculations
		/// </summary>
		public ref class Proj sealed abstract
		{
			/// <summary>
			/// Effectively 1 but with a tolerance of 1E-14
			/// </summary>
		private:
			static constexpr double OneTol = 1.00000000000001;
			/// <summary>
			/// 1E-50
			/// </summary>
			static constexpr double Atol = 1E-50;
			/// <summary>
			/// Tolerant Arcsin
			/// </summary>
			/// <param name="v"></param>
			/// <returns></returns>
		public:
			static double Aasin(double v);

			/// <summary>
			/// Tolerant ArcCosine
			/// </summary>
			/// <param name="v"></param>
			/// <returns></returns>
			static double Aacos(double v);

			/// <summary>
			/// Tollerant Sqrt
			/// </summary>
			/// <param name="v"></param>
			/// <returns></returns>
			static double Asqrt(double v);

			/// <summary>
			/// Tollerant Math.Atan method.
			/// </summary>
			/// <param name="n"></param>
			/// <param name="d"></param>
			/// <returns></returns>
			static double Aatan2(double n, double d);

			/// <summary>
			/// Calculates the hypotenuse of a triangle: Sqrt(x*x + y*y);
			/// </summary>
			/// <param name="x">The length of one orthogonal leg of the triangle</param>
			/// <param name="y">The length of the other orthogonal leg of the triangle</param>
			/// <returns>The length of the diagonal.</returns>
			static double Hypot(double x, double y);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="lon"></param>
			/// <returns></returns>
			static double Adjlon(double lon);

			/// <summary>
			/// Determines latitude from authalic latitude
			/// </summary>
			/// <param name="es">Epsilon squared</param>
			/// <returns>The array of double values for the apa parameter</returns>
			static array<double> ^Authset(double es);

			/// <summary>
			/// Obtains the authalic latitude
			/// </summary>
			/// <param name="beta"></param>
			/// <param name="apa"></param>
			/// <returns></returns>
			static double AuthLat(double beta, array<double> ^apa);

			/// <summary>
			/// Obtains the EN parameters for the Meridional distance
			/// </summary>
			/// <param name="es"></param>
			/// <returns></returns>
			static array<double> ^Enfn(double es);

			/// <summary>
			/// Meridonal length function
			/// </summary>
			/// <param name="phi"></param>
			/// <param name="sphi"></param>
			/// <param name="cphi"></param>
			/// <param name="en"></param>
			/// <returns></returns>
			static double Mlfn(double phi, double sphi, double cphi, array<double> ^en);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="arg"></param>
			/// <param name="es"></param>
			/// <param name="en"></param>
			/// <returns></returns>
			static double InvMlfn(double arg, double es, array<double> ^en);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="sinphi"></param>
			/// <param name="e"></param>
			/// <param name="oneEs"></param>
			/// <returns></returns>
			static double Qsfn(double sinphi, double e, double oneEs);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="phi"></param>
			/// <param name="sinphi"></param>
			/// <param name="e"></param>
			/// <returns></returns>
			static double Tsfn(double phi, double sinphi, double e);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="sinphi"></param>
			/// <param name="cosphi"></param>
			/// <param name="es"></param>
			/// <returns></returns>
			static double Msfn(double sinphi, double cosphi, double es);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="ts"></param>
			/// <param name="e"></param>
			/// <returns></returns>
			static double Phi2(double ts, double e);

		private:
			static constexpr int R = 0;
			static constexpr int I = 1;
			///<summary>
			///</summary>
			///<param name="z"></param>
			///<param name="c"></param>
			///<param name="n"></param>
			///<returns></returns>
		public:
			static array<double> ^Zpoly1(array<double> ^z, array<array<double>^> ^c, int n);

			///<summary>
			///</summary>
			///<param name="z"></param>
			///<param name="c"></param>
			///<param name="n"></param>
			///<param name="der"></param>
			///<returns></returns>
			static array<double> ^Zpolyd1(array<double> ^z, array<array<double>^> ^c, int n, [System::Runtime::InteropServices::Out] array<double> ^%der);

		};
	}
}
