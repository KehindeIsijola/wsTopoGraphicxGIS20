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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:18:17 PM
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
			/// SouthAmerica
			/// </summary>
			public ref class SouthAmerica : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^Aratu;
				initonly ProjectionInfo ^Bogota;
				initonly ProjectionInfo ^BogotaBogota;
				initonly ProjectionInfo ^CampoInchauspe;
				initonly ProjectionInfo ^ChosMalal1914;
				initonly ProjectionInfo ^Chua;
				initonly ProjectionInfo ^CorregoAlegre;
				initonly ProjectionInfo ^GuyaneFrancaise;
				initonly ProjectionInfo ^HitoXVIII1963;
				initonly ProjectionInfo ^LaCanoa;
				initonly ProjectionInfo ^Lake;
				initonly ProjectionInfo ^LomaQuintana;
				initonly ProjectionInfo ^MountDillon;
				initonly ProjectionInfo ^Naparima1955;
				initonly ProjectionInfo ^Naparima1972;
				initonly ProjectionInfo ^PampadelCastillo;
				initonly ProjectionInfo ^POSGAR;
				initonly ProjectionInfo ^POSGAR1998;
				initonly ProjectionInfo ^ProvisionalSouthAmer;
				initonly ProjectionInfo ^REGVEN;
				initonly ProjectionInfo ^SapperHill1943;
				initonly ProjectionInfo ^SIRGAS;
				initonly ProjectionInfo ^SouthAmericanDatum1969;
				initonly ProjectionInfo ^Trinidad1903;
				initonly ProjectionInfo ^Yacare;
				initonly ProjectionInfo ^Zanderij;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of SouthAmerica
				/// </summary>
				SouthAmerica();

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
