#pragma once

using namespace System;

#include "../CoordinateSystemCategory.h"
#include "../Transforms/NewZealandMapGrid.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:52:35 PM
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
			/// NationalGridsNewZealand
			/// </summary>
			public ref class NationalGridsNewZealand : CoordinateSystemCategory
			{
				#pragma region Private Variables
			public:
				initonly ProjectionInfo ^ChathamIslands1979MapGrid;
				initonly ProjectionInfo ^NewZealandMapGrid;
				initonly ProjectionInfo ^NewZealandNorthIsland;
				initonly ProjectionInfo ^NewZealandSouthIsland;
				initonly ProjectionInfo ^NZGD1949AmuriCircuit;
				initonly ProjectionInfo ^NZGD1949BayofPlentyCircuit;
				initonly ProjectionInfo ^NZGD1949BluffCircuit;
				initonly ProjectionInfo ^NZGD1949BullerCircuit;
				initonly ProjectionInfo ^NZGD1949CollingwoodCircuit;
				initonly ProjectionInfo ^NZGD1949GawlerCircuit;
				initonly ProjectionInfo ^NZGD1949GreyCircuit;
				initonly ProjectionInfo ^NZGD1949HawkesBayCircuit;
				initonly ProjectionInfo ^NZGD1949HokitikaCircuit;
				initonly ProjectionInfo ^NZGD1949JacksonsBayCircuit;
				initonly ProjectionInfo ^NZGD1949KarameaCircuit;
				initonly ProjectionInfo ^NZGD1949LindisPeakCircuit;
				initonly ProjectionInfo ^NZGD1949MarlboroughCircuit;
				initonly ProjectionInfo ^NZGD1949MountEdenCircuit;
				initonly ProjectionInfo ^NZGD1949MountNicholasCircuit;
				initonly ProjectionInfo ^NZGD1949MountPleasantCircuit;
				initonly ProjectionInfo ^NZGD1949MountYorkCircuit;
				initonly ProjectionInfo ^NZGD1949NelsonCircuit;
				initonly ProjectionInfo ^NZGD1949NorthTaieriCircuit;
				initonly ProjectionInfo ^NZGD1949ObservationPointCircuit;
				initonly ProjectionInfo ^NZGD1949OkaritoCircuit;
				initonly ProjectionInfo ^NZGD1949PovertyBayCircuit;
				initonly ProjectionInfo ^NZGD1949TaranakiCircuit;
				initonly ProjectionInfo ^NZGD1949TimaruCircuit;
				initonly ProjectionInfo ^NZGD1949TuhirangiCircuit;
				initonly ProjectionInfo ^NZGD1949UTMZone58S;
				initonly ProjectionInfo ^NZGD1949UTMZone59S;
				initonly ProjectionInfo ^NZGD1949UTMZone60S;
				initonly ProjectionInfo ^NZGD1949WairarapaCircuit;
				initonly ProjectionInfo ^NZGD1949WanganuiCircuit;
				initonly ProjectionInfo ^NZGD1949WellingtonCircuit;
				initonly ProjectionInfo ^NZGD2000AmuriCircuit;
				initonly ProjectionInfo ^NZGD2000BayofPlentyCircuit;
				initonly ProjectionInfo ^NZGD2000BluffCircuit;
				initonly ProjectionInfo ^NZGD2000BullerCircuit;
				initonly ProjectionInfo ^NZGD2000ChathamIslandCircuit;
				initonly ProjectionInfo ^NZGD2000CollingwoodCircuit;
				initonly ProjectionInfo ^NZGD2000GawlerCircuit;
				initonly ProjectionInfo ^NZGD2000GreyCircuit;
				initonly ProjectionInfo ^NZGD2000HawkesBayCircuit;
				initonly ProjectionInfo ^NZGD2000HokitikaCircuit;
				initonly ProjectionInfo ^NZGD2000JacksonsBayCircuit;
				initonly ProjectionInfo ^NZGD2000KarameaCircuit;
				initonly ProjectionInfo ^NZGD2000LindisPeakCircuit;
				initonly ProjectionInfo ^NZGD2000MarlboroughCircuit;
				initonly ProjectionInfo ^NZGD2000MountEdenCircuit;
				initonly ProjectionInfo ^NZGD2000MountNicholasCircuit;
				initonly ProjectionInfo ^NZGD2000MountPleasantCircuit;
				initonly ProjectionInfo ^NZGD2000MountYorkCircuit;
				initonly ProjectionInfo ^NZGD2000NelsonCircuit;
				initonly ProjectionInfo ^NZGD2000NewZealandTransverseMercator;
				initonly ProjectionInfo ^NZGD2000NorthTaieriCircuit;
				initonly ProjectionInfo ^NZGD2000ObservationPointCircuit;
				initonly ProjectionInfo ^NZGD2000OkaritoCircuit;
				initonly ProjectionInfo ^NZGD2000PovertyBayCircuit;
				initonly ProjectionInfo ^NZGD2000TaranakiCircuit;
				initonly ProjectionInfo ^NZGD2000TimaruCircuit;
				initonly ProjectionInfo ^NZGD2000TuhirangiCircuit;
				initonly ProjectionInfo ^NZGD2000UTMZone58S;
				initonly ProjectionInfo ^NZGD2000UTMZone59S;
				initonly ProjectionInfo ^NZGD2000UTMZone60S;
				initonly ProjectionInfo ^NZGD2000WairarapaCircuit;
				initonly ProjectionInfo ^NZGD2000WanganuiCircuit;
				initonly ProjectionInfo ^NZGD2000WellingtonCircuit;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of NationalGridsNewZealand
				/// </summary>
				NationalGridsNewZealand();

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
