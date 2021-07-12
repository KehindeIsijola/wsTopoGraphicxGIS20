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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:36:17 PM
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
			/// GaussKrugerOther
			/// </summary>
			public ref class GaussKrugerOther : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^Albanian1987GKZone4;
				initonly ProjectionInfo ^ED19503DegreeGKZone10;
				initonly ProjectionInfo ^ED19503DegreeGKZone11;
				initonly ProjectionInfo ^ED19503DegreeGKZone12;
				initonly ProjectionInfo ^ED19503DegreeGKZone13;
				initonly ProjectionInfo ^ED19503DegreeGKZone14;
				initonly ProjectionInfo ^ED19503DegreeGKZone15;
				initonly ProjectionInfo ^ED19503DegreeGKZone9;
				initonly ProjectionInfo ^Hanoi1972GKZone18;
				initonly ProjectionInfo ^Hanoi1972GKZone19;
				initonly ProjectionInfo ^Pulkovo1942Adj19833DegreeGKZone3;
				initonly ProjectionInfo ^Pulkovo1942Adj19833DegreeGKZone4;
				initonly ProjectionInfo ^Pulkovo1942Adj19833DegreeGKZone5;
				initonly ProjectionInfo ^SouthYemenGKZone8;
				initonly ProjectionInfo ^SouthYemenGKZone9;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of GaussKrugerOther
				/// </summary>
				GaussKrugerOther();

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
