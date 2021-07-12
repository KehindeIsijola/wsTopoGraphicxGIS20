#pragma once

#include "EllipticalTransform.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/23/2009 11:18:39 AM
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
		/// TransverseMercator
		/// </summary>
		public ref class TransverseMercator : EllipticalTransform
		{
			#pragma region Private Variables

		private:
			static constexpr double FC1 = 1.0;
			static constexpr double FC2 = .5;
			static constexpr double FC3 = .16666666666666666666;
			static constexpr double FC4 = .08333333333333333333;
			static constexpr double FC5 = .05;
			static constexpr double FC6 = .03333333333333333333;
			static constexpr double FC7 = .02380952380952380952;
			static constexpr double FC8 = .01785714285714285714;



			double _esp = 0;
			double _ml0 = 0;
			array<double> ^_en;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of TransverseMercator
			/// </summary>
		public:
			TransverseMercator();

			#pragma endregion

			#pragma region Methods
			/// <summary>
			/// Initializes the transform using the parameters from the specified coordinate system information
			/// </summary>
			/// <param name="projInfo">A ProjectionInfo class contains all the standard and custom parameters needed to initialize this transform</param>
		protected:
			virtual void OnInit(ProjectionInfo ^projInfo) override;





			#pragma endregion



			#pragma region Private Methods

			/// <summary>
			/// The forward transform in the special case where there is no flattening of the spherical model of the earth.
			/// </summary>
			/// <param name="lp">The input lambda and phi geodetic values organized in an array</param>
			/// <param name="xy">The output x and y values organized in an array</param>
			virtual void SphericalForward(array<double> ^lp, array<double> ^xy) override;
			/// <summary>
			/// The forward transform where the spheroidal model of the earth has a flattening factor, 
			/// matching more closely with the oblique spheroid of the actual earth
			/// </summary>
			/// <param name="lp">The double values for geodetic lambda and phi organized into a one dimensional array</param>
			/// <param name="xy">The double values for linear x and y organized into a one dimensional array</param>
			virtual void EllipticalForward(array<double> ^lp, array<double> ^xy) override;

			/// <summary>
			/// Performs the inverse transform from a single coordinate of linear units to the same coordinate in geodetic lambda and
			/// phi units in the special case where the shape of the earth is being approximated as a perfect sphere.
			/// </summary>
			/// <param name="xy">The double linear input x and y values organized into a 1 dimensional array</param>
			/// <param name="lp">The double geodetic output lambda and phi values organized into a 1 dimensional array</param>
			virtual void SphericalInverse(array<double> ^xy, array<double> ^lp) override;
			/// <summary>
			/// Performs the inverse transfrom from a single coordinate of linear units to the same coordinate in geodetic units    
			/// </summary>
			/// <param name="xy">The double linear input x and y values organized into a 1 dimensional array</param>
			/// <param name="lp">The double geodetic output lambda and phi values organized into a 1 dimensional array</param>
			virtual void EllipticalInverse(array<double> ^xy, array<double> ^lp) override;


			#pragma endregion

		};
	}
}
