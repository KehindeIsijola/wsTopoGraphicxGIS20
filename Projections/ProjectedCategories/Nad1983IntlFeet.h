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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:01:00 PM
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
			/// Nad1983IntlFeet
			/// </summary>
			public ref class Nad1983IntlFeet : CoordinateSystemCategory
			{
				#pragma region Private Variables
			public:
				initonly ProjectionInfo ^NAD1983StatePlaneArizonaCentralFIPS0202FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneArizonaEastFIPS0201FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneArizonaWestFIPS0203FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneMichiganCentralFIPS2112FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneMichiganNorthFIPS2111FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneMichiganSouthFIPS2113FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneMontanaFIPS2500FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneNorthDakotaNorthFIPS3301FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneNorthDakotaSouthFIPS3302FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneOregonNorthFIPS3601FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneOregonSouthFIPS3602FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneSouthCarolinaFIPS3900FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneUtahCentralFIPS4302FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneUtahNorthFIPS4301FeetIntl;
				initonly ProjectionInfo ^NAD1983StatePlaneUtahSouthFIPS4303FeetIntl;

				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of Nad1983IntlFeet
				/// </summary>
				Nad1983IntlFeet();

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
