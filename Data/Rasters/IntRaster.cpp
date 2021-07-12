#include "IntRaster.h"
#include "Internal/Integer/IntRasterList.h"
#include "RasterBounds.h"
#include "Internal/Integer/IntValueGrid.h"
#include "Smoother.h"
#include "RCIndex.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Drawing;
using namespace System::Drawing::Imaging;
using namespace System::Runtime::InteropServices;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		IntRaster::IntRaster()
		{
			DataType = int::typeid;
			Raster::Bounds = gcnew RasterBounds(Raster::NumRows, Raster::NumColumns, gcnew array<double> {0.0, 0.0, 0.0, 0.0, 0.0, 0.0});
		}

		IntRaster::IntRaster(int numRows, int numColumns)
		{
			DataType = int::typeid;

			if (numRows * numColumns > 64000000)
			{
				throw gcnew ApplicationException(MessageStrings::RasterTooLarge);
			}
			Raster::NumRows = numRows;
			Raster::NumColumns = numColumns;
			Raster::IsInRam = true;
			Initialize();
		}

		void IntRaster::Initialize()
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
				Data = gcnew array<array<int>^>(NumRows);
				for (int row = 0; row < NumRows; row++)
				{
					Data[row] = gcnew array<int>(NumColumns);
				}
			}
			Value = gcnew IntValueGrid(this);
			_intNoDataValue = int::MinValue; // Sets it to the appropriate minimum for the int datatype
		}

		IntRaster ^IntRaster::Copy()
		{
			IntRaster ^copy = dynamic_cast<IntRaster^>(MemberwiseClone());
			if (copy == nullptr)
			{
				return nullptr;
			}
			copy->Bounds = Bounds->Copy();
			copy->Data = gcnew array<array<int>^>(NumRows);
			for (int row = 0; row < NumRows; row++)
			{
				copy->Data[row] = gcnew array<int>(NumColumns);
				for (int col = 0; col < NumColumns; col++)
				{
					copy->Data[row][col] = Data[row][col];
				}
			}
			copy->Value = gcnew IntValueGrid(copy);
			copy->Bands = gcnew IntRasterList();
			for each (IntRaster ^band in _bands)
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

		IRaster ^IntRaster::IRaster_Copy()
		{
			return Copy();
		}

		IRaster ^IntRaster::CopyWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool copyValues, bool inRam)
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


			IntRaster ^result = gcnew IntRaster(numRows, numCols);

			result->Projection = Projection;

			// The affine coefficients defining the world file are the same except that they are translated over.  Only the position of the
			// upper left corner changes.  Everything else is the same as the previous raster.

			// X = [0] + [1] * column + [2] * row;
			// Y = [3] + [4] * column + [5] * row;
			result->Bounds->AffineCoefficients = gcnew array<double>(6);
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


			result->Value = gcnew IntValueGrid(result);
			return result;
		}

		array<array<float>^> ^IntRaster::CreateHillShade(IShadedRelief ^shadedRelief, IProgressHandler ^progressHandler)
		{
			if (Data == nullptr)
			{
				return nullptr;
			}

			int numCols = NumColumns;
			int numRows = NumRows;
			int noData = IntNoDataValue;
			float extrusion = shadedRelief->Extrusion;
			float elevationFactor = shadedRelief->ElevationFactor;
			float lightIntensity = shadedRelief->LightIntensity;
			float ambientIntensity = shadedRelief->AmbientIntensity;
			FloatVector3 ^lightDirection = shadedRelief->GetLightDirection();



			array<float> ^aff = gcnew array<float>(6); // affine coefficients converted to float format
			for (int i = 0; i < 6; i++)
			{
				aff[i] = Convert::ToSingle(Bounds->AffineCoefficients[i]);
			}
			array<array<float>^> ^hillshade = gcnew array<array<float>^>(numRows);

			ProgressMeter ^pm = gcnew ProgressMeter(progressHandler, MessageStrings::CreatingShadedRelief, numRows);
			if (NumRows * NumColumns < 100000)
			{
				pm->StepPercent = 50;
			}
			if (NumRows * NumColumns < 500000)
			{
				pm->StepPercent = 10;
			}
			if (NumRows * NumColumns < 1000000)
			{
				pm->StepPercent = 5;
			}
			for (int row = 0; row < numRows; row++)
			{
				hillshade[row] = gcnew array<float>(numCols);

				for (int col = 0; col < numCols; col++)
				{
					// 3D position vectors of three points to create a triangle.
					FloatVector3 ^v1 = gcnew FloatVector3(0.0f, 0.0f, 0.0f);
					FloatVector3 ^v2 = gcnew FloatVector3(0.0f, 0.0f, 0.0f);
					FloatVector3 ^v3 = gcnew FloatVector3(0.0f, 0.0f, 0.0f);

					int val = Data[row][col];
					// Cannot compute polygon ... make the best guess
					if (col >= numCols - 1 || row <= 0)
					{
						if (col >= numCols - 1 && row <= 0)
						{
							v1->Z = val;
							v2->Z = val;
							v3->Z = val;
						}
						else if (col >= numCols - 1)
						{
							v1->Z = Data[row][col - 1]; // 3 - 2
							v2->Z = Data[row - 1][col]; // | /
							v3->Z = Data[row - 1][col - 1]; // 1   *
						}
						else if (row <= 0)
						{
							v1->Z = Data[row + 1][col]; //  3* 2
							v2->Z = Data[row][col + 1]; //  | /
							v3->Z = val; //  1
						}
					}
					else
					{
						v1->Z = val; //  3 - 2
						v2->Z = Data[row - 1][col + 1]; //  | /
						v3->Z = Data[row - 1][col]; //  1*
					}

					// Test for no-data values and don't calculate hillshade in that case
					if (v1->Z == noData || v2->Z == noData || v3->Z == noData)
					{
						hillshade[row][col] = -1; // should never be negative otherwise.
						continue;
					}
					// Apply the Conversion Factor to put elevation into the same range as lat/lon
					v1->Z = v1->Z * elevationFactor * extrusion;
					v2->Z = v2->Z * elevationFactor * extrusion;
					v3->Z = v3->Z * elevationFactor * extrusion;

					// Complete the vectors using the latitude/longitude coordinates
					v1->X = aff[0] + aff[1] * col + aff[2] * row;
					v1->Y = aff[3] + aff[4] * col + aff[5] * row;

					v2->X = aff[0] + aff[1] * (col + 1) + aff[2] * (row + 1);
					v2->Y = aff[3] + aff[4] * (col + 1) + aff[5] * (row + 1);

					v3->X = aff[0] + aff[1] * col + aff[2] * (row + 1);
					v3->Y = aff[3] + aff[4] * col + aff[5] * (row + 1);

					// We need two direction vectors in order to obtain a cross product
					FloatVector3 ^dir2 = FloatVector3::Subtract(v2, v1); // points from 1 to 2
					FloatVector3 ^dir3 = FloatVector3::Subtract(v3, v1); // points from 1 to 3

					FloatVector3 ^cross = FloatVector3::CrossProduct(dir3, dir2);
						// right hand rule - cross direction should point into page... reflecting more if light direction is in the same direction

					// Normalizing this vector ensures that this vector is a pure direction and won't affect the intensity
					cross->Normalize();

					// Hillshade now has an "intensity" modifier that should be applied to the R, G and B values of the color found at each pixel.
					hillshade[row][col] = FloatVector3::Dot(cross, lightDirection) * lightIntensity + ambientIntensity;
				}
				pm->CurrentValue = row;
			}
			pm->Reset();
			// Setting this indicates that a hillshade has been created more recently than characteristics have been changed.
			shadedRelief->HasChanged = false;
			return hillshade;
		}

		void IntRaster::DrawToBitmap(IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler)
		{
			Debug::WriteLine("IntRaster Calculated Bitmap");
			BitmapData ^bmpData;
			if (Data == nullptr)
			{
				return;
			}

			if (rasterSymbolizer == nullptr)
			{
				throw gcnew NullLogException("rasterSymbolizer");
			}

			if (rasterSymbolizer->Scheme == nullptr || rasterSymbolizer->Scheme->Categories == nullptr || rasterSymbolizer->Scheme->Categories->Count == 0)
			{
				return;
			}

			// Create a new Bitmap and use LockBits combined with Marshal.Copy to get an array of bytes to work with.

			Rectangle rect = Rectangle(0, 0, NumColumns, NumRows);
			try
			{
				bmpData = bitmap->LockBits(rect, ImageLockMode::WriteOnly, PixelFormat::Format32bppArgb);
			}
			catch (ArgumentException ^ex)
			{
				if (ex->ParamName == "format")
				{
					throw gcnew BitmapFormatException();
				}
				LogManager::DefaultLogManager::Exception(ex);
				throw;
			}
			int numBytes = bmpData->Stride * bmpData->Height;
			array<Byte> ^rgbData = gcnew array<Byte>(numBytes);
			Marshal::Copy(bmpData->Scan0, rgbData, 0, numBytes);

			bool useHillShade = false;
			array<array<float>^> ^hillshade = rasterSymbolizer->HillShade;
			if (rasterSymbolizer->ShadedRelief.IsUsed)
			{
				hillshade = rasterSymbolizer->HillShade;
				useHillShade = true;
			}
			Color pixelColor;
			ProgressMeter ^pm = gcnew ProgressMeter(progressHandler, MessageStrings::CreatingTexture, NumRows);
			if (NumRows * NumColumns < 100000)
			{
				pm->StepPercent = 50;
			}
			if (NumRows * NumColumns < 500000)
			{
				pm->StepPercent = 10;
			}
			if (NumRows * NumColumns < 1000000)
			{
				pm->StepPercent = 5;
			}
			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					// use the colorbreaks to calculate the colors
					pixelColor = rasterSymbolizer->GetColor(Data[row][col]);

					// control transparency here
					int alpha = Convert::ToInt32(rasterSymbolizer->Opacity * 255);
					if (alpha > 255)
					{
						alpha = 255;
					}
					if (alpha < 0)
					{
						alpha = 0;
					}
					Byte a = safe_cast<Byte>(alpha);


					Byte r, g, b;
					if (useHillShade && hillshade != nullptr)
					{
						if (hillshade[row][col] == -1)
						{
							pixelColor = rasterSymbolizer->NoDataColor;
							r = pixelColor.R;
							g = pixelColor.G;
							b = pixelColor.B;
						}
						else
						{
							int red = Convert::ToInt32(pixelColor.R * hillshade[row][col]);
							int green = Convert::ToInt32(pixelColor.G * hillshade[row][col]);
							int blue = Convert::ToInt32(pixelColor.B * hillshade[row][col]);
							if (red > 255)
							{
								red = 255;
							}
							if (green > 255)
							{
								green = 255;
							}
							if (blue > 255)
							{
								blue = 255;
							}
							if (red < 0)
							{
								red = 0;
							}
							if (green < 0)
							{
								green = 0;
							}
							if (blue < 0)
							{
								blue = 0;
							}
							b = safe_cast<Byte>(blue);
							r = safe_cast<Byte>(red);
							g = safe_cast<Byte>(green);
						}
					}
					else
					{
						r = pixelColor.R;
						g = pixelColor.G;
						b = pixelColor.B;
					}

					int offset = row * bmpData->Stride + col * 4;
					rgbData[offset] = b;
					rgbData[offset + 1] = g;
					rgbData[offset + 2] = r;
					rgbData[offset + 3] = a;
				}
				pm->CurrentValue = row;
			}
			pm->Reset();

			if (rasterSymbolizer->IsSmoothed)
			{
				Smoother ^sm = gcnew Smoother(bmpData, rgbData, progressHandler);
				rgbData = sm->Smooth();
			}
			// Copy the values back into the bitmap
			Marshal::Copy(rgbData, 0, bmpData->Scan0, numBytes);
			bitmap->UnlockBits(bmpData);

			rasterSymbolizer->ColorSchemeHasUpdated = true;
			return;
		}

		void IntRaster::PaintColorSchemeToBitmap(IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler)
		{
			Debug::WriteLine("IntRaster - PaintColorSchemeToBitamp");
			BitmapData ^bmpData;
			if (Data == nullptr)
			{
				return;
			}

			if (rasterSymbolizer == nullptr)
			{
				throw gcnew NullLogException("rasterSymbolizer");
			}

			if (rasterSymbolizer->Scheme == nullptr || rasterSymbolizer->Scheme->Categories == nullptr || rasterSymbolizer->Scheme->Categories->Count == 0)
			{
				return;
			}

			// Create a new Bitmap and use LockBits combined with Marshal.Copy to get an array of bytes to work with.

			Rectangle rect = Rectangle(0, 0, NumColumns, NumRows);
			try
			{
				bmpData = bitmap->LockBits(rect, ImageLockMode::WriteOnly, PixelFormat::Format32bppArgb);
			}
			catch (ArgumentException ^ex)
			{
				if (ex->ParamName == "format")
				{
					throw gcnew BitmapFormatException();
				}
				LogManager::DefaultLogManager::Exception(ex);
				throw;
			}
			int numBytes = bmpData->Stride * bmpData->Height;
			array<Byte> ^rgbData = gcnew array<Byte>(numBytes);
			Marshal::Copy(bmpData->Scan0, rgbData, 0, numBytes);


			Color pixelColor;
			ProgressMeter ^pm = gcnew ProgressMeter(progressHandler, MessageStrings::PaintingColorScheme, NumRows);
			if (NumRows * NumColumns < 100000)
			{
				pm->StepPercent = 50;
			}
			if (NumRows * NumColumns < 500000)
			{
				pm->StepPercent = 10;
			}
			if (NumRows * NumColumns < 1000000)
			{
				pm->StepPercent = 5;
			}
			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					// use the colorbreaks to calculate the colors
					pixelColor = rasterSymbolizer->GetColor(Data[row][col]);

					// control transparency here
					int alpha = Convert::ToInt32(rasterSymbolizer->Opacity * 255);
					if (alpha > 255)
					{
						alpha = 255;
					}
					if (alpha < 0)
					{
						alpha = 0;
					}
					Byte a = safe_cast<Byte>(alpha);


					Byte r = pixelColor.R;
					Byte g = pixelColor.G;
					Byte b = pixelColor.B;

					int offset = row * bmpData->Stride + col * 4;
					rgbData[offset] = b;
					rgbData[offset + 1] = g;
					rgbData[offset + 2] = r;
					rgbData[offset + 3] = a;
				}
				pm->CurrentValue = row;
			}
			pm->Reset();
			// Copy the values back into the bitmap
			Marshal::Copy(rgbData, 0, bmpData->Scan0, numBytes);
			bitmap->UnlockBits(bmpData);
			rasterSymbolizer->ColorSchemeHasUpdated = true;
			return;
		}

		void IntRaster::GetStatistics()
		{
			if (IsInRam == false || this->IsFullyWindowed() == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}
			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::CalculatingStatistics, NumRows);

			int min = int::MaxValue;
			int max = int::MinValue;

			double total = 0;
			double sqrTotal = 0;
			int count = 0;

			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					int val = Data[row][col];

					if (val != _intNoDataValue)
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
			pm->Reset();
		}

		IRaster ^IntRaster::GetWindow(int startRow, int endRow, int startColumn, int endColumn, bool inRam)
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
			IntRaster ^result = gcnew IntRaster(numRows, numCols);
			result->Filename = Filename;
			result->Projection = Projection;
			result->DataType = int::typeid;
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
			result->Bounds->AffineCoefficients = gcnew array<double>(6);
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

			result->Value = gcnew IntValueGrid(result);
			return result;
		}

		void IntRaster::GetWindowStatistics()
		{
			if (IsInRam == false)
			{
				throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
			}


			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, "Calculating Statistics.", NumRows);


			double total = 0;
			double sqrTotal = 0;
			int count = 0;
			int min = int::MaxValue;
			int max = int::MinValue;

			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					int val = Data[row][col];
					if (val != _intNoDataValue)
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

		int IntRaster::GetNearestIntValue(double x, double y)
		{
			RcIndex position = this->ProjToCell(x, y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return _intNoDataValue;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return _intNoDataValue;
			}
			return Data[position.Row][position.Column];
		}

		int IntRaster::GetNearestIntValue(Coordinate ^location)
		{
			RcIndex position = this->ProjToCell(location->X, location->Y);
			if (position.Row < 0 || position.Row >= NumRows)
			{
				return _intNoDataValue;
			}
			if (position.Column < 0 || position.Column >= NumColumns)
			{
				return _intNoDataValue;
			}
			return Data[position.Row][position.Column];
		}

		array<int> ^IntRaster::ReadRow(int row)
		{
			throw gcnew NotImplementedException(MessageStrings::NotImplemented);
		}

		void IntRaster::SetNearestIntValue(double x, double y, int value)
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

		void IntRaster::SetNearestIntValue(Coordinate ^location, int value)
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

		void IntRaster::WriteValue(int row, int column, int value)
		{
			throw gcnew NotImplementedException(MessageStrings::NotImplemented);
		}

		IList<IRaster^> ^IntRaster::Bands::get()
		{
			return _bands;
		}

		void IntRaster::Bands::set(IList<IRaster^> ^value)
		{
			IntRasterList ^tmp = dynamic_cast<IntRasterList^>(value);
			if (tmp == nullptr && value != nullptr)
			{
				_bands = gcnew IntRasterList();
				for each (IntRaster ^s in value)
				{
					_bands->Add(s);
				}
				return;
			}
			_bands = tmp;
		}

		IList<IntRaster^> ^IntRaster::IntBands::get()
		{
			return _bands;
		}

		void IntRaster::IntBands::set(IList<IntRaster^> ^value)
		{
			IntRasterList ^tmp = dynamic_cast<IntRasterList^>(value);
			if (tmp == nullptr && value != nullptr)
			{
				_bands = gcnew IntRasterList();
				for each (IntRaster ^s in value)
				{
					_bands->Add(s);
				}
				return;
			}
			_bands = tmp;
		}

		int IntRaster::IntNoDataValue::get()
		{
			return _intNoDataValue;
		}

		void IntRaster::IntNoDataValue::set(int value)
		{
			_intNoDataValue = value;
		}

		double IntRaster::NoDataValue::get()
		{
			return _intNoDataValue;
		}

		void IntRaster::NoDataValue::set(double value)
		{
			if (value > int::MaxValue)
			{
				_intNoDataValue = int::MaxValue;
			}
			else if (value < int::MinValue)
			{
				_intNoDataValue = int::MinValue;
			}
			else
			{
				_intNoDataValue = Convert::ToInt32(value);
			}
		}
	}
}
