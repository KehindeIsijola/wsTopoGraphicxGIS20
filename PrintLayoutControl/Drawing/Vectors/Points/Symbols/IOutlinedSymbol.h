#pragma once

using namespace System;

#include "IOutlined.h"
#include "ISymbol.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/13/2009 3:05:48 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IOutlinedSymbol
		/// </summary>
		public interface class IOutlinedSymbol : ISymbol, IOutlined
		{

			#pragma region Methods



			/// <summary>
			/// Copies only the use outline, outline width and outline color properties from the specified symbol.
			/// </summary>
			/// <param name="symbol">The symbol to copy from.</param>
			void CopyOutline(IOutlinedSymbol ^symbol);


			#pragma endregion




		};
	}
}
