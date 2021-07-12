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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:14:40 PM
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
		namespace GeographicCategories
		{


			/// <summary>
			/// NorthAmerica
			/// </summary>
			public ref class NorthAmerica : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^AlaskanIslands;
				initonly ProjectionInfo ^AmericanSamoa1962;
				initonly ProjectionInfo ^Ammassalik1958;
				initonly ProjectionInfo ^ATS1977;
				initonly ProjectionInfo ^Barbados;
				initonly ProjectionInfo ^Bermuda1957;
				initonly ProjectionInfo ^Bermuda2000;
				initonly ProjectionInfo ^CapeCanaveral;
				initonly ProjectionInfo ^Guam1963;
				initonly ProjectionInfo ^Helle1954;
				initonly ProjectionInfo ^Jamaica1875;
				initonly ProjectionInfo ^Jamaica1969;
				initonly ProjectionInfo ^NAD1927CGQ77;
				initonly ProjectionInfo ^NAD1927Definition1976;
				initonly ProjectionInfo ^NADMichigan;
				initonly ProjectionInfo ^NorthAmerican1983CSRS98;
				initonly ProjectionInfo ^NorthAmerican1983HARN;
				initonly ProjectionInfo ^NorthAmericanDatum1927;
				initonly ProjectionInfo ^NorthAmericanDatum1983;
				initonly ProjectionInfo ^OldHawaiian;
				initonly ProjectionInfo ^PuertoRico;
				initonly ProjectionInfo ^Qornoq;
				initonly ProjectionInfo ^Qornoq1927;
				initonly ProjectionInfo ^Scoresbysund1952;
				initonly ProjectionInfo ^StGeorgeIsland;
				initonly ProjectionInfo ^StLawrenceIsland;
				initonly ProjectionInfo ^StPaulIsland;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of NorthAmerica
				/// </summary>
				NorthAmerica();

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
