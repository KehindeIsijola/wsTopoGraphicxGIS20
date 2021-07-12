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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/13/2009 11:39:09 AM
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
		/// Sinusoidal
		/// </summary>
		public ref class Sinusoidal : EllipticalTransform
		{
			#pragma region Private Variables

		private:
			array<double> ^_en;
			double _m = 0;
			double _n = 0;
			double _cX = 0;
			double _cY = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Sinusoidal
			/// </summary>
		public:
			Sinusoidal();

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// The forward transform in the special case where there is no flattening of the spherical model of the earth.
			/// </summary>
			/// <param name="lp">The input lambda and phi geodetic values organized in an array</param>
			/// <param name="xy">The output x and y values organized in an array</param>
		protected:
			virtual void SphericalForward(array<double> ^lp, array<double> ^xy) override;

			/// <summary>
			/// Performs the inverse transform from a single coordinate of linear units to the same coordinate in geodetic lambda and
			/// phi units in the special case where the shape of the earth is being approximated as a perfect sphere.
			/// </summary>
			/// <param name="xy">The double linear input x and y values organized into a 1 dimensional array</param>
			/// <param name="lp">The double geodetic output lambda and phi values organized into a 1 dimensional array</param>
			virtual void SphericalInverse(array<double> ^xy, array<double> ^lp) override;
			/// <summary>
			/// The forward transform where the spheroidal model of the earth has a flattening factor, 
			/// matching more closely with the oblique spheroid of the actual earth
			/// </summary>
			/// <param name="lp">The double values for geodetic lambda and phi organized into a one dimensional array</param>
			/// <param name="xy">The double values for linear x and y organized into a one dimensional array</param>
			virtual void EllipticalForward(array<double> ^lp, array<double> ^xy) override;

			/// <summary>
			/// Performs the inverse transfrom from a single coordinate of linear units to the same coordinate in geodetic units    
			/// </summary>
			/// <param name="xy">The double linear input x and y values organized into a 1 dimensional array</param>
			/// <param name="lp">The double geodetic output lambda and phi values organized into a 1 dimensional array</param>
			virtual void EllipticalInverse(array<double> ^xy, array<double> ^lp) override;
			/// <summary>
			/// Handles the original configuration of sinusoidal transforms
			/// </summary>
			void Setup();
			/// <summary>
			/// Initializes the transform using the parameters from the specified coordinate system information
			/// </summary>
			/// <param name="projInfo">A ProjectionInfo class contains all the standard and custom parameters needed to initialize this transform</param>
			virtual void OnInit(ProjectionInfo ^projInfo) override;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the double M value
			/// </summary>
			property double M
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the N value
			/// </summary>
			property double N
			{
				double get();
				void set(double value);
			}

			#pragma endregion




		};
	}
}
