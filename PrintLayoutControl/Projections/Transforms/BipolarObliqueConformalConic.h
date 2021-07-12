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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/12/2009 2:42:59 PM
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
		/// BipolarObliqueConformalConic
		/// </summary>
		public ref class BipolarObliqueConformalConic : Transform
		{
			#pragma region Private Variables

		private:
			static constexpr double EPS = 1e-10;
			static constexpr double ONEEPS = 1.000000001;
			static constexpr int NITER = 10;
			static constexpr double lamB = -.34894976726250681539;
			static constexpr double n = .63055844881274687180;
			static constexpr double F = 1.89724742567461030582;
			static constexpr double Azab = .81650043674686363166;
			static constexpr double Azba = 1.82261843856185925133;
			static constexpr double T = 1.27246578267089012270;
			static constexpr double rhoc = 1.20709121521568721927;
			static constexpr double cAzc = .69691523038678375519;
			static constexpr double sAzc = .71715351331143607555;
			static constexpr double C45 = .70710678118654752469;
			static constexpr double S45 = .70710678118654752410;
			static constexpr double C20 = .93969262078590838411;
			static constexpr double S20 = -.34202014332566873287;
			static constexpr double R110 = 1.91986217719376253360;
			static constexpr double R104 = 1.81514242207410275904;

			bool _noskew = false;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of BipolarObliqueConformalConic
			/// </summary>
		public:
			BipolarObliqueConformalConic();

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
			/// <summary>
			/// Initializes the transform using the parameters from the specified coordinate system information
			/// </summary>
			/// <param name="projInfo">A ProjectionInfo class contains all the standard and custom parameters needed to initialize this transform</param>
			virtual void OnInit(ProjectionInfo ^projInfo) override;

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
