#pragma once

#include "Transform.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class ProjectionInfo; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 8:52:12 AM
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
		/// TwoPointEquidistant
		/// </summary>
		public ref class TwoPointEquidistant : Transform
		{
			#pragma region Private Variables

		private:
			double _cp1 = 0;
			double _sp1 = 0;
			double _cp2 = 0;
			double _sp2 = 0;
			double _ccs = 0;
			double _cs = 0;
			double _sc = 0;
			double _r2z0 = 0;
			double _z02 = 0;
			double _dlam2 = 0;
			double _hz0 = 0;
			double _thz0 = 0;
			double _rhshz0 = 0;
			double _ca = 0;
			double _sa = 0;
			double _lp = 0;
			double _lamc = 0;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of TwoPointEquidistant
			/// </summary>
		public:
			TwoPointEquidistant();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Initializes the transform using the parameters from the specified coordinate system information
			/// </summary>
			/// <param name="projInfo">A ProjectionInfo class contains all the standard and custom parameters needed to initialize this transform</param>
		protected:
			virtual void OnInit(ProjectionInfo ^projInfo) override;

			/// <summary>
			/// The forward transform from geodetic units to linear units
			/// </summary>
			/// <param name="lp">The array of lambda, phi coordinates</param>
			/// <param name="xy">The array of x, y coordinates</param>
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
