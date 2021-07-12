#include "DoubleRaster.h"
#include "Internal/Double/DoubleRasterList.h"
#include "RasterBounds.h"
#include "Internal/Double/DoubleValueGrid.h"
#include "RCIndex.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		DoubleRaster::DoubleRaster()
		{
			Raster::DataType = double::typeid;
		}

		DoubleRaster::DoubleRaster(int numRows, int numColumns)
		{
			Raster::DataType = double::typeid;
			if (numRows * numColumns > 64000000)
			{
				throw gcnew ApplicationException(MessageStrings::RasterTooLarge);
			}
			Raster::NumRows = numRows;
			Raster::NumColumns = numColumns;
			Raster::IsInRam = true;
			Initialize();
		}

		void DoubleRaster::Initialize()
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
			NoDataValue = int::MinValue; // sets the no-data value to the minimum value for the specified type.
			if (IsInRam)
			{
				Data = gcnew array<array<double>^>(NumRows);
				for (int row = 0; row < NumRows; row++)
				{
					Data[row] = gcnew array<double>(NumColumns);
				}
			}
			Value = gcnew DoubleValueGrid(this);
			_doubleNoDataValue = double::MinValue; // Sets it to the appropriate minimum for the int datatype
		}

		DoubleRaster ^DoubleRaster::Copy()
		{
			DoubleRaster ^copy = dynamic_cast<DoubleRaster^>(MemberwiseClone());
			if (copy == nullptr)
			{
				return nullptr;
			}
			copy->Bounds = Bounds->Copy();
			copy->Data = gcnew array<array<double>^>(NumRows);
			for (int row = 0; row < NumRows; row++)
			{
				copy->Data[row] = gcnew array<double>(NumColumns);
				for (int col = 0; col < NumColumns; col++)
				{
					copy->Data[row][col] = Data[row][col];
				}
			}
			copy->Value = gcnew DoubleValueGrid(copy);
			copy->Bands = gcnew DoubleRasterList();
			for each (DoubleRaster ^band in _bands)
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

		IRaster ^DoubleRaster::IRaster_Copy()
		{
			return Copy();
		}

		IRaster ^DoubleRaster::CopyWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool copyValues, bool inRam)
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

			DoubleRaster ^result = gcnew DoubleRaster(numRows, numCols);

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


			result->Value = gcnew DoubleValueGrid(result);
			return result;

		}

		void DoubleRaster::GetStatistics()
		{
			if (IsInRam == false || this->IsFullyWindowed() == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}
			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::CalculatingStatistics, NumRows);

			double min = double::MaxValue;
			double max = double::MinValue;

			double total = 0;
			double sqrTotal = 0;
			int count = 0;

			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					double val = Data[row][col];

					if (val != _doubleNoDataValue)
					{
						if (val > max)
						{
							max = val;
						}
						if (val < min)
						{
							min = val;
						}

						total += val;
						sqrTotal += val * val;
						count++;
					}
				}
				pm->CurrentValue = row;
			}
			Minimum = min;
			Maximum = max;
			NumValueCells = count;
			StdDeviation = Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells));
			pm->Reset();
		}

		IRaster ^DoubleRaster::GetWindow(int startRow, int endRow, int startColumn, int endColumn, bool inRam)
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
			DoubleRaster ^result = gcnew DoubleRaster();
			result->Filename = Filename;
			result->Projection = Projection;
			result->DataType = double::typeid;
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

			result->Value = gcnew DoubleValueGrid(result);
			return result;
		}

		void DoubleRaster::GetWindowStatistics()
		{
			if (IsInRam == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}


			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, "Calculating Statistics.", NumRows);


			double total = 0;
			double sqrTotal = 0;
			int count = 0;
			double min = double::MaxValue;
			double max = double::MinValue;

			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					double val = Data[row][col];
					if (val != _doubleNoDataValue)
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
			StdDeviation = Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells));
			Value->Updated = false;
		}

		double DoubleRaster::GetNearestIntValue(double x, double y)
		{
			RcIndex position = this->ProjToCell(x, y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return _doubleNoDataValue;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return _doubleNoDataValue;
			}
			return Data[position.Row][position.Column];

		}

		double DoubleRaster::GetNearestIntValue(Coordinate ^location)
		{
			RcIndex position = this->ProjToCell(location->X, location->Y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return _doubleNoDataValue;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return _doubleNoDataValue;
			}
			return Data[position.Row][position.Column];

		}

		array<double> ^DoubleRaster::ReadRow(int row)
		{
			throw gcnew NotImplementedException(MessageStrings::NotImplemented);
		}

		void DoubleRaster::SetNearestIntValue(double x, double y, float value)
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

		void DoubleRaster::SetNearestIntValue(Coordinate ^location, double value)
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

		void DoubleRaster::WriteValue(int row, int column, double value)
		{
			throw gcnew NotImplementedException(MessageStrings::NotImplemented);
		}

		IList<IRaster^> ^DoubleRaster::Bands::get()
		{
			return _bands;
		}

		void DoubleRaster::Bands::set(IList<IRaster^> ^value)
		{
			DoubleRasterList ^tmp = dynamic_cast<DoubleRasterList^>(value);
			if (tmp == nullptr && value != nullptr)
			{
				_bands = gcnew DoubleRasterList();
				for each (DoubleRaster ^s in value)
				{
					_bands->Add(s);
				}
				return;
			}
			_bands = tmp;
		}

		IList<DoubleRaster^> ^DoubleRaster::DoubleBands::get()
		{
			return _bands;
		}

		void DoubleRaster::DoubleBands::set(IList<DoubleRaster^> ^value)
		{
			DoubleRasterList ^tmp = dynamic_cast<DoubleRasterList^>(value);
			if (tmp == nullptr && value != nullptr)
			{
				_bands = gcnew DoubleRasterList();
				for each (DoubleRaster ^s in value)
				{
					_bands->Add(s);
				}
				return;
			}
			_bands = nullptr;
		}

		double DoubleRaster::DoubleNoDataValue::get()
		{
			return _doubleNoDataValue;
		}

		void DoubleRaster::DoubleNoDataValue::set(double value)
		{
			_doubleNoDataValue = value;
		}

		double DoubleRaster::NoDataValue::get()
		{
			return _doubleNoDataValue;
		}

		void DoubleRaster::NoDataValue::set(double value)
		{
			_doubleNoDataValue = value;
		}
	}
}
