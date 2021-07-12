#pragma once

#include "../../IValueGrid.h"
#include "../../Raster.h"
#include "Raster.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/23/2008 11:54:00 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// IntBuffer
		/// </summary>
		generic<typename T> where T:IEquatable<T>, IComparable<T>, IConvertible
		private ref class ValueGrid : IValueGrid
		{



			#pragma region Private Variables

		private:
			initonly Raster<T> ^_sourceRaster;
			initonly int _topRow;
			bool _updated = false;
			initonly array<array<T>^> ^_rowBuffer;

			#pragma endregion

			#pragma region Constructors



			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// Constructing an ObjectGrid this way assumes the values are not in ram and will
			/// simply buffer 3 rows.
			/// </summary>
			/// <param name="sourceRaster"></param>
		public:
			ValueGrid(Raster<T> ^sourceRaster)
			{
				_sourceRaster = sourceRaster;

				if (sourceRaster->IsInRam)
				{
					// we will just be forwarding requests to the data array
				}
				else
				{
					_rowBuffer = gcnew array<array<T>^>(3);
					_topRow = 0;
					//for (int row = 0; row < 3; row++)
					//{
					//    _rowBuffer[row] = _sourceRaster.ReadRow(row);   
					//}
				}

			}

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
				double get(int row, int column)
				{
					if (_sourceRaster->IsInRam)
					{
						return AsDouble(_sourceRaster->Data[row][column]);
					}
					int shift = row - _topRow;
					if (shift >= 0 && shift < 3)
					{
						// the value is in a row buffer
						return AsDouble(_rowBuffer[row - _topRow][column]);
					}
					// the value was not found in the buffer.  If the value is below the row buffer, load the new row as the bottom row.
					if (shift == 3)
					{
						_rowBuffer[0] = _rowBuffer[1];
						_rowBuffer[1] = _rowBuffer[2];
						_rowBuffer[2] = _sourceRaster->ReadRow(row);
						return AsDouble(_rowBuffer[2][column]);
					}
					if (shift == 4)
					{
						_rowBuffer[0] = _rowBuffer[2];
						_rowBuffer[1] = _sourceRaster->ReadRow(row - 1);
						_rowBuffer[2] = _sourceRaster->ReadRow(row);
						return AsDouble(_rowBuffer[2][column]);
					}
					if (shift > 4)
					{
						_rowBuffer[0] = _sourceRaster->ReadRow(row - 2);
						_rowBuffer[1] = _sourceRaster->ReadRow(row - 1);
						_rowBuffer[2] = _sourceRaster->ReadRow(row);
						return AsDouble(_rowBuffer[2][column]);
					}
					if (shift == -1)
					{
						_rowBuffer[0] = _sourceRaster->ReadRow(row);
						_rowBuffer[1] = _rowBuffer[0];
						_rowBuffer[2] = _rowBuffer[1];
						return AsDouble(_rowBuffer[0][column]);

					}
					if (shift == -2)
					{
						_rowBuffer[0] = _sourceRaster->ReadRow(row);
						_rowBuffer[1] = _sourceRaster->ReadRow(row + 1);
						_rowBuffer[2] = _rowBuffer[0];
						return AsDouble(_rowBuffer[0][column]);
					}
					if (shift < -2)
					{
						_rowBuffer[0] = _sourceRaster->ReadRow(row);
						_rowBuffer[1] = _sourceRaster->ReadRow(row + 1);
						_rowBuffer[2] = _sourceRaster->ReadRow(row + 2);
						return AsDouble(_rowBuffer[0][column]);
					}
					// this should never happen
					throw gcnew ApplicationException(MessageStrings::IndexingErrorIn_S->Replace("%S", "Raster.Value[" + row + ", " + column + "]"));
				}
				void set(int row, int column, double value)
				{
					_updated = true;
					if (!_sourceRaster->IsInRam)
					{
						return;
					}
					if (value > int::MaxValue)
					{
						_sourceRaster->Data[row][column] = Global::MaximumValue<T>();
					}
					else if (value < int::MinValue)
					{
						_sourceRaster->Data[row][column] = Global::MinimumValue<T>();
					}
					else
					{
						// This is slow so only do this when we have to.
						_sourceRaster->Data[row][column] = Global::ConvertT<T>(value);
					}
				}
			}



			/// <summary>
			/// This is just a boolean flag that is set to true when the values 
			/// are updated.  It is the responsibility of the user to set this
			/// value to false again when the situation warents it.
			/// </summary>
			property bool Updated
			{
				virtual bool get() sealed
				{
					return _updated;
				}
				virtual void set(bool value) sealed
				{
					_updated = value;
				}
			}

			#pragma endregion

			// float to double
		private:
			double AsDouble(T val)
			{
				return val.ToDouble(nullptr).Equals(_sourceRaster->NoDataValue) ? _sourceRaster->NoDataValue : val.ToDouble(nullptr);
			}
		};
	}
}
