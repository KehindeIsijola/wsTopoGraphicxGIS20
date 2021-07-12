#pragma once

#include "TransverseMercator.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/24/2009 1:28:49 PM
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
		/// UniversalTransverseMercator
		/// </summary>
		public ref class UniversalTransverseMercator : TransverseMercator
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of UniversalTransverseMercator.  The only difference
			/// for this one is that the proj4 name is a little different and when reading
			/// from proj4, we have to parse the zone and south parameters in order to
			/// create the transverse mercator projection.
			/// </summary>
		public:
			UniversalTransverseMercator();

			#pragma endregion

			#pragma region Methods
			/// <summary>
			/// Initializes the transform using the parameters from the specified coordinate system information
			/// </summary>
			/// <param name="projInfo">A ProjectionInfo class contains all the standard and custom parameters needed to initialize this transform</param>
		protected:
			virtual void OnInit(ProjectionInfo ^projInfo) override;

			#pragma endregion



		};
	}
}
