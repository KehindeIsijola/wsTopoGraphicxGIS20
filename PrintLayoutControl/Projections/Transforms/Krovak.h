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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/13/2009 1:23:04 PM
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
		/// Krovak
		/// NOTES: According to EPSG the full Krovak projection method should have
		///          the following parameters.  Within PROJ.4 the azimuth, and pseudo
		///          standard parallel are hardcoded in the algorithm and can't be 
		///          altered from outside.  The others all have defaults to match the
		///          common usage with Krovak projection.
		///
		///  lat_0 = latitude of centre of the projection
		///         
		///  lon_0 = longitude of centre of the projection
		///   
		///  ** = azimuth (true) of the centre line passing through the centre of the projection
		///
		///  ** = latitude of pseudo standard parallel
		///   
		///  k  = scale factor on the pseudo standard parallel
		///  
		///  x_0 = False Easting of the centre of the projection at the apex of the cone
		///  
		///  y_0 = False Northing of the centre of the projection at the apex of the cone
		/// </summary>
		public ref class Krovak : Transform
		{
			#pragma region Private Variables

		private:
			double _C_x = 0;
			bool _czech = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Krovak
			/// </summary>
		public:
			Krovak();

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



		};
	}
}
