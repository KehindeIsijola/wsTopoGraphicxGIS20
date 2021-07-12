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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 2:20:30 PM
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
			/// SpheroidBased
			/// </summary>
			public ref class SpheroidBased : CoordinateSystemCategory
			{
				#pragma region Fields

			public:
				initonly ProjectionInfo ^Airy1830;
				initonly ProjectionInfo ^Airymodified;
				initonly ProjectionInfo ^AustralianNational;
				initonly ProjectionInfo ^Authalicsphere;
				initonly ProjectionInfo ^AuthalicsphereARCINFO;
				initonly ProjectionInfo ^AverageTerrestrialSystem1977;
				initonly ProjectionInfo ^Bessel1841;
				initonly ProjectionInfo ^Besselmodified;
				initonly ProjectionInfo ^BesselNamibia;
				initonly ProjectionInfo ^Clarke1858;
				initonly ProjectionInfo ^Clarke1866;
				initonly ProjectionInfo ^Clarke1866Michigan;
				initonly ProjectionInfo ^Clarke1880;
				initonly ProjectionInfo ^Clarke1880Arc;
				initonly ProjectionInfo ^Clarke1880Benoit;
				initonly ProjectionInfo ^Clarke1880IGN;
				initonly ProjectionInfo ^Clarke1880RGS;
				initonly ProjectionInfo ^Clarke1880SGA;
				initonly ProjectionInfo ^Everestdefinition1967;
				initonly ProjectionInfo ^Everestdefinition1975;
				initonly ProjectionInfo ^Everest1830;
				initonly ProjectionInfo ^Everestmodified;
				initonly ProjectionInfo ^Everestmodified1969;
				initonly ProjectionInfo ^Fischer1960;
				initonly ProjectionInfo ^Fischer1968;
				initonly ProjectionInfo ^Fischermodified;
				initonly ProjectionInfo ^GRS1967;
				initonly ProjectionInfo ^GRS1980;
				initonly ProjectionInfo ^Helmert1906;
				initonly ProjectionInfo ^Hough1960;
				initonly ProjectionInfo ^IndonesianNational;
				initonly ProjectionInfo ^International1924;
				initonly ProjectionInfo ^International1967;
				initonly ProjectionInfo ^Krasovsky1940;
				initonly ProjectionInfo ^OSU1986geoidalmodel;
				initonly ProjectionInfo ^OSU1991geoidalmodel;
				initonly ProjectionInfo ^Plessis1817;
				initonly ProjectionInfo ^SphereEMEP;
				initonly ProjectionInfo ^Struve1860;
				initonly ProjectionInfo ^Transitpreciseephemeris;
				initonly ProjectionInfo ^Walbeck;
				initonly ProjectionInfo ^WarOffice;
				initonly ProjectionInfo ^WGS1966;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of SpheroidBased
				/// </summary>
				SpheroidBased();

				#pragma endregion





			};
		}
	}
}
//C# TO C++ CONVERTER TODO TASK: C++ #pragma warning numbers are different from C# #pragma warning numbers:
#pragma warning( default: 1591 )
