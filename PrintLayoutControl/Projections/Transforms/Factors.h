#pragma once

using namespace System;

#include "AnalyticModes.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/29/2009 3:23:29 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// Factors
		/// </summary>
		public ref class Factors
		{
			/// <summary>
			/// derivatives of x for lambda
			/// </summary>
		public:
			double x_l = 0;
			/// <summary>
			/// derivatives of x for phi
			/// </summary>
			double x_p = 0;
			/// <summary>
			/// derivatives of y for lambda
			/// </summary>
			double y_l = 0;
			/// <summary>
			/// derivatives of y for phi
			/// </summary>
			double y_p = 0;
			/// <summary>
			/// Meridinal scale
			/// </summary>
			double h = 0;
			/// <summary>
			/// parallel scale
			/// </summary>
			double k = 0;
			/// <summary>
			/// Angular distortion
			/// </summary>
			double omega = 0;
			/// <summary>
			/// theta prime
			/// </summary>
			double thetap = 0;
			/// <summary>
			/// Convergence
			/// </summary>
			double conv = 0;
			/// <summary>
			/// Areal scale factor
			/// </summary>
			double s = 0;
			/// <summary>
			/// max scale error
			/// </summary>
			double a = 0;
			/// <summary>
			/// min scale error
			/// </summary>
			double b = 0;
			/// <summary>
			/// Info as to analytics 
			/// </summary>
			AnalyticModes code = safe_cast<AnalyticModes>(0);

			#pragma region Private Variables


			#pragma endregion

			#pragma region Constructors


			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
