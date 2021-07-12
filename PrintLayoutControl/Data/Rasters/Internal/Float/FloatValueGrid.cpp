#include "FloatValueGrid.h"
#include "../../FloatRaster.h"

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

		FloatValueGrid::FloatValueGrid()
		{

		}

		FloatValueGrid::FloatValueGrid(FloatRaster ^sourceRaster)
		{
			_sourceRaster = sourceRaster;

			if (sourceRaster->IsInRam == true)
			{
				// we will just be forwarding requests to the data array
			}
			else
			{
				_rowBuffer = gcnew array<array<float>^>(3);
				_topRow = 0;
				for (int row = 0; row < 3; row++)
				{
					_rowBuffer[row] = _sourceRaster->ReadRow(row);
				}
			}

		}

		double FloatValueGrid::AsDouble(float val)
		{
			if (val == _sourceRaster->FloatNoDataValue) // to handle noise when converting from float to double
			{
				return _sourceRaster->NoDataValue;
			}
			return safe_cast<double>(val);
		}

		float FloatValueGrid::AsFloat(double val)
		{
			if (val == _sourceRaster->NoDataValue)
			{
				return _sourceRaster->FloatNoDataValue;
			}
			if (val > safe_cast<double>(float::MaxValue))
			{
				return float::MaxValue;
			}
			if (val < safe_cast<double>(float::MinValue))
			{
				return float::MinValue;
			}
			return Convert::ToSingle(val);
		}

		double FloatValueGrid::default::get(int row, int column)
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

		void FloatValueGrid::default::set(int row, int column, double value)
		{
			_updated = true;
			if (_sourceRaster->IsInRam)
			{
				_sourceRaster->Data[row][column] = AsFloat(value);
			}
			else
			{
				_sourceRaster->WriteValue(row, column, AsFloat(value));

			}
		}

		bool FloatValueGrid::Updated::get()
		{
			return _updated;
		}

		void FloatValueGrid::Updated::set(bool value)
		{
			_updated = value;
		}
	}
}
