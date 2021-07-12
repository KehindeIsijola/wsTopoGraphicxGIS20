#pragma once

#include "Transform.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 9:07:59 AM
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
		/// VanderGrinten1
		/// </summary>
		public ref class VanderGrinten1 : Transform
		{
			#pragma region Private Variables

		private:
			static constexpr double TOL = 1E-10;
			static constexpr double THIRD = .33333333333333333333;
			static constexpr double C227 = .07407407407407407407;
			static constexpr double Pi43 = 4.18879020478639098458;
			static constexpr double Pisq = 9.86960440108935861869;
			static constexpr double Tpisq = 19.73920880217871723738;
			static constexpr double Hpisq = 4.93480220054467930934;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of VanderGrinten1
			/// </summary>
		public:
			VanderGrinten1();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// The forward transform from geodetic units to linear units
			/// </summary>
			/// <param name="lp">The array of lambda, phi coordinates</param>
			/// <param name="xy">The array of x, y coordinates</param>
		protected:
			virtual void OnForward(array<double> ^lp, array<double> ^xy) override;
			/// <summary>
			/// The inverse transform from linear units to geodetic units
			/// </summary>
			/// <param name="xy">The double values for the input x and y values stored in an array</param>
			/// <param name="lp">The double values for the output lambda and phi values stored in an array</param>
			virtual void OnInverse(array<double> ^xy, array<double> ^lp) override;

			#pragma endregion




		};
	}
}
