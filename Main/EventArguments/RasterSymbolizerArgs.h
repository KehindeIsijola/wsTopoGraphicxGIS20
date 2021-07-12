#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description: The core library for the TopoGraphicxGIS6.0 project.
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/28/2008 9:46:04 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// RasterSymbolizerArgs
		/// </summary>
		public ref class RasterSymbolizerArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			IRasterSymbolizer ^_rasterSymbolizer;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of RasterSymbolizerArgs
			/// </summary>
		public:
			RasterSymbolizerArgs(IRasterSymbolizer ^rasterSymbolizer);

			#pragma endregion



			#pragma region Properties

			/// <summary>
			/// Gets the RasterSymbolizer that is involved in this event.
			/// </summary>
			property IRasterSymbolizer ^RasterSymbolizer
			{
				IRasterSymbolizer ^get();
			protected:
				void set(IRasterSymbolizer ^value);
			}


			#pragma endregion



		};
	}
}
