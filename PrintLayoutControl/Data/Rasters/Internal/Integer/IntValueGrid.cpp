#include "IntValueGrid.h"
#include "../../IntRaster.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		IntValueGrid::IntValueGrid(IntRaster ^sourceRaster)
		{
			_sourceRaster = sourceRaster;

			if (sourceRaster->IsInRam == true)
			{
				// we will just be forwarding requests to the data array
			}
			else
			{
				_rowBuffer = gcnew array<array<int>^>(3);
				_topRow = 0;
				for (int row = 0; row < 3; row++)
				{
					_rowBuffer[row] = _sourceRaster->ReadRow(row);
				}
			}

		}

		double IntValueGrid::default::get(int row, int column)
		{
			if (_sourceRaster->IsInRam)
			{
				return AsDouble(_sourceRaster->Data[row][column]);
			}
			else
			{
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

		}

		void IntValueGrid::default::set(int row, int column, double value)
		{
			_updated = true;
			if (_sourceRaster->IsInRam)
			{
				if (value > int::MaxValue)
				{
					_sourceRaster->Data[row][column] = int::MaxValue;
				}
				else if (value < int::MinValue)
				{
					 _sourceRaster->Data[row][column] = int::MinValue;
				}
				else
				{
					// This is slow so only do this when we have to.
					_sourceRaster->Data[row][column] = Convert::ToInt32(value);
				}
			}

		}

		bool IntValueGrid::Updated::get()
		{
			return _updated;
		}

		void IntValueGrid::Updated::set(bool value)
		{
			_updated = value;
		}

		double IntValueGrid::AsDouble(int val)
		{
			if (val == _sourceRaster->IntNoDataValue) // to be consistent with float implementation.
			{
				return _sourceRaster->NoDataValue;
			}
			return safe_cast<double>(val);
		}

		int IntValueGrid::AsInteger(double val)
		{
			if (val == _sourceRaster->NoDataValue)
			{
				return _sourceRaster->IntNoDataValue;
			}
			if (val > safe_cast<double>(int::MaxValue))
			{
				return int::MaxValue;
			}
			if (val < safe_cast<double>(int::MinValue))
			{
				return int::MinValue;
			}
			return Convert::ToInt32(val);
		}
	}
}
