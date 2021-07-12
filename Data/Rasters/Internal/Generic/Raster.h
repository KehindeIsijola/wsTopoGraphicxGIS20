#pragma once

#include "../../RasterBounds.h"
#include "ValueGrid.h"
#include "../../IRaster.h"
#include "../../Smoother.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/1/2009 4:01:55 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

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


		/// <summary>
		/// Raster
		/// </summary>
		generic<typename T> where T : IEquatable<T>, IComparable<T>, IConvertible
		public ref class Raster : Raster
		{
			#pragma region Private Variables

			/// <summary>
			/// The actual data values, stored as a jagged array of values of type T
			/// </summary>
		public:
			array<array<T>^> ^Data;




			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Raster
			/// </summary>
			Raster()
			{

			}



			/// <summary>
			/// Creates an raster of data type T
			/// </summary>
			/// <param name="numRows">The number of rows in the raster</param>
			/// <param name="numColumns">The number of columns in the raster</param>
			Raster(int numRows, int numColumns)
			{
				Raster::NumRows = numRows;
				Raster::NumColumns = numColumns;
				Raster::IsInRam = true;

				if (numRows * numColumns > 64000000)
				{
					Raster::NumRowsInFile = numRows;
					Raster::NumColumnsInFile = numColumns;
					Raster::IsInRam = false;
					Raster::Bounds = gcnew RasterBounds(numRows, numColumns, gcnew array<double> {0.5, 1.0, 0.0, numRows - .5, 0.0, -1.0});
					Raster::NoDataValue = Global::MinimumValue<T>().ToDouble(nullptr); // sets the no-data value to the minimum value for the specified type.
					Raster::Value = gcnew ValueGrid<T>(this);
					return;
				}


				Initialize();
			}

			/// <summary>
			/// Used especially by the "save as" situation, this simply creates a new reference pointer for the actual data values.
			/// </summary>
			/// <param name="original"></param>
		protected:
			virtual void SetData(IRaster ^original) override
			{
				Raster<T> ^temp = dynamic_cast<Raster<T>^>(original);
				if (temp == nullptr)
				{
					return;
				}
				Data = temp->Data;
				Value = temp->Value;
			}

			/// <summary>
			/// Calls the basic setup for the raster
			/// </summary>
			void Initialize()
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
				if (IsInRam)
				{
					Data = gcnew array<array<T>^>(NumRows);
					for (int row = 0; row < NumRows; row++)
					{
						Data[row] = gcnew array<T>(NumColumns);
					}
				}
				Value = gcnew ValueGrid<T>(this);
				NoDataValue = Global::MinimumValue<T>().ToDouble(nullptr); // Sets it to the appropriate minimum for the int datatype
				DataType = Global::GetNumericType(T());
			}





			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a deep copy of this raster object so that the data values can be manipulated without
			/// interfering with the original raster.
			/// </summary>
			/// <returns></returns>
		public:
			Raster<T> ^Copy() new
			{
				Raster<T> ^copy = dynamic_cast<Raster<T>^>(MemberwiseClone());
				if (copy == nullptr)
				{
					return nullptr;
				}
				copy->Bounds = Bounds->Copy();
				copy->Data = gcnew array<array<T>^>(NumRows);
				for (int row = 0; row < NumRows; row++)
				{
					copy->Data[row] = gcnew array<T>(NumColumns);
					for (int col = 0; col < NumColumns; col++)
					{
						copy->Data[row][col] = Data[row][col];
					}
				}
				copy->Value = gcnew ValueGrid<T>(copy);
				copy->Bands = gcnew List<IRaster^>();
				for each (IRaster ^band in Raster::Bands)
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

			// ------------------------------------------FROM AND TO IN RAM ONLY -----------------
			/// <summary>
			/// This creates a completely new raster from the windowed domain on the original raster.  This new raster
			/// will not have a source file, and values like NumRowsInFile will correspond to the in memory version.
			/// All the values will be copied to the new source file.  InRam must be true at this level.
			/// </summary>
			/// <param name="filename"></param>
			/// <param name="startRow">The 0 based integer index of the top row to copy from this raster.  If this raster is itself a window, 0 represents the startRow from the file.</param>
			/// <param name="endRow">The integer index of the bottom row to copy from this raster.  The largest allowed value is NumRows - 1.</param>
			/// <param name="startColumn">The 0 based integer index of the leftmost column to copy from this raster.  If this raster is a window, 0 represents the startColumn from the file.</param>
			/// <param name="endColumn">The 0 based integer index of the rightmost column to copy from this raster.  The largest allowed value is NumColumns - 1</param>
			/// <param name="copyValues">If this is true, the valeus are saved to the file.  If this is false and the data can be loaded into Ram, no file handling is done.  Otherwise, a file of NoData values is created.</param>
			/// <param name="inRam">Boolean.  If this is true and the window is small enough, a copy of the values will be loaded into memory.</param>
			/// <returns>An implementation of IRaster</returns>
			IRaster ^CopyWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool copyValues, bool inRam)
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


				Raster<T> ^result = gcnew Raster<T>(numRows, numCols);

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
				result->Value = gcnew ValueGrid<T>(result);
				return result;
			}

			/// <summary>
			/// Create Hillshade of values ranging from 0 to 1, or -1 for no-data regions.  
			/// This should be a little faster since we are accessing the Data field directly instead of working 
			/// through a value parameter.
			/// </summary>
			virtual array<array<float>^> ^CreateHillShade(IShadedRelief ^shadedRelief, IProgressHandler ^progressHandler)
			{
				if (Data == nullptr)
				{
					return nullptr;
				}

				int numCols = NumColumns;
				int numRows = NumRows;
				float noData = Convert::ToSingle(NoDataValue);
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

						T val = Data[row][col];
						// Cannot compute polygon ... make the best guess
						if (col >= numCols - 1 || row <= 0)
						{
							if (col >= numCols - 1 && row <= 0)
							{
								v1->Z = val.ToSingle(nullptr);
								v2->Z = val.ToSingle(nullptr);
								v3->Z = val.ToSingle(nullptr);
							}
							else if (col >= numCols - 1)
							{
								v1->Z = Data[row][col - 1].ToSingle(nullptr); // 3 - 2
								v2->Z = Data[row - 1][col].ToSingle(nullptr); // | /
								v3->Z = Data[row - 1][col - 1].ToSingle(nullptr); // 1   *
							}
							else if (row <= 0)
							{
								v1->Z = Data[row + 1][col].ToSingle(nullptr); //  3* 2
								v2->Z = Data[row][col + 1].ToSingle(nullptr); //  | /
								v3->Z = val.ToSingle(nullptr); //  1
							}
						}
						else
						{
							v1->Z = val.ToSingle(nullptr); //  3 - 2
							v2->Z = Data[row - 1][col + 1].ToSingle(nullptr); //  | /
							v3->Z = Data[row - 1][col].ToSingle(nullptr); //  1*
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

			/// <summary>
			/// Creates a bitmap based on the specified RasterSymbolizer
			/// </summary>
			/// <returns></returns>
			/// <exception cref="TopoGraphicxGIS.Main.NullLogException">rasterSymbolizer cannot be null</exception>
			virtual void DrawToBitmap(IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler)
			{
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
						pixelColor = rasterSymbolizer->GetColor(Data[row][col].ToDouble(nullptr));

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

			/// <summary>
			/// Creates a bitmap using only the colorscheme, even if a hillshade was specified
			/// </summary>
			/// <param name="bitmap">The bitmap to edit.  Ensure that this has been created and saved at least once</param>
			/// <param name="progressHandler">An IProgressHandler</param>
			/// <param name="rasterSymbolizer">The raster symbolizer to use</param>
			/// <exception cref="TopoGraphicxGIS.Main.NullLogException">rasterSymbolizer cannot be null</exception>
			virtual void PaintColorSchemeToBitmap(IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler)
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
						pixelColor = rasterSymbolizer->GetColor(Data[row][col].ToDouble(nullptr));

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


			/// <summary>
			/// Gets the statistics all the values.  If the entire content is not currently in-ram,
			/// ReadRow will be used to read individual lines and performing the calculations.
			/// </summary>
			virtual void GetStatistics() override
			{
				ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::CalculatingStatistics, NumRows);

				T min = Global::MaximumValue<T>();
				T max = Global::MinimumValue<T>();

				double total = 0;
				double sqrTotal = 0;
				int count = 0;

				if (IsInRam == false || this->IsFullyWindowed() == false)
				{
					for (int row = 0; row < NumRowsInFile; row++)
					{
						array<T> ^values = ReadRow(row);
						for (int col = 0; col < NumColumnsInFile; col++)
						{
							T val = values[col];
							double dblVal = val.ToDouble(nullptr);
							if (dblVal == NoDataValue)
							{
								continue;
							}
							if (val.CompareTo(max) > 0)
							{
								max = val;
							}
							if (val.CompareTo(min) < 0)
							{
								min = val;
							}
							total += dblVal;
							sqrTotal += dblVal * dblVal;
							count++;
						}
						pm->CurrentValue = row;
					}
				}
				else
				{
					for (int row = 0; row < NumRows; row++)
					{
						for (int col = 0; col < NumColumns; col++)
						{
							T val = Data[row][col];
							double dblVal = val.ToDouble(nullptr);
							if (dblVal == NoDataValue)
							{
								continue;
							}
							if (val.CompareTo(max) > 0)
							{
								max = val;
							}
							if (val.CompareTo(min) < 0)
							{
								min = val;
							}
							total += dblVal;
							sqrTotal += dblVal * dblVal;
							count++;
						}
						pm->CurrentValue = row;
					}
				}


				double test = min.ToDouble(nullptr);
				Raster::Minimum = test;
				Raster::Maximum = max.ToDouble(nullptr);
				NumValueCells = count;
				StdDeviation = safe_cast<float>(Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells)));
				pm->Reset();
			}

			// ----------------------------------- FROM AND TO IN RAM ONLY ---------------------------------
			/// <summary>
			/// This creates an IN MEMORY ONLY window from the in-memory window of this raster.  If, however, the requested range
			/// is outside of what is contained in the in-memory portions of this raster, an appropriate cast
			/// is required to ensure that you have the correct File handling, like a BinaryRaster etc.
			/// </summary>
			/// <param name="startRow">The 0 based integer index of the top row to get from this raster.  If this raster is itself a window, 0 represents the startRow from the file.</param>
			/// <param name="endRow">The integer index of the bottom row to get from this raster.  The largest allowed value is NumRows - 1.</param>
			/// <param name="startColumn">The 0 based integer index of the leftmost column to get from this raster.  If this raster is a window, 0 represents the startColumn from the file.</param>
			/// <param name="endColumn">The 0 based integer index of the rightmost column to get from this raster.  The largest allowed value is NumColumns - 1</param>
			/// <param name="inRam">Boolean.  If this is true and the window is small enough, a copy of the values will be loaded into memory.</param>
			/// <returns>An implementation of IRaster</returns>
			IRaster ^GetWindow(int startRow, int endRow, int startColumn, int endColumn, bool inRam)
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
				Raster<T> ^result = gcnew Raster<T>(numRows, numCols);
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

				result->Value = gcnew ValueGrid<T>(result);
				return result;
			}

			/// <summary>
			/// Obtains only the statistics for the small window specified by startRow, endRow etc.
			/// this only works if the window is also InRam.
			/// </summary>
			void GetWindowStatistics()
			{
				if (IsInRam == false)
				{
					throw gcnew ArgumentException(MessageStrings::RasterRequiresCast);
				}


				ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, "Calculating Statistics.", NumRows);


				double total = 0;
				double sqrTotal = 0;
				int count = 0;
				T min = Global::MaximumValue<T>();
				T max = Global::MinimumValue<T>();

				for (int row = 0; row < NumRows; row++)
				{
					for (int col = 0; col < NumColumns; col++)
					{
						T val = Data[row][col];
						double dblVal = val.ToDouble(nullptr);
						if (dblVal != NoDataValue)
						{
							if (val.CompareTo(max) > 0)
							{
								max = val;
							}
							if (val.CompareTo(min) < 0)
							{
								min = val;
							}

							total += dblVal;
							sqrTotal += dblVal * dblVal;
							count++;
						}
					}
					pm->CurrentValue = row;
				}
				Minimum = min.ToDouble(nullptr);
				Maximum = max.ToDouble(nullptr);
				NumValueCells = count;
				StdDeviation = safe_cast<float>(Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells)));
				Value->Updated = false;
			}

			/// <summary>
			/// Prevent nested opening.
			/// </summary>
			virtual void Open() override
			{
				Open(Filename);
			}

			/// <summary>
			/// Prevent the base raster "factory" style open function from working in subclasses.
			/// </summary>
			/// <param name="filename"></param>
			virtual void Open(String ^filename) override
			{
				if (IsInRam)
				{
					Data = ReadRaster();
					GetStatistics();
				}

			}

			/// <summary>
			/// This saves content from memory stored in the Data field to the file using whatever
			/// file format the file already exists as.
			/// </summary>
			virtual void Save() override
			{
				UpdateHeader();
				WriteRaster(Data);
			}


			/// <summary>
			/// Reads a specific 
			/// </summary>
			/// <param name="row"></param>
			/// <returns></returns>
			array<T> ^ReadRow(int row)
			{
				return ReadRaster(0, row, NumColumns, 1)[0];
			}
			/// <summary>
			/// This method reads the values from the entire band into an array and returns the array as a single array.
			/// This assumes 0 offsets, the size of the entire image, and 0 for the pixel or line space.
			/// </summary>
			/// <returns>An array of values of type T, in row major order</returns>
			array<array<T>^> ^ReadRaster()
			{
				return ReadRaster(0, 0, NumColumns, NumRows);
			}


			/// <summary>
			/// This Method should be overrridden by classes, and provides the primary ability
			/// </summary>
			/// <param name="xOff">The horizontal offset of the area to read values from</param>
			/// <param name="sizeX">The number of values to read into the buffer</param>
			/// <param name="yOff">The vertical offset of the window to read values from</param>
			/// <param name="sizeY">The vertical size of the window to read into the buffer</param>
			/// <returns></returns>
			virtual array<array<T>^> ^ReadRaster(int xOff, int yOff, int sizeX, int sizeY)
			{
				throw gcnew NotImplementedException("This should be overridden by classes that specify a file format.");
			}

			/// <summary>
			/// Reads a specific 
			/// </summary>
			/// <param name="buffer">The one dimensional array of values containing all the data for this particular content.</param>
			/// <param name="row">The integer row to write to the raster</param>
			/// <returns></returns>
			void WriteRow(array<T> ^buffer, int row)
			{
				array<array<T>^> ^bufferJagged = gcnew array<array<T>^>(1);
				bufferJagged[0] = buffer;
				WriteRaster(bufferJagged, 0, row, NumColumns, 1);
			}
			/// <summary>
			/// This method reads the values from the entire band into an array and returns the array as a single array.
			/// This assumes 0 offsets, the size of the entire image, and 0 for the pixel or line space.
			/// </summary>
			/// <param name="buffer">The one dimensional array of values containing all the data for this particular content.</param>
			/// <returns>An array of values of type T, in row major order</returns>
			void WriteRaster(array<array<T>^> ^buffer)
			{
				WriteRaster(buffer, 0, 0, NumColumns, NumRows);
			}

			/// <summary>
			/// This method reads the values from the entire band into an array and returns the array as a single array.
			/// This specifies a window where the xSize and ySize specified and 0 is used for the pixel and line space.
			/// </summary>
			/// <param name="buffer">The one dimensional array of values containing all the data for this particular content.</param>
			/// <param name="xOff">The horizontal offset of the area to read values from</param>
			/// <param name="xSize">The number of values to read into the buffer</param>
			/// <param name="yOff">The vertical offset of the window to read values from</param>
			/// <param name="ySize">The vertical size of the window to read into the buffer</param>
			/// <returns>An array of values of type T, in row major order</returns>
			virtual void WriteRaster(array<array<T>^> ^buffer, int xOff, int yOff, int xSize, int ySize)
			{
				throw gcnew NotImplementedException("This should be overridden by classes that specify a file format.");
			}


			/// <summary>
			/// During a save opperation, this instructs the program to perform any writing that is not handled by
			/// the write raster content.
			/// </summary>
		protected:
			virtual void UpdateHeader()
			{
				throw gcnew NotImplementedException("This should be overridden by classes that specify a file format.");
			}


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// This only works for a few numeric types, and will return 0 if it is not identifiable as one
			/// of these basic types: byte, short, int, long, float, double, decimal, UInt16, UInt32, UInt64, 
			/// </summary>
		public:
			property int ByteSize
			{
				virtual int get() override
				{
					return GetByteSize(T());
				}
			}


		private:
			static int GetByteSize(Object ^value)
			{
				if (dynamic_cast<Byte>(value) != nullptr)
				{
					return 1;
				}
				if (dynamic_cast<short>(value) != nullptr)
				{
					return 2;
				}
				if (dynamic_cast<int>(value) != nullptr)
				{
					return 4;
				}
				if (dynamic_cast<Int64>(value) != nullptr)
				{
					return 8;
				}
				if (dynamic_cast<float>(value) != nullptr)
				{
					return 4;
				}
				if (dynamic_cast<double>(value) != nullptr)
				{
					return 8;
				}
				if (dynamic_cast<Decimal>(value) != nullptr)
				{
					return 16;
				}
				if (dynamic_cast<UInt16>(value) != nullptr)
				{
					return 2;
				}
				if (dynamic_cast<UInt32>(value) != nullptr)
				{
					return 4;
				}
				if (dynamic_cast<UInt64>(value) != nullptr)
				{
					return 8;
				}

				return 0;
			}


			#pragma endregion



		};
	}
}
