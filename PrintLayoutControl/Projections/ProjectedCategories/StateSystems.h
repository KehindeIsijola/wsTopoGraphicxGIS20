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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:05:31 PM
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
			/// StateSystems
			/// </summary>
			public ref class StateSystems : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NAD1927AlaskaAlbersFeet;
				initonly ProjectionInfo ^NAD1927AlaskaAlbersMeters;
				initonly ProjectionInfo ^NAD1927CaliforniaTealeAlbers;
				initonly ProjectionInfo ^NAD1927GeorgiaStatewideAlbers;
				initonly ProjectionInfo ^NAD1927TexasStatewideMappingSystem;
				initonly ProjectionInfo ^NAD1983CaliforniaTealeAlbers;
				initonly ProjectionInfo ^NAD1983GeorgiaStatewideLambert;
				initonly ProjectionInfo ^NAD1983HARNOregonStatewideLambert;
				initonly ProjectionInfo ^NAD1983HARNOregonStatewideLambertFeetIntl;
				initonly ProjectionInfo ^NAD1983IdahoTM;
				initonly ProjectionInfo ^NAD1983OregonStatewideLambert;
				initonly ProjectionInfo ^NAD1983OregonStatewideLambertFeetIntl;
				initonly ProjectionInfo ^NAD1983TexasCentricMappingSystemAlbers;
				initonly ProjectionInfo ^NAD1983TexasCentricMappingSystemLambert;
				initonly ProjectionInfo ^NAD1983TexasStatewideMappingSystem;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of StateSystems
				/// </summary>
				StateSystems();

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
