#pragma once

using namespace System;

#include "../FeatureSymbolizerEventArgs.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/20/2009 3:17:36 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PointSymbolizerEventArgs
		/// </summary>
		public ref class PointSymbolizerEventArgs : FeatureSymbolizerEventArgs
		{
			#pragma region Private Variables



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointSymbolizerEventArgs
			/// </summary>
		public:
			PointSymbolizerEventArgs(IPointSymbolizer ^symbolizer);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets the symbolizer cast as an IPointSymbolizer
			/// </summary>
			property IPointSymbolizer ^Symbolizer
			{
				IPointSymbolizer ^get() new;
			protected:
				void set(IPointSymbolizer ^value) new;
			}

			#pragma endregion



		};
	}
}
