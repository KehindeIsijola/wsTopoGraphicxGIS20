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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:54:34 PM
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
			/// NationalGridsSweden
			/// </summary>
			public ref class NationalGridsSweden : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^RT380gon;
				initonly ProjectionInfo ^RT3825gonO;
				initonly ProjectionInfo ^RT3825gonV;
				initonly ProjectionInfo ^RT385gonO;
				initonly ProjectionInfo ^RT385gonV;
				initonly ProjectionInfo ^RT3875gonV;
				initonly ProjectionInfo ^RT900gon;
				initonly ProjectionInfo ^RT9025gonO;
				initonly ProjectionInfo ^RT9025gonV;
				initonly ProjectionInfo ^RT905gonO;
				initonly ProjectionInfo ^RT905gonV;
				initonly ProjectionInfo ^RT9075gonV;
				initonly ProjectionInfo ^SWEREF991200;
				initonly ProjectionInfo ^SWEREF991330;
				initonly ProjectionInfo ^SWEREF991415;
				initonly ProjectionInfo ^SWEREF991500;
				initonly ProjectionInfo ^SWEREF991545;
				initonly ProjectionInfo ^SWEREF991630;
				initonly ProjectionInfo ^SWEREF991715;
				initonly ProjectionInfo ^SWEREF991800;
				initonly ProjectionInfo ^SWEREF991845;
				initonly ProjectionInfo ^SWEREF992015;
				initonly ProjectionInfo ^SWEREF992145;
				initonly ProjectionInfo ^SWEREF992315;
				initonly ProjectionInfo ^SWEREF99TM;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of NationalGridsSweden
				/// </summary>
				NationalGridsSweden();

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
