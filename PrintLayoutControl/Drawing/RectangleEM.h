#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/7/2009 5:56:39 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System::Drawing;
using namespace System::Runtime::CompilerServices;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// RectangleEM
		/// </summary>
		[ExtensionAttribute]
		public ref class RectangleEM sealed abstract
		{

			#pragma region Methods

			/// <summary>
			/// Calculates the intersection by casting the floating point values to integer values.
			/// </summary>
			/// <param name="self">This rectangle</param>
			/// <param name="other">The floating point rectangle to calculate against</param>
			/// <returns></returns>
		public:
			[ExtensionAttribute]
			static bool IntersectsWith(Rectangle ^self, RectangleF ^other);



			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
