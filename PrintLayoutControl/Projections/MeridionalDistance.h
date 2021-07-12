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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/20/2009 5:01:45 PM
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
		/// MeridinalDistance
		/// </summary>
		public ref class MeridionalDistance sealed abstract
		{
		private:
			static constexpr double C00 = 1;
			static constexpr double C02 = 0.25;
			static constexpr double C04 = .046875;
			static constexpr double C06 = .01953125;
			static constexpr double C08 = .01068115234375;
			static constexpr double C22 = .75;
			static constexpr double C44 = .46875;
			static constexpr double C46 = .01302083333333333333;
			static constexpr double C48 = .00712076822916666666;
			static constexpr double C66 = .36458333333333333333;
			static constexpr double C68 = .00569661458333333333;
			static constexpr double C88 = .3076171875;
			static constexpr double EPS = 1e-11;
			static constexpr int MAX_ITER = 10;
			static constexpr int EN_SIZE = 5;

			/// <summary>
			/// Formerly pj_enfn from Proj4
			/// </summary>
			/// <param name="es"></param>
			/// <returns></returns>
		public:
			static array<double> ^GetEN(double es);

			/// <summary>
			/// Formerly pj_mlfn
			/// Given geodetic angular displacement phi, this calculates the equivalent meridional distance 
			/// </summary>
			/// <param name="phi">The geodetic angular displacement</param>
			/// <param name="sphi"></param>
			/// <param name="cphi"></param>
			/// <param name="en"></param>
			/// <returns></returns>
			static double MeridionalLength(double phi, double sphi, double cphi, array<double> ^en);

			/// <summary>
			/// Formerly pj_inv_mlfn
			/// Given the linear distance, this calculates the equivalent geodetic angular displacement
			/// </summary>
			/// <param name="arg"></param>
			/// <param name="es"></param>
			/// <param name="en"></param>
			/// <returns></returns>
			static double AngularDistance(double arg, double es, array<double> ^en);


		};
	}
}
