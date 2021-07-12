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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:12:33 PM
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
			/// World
			/// </summary>
			public ref class World : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^Aitoffworld;
				initonly ProjectionInfo ^Behrmannworld;
				initonly ProjectionInfo ^Bonneworld;
				initonly ProjectionInfo ^CrasterParabolicworld;
				initonly ProjectionInfo ^Cubeworld;
				initonly ProjectionInfo ^CylindricalEqualAreaworld;
				initonly ProjectionInfo ^EckertIIIworld;
				initonly ProjectionInfo ^EckertIIworld;
				initonly ProjectionInfo ^EckertIVworld;
				initonly ProjectionInfo ^EckertIworld;
				initonly ProjectionInfo ^EckertVIworld;
				initonly ProjectionInfo ^EckertVworld;
				initonly ProjectionInfo ^EquidistantConicworld;
				initonly ProjectionInfo ^EquidistantCylindricalworld;
				initonly ProjectionInfo ^FlatPolarQuarticworld;
				initonly ProjectionInfo ^Fullerworld;
				initonly ProjectionInfo ^GallStereographicworld;
				initonly ProjectionInfo ^HammerAitoffworld;
				initonly ProjectionInfo ^Loximuthalworld;
				initonly ProjectionInfo ^Mercatorworld;
				initonly ProjectionInfo ^MillerCylindricalworld;
				initonly ProjectionInfo ^Mollweideworld;
				initonly ProjectionInfo ^PlateCarreeworld;
				initonly ProjectionInfo ^Polyconicworld;
				initonly ProjectionInfo ^QuarticAuthalicworld;
				initonly ProjectionInfo ^Robinsonworld;
				initonly ProjectionInfo ^Sinusoidalworld;
				initonly ProjectionInfo ^TheWorldfromSpace;
				initonly ProjectionInfo ^Timesworld;
				initonly ProjectionInfo ^VanderGrintenIworld;
				initonly ProjectionInfo ^VerticalPerspectiveworld;
				initonly ProjectionInfo ^WinkelIIworld;
				initonly ProjectionInfo ^WinkelIworld;
				initonly ProjectionInfo ^WinkelTripelNGSworld;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of World
				/// </summary>
				World();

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
