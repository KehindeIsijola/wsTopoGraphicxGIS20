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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:47:45 PM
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
			/// NationalGridsCanada
			/// </summary>
			public ref class NationalGridsCanada : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^ATS1977MTM4NovaScotia;
				initonly ProjectionInfo ^ATS1977MTM5NovaScotia;
				initonly ProjectionInfo ^ATS1977NewBrunswickStereographic;
				initonly ProjectionInfo ^NAD192710TMAEPForest;
				initonly ProjectionInfo ^NAD192710TMAEPResource;
				initonly ProjectionInfo ^NAD19273TM111;
				initonly ProjectionInfo ^NAD19273TM114;
				initonly ProjectionInfo ^NAD19273TM117;
				initonly ProjectionInfo ^NAD19273TM120;
				initonly ProjectionInfo ^NAD1927CGQ77MTM10SCoPQ;
				initonly ProjectionInfo ^NAD1927CGQ77MTM2SCoPQ;
				initonly ProjectionInfo ^NAD1927CGQ77MTM3SCoPQ;
				initonly ProjectionInfo ^NAD1927CGQ77MTM4SCoPQ;
				initonly ProjectionInfo ^NAD1927CGQ77MTM5SCoPQ;
				initonly ProjectionInfo ^NAD1927CGQ77MTM6SCoPQ;
				initonly ProjectionInfo ^NAD1927CGQ77MTM7SCoPQ;
				initonly ProjectionInfo ^NAD1927CGQ77MTM8SCoPQ;
				initonly ProjectionInfo ^NAD1927CGQ77MTM9SCoPQ;
				initonly ProjectionInfo ^NAD1927CGQ77QuebecLambert;
				initonly ProjectionInfo ^NAD1927CGQ77UTMZone17N;
				initonly ProjectionInfo ^NAD1927CGQ77UTMZone18N;
				initonly ProjectionInfo ^NAD1927CGQ77UTMZone19N;
				initonly ProjectionInfo ^NAD1927CGQ77UTMZone20N;
				initonly ProjectionInfo ^NAD1927CGQ77UTMZone21N;
				initonly ProjectionInfo ^NAD1927DEF1976MTM10;
				initonly ProjectionInfo ^NAD1927DEF1976MTM11;
				initonly ProjectionInfo ^NAD1927DEF1976MTM12;
				initonly ProjectionInfo ^NAD1927DEF1976MTM13;
				initonly ProjectionInfo ^NAD1927DEF1976MTM14;
				initonly ProjectionInfo ^NAD1927DEF1976MTM15;
				initonly ProjectionInfo ^NAD1927DEF1976MTM16;
				initonly ProjectionInfo ^NAD1927DEF1976MTM17;
				initonly ProjectionInfo ^NAD1927DEF1976MTM8;
				initonly ProjectionInfo ^NAD1927DEF1976MTM9;
				initonly ProjectionInfo ^NAD1927DEF1976UTMZone15N;
				initonly ProjectionInfo ^NAD1927DEF1976UTMZone16N;
				initonly ProjectionInfo ^NAD1927DEF1976UTMZone17N;
				initonly ProjectionInfo ^NAD1927DEF1976UTMZone18N;
				initonly ProjectionInfo ^NAD1927MTM1;
				initonly ProjectionInfo ^NAD1927MTM2;
				initonly ProjectionInfo ^NAD1927MTM3;
				initonly ProjectionInfo ^NAD1927MTM4;
				initonly ProjectionInfo ^NAD1927MTM5;
				initonly ProjectionInfo ^NAD1927MTM6;
				initonly ProjectionInfo ^NAD1927QuebecLambert;
				initonly ProjectionInfo ^NAD198310TMAEPForest;
				initonly ProjectionInfo ^NAD198310TMAEPResource;
				initonly ProjectionInfo ^NAD19833TM111;
				initonly ProjectionInfo ^NAD19833TM114;
				initonly ProjectionInfo ^NAD19833TM117;
				initonly ProjectionInfo ^NAD19833TM120;
				initonly ProjectionInfo ^NAD1983BCEnvironmentAlbers;
				initonly ProjectionInfo ^NAD1983CSRS98MTM10;
				initonly ProjectionInfo ^NAD1983CSRS98MTM2SCoPQ;
				initonly ProjectionInfo ^NAD1983CSRS98MTM3;
				initonly ProjectionInfo ^NAD1983CSRS98MTM4;
				initonly ProjectionInfo ^NAD1983CSRS98MTM5;
				initonly ProjectionInfo ^NAD1983CSRS98MTM6;
				initonly ProjectionInfo ^NAD1983CSRS98MTM7;
				initonly ProjectionInfo ^NAD1983CSRS98MTM8;
				initonly ProjectionInfo ^NAD1983CSRS98MTM9;
				initonly ProjectionInfo ^NAD1983CSRS98NewBrunswickStereographic;
				initonly ProjectionInfo ^NAD1983CSRS98PrinceEdwardIsland;
				initonly ProjectionInfo ^NAD1983CSRS98UTMZone11N;
				initonly ProjectionInfo ^NAD1983CSRS98UTMZone12N;
				initonly ProjectionInfo ^NAD1983CSRS98UTMZone13N;
				initonly ProjectionInfo ^NAD1983CSRS98UTMZone17N;
				initonly ProjectionInfo ^NAD1983CSRS98UTMZone18N;
				initonly ProjectionInfo ^NAD1983CSRS98UTMZone19N;
				initonly ProjectionInfo ^NAD1983CSRS98UTMZone20N;
				initonly ProjectionInfo ^NAD1983CSRS98UTMZone21N;
				initonly ProjectionInfo ^NAD1983MTM1;
				initonly ProjectionInfo ^NAD1983MTM10;
				initonly ProjectionInfo ^NAD1983MTM11;
				initonly ProjectionInfo ^NAD1983MTM12;
				initonly ProjectionInfo ^NAD1983MTM13;
				initonly ProjectionInfo ^NAD1983MTM14;
				initonly ProjectionInfo ^NAD1983MTM15;
				initonly ProjectionInfo ^NAD1983MTM16;
				initonly ProjectionInfo ^NAD1983MTM17;
				initonly ProjectionInfo ^NAD1983MTM2;
				initonly ProjectionInfo ^NAD1983MTM2SCoPQ;
				initonly ProjectionInfo ^NAD1983MTM3;
				initonly ProjectionInfo ^NAD1983MTM4;
				initonly ProjectionInfo ^NAD1983MTM5;
				initonly ProjectionInfo ^NAD1983MTM6;
				initonly ProjectionInfo ^NAD1983MTM7;
				initonly ProjectionInfo ^NAD1983MTM8;
				initonly ProjectionInfo ^NAD1983MTM9;
				initonly ProjectionInfo ^NAD1983QuebecLambert;
				initonly ProjectionInfo ^PrinceEdwardIslandStereographic;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of NationalGridsCanada
				/// </summary>
				NationalGridsCanada();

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
