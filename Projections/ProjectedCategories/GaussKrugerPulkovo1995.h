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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:38:49 PM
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
			/// GaussKrugerPulkovo1995
			/// </summary>
			public ref class GaussKrugerPulkovo1995 : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM102E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM105E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM108E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM111E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM114E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM117E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM120E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM123E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM126E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM129E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM132E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM135E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM138E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM141E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM144E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM147E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM150E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM153E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM156E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM159E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM162E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM165E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM168E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM168W;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM171E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM171W;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM174E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM174W;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM177E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM177W;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM180E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM21E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM24E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM27E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM30E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM33E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM36E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM39E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM42E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM45E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM48E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM51E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM54E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM57E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM60E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM63E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM66E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM69E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM72E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM75E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM78E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM81E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM84E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM87E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM90E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM93E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM96E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKCM99E;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone10;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone11;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone12;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone13;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone14;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone15;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone16;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone17;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone18;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone19;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone20;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone21;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone22;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone23;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone24;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone25;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone26;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone27;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone28;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone29;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone30;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone31;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone32;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone33;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone34;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone35;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone36;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone37;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone38;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone39;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone40;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone41;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone42;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone43;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone44;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone45;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone46;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone47;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone48;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone49;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone50;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone51;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone52;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone53;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone54;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone55;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone56;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone57;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone58;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone59;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone60;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone61;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone62;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone63;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone64;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone7;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone8;
				initonly ProjectionInfo ^Pulkovo19953DegreeGKZone9;
				initonly ProjectionInfo ^Pulkovo1995GKZone10;
				initonly ProjectionInfo ^Pulkovo1995GKZone10N;
				initonly ProjectionInfo ^Pulkovo1995GKZone11;
				initonly ProjectionInfo ^Pulkovo1995GKZone11N;
				initonly ProjectionInfo ^Pulkovo1995GKZone12;
				initonly ProjectionInfo ^Pulkovo1995GKZone12N;
				initonly ProjectionInfo ^Pulkovo1995GKZone13;
				initonly ProjectionInfo ^Pulkovo1995GKZone13N;
				initonly ProjectionInfo ^Pulkovo1995GKZone14;
				initonly ProjectionInfo ^Pulkovo1995GKZone14N;
				initonly ProjectionInfo ^Pulkovo1995GKZone15;
				initonly ProjectionInfo ^Pulkovo1995GKZone15N;
				initonly ProjectionInfo ^Pulkovo1995GKZone16;
				initonly ProjectionInfo ^Pulkovo1995GKZone16N;
				initonly ProjectionInfo ^Pulkovo1995GKZone17;
				initonly ProjectionInfo ^Pulkovo1995GKZone17N;
				initonly ProjectionInfo ^Pulkovo1995GKZone18;
				initonly ProjectionInfo ^Pulkovo1995GKZone18N;
				initonly ProjectionInfo ^Pulkovo1995GKZone19;
				initonly ProjectionInfo ^Pulkovo1995GKZone19N;
				initonly ProjectionInfo ^Pulkovo1995GKZone2;
				initonly ProjectionInfo ^Pulkovo1995GKZone20;
				initonly ProjectionInfo ^Pulkovo1995GKZone20N;
				initonly ProjectionInfo ^Pulkovo1995GKZone21;
				initonly ProjectionInfo ^Pulkovo1995GKZone21N;
				initonly ProjectionInfo ^Pulkovo1995GKZone22;
				initonly ProjectionInfo ^Pulkovo1995GKZone22N;
				initonly ProjectionInfo ^Pulkovo1995GKZone23;
				initonly ProjectionInfo ^Pulkovo1995GKZone23N;
				initonly ProjectionInfo ^Pulkovo1995GKZone24;
				initonly ProjectionInfo ^Pulkovo1995GKZone24N;
				initonly ProjectionInfo ^Pulkovo1995GKZone25;
				initonly ProjectionInfo ^Pulkovo1995GKZone25N;
				initonly ProjectionInfo ^Pulkovo1995GKZone26;
				initonly ProjectionInfo ^Pulkovo1995GKZone26N;
				initonly ProjectionInfo ^Pulkovo1995GKZone27;
				initonly ProjectionInfo ^Pulkovo1995GKZone27N;
				initonly ProjectionInfo ^Pulkovo1995GKZone28;
				initonly ProjectionInfo ^Pulkovo1995GKZone28N;
				initonly ProjectionInfo ^Pulkovo1995GKZone29;
				initonly ProjectionInfo ^Pulkovo1995GKZone29N;
				initonly ProjectionInfo ^Pulkovo1995GKZone2N;
				initonly ProjectionInfo ^Pulkovo1995GKZone3;
				initonly ProjectionInfo ^Pulkovo1995GKZone30;
				initonly ProjectionInfo ^Pulkovo1995GKZone30N;
				initonly ProjectionInfo ^Pulkovo1995GKZone31;
				initonly ProjectionInfo ^Pulkovo1995GKZone31N;
				initonly ProjectionInfo ^Pulkovo1995GKZone32;
				initonly ProjectionInfo ^Pulkovo1995GKZone32N;
				initonly ProjectionInfo ^Pulkovo1995GKZone3N;
				initonly ProjectionInfo ^Pulkovo1995GKZone4;
				initonly ProjectionInfo ^Pulkovo1995GKZone4N;
				initonly ProjectionInfo ^Pulkovo1995GKZone5;
				initonly ProjectionInfo ^Pulkovo1995GKZone5N;
				initonly ProjectionInfo ^Pulkovo1995GKZone6;
				initonly ProjectionInfo ^Pulkovo1995GKZone6N;
				initonly ProjectionInfo ^Pulkovo1995GKZone7;
				initonly ProjectionInfo ^Pulkovo1995GKZone7N;
				initonly ProjectionInfo ^Pulkovo1995GKZone8;
				initonly ProjectionInfo ^Pulkovo1995GKZone8N;
				initonly ProjectionInfo ^Pulkovo1995GKZone9;
				initonly ProjectionInfo ^Pulkovo1995GKZone9N;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of GaussKrugerPulkovo1995
				/// </summary>
				GaussKrugerPulkovo1995();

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
