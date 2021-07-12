#include "ShortRaster.h"
#include "Internal/Short/ShortRasterList.h"
#include "RasterBounds.h"
#include "Internal/Short/ShortValueGrid.h"
#include "RCIndex.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		ShortRaster::ShortRaster()
		{
			Raster::DataType = short::typeid;

		}

		ShortRaster::ShortRaster(int numRows, int numColumns)
		{
			Raster::DataType = short::typeid;
			if (numRows * numColumns > 64000000)
			{
				throw gcnew ApplicationException(MessageStrings::RasterTooLarge);
			}
			Raster::NumRows = numRows;
			Raster::NumColumns = numColumns;
			Raster::IsInRam = true;
			Initialize();
		}

		void ShortRaster::Initialize()
		{
			StartRow = 0;
			EndRow = NumRows - 1;
			StartColumn = 0;
			EndColumn = NumColumns - 1;
			NumColumnsInFile = NumColumns;
			NumRowsInFile = NumRows;

			// Just set the cell size to one
			Bounds = gcnew RasterBounds(NumRows, NumColumns, gcnew array<double> {0.5, 1.0, 0.0, NumRows - .5, 0.0, -1.0});
			NumValueCells = 0;
			NoDataValue = short::MinValue; // sets the no-data value to the minimum value for the specified type.
			if (IsInRam)
			{
				Data = gcnew array<array<short>^>(NumRows);
				for (short row = 0; row < NumRows; row++)
				{
					Data[row] = gcnew array<short>(NumColumns);
				}
			}
			Value = gcnew ShortValueGrid(this);
			_shortNoDataValue = short::MinValue; // Sets it to the appropriate minimum for the int datatype
		}

		ShortRaster ^ShortRaster::Copy()
		{
			ShortRaster ^copy = dynamic_cast<ShortRaster^>(MemberwiseClone());
			if (copy == nullptr)
			{
				return nullptr;
			}
			copy->Bounds = Bounds->Copy();
			copy->Data = gcnew array<array<short>^>(NumRows);
			for (int row = 0; row < NumRows; row++)
			{
				copy->Data[row] = gcnew array<short>(NumColumns);
				for (int col = 0; col < NumColumns; col++)
				{
					copy->Data[row][col] = Data[row][col];
				}
			}
			copy->Value = gcnew ShortValueGrid(copy);
			copy->Bands = gcnew ShortRasterList();
			for each (ShortRaster ^band in _bands)
			{
				if (band != this)
				{
					copy->Bands->Add(band->Copy());
				}
				else
				{
					copy->Bands->Add(copy);
				}
			}
			return copy;

		}

		IRaster ^ShortRaster::IRaster_Copy()
		{
			return Copy();
		}

		IRaster ^ShortRaster::CopyWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool copyValues, bool inRam)
		{
			if (inRam == false || (endColumn - startColumn + 1) * (endRow - startRow + 1) > 64000000)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}
			if (IsInRam == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}
			int numCols = endColumn - startColumn + 1;
			int numRows = endRow - startRow + 1;



			ShortRaster ^result = gcnew ShortRaster(numRows, numCols);

			result->Projection = Projection;

			// The affine coefficients defining the world file are the same except that they are translated over.  Only the position of the
			// upper left corner changes.  Everything else is the same as the previous raster.

			// X = [0] + [1] * column + [2] * row;
			// Y = [3] + [4] * column + [5] * row;
			result->Bounds = gcnew RasterBounds(result->NumRows, result->NumColumns, gcnew array<double>(6));
			result->Bounds->AffineCoefficients[0] = Bounds->AffineCoefficients[0] + Bounds->AffineCoefficients[1] * startColumn + Bounds->AffineCoefficients[2] * startRow;
			result->Bounds->AffineCoefficients[1] = Bounds->AffineCoefficients[1];
			result->Bounds->AffineCoefficients[2] = Bounds->AffineCoefficients[2];
			result->Bounds->AffineCoefficients[3] = Bounds->AffineCoefficients[3] + Bounds->AffineCoefficients[4] * startColumn + Bounds->AffineCoefficients[5] * startRow;
			result->Bounds->AffineCoefficients[4] = Bounds->AffineCoefficients[4];
			result->Bounds->AffineCoefficients[5] = Bounds->AffineCoefficients[5];


			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::CopyingValues, numRows);
			// copy values directly using both data structures
			for (int row = 0; row < numRows; row++)
			{
				for (int col = 0; col < numCols; col++)
				{
					result->Data[row][col] = Data[startRow + row][startColumn + col];
				}
				pm->CurrentValue = row;
			}
			pm->Reset();


			result->Value = gcnew ShortValueGrid(result);
			return result;

		}

		void ShortRaster::GetStatistics()
		{
			if (IsInRam == false || this->IsFullyWindowed() == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}
			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::CalculatingStatistics, NumRows);

			short min = short::MaxValue;
			short max = short::MinValue;

			double total = 0;
			double sqrTotal = 0;
			int count = 0;

			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					short val = Data[row][col];

					if (val.CompareTo(_shortNoDataValue) != 0)
					{
						if (val.CompareTo(max) > 0)
						{
							max = val;
						}
						if (val.CompareTo(min) < 0)
						{
							min = val;
						}
						double dblVal = val;
						total += dblVal;
						sqrTotal += dblVal * dblVal;
						count++;
					}
				}
				pm->CurrentValue = row;
			}
			Minimum = min;
			Maximum = max;
			NumValueCells = count;
			StdDeviation = safe_cast<short>(Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells)));
			pm->Reset();
		}

		IRaster ^ShortRaster::GetWindow(int startRow, int endRow, int startColumn, int endColumn, bool inRam)
		{
			if (IsInRam == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}
			if (startRow < StartRow || endRow > EndRow || StartColumn < startColumn || EndColumn > endColumn)
			{
				// the requested extents are outside of the extents that have been windowed into ram.  File Handling is required.
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}

			int numCols = endColumn - startColumn + 1;
			int numRows = endRow - startRow + 1;
			ShortRaster ^result = gcnew ShortRaster(numRows, numCols);
			result->Filename = Filename;
			result->Projection = Projection;
			result->DataType = short::typeid;
			result->NumRows = numRows;
			result->NumColumns = numCols;
			result->NumRowsInFile = NumRowsInFile;
			result->NumColumnsInFile = NumColumnsInFile;
			result->NoDataValue = NoDataValue;
			result->StartColumn = startColumn;
			result->StartRow = startRow;
			result->EndColumn = endColumn;
			result->EndRow = EndRow;
			result->FileType = FileType;

			// Reposition the new "raster" so that it matches the specified window, not the whole raster
			// X = [0] + [1] * column + [2] * row;
			// Y = [3] + [4] * column + [5] * row;
			result->Bounds = gcnew RasterBounds(result->NumRows, result->NumColumns, gcnew array<double>(6));
			result->Bounds->AffineCoefficients[0] = Bounds->AffineCoefficients[0] + Bounds->AffineCoefficients[1] * startColumn + Bounds->AffineCoefficients[2] * startRow;
			result->Bounds->AffineCoefficients[1] = Bounds->AffineCoefficients[1];
			result->Bounds->AffineCoefficients[2] = Bounds->AffineCoefficients[2];
			result->Bounds->AffineCoefficients[3] = Bounds->AffineCoefficients[3] + Bounds->AffineCoefficients[4] * startColumn + Bounds->AffineCoefficients[5] * startRow;
			result->Bounds->AffineCoefficients[4] = Bounds->AffineCoefficients[4];
			result->Bounds->AffineCoefficients[5] = Bounds->AffineCoefficients[5];



			// Now we can copy any values currently in memory.


			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::CopyingValues, endRow);
			pm->StartValue = startRow;
			// copy values directly using both data structures
			for (int row = 0; row < numRows; row++)
			{
				for (int col = 0; col < numCols; col++)
				{
					result->Data[row][col] = Data[startRow + row][startColumn + col];
				}
				pm->CurrentValue = row;
			}
			pm->Reset();

			result->Value = gcnew ShortValueGrid(result);
			return result;
		}

		void ShortRaster::GetWindowStatistics()
		{
			if (IsInRam == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}


			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, "Calculating Statistics.", NumRows);


			double total = 0;
			double sqrTotal = 0;
			int count = 0;
			short min = short::MaxValue;
			short max = short::MinValue;

			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					short val = Data[row][col];
					if (val != _shortNoDataValue)
					{
						if (val > max)
						{
							max = val;
						}
						if (val < min)
						{
							min = val;
						}
						double dblVal = val;
						total += dblVal;
						sqrTotal += dblVal * dblVal;
						count++;
					}
				}
				pm->CurrentValue = row;
			}
			Minimum = min;
			Maximum = max;
			NumValueCells = count;
			StdDeviation = safe_cast<short>(Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells)));
			Value->Updated = false;
		}

		int ShortRaster::GetNearestIntValue(double x, double y)
		{
			RcIndex position = this->ProjToCell(x, y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return _shortNoDataValue;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return _shortNoDataValue;
			}
			return Data[position.Row][position.Column];

		}

		int ShortRaster::GetNearestIntValue(Coordinate ^location)
		{
			RcIndex position = this->ProjToCell(location->X, location->Y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return _shortNoDataValue;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return _shortNoDataValue;
			}
			return Data[position.Row][position.Column];

		}

		array<short> ^ShortRaster::ReadRow(int row)
		{
			throw gcnew NotImplementedException(MessageStrings::NotImplemented);
		}

		void ShortRaster::SetNearestIntValue(double x, double y, short value)
		{
			RcIndex position = this->ProjToCell(x, y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return;
			}
			Data[position.Row][position.Column] = value;
		}

		void ShortRaster::SetNearestIntValue(Coordinate ^location, short value)
		{
			RcIndex position = this->ProjToCell(location->X, location->Y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return;
			}
			Data[position.Row][position.Column] = value;
		}

		void ShortRaster::WriteValue(int row, int column, short value)
		{
			throw gcnew NotImplementedException(MessageStrings::NotImplemented);
		}

		IList<IRaster^> ^ShortRaster::Bands::get()
		{
			return _bands;
		}

		void ShortRaster::Bands::set(IList<IRaster^> ^value)
		{
			ShortRasterList ^tmp = dynamic_cast<ShortRasterList^>(value);
			if (tmp == nullptr && value != nullptr)
			{
				_bands = gcnew ShortRasterList();
				for each (ShortRaster ^s in value)
				{
					_bands->Add(s);
				}
				return;
			}
			_bands = tmp;
		}

		IList<ShortRaster^> ^ShortRaster::IntBands::get()
		{
			return _bands;
		}

		void ShortRaster::IntBands::set(IList<ShortRaster^> ^value)
		{
			ShortRasterList ^tmp = dynamic_cast<ShortRasterList^>(value);
			if (tmp == nullptr && value != nullptr)
			{
				_bands = gcnew ShortRasterList();
				for each (ShortRaster ^s in value)
				{
					_bands->Add(s);
				}
				return;
			}
			_bands = tmp;
		}

		short ShortRaster::ShortNoDataValue::get()
		{
			return _shortNoDataValue;
		}

		void ShortRaster::ShortNoDataValue::set(short value)
		{
			_shortNoDataValue = value;
		}

		double ShortRaster::NoDataValue::get()
		{
			return _shortNoDataValue;
		}

		void ShortRaster::NoDataValue::set(double value)
		{
			if (value > short::MaxValue)
			{
				_shortNoDataValue = short::MaxValue;
			}
			else if (value < short::MinValue)
			{
				_shortNoDataValue = short::MinValue;
			}
			else
			{
				_shortNoDataValue = Convert::ToInt16(value);
			}

		}
	}
}
