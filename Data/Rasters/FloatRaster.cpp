#include "FloatRaster.h"
#include "Internal/Float/FloatRasterList.h"
#include "RasterBounds.h"
#include "Internal/Float/FloatValueGrid.h"
#include "RCIndex.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		FloatRaster::FloatRaster()
		{
			DataType = float::typeid;

		}

		FloatRaster::FloatRaster(int numRows, int numColumns)
		{
			DataType = float::typeid;
			if (numRows * numColumns > 64000000)
			{
				throw gcnew ApplicationException(MessageStrings::RasterTooLarge);
			}
			Raster::NumRows = numRows;
			Raster::NumColumns = numColumns;
			Raster::IsInRam = true;
			Initialize();
		}

		void FloatRaster::Initialize()
		{
			StartRow = 0;
			EndRow = NumRows - 1;
			StartColumn = 0;
			EndColumn = NumColumns - 1;
			NumColumnsInFile = NumColumns;
			NumRowsInFile = NumRows;

			// Just set the cell size to one
			Bounds = gcnew RasterBounds(NumRows, NumColumns, gcnew array<double>{0.5, 1.0, 0.0, NumRows - .5, 0.0, -1.0});

			NumValueCells = 0;
			_floatNoDataValue = int::MinValue; // sets the no-data value to the minimum value for the specified type.
			if (IsInRam)
			{
				Data = gcnew array<array<float>^>(NumRows);
				for (int row = 0; row < NumRows; row++)
				{
					Data[row] = gcnew array<float>(NumColumns);
				}
			}
			Value = gcnew FloatValueGrid(this);
			_floatNoDataValue = float::MinValue; // Sets it to the appropriate minimum for the int datatype
		}

		FloatRaster ^FloatRaster::Copy()
		{
			FloatRaster ^copy = dynamic_cast<FloatRaster^>(MemberwiseClone());
			if (copy == nullptr)
			{
				return nullptr;
			}
			copy->Bounds = Bounds->Copy();
			copy->Data = gcnew array<array<float>^>(NumRows);
			for (int row = 0; row < NumRows; row++)
			{
				copy->Data[row] = gcnew array<float>(NumColumns);
				for (int col = 0; col < NumColumns; col++)
				{
					copy->Data[row][col] = Data[row][col];
				}
			}
			copy->Value = gcnew FloatValueGrid(copy);
			copy->Bands = gcnew FloatRasterList();
			for each (FloatRaster ^band in _bands)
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

		IRaster ^FloatRaster::IRaster_Copy()
		{
			return Copy();
		}

		IRaster ^FloatRaster::CopyWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool copyValues, bool inRam)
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



			FloatRaster ^result = gcnew FloatRaster(numRows, numCols);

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


			result->Value = gcnew FloatValueGrid(result);
			return result;

		}

		void FloatRaster::GetStatistics()
		{
			if (IsInRam == false || this->IsFullyWindowed() == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}
			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::CalculatingStatistics, NumRows);

			float min = float::MaxValue;
			float max = float::MinValue;

			double total = 0;
			double sqrTotal = 0;
			int count = 0;

			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					float val = Data[row][col];

					if (val.CompareTo(_floatNoDataValue) != 0)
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
			StdDeviation = safe_cast<float>(Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells)));
			pm->Reset();
		}

		List<float> ^FloatRaster::GetUniqueFloatValues()
		{
			List<float> ^floatList = gcnew List<float>();
			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					float val = Data[row][col];
					if (floatList->Contains(val) == false)
					{
						floatList->Add(val);
					}
				}
			}
			return floatList;
		}

		List<float> ^FloatRaster::GetUniqueFloatValues(int maxCount, [System::Runtime::InteropServices::Out] bool %overMaxCount)
		{
			overMaxCount = false;
			List<float> ^floatList = gcnew List<float>();
			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					float val = Data[row][col];
					if (floatList->Contains(val) == false)
					{
						floatList->Add(val);
						if (floatList->Count > maxCount)
						{
							overMaxCount = true;
							return floatList;
						}
					}
				}
			}
			return floatList;
		}

		IRaster ^FloatRaster::GetWindow(int startRow, int endRow, int startColumn, int endColumn, bool inRam)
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
			FloatRaster ^result = gcnew FloatRaster();
			result->Filename = Filename;
			result->Projection = Projection;
			result->DataType = float::typeid;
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

			result->Value = gcnew FloatValueGrid(result);
			return result;
		}

		void FloatRaster::GetWindowStatistics()
		{
			if (IsInRam == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}


			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, "Calculating Statistics.", NumRows);


			double total = 0;
			double sqrTotal = 0;
			int count = 0;
			float min = float::MaxValue;
			float max = float::MinValue;

			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					float val = Data[row][col];
					if (val != _floatNoDataValue)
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
			StdDeviation = safe_cast<float>(Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells)));
			Value->Updated = false;
		}

		float FloatRaster::GetNearestIntValue(double x, double y)
		{
			RcIndex position = this->ProjToCell(x, y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return _floatNoDataValue;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return _floatNoDataValue;
			}
			return Data[position.Row][position.Column];

		}

		float FloatRaster::GetNearestIntValue(Coordinate ^location)
		{
			RcIndex position = this->ProjToCell(location->X, location->Y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return _floatNoDataValue;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return _floatNoDataValue;
			}
			return Data[position.Row][position.Column];

		}

		array<float> ^FloatRaster::ReadRow(int row)
		{
			throw gcnew NotImplementedException(MessageStrings::NotImplemented);
		}

		void FloatRaster::SetNearestIntValue(double x, double y, float value)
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

		void FloatRaster::SetNearestIntValue(Coordinate ^location, float value)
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

		void FloatRaster::WriteValue(int row, int column, float value)
		{
			throw gcnew NotImplementedException(MessageStrings::NotImplemented);
		}

		IList<IRaster^> ^FloatRaster::Bands::get()
		{
			return _bands;
		}

		void FloatRaster::Bands::set(IList<IRaster^> ^value)
		{
			FloatRasterList ^tmp = dynamic_cast<FloatRasterList^>(value);
			if (tmp == nullptr && value != nullptr)
			{
				_bands = gcnew FloatRasterList();
				for each (FloatRaster ^s in value)
				{
					_bands->Add(s);
				}
				return;
			}
			_bands = tmp;
		}

		IList<FloatRaster^> ^FloatRaster::IntBands::get()
		{
			return _bands;
		}

		void FloatRaster::IntBands::set(IList<FloatRaster^> ^value)
		{
			FloatRasterList ^tmp = dynamic_cast<FloatRasterList^>(value);
			if (tmp == nullptr && value != nullptr)
			{
				_bands = gcnew FloatRasterList();
				for each (FloatRaster ^s in value)
				{
					_bands->Add(s);
				}
				return;
			}
			_bands = tmp;
		}

		float FloatRaster::FloatNoDataValue::get()
		{
			return _floatNoDataValue;
		}

		void FloatRaster::FloatNoDataValue::set(float value)
		{
			_floatNoDataValue = value;
		}

		double FloatRaster::NoDataValue::get()
		{
			return _floatNoDataValue;
		}

		void FloatRaster::NoDataValue::set(double value)
		{
			if (value > float::MaxValue)
			{
				_floatNoDataValue = float::MaxValue;
			}
			else if (value < float::MinValue)
			{
				_floatNoDataValue = float::MinValue;
			}
			else
			{
				_floatNoDataValue = Convert::ToSingle(value);
			}


		}
	}
}
