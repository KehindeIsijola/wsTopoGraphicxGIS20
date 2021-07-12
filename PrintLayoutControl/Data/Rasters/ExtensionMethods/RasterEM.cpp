#include "RasterEM.h"
#include "../IRaster.h"
#include "../RCIndex.h"
#include "../Smoother.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		void RasterEM::MoveTo(IRaster ^raster, Coordinate ^position)
		{
			array<double> ^vals = raster->Bounds->AffineCoefficients;
			vals[0] = position->X;
			vals[3] = position->Y;
		}

		void RasterEM::Rotate(IRaster ^raster, float degrees)
		{

			System::Drawing::Drawing2D::Matrix ^m = raster->Bounds->Get_AffineMatrix();
			m->Rotate(degrees);
			raster->Bounds->Set_AffineMatrix(m);
		}

		void RasterEM::RotateAt(IRaster ^raster, float degrees, Coordinate ^center)
		{

			System::Drawing::Drawing2D::Matrix ^m = raster->Bounds->Get_AffineMatrix();
			m->RotateAt(degrees, PointF(Convert::ToSingle(center->X), Convert::ToSingle(center->Y)));
			raster->Bounds->Set_AffineMatrix(m);
		}

		void RasterEM::Scale(IRaster ^raster, float scaleX, float scaleY)
		{

			System::Drawing::Drawing2D::Matrix ^m = raster->Bounds->Get_AffineMatrix();
			m->Scale(scaleX, scaleY);
			raster->Bounds->Set_AffineMatrix(m);
		}

		void RasterEM::Shear(IRaster ^raster, float shearX, float shearY)
		{
			System::Drawing::Drawing2D::Matrix ^m = raster->Bounds->Get_AffineMatrix();
			m->Shear(shearX, shearY);
			raster->Bounds->Set_AffineMatrix(m);
		}

		void RasterEM::Translate(IRaster ^raster, Coordinate ^shift)
		{
			array<double> ^affine = raster->Bounds->AffineCoefficients;
			affine[0] += shift->X;
			affine[3] += shift->Y;
		}

		double RasterEM::GetNearestValue(IRaster ^raster, Coordinate ^location)
		{
			RcIndex position = raster->ProjToCell(location->X, location->Y);
			if (position.Row < 0 || position.Row >= raster->NumRows)
			{
				return raster->NoDataValue;
			}
			if (position.Column < 0 || position.Column >= raster->NumColumns)
			{
				return raster->NoDataValue;
			}
			return raster->Value[position.Row, position.Column];
		}

		double RasterEM::GetNearestValue(IRaster ^raster, double x, double y)
		{
			RcIndex position = raster->ProjToCell(x, y);
			if (position.Row < 0 || position.Row >= raster->NumRows)
			{
				return raster->NoDataValue;
			}
			if (position.Column < 0 || position.Column >= raster->NumColumns)
			{
				return raster->NoDataValue;
			}
			return raster->Value[position.Row, position.Column];
		}

		void RasterEM::SetNearestValue(IRaster ^raster, double x, double y, double value)
		{

			RcIndex position = raster->ProjToCell(x, y);
			if (position.Row < 0 || position.Row >= raster->NumRows)
			{
				return;
			}
			if (position.Column < 0 || position.Column >= raster->NumColumns)
			{
				return;
			}
			raster->Value[position.Row, position.Column] = value;
		}

		void RasterEM::SetNearestValue(IRaster ^raster, Coordinate ^location, double value)
		{
			RcIndex position = raster->ProjToCell(location->X, location->Y);
			if (position.Row < 0 || position.Row >= raster->NumRows)
			{
				return;
			}
			if (position.Column < 0 || position.Column >= raster->NumColumns)
			{
				return;
			}
			raster->Value[position.Row, position.Column] = value;
		}

		Coordinate ^RasterEM::CellToProj(IRaster ^raster, RcIndex position)
		{
			if (raster == nullptr)
			{
				return nullptr;
			}
			if (raster->Bounds == nullptr)
			{
				return nullptr;
			}
			return raster->Bounds->CellCenter_ToProj(position.Row, position.Column);
		}

		Coordinate ^RasterEM::CellToProj(IRaster ^raster, int row, int col)
		{
			if (raster == nullptr)
			{
				return nullptr;
			}
			if (raster->Bounds == nullptr)
			{
				return nullptr;
			}
			return raster->Bounds->CellCenter_ToProj(row, col);
		}

		RcIndex RasterEM::ProjToCell(IRaster ^raster, Coordinate ^location)
		{
			if (raster == nullptr)
			{
				return RcIndex::Empty;
			}
			if (raster->Bounds == nullptr)
			{
				return RcIndex::Empty;
			}
			return raster->Bounds->ProjToCell(location);
		}

		RcIndex RasterEM::ProjToCell(IRaster ^raster, double x, double y)
		{
			if (raster == nullptr)
			{
				return RcIndex::Empty;
			}
			if (raster->Bounds == nullptr)
			{
				return RcIndex::Empty;
			}
			return raster->Bounds->ProjToCell(gcnew Coordinate(x, y));
		}

		array<array<float>^> ^RasterEM::CreateHillShade(IRaster ^raster, IShadedRelief ^shadedRelief)
		{
			return CreateHillShade(raster, shadedRelief, raster->ProgressHandler);
		}

		array<array<float>^> ^RasterEM::CreateHillShade(IRaster ^raster, IShadedRelief ^shadedRelief, IProgressHandler ^progressHandler)
		{

			int numCols = raster->NumColumns;
			int numRows = raster->NumRows;
			double noData = raster->NoDataValue;
			float extrusion = shadedRelief->Extrusion;
			float elevationFactor = shadedRelief->ElevationFactor;
			float lightIntensity = shadedRelief->LightIntensity;
			float ambientIntensity = shadedRelief->AmbientIntensity;
			FloatVector3 ^lightDirection = shadedRelief->GetLightDirection();



			array<float> ^aff = gcnew array<float>(6); // affine coefficients converted to float format
			for (int i = 0; i < 6; i++)
			{
				aff[i] = Convert::ToSingle(raster->Bounds->AffineCoefficients[i]);
			}
			array<array<float>^> ^hillshade = gcnew array<array<float>^>(numRows);

			ProgressMeter ^pm = gcnew ProgressMeter(progressHandler, MessageStrings::CreatingShadedRelief, numRows);
			for (int row = 0; row < numRows; row++)
			{
				hillshade[row] = gcnew array<float>(numCols);

				for (int col = 0; col < numCols; col++)
				{
					// 3D position vectors of three points to create a triangle.
					FloatVector3 ^v1 = gcnew FloatVector3(0.0f, 0.0f, 0.0f);
					FloatVector3 ^v2 = gcnew FloatVector3(0.0f, 0.0f, 0.0f);
					FloatVector3 ^v3 = gcnew FloatVector3(0.0f, 0.0f, 0.0f);

					double val = raster->Value[row, col];
					// Cannot compute polygon ... make the best guess
					if (col >= numCols - 1 || row <= 0)
					{
						if (col >= numCols - 1 && row <= 0)
						{
							v1->Z = safe_cast<float>(val);
							v2->Z = safe_cast<float>(val);
							v3->Z = safe_cast<float>(val);
						}
						else if (col >= numCols - 1)
						{
							v1->Z = safe_cast<float>(raster->Value[row, col - 1]); // 3 - 2
							v2->Z = safe_cast<float>(raster->Value[row - 1, col]); // | /
							v3->Z = safe_cast<float>(raster->Value[row - 1, col - 1]); // 1   *
						}
						else if (row <= 0)
						{
							v1->Z = safe_cast<float>(raster->Value[row + 1, col]); //  3* 2
							v2->Z = safe_cast<float>(raster->Value[row, col + 1]); //  | /
							v3->Z = safe_cast<float>(val); //  1
						}
					}
					else
					{
						v1->Z = safe_cast<float>(val); //  3 - 2
						v2->Z = safe_cast<float>(raster->Value[row - 1, col + 1]); //  | /
						v3->Z = safe_cast<float>(raster->Value[row - 1, col]); //  1*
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


					FloatVector3 ^cross = FloatVector3::CrossProduct(dir3, dir2); // right hand rule - cross direction should point into page... reflecting more if light direction is in the same direction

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

		void RasterEM::DrawToBitmap(IRaster ^raster, IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap)
		{
			DrawToBitmap(raster, rasterSymbolizer, bitmap, raster->ProgressHandler);
		}

		void RasterEM::DrawToBitmap(IRaster ^raster, IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler)
		{

			System::Drawing::Imaging::BitmapData ^bmpData;

			if (rasterSymbolizer == nullptr)
			{
				throw gcnew NullLogException("rasterSymbolizer");
			}

			if (rasterSymbolizer->Scheme->Categories == nullptr || rasterSymbolizer->Scheme->Categories->Count == 0)
			{
				return;
			}

			Rectangle rect = Rectangle(0, 0, raster->NumColumns, raster->NumRows);
			try
			{
				bmpData = bitmap->LockBits(rect, System::Drawing::Imaging::ImageLockMode::WriteOnly, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
			}
			catch (Exception ^ex)
			{
				String ^originalError = ex->ToString();
				// if they have not saved the bitmap yet, it can cause an exception
				System::IO::MemoryStream ^ms = gcnew System::IO::MemoryStream();
				bitmap->Save(ms, System::Drawing::Imaging::ImageFormat::Bmp);
				ms->Position = 0;
				bmpData = bitmap->LockBits(rect, System::Drawing::Imaging::ImageLockMode::WriteOnly, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
				// any further exceptions should simply throw exceptions to allow easy debugging
			}

			int numBytes = bmpData->Stride * bmpData->Height;
			array<Byte> ^rgbData = gcnew array<Byte>(numBytes);
			System::Runtime::InteropServices::Marshal::Copy(bmpData->Scan0, rgbData, 0, numBytes);

			bool useHillShade = false;
			array<array<float>^> ^hillshade = rasterSymbolizer->HillShade;
			if (rasterSymbolizer->ShadedRelief.IsUsed)
			{
				hillshade = rasterSymbolizer->HillShade;
				useHillShade = true;
			}
			Color pixelColor;
			ProgressMeter ^pm = gcnew ProgressMeter(progressHandler, "Recreating Bitmap", raster->NumRows);

			try
			{
				for (int row = 0; row < raster->NumRows; row++)
				{
					for (int col = 0; col < raster->NumColumns; col++)
					{
						// use the colorbreaks to calculate the colors
						pixelColor = rasterSymbolizer->GetColor(raster->Value[row, col]);

						// control transparency here
						float alpha = rasterSymbolizer->Opacity * 255.0f;
						if (alpha > 255.0f)
						{
							alpha = 255.0f;
						}
						if (alpha < 0.0f)
						{
							alpha = 0.0f;
						}
						Byte a = Convert::ToByte(alpha);
						Byte g;
						Byte r;
						Byte b;
						if (useHillShade && hillshade != nullptr)
						{
							if (hillshade[row][col] == -1 || float::IsNaN(hillshade[row][col]))
							{
								pixelColor = rasterSymbolizer->NoDataColor;
								r = pixelColor.R;
								g = pixelColor.G;
								b = pixelColor.B;
							}
							else
							{
								float red = pixelColor.R * hillshade[row][col];
								float green = pixelColor.G * hillshade[row][col];
								float blue = pixelColor.B * hillshade[row][col];
								if (red > 255.0f)
								{
									red = 255.0f;
								}
								if (green > 255.0f)
								{
									green = 255.0f;
								}
								if (blue > 255.0f)
								{
									blue = 255.0f;
								}
								if (red < 0.0f)
								{
									red = 0.0f;
								}
								if (green < 0.0f)
								{
									green = 0.0f;
								}
								if (blue < 0.0f)
								{
									blue = 0.0f;
								}
								b = Convert::ToByte(blue);
								r = Convert::ToByte(red);
								g = Convert::ToByte(green);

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
			}
			catch (...)
			{
				System::Diagnostics::Debug::WriteLine(" Unable to write data to raster.");
			}
			pm->Reset();
			if (rasterSymbolizer->IsSmoothed)
			{
				Smoother ^mySmoother = gcnew Smoother(bmpData, rgbData, progressHandler);
				rgbData = mySmoother->Smooth();
			}


			// Copy the values back into the bitmap
			System::Runtime::InteropServices::Marshal::Copy(rgbData, 0, bmpData->Scan0, numBytes);
			bitmap->UnlockBits(bmpData);
			rasterSymbolizer->ColorSchemeHasUpdated = true;
			return;
		}

		void RasterEM::PaintColorSchemeToBitmap(IRaster ^raster, IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler)
		{

			System::Drawing::Imaging::BitmapData ^bmpData;
			int numRows = raster->NumRows;
			int numColumns = raster->NumColumns;
			if (rasterSymbolizer == nullptr)
			{
				throw gcnew NullLogException("rasterSymbolizer");
			}

			if (rasterSymbolizer->Scheme->Categories == nullptr || rasterSymbolizer->Scheme->Categories->Count == 0)
			{
				return;
			}

			// Create a new Bitmap and use LockBits combined with Marshal.Copy to get an array of bytes to work with.

			Rectangle rect = Rectangle(0, 0, numColumns, numRows);
			try
			{
				bmpData = bitmap->LockBits(rect, System::Drawing::Imaging::ImageLockMode::WriteOnly, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
			}
			catch (...)
			{
				System::IO::MemoryStream ^ms = gcnew System::IO::MemoryStream();
				bitmap->Save(ms, System::Drawing::Imaging::ImageFormat::Bmp);
				ms->Position = 0;
				bmpData = bitmap->LockBits(rect, System::Drawing::Imaging::ImageLockMode::WriteOnly, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
			}
			int numBytes = bmpData->Stride * bmpData->Height;
			array<Byte> ^rgbData = gcnew array<Byte>(numBytes);
			System::Runtime::InteropServices::Marshal::Copy(bmpData->Scan0, rgbData, 0, numBytes);

			Color pixelColor;
			ProgressMeter ^pm = gcnew ProgressMeter(progressHandler, MessageStrings::PaintingColorScheme, raster->NumRows);
			if (numRows * numColumns < 100000)
			{
				pm->StepPercent = 50;
			}
			if (numRows * numColumns < 500000)
			{
				pm->StepPercent = 10;
			}
			if (numRows * numColumns < 1000000)
			{
				pm->StepPercent = 5;
			}
			for (int row = 0; row < numRows; row++)
			{
				for (int col = 0; col < numColumns; col++)
				{
					// use the colorbreaks to calculate the colors
					pixelColor = rasterSymbolizer->GetColor(raster->Value[row, col]);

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
			if (rasterSymbolizer->IsSmoothed)
			{
				Smoother ^mySmoother = gcnew Smoother(bmpData, rgbData, progressHandler);
				rgbData = mySmoother->Smooth();
			}


			// Copy the values back into the bitmap
			System::Runtime::InteropServices::Marshal::Copy(rgbData, 0, bmpData->Scan0, numBytes);
			bitmap->UnlockBits(bmpData);
			rasterSymbolizer->ColorSchemeHasUpdated = true;
			return;
		}

		List<double> ^RasterEM::GetUniqueValues(IRaster ^raster)
		{
			List<double> ^list = gcnew List<double>();
			for (int row = 0; row < raster->NumRows; row++)
			{
				for (int col = 0; col < raster->NumColumns; col++)
				{
					double val = raster->Value[row, col];
					if (list->Contains(val) == false)
					{
						list->Add(val);
					}
				}
			}
			return list;
		}

		List<double> ^RasterEM::GetUniqueValues(IRaster ^raster, int maxCount, [System::Runtime::InteropServices::Out] bool %overMaxCount)
		{

			overMaxCount = false;
			List<double> ^list = gcnew List<double>();
			for (int row = 0; row < raster->NumRows; row++)
			{
				for (int col = 0; col < raster->NumColumns; col++)
				{
					double val = raster->Value[row, col];
					if (list->Contains(val) == false)
					{
						list->Add(val);
						if (list->Count > maxCount)
						{
							overMaxCount = true;
							return list;
						}
					}
				}
			}

			return list;
		}

		List<double> ^RasterEM::GetRandomValues(IRaster ^raster, int sampleSize)
		{
			int numRows = raster->NumRows;
			int numCols = raster->NumColumns;
			List<double> ^result = gcnew List<double>();
			double noData = raster->NoDataValue;
			if (numRows * numCols < sampleSize)
			{
				for (int row = 0; row < numRows; row++)
				{
					for (int col = 0; col < numCols; col++)
					{
						double val = raster->Value[row, col];
						if (val != noData)
						{
							result->Add(raster->Value[row, col]);
						}
					}
				}
				return result;
			}
			Random ^rnd = gcnew Random(DateTime::Now.Millisecond);
			if (safe_cast<Int64>(numRows) * safe_cast<Int64>(numCols) < safe_cast<Int64>(sampleSize) * 5 && safe_cast<Int64>(numRows) * safe_cast<Int64>(numCols) < safe_cast<Int64>(int::MaxValue))
			{
				// When the raster is only just barely larger than the sample size, 
				// we want to prevent lost of repeat guesses that fail.  So
				// instead, we just draw from a depleating reservoir of values.
				// Random only lets us use this trick for integer sized number though.
				Dictionary<Int64, double> ^reservoir = gcnew Dictionary<Int64, double>();
				for (int row = 0; row < numRows; row++)
				{
					for (int col = 0; col < numCols; col++)
					{
						double val = raster->Value[row, col];
						if (val != noData)
						{
							reservoir->Add(safe_cast<Int64>(row) * safe_cast<Int64>(col), val);
						}
					}
				}
				int count = numRows * numCols;
				for (int i = 0; i < sampleSize; i++)
				{
					int indx = rnd->Next(count);
					result->Add(reservoir[indx]);
					reservoir->Remove(indx);
					count--;
				}
				return result;
			}

			// This is the brute force method, but is actually better if the raster
			// is much larger than the sample size, since we don't need to process
			// a huge reservoir to take a small number of random samples, and the
			// actual number of repeats should be small.
			Dictionary<Int64, double> ^exclusiveResults = gcnew Dictionary<Int64, double>();
			int remaining = sampleSize;
			while (remaining > 0)
			{
				int row = rnd->Next(numRows);
				int col = rnd->Next(numCols);
				double value = raster->Value[row, col];
				if (value != noData)
				{
					Int64 index = row * col;
					if (exclusiveResults->ContainsKey(index))
					{
						continue;
					}
					exclusiveResults->Add(index, value);
					remaining--;
				}

			}
			for each (KeyValuePair<Int64, double> ^pair in exclusiveResults)
			{
				result->Add(pair.Value);
			}
			return result;



		}

		bool RasterEM::IsFullyWindowed(IRaster ^raster)
		{
			if (raster->StartRow != 0)
			{
				return false;
			}
			if (raster->StartColumn != 0)
			{
				return false;
			}

			if (raster->EndRow != raster->NumRowsInFile - 1)
			{
				return false;
			}
			if (raster->EndColumn != raster->NumColumnsInFile - 1)
			{
				return false;
			}
			return true;
		}
	}
}
