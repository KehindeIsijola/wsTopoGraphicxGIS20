#pragma once

#include "../../IValueGrid.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class ShortRaster; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/23/2008 12:55:29 PM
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
	namespace Data
	{


		/// <summary>
		/// FloatBuffer
		/// </summary>
		private ref class ShortValueGrid : IValueGrid
		{
			#pragma region Private Variables

		private:
			ShortRaster ^_sourceRaster;
			int _topRow = 0;
			bool _updated = false;
			array<array<short>^> ^_rowBuffer;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new, completely empty datablock. 
			/// </summary>
		public:
			ShortValueGrid();

			/// <summary>
			/// Constructing an ObjectGrid this way assumes the values are not in ram and will
			/// simply buffer 3 rows.
			/// </summary>
			/// <param name="sourceRaster"></param>
			ShortValueGrid(ShortRaster ^sourceRaster);

			#pragma endregion

			#pragma region Methods




			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a value at the 0 row, 0 column index.
			/// </summary>
			/// <param name="row">The 0 based vertical row index from the top</param>
			/// <param name="column">The 0 based horizontal column index from the left</param>
			/// <returns>An object reference to the actual value in the data member.</returns>
			property double default[int, int]
			{
				double get(int row, int column);
				void set(int row, int column, double value);
			}

			/// <summary>
			/// This is just a boolean flag that is set to true when the values 
			/// are updated.  It is the responsibility of the user to set this
			/// value to false again when the situation warents it.
			/// </summary>
			property bool Updated
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			#pragma endregion


			// float to double
		private:
			double AsDouble(short val);

			// double to float
			short AsShort(double val);
		};
	}
}
