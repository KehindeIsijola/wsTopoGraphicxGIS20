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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:13:38 PM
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
			/// WorldSpheroid
			/// </summary>
			public ref class WorldSpheroid : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^Aitoffsphere;
				initonly ProjectionInfo ^Behrmannsphere;
				initonly ProjectionInfo ^Bonnesphere;
				initonly ProjectionInfo ^CrasterParabolicsphere;
				initonly ProjectionInfo ^CylindricalEqualAreasphere;
				initonly ProjectionInfo ^EckertIIIsphere;
				initonly ProjectionInfo ^EckertIIsphere;
				initonly ProjectionInfo ^EckertIsphere;
				initonly ProjectionInfo ^EckertIVsphere;
				initonly ProjectionInfo ^EckertVIsphere;
				initonly ProjectionInfo ^EckertVsphere;
				initonly ProjectionInfo ^EquidistantConicsphere;
				initonly ProjectionInfo ^EquidistantCylindricalsphere;
				initonly ProjectionInfo ^FlatPolarQuarticsphere;
				initonly ProjectionInfo ^GallStereographicsphere;
				initonly ProjectionInfo ^HammerAitoffsphere;
				initonly ProjectionInfo ^Loximuthalsphere;
				initonly ProjectionInfo ^Mercatorsphere;
				initonly ProjectionInfo ^MillerCylindricalsphere;
				initonly ProjectionInfo ^Mollweidesphere;
				initonly ProjectionInfo ^PlateCarreesphere;
				initonly ProjectionInfo ^Polyconicsphere;
				initonly ProjectionInfo ^QuarticAuthalicsphere;
				initonly ProjectionInfo ^Robinsonsphere;
				initonly ProjectionInfo ^Sinusoidalsphere;
				initonly ProjectionInfo ^Timessphere;
				initonly ProjectionInfo ^VanderGrintenIsphere;
				initonly ProjectionInfo ^VerticalPerspectivesphere;
				initonly ProjectionInfo ^WinkelIIsphere;
				initonly ProjectionInfo ^WinkelIsphere;
				initonly ProjectionInfo ^WinkelTripelNGSsphere;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of WorldSpheroid
				/// </summary>
				WorldSpheroid();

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
