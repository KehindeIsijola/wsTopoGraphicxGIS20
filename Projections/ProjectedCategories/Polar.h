#pragma once

using namespace System;

#include "../CoordinateSystemCategory.h"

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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:55:21 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

//C# TO C++ CONVERTER TODO TASK: C++ #pragma warning numbers are different from C# #pragma warning numbers:
#pragma warning( disable: 1591 )

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{


			/// <summary>
			/// Polar
			/// </summary>
			public ref class Polar : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NorthPoleAzimuthalEquidistant;
				initonly ProjectionInfo ^NorthPoleGnomonic;
				initonly ProjectionInfo ^NorthPoleLambertAzimuthalEqualArea;
				initonly ProjectionInfo ^NorthPoleOrthographic;
				initonly ProjectionInfo ^NorthPoleStereographic;
				initonly ProjectionInfo ^Perroud1950TerreAdeliePolarStereographic;
				initonly ProjectionInfo ^Petrels1972TerreAdeliePolarStereographic;
				initonly ProjectionInfo ^SouthPoleAzimuthalEquidistant;
				initonly ProjectionInfo ^SouthPoleGnomonic;
				initonly ProjectionInfo ^SouthPoleLambertAzimuthalEqualArea;
				initonly ProjectionInfo ^SouthPoleOrthographic;
				initonly ProjectionInfo ^SouthPoleStereographic;
				initonly ProjectionInfo ^UPSNorth;
				initonly ProjectionInfo ^UPSSouth;
				initonly ProjectionInfo ^WGS1984AntarcticPolarStereographic;
				initonly ProjectionInfo ^WGS1984AustralianAntarcticLambert;
				initonly ProjectionInfo ^WGS1984AustralianAntarcticPolarStereographic;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of Polar
				/// </summary>
				Polar();

				#pragma endregion

				#pragma region Methods

				#pragma endregion

				#pragma region Properties



				#pragma endregion



			};
		}
	}
}
//C# TO C++ CONVERTER TODO TASK: C++ #pragma warning numbers are different from C# #pragma warning numbers:
#pragma warning( default: 1591 )
