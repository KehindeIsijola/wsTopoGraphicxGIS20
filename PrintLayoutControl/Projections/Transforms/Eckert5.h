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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/12/2009 5:02:20 PM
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
		/// Eckert5
		/// </summary>
		public ref class Eckert5 : Transform
		{
			#pragma region Private Variables

		private:
			static constexpr double Xf = 0.44101277172455148219;
			static constexpr double Rxf = 2.26750802723822639137;
			static constexpr double Yf = 0.88202554344910296438;
			static constexpr double Ryf = 1.13375401361911319568;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Eckert5
			/// </summary>
		public:
			Eckert5();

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
