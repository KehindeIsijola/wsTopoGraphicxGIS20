#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/12/2009 4:43:14 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// Wagner6
		/// </summary>
		public ref class Wagner6 : Transform
		{
			#pragma region Private Variables

		private:
			static constexpr double Cx = 0.94745;
			static constexpr double Cy = 0.94745;
			static constexpr double Ca = 0.0;
			static constexpr double Cb = 0.30396355092701331433;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Wagner6
			/// </summary>
		public:
			Wagner6();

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

			#pragma region Properties



			#pragma endregion



		};
	}
}
