#include "ShortValueGrid.h"
#include "../../ShortRaster.h"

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

		ShortValueGrid::ShortValueGrid()
		{

		}

		ShortValueGrid::ShortValueGrid(ShortRaster ^sourceRaster)
		{
			_sourceRaster = sourceRaster;

			if (sourceRaster->IsInRam == true)
			{
				// we will just be forwarding requests to the data array
			}
			else
			{
				_rowBuffer = gcnew array<array<short>^>(3);
				_topRow = 0;
				for (int row = 0; row < 3; row++)
				{
					_rowBuffer[row] = _sourceRaster->ReadRow(row);
				}
			}

		}

		double ShortValueGrid::default::get(int row, int column)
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

		void ShortValueGrid::default::set(int row, int column, double value)
		{
			_updated = true;
			if (_sourceRaster->IsInRam)
			{
				_sourceRaster->Data[row][column] = AsShort(value);

			}
			else
			{
				_sourceRaster->WriteValue(row, column, AsShort(value));
			}
		}

		bool ShortValueGrid::Updated::get()
		{
			return _updated;
		}

		void ShortValueGrid::Updated::set(bool value)
		{
			_updated = value;
		}

		double ShortValueGrid::AsDouble(short val)
		{
			if (val == _sourceRaster->ShortNoDataValue) // to be consistent with float implementation.
			{
				return _sourceRaster->NoDataValue;
			}
			return safe_cast<double>(val);
		}

		short ShortValueGrid::AsShort(double val)
		{
			if (val == _sourceRaster->NoDataValue)
			{
				return _sourceRaster->ShortNoDataValue;
			}
			if (val > safe_cast<double>(short::MaxValue))
			{
				return short::MaxValue;
			}
			if (val < safe_cast<double>(short::MinValue))
			{
				return short::MinValue;
			}
			return Convert::ToInt16(val);
		}
	}
}
