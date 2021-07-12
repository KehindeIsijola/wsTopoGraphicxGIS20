#include "BinaryShortRaster.h"
#include "../../IRaster.h"
#include "../../RasterBounds.h"
#include "ShortValueGrid.h"
#include "../../RasterDataTypes.h"

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Projections;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		BinaryShortRaster::BinaryShortRaster()
		{
			// This is basically an empty place holder until someone calls an Open or something.
		}

		BinaryShortRaster::BinaryShortRaster(String ^filename, int numRows, int numColumns) : BinaryShortRaster(filename, numRows, numColumns, true)
		{
			// this just forces the inRam to default to true.
		}

		BinaryShortRaster::BinaryShortRaster(String ^filename, int numRows, int numColumns, bool inRam)
		{
			// Since we know that we are working with the integer type, we can specify an integer calculator here.

			if (File::Exists(filename))
			{
				if (OnFileExists(filename))
				{
					return; // user cancelled
				}
			}
			ShortRaster::Filename = filename;

			if (inRam && numColumns * numRows < 64000000)
			{
				ShortRaster::IsInRam = true;
			}
			else
			{
				ShortRaster::IsInRam = false;
			}
			ShortRaster::NumRows = numRows;
			ShortRaster::NumColumns = numColumns;
			Initialize();
		}

		void BinaryShortRaster::Copy(String ^filename, bool copyValues)
		{
			if (filename == Filename)
			{
				throw gcnew ArgumentException(MessageStrings::CannotCopyToSelf_S->Replace("%S", filename));
			}
			if (File::Exists(filename))
			{
				if (OnFileExists(filename))
				{
					return; // The copy event was cancelled
				}
				// The copy event was not cancelled, so overwrite the file
				File::Delete(filename);
			}
			if (copyValues)
			{
				// this should be faster than copying values in code
				File::Copy(Filename, filename);
			}
			else
			{
				// since at this point, there is no file, a blank file will be created with empty values.
				Write(filename);
			}
		}

		IRaster ^BinaryShortRaster::CopyWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool copyValues, bool inRam)
		{
			int numCols = endColumn - startColumn + 1;
			int numRows = endRow - startRow + 1;


			BinaryShortRaster ^result = gcnew BinaryShortRaster(filename, numCols, numRows, inRam);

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

			if (IsInRam)
			{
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

				if (result->IsInRam == false)
				{
					// Force the result raster to write itself to a file and then purge its memory.
					result->Write(filename);
					result->Data = nullptr;
				}
			}
			else
			{
				if (result->IsInRam)
				{
					// the source is not in memory, so we just read the values from the file as if opening it directly from the file.
					result->OpenWindow(Filename, startRow, endRow, startColumn, endColumn, true);
				}
				else
				{
					// Both sources are file based so we basically copy rows of bytes from one to the other.
					FileStream ^source = gcnew FileStream(Filename, FileMode::Open, FileAccess::Read, FileShare::Read);
					result->WriteHeader(filename);
					FileStream ^dest = gcnew FileStream(filename, FileMode::Append, FileAccess::Write, FileShare::None);
					source->Seek(HeaderSize, SeekOrigin::Begin);
					BinaryReader ^bReader = gcnew BinaryReader(source);
					BinaryWriter ^bWriter = gcnew BinaryWriter(dest);
					ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::CopyingValues, numRows);
					// copy values directly using both data structures
					source->Seek(NumColumnsInFile * startRow * ByteSize, SeekOrigin::Current);
					for (int row = 0; row < numRows; row++)
					{
						source->Seek(numCols * ByteSize, SeekOrigin::Current);
						array<Byte> ^rowData = bReader->ReadBytes(ByteSize * numCols);
						bWriter->Write(rowData);
						source->Seek(NumColumnsInFile - endColumn + 1, SeekOrigin::Current);
						bWriter->Flush();
						pm->CurrentValue = row;
					}
					pm->Reset();
				}
			}
			return result;
		}

		void BinaryShortRaster::GetStatistics()
		{
			if (IsInRam && this->IsFullyWindowed())
			{
				// The in-memory version of this is a little faster, so use it, but only if we can.
				ShortRaster::GetStatistics();
				return;
			}
			// If we get here, we either need to check the file because no data is in memory or because
			// the window that is in memory does not have all the values.

			FileStream ^fs = gcnew FileStream(Filename, FileMode::Open, FileAccess::Read);
			BinaryReader ^br = gcnew BinaryReader(fs);
			fs->Seek(HeaderSize, SeekOrigin::Begin);
			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, "Calculating Statistics for the entire raster " + Filename, NumRowsInFile);
			short min = short::MaxValue;
			short max = short::MinValue;

			double total = 0;
			double sqrTotal = 0;
			int count = 0;

			for (int row = 0; row < NumRowsInFile; row++)
			{
				for (int col = 0; col < NumColumnsInFile; col++)
				{
					short val = br->ReadInt16();


					if (val != ShortNoDataValue || val < -30000)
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
			br->Close();
		}

		IRaster ^BinaryShortRaster::GetWindow(int startRow, int endRow, int startColumn, int endColumn, bool inRam)
		{
			int numCols = endColumn - startColumn + 1;
			int numRows = endRow - startRow + 1;
			BinaryShortRaster ^result = gcnew BinaryShortRaster();
			result->Filename = Filename;
			result->Projection = Projection;
			result->NumRows = endRow - startRow + 1;
			result->NumColumns = endColumn - startColumn + 1;
			result->NumRowsInFile = NumRowsInFile;
			result->NumColumnsInFile = NumColumnsInFile;
			result->NoDataValue = NoDataValue;
			result->StartColumn = startColumn + StartColumn;
			result->StartRow = startRow + StartRow;
			result->EndColumn = endColumn + StartColumn;
			result->EndRow = EndRow + StartRow;

			// Reposition the "raster" so that it matches the window, not the whole raster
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
			if (IsInRam)
			{
				//result.ReadHeader(Filename);
				result->Data = gcnew array<array<short>^>(numRows);
				ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::CopyingValues, endRow);
				pm->StartValue = startRow;
				// copy values directly using both data structures
				for (int row = 0; row < numRows; row++)
				{
					result->Data[row] = gcnew array<short>(numCols);
					for (int col = 0; col < numCols; col++)
					{
						result->Data[row][col] = Data[startRow + row][startColumn + col];
					}
					pm->CurrentValue = row;
				}
				pm->Reset();
			}
			else
			{
				result->OpenWindow(Filename, startRow, endRow, startColumn, endColumn, inRam);
			}
			result->Value = gcnew ShortValueGrid(result);
			return result;
		}

		void BinaryShortRaster::GetWindowStatistics()
		{
			if (IsInRam)
			{
				// don't bother to do file calculations if the whole raster is in memory
				ShortRaster::GetWindowStatistics();
				return;
			}

			// The window was not in memory, so go ahead and get statistics for the window from the file.

			FileStream ^fs = gcnew FileStream(Filename, FileMode::Open, FileAccess::Read, FileShare::Read, NumColumns * ByteSize);
			BinaryReader ^br = gcnew BinaryReader(fs);
			fs->Seek(HeaderSize, SeekOrigin::Begin);
			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, "Calculating Statistics for the entire raster " + Filename, NumRows);


			double total = 0;
			double sqrTotal = 0;
			int count = 0;
			int byteSize = ByteSize; // cache this for faster calcs
			short min = short::MaxValue;
			short max = short::MinValue;
			fs->Seek(StartRow * ByteSize * NumColumnsInFile, SeekOrigin::Current); // To top edge of the Window


			for (int row = 0; row < NumRows; row++)
			{
				fs->Seek(StartColumn * byteSize, SeekOrigin::Current); // to the left edge of the window
				for (int col = 0; col < NumColumns; col++)
				{
					short val = br->ReadInt16();

					if (val != ShortNoDataValue || val < -30000)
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
				fs->Seek(NumColumnsInFile - EndRow - 1, SeekOrigin::Current); // skip to the end of this row.
				pm->CurrentValue = row;
			}
			Minimum = min;
			Maximum = max;
			NumValueCells = count;
			StdDeviation = safe_cast<float>(Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells)));
			br->Close();
		}

		void BinaryShortRaster::Open(String ^filename)
		{
			Open(filename, true);
		}

		void BinaryShortRaster::Open(String ^filename, bool inRam)
		{
			Filename = filename;
			ReadHeader(filename);
			if (inRam)
			{
				if (NumRowsInFile * NumColumnsInFile < 64000000)
				{
					IsInRam = true;
					Read();
				}
			}
			Value = gcnew ShortValueGrid(this);
		}

		void BinaryShortRaster::OpenWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool inRam)
		{
			Filename = filename;
			ReadHeader(filename);
			NumRows = endRow - startRow + 1;
			NumColumns = endColumn - startColumn + 1;


			StartColumn = startColumn;
			StartRow = startRow;
			EndColumn = endColumn;
			EndRow = EndRow;

			// Reposition the "raster" so that it matches the window, not the whole raster
			// X = [0] + [1] * column + [2] * row;
			// Y = [3] + [4] * column + [5] * row;

			// Translation only needs to change two coefficients
			Bounds->AffineCoefficients[0] = Bounds->AffineCoefficients[0] + Bounds->AffineCoefficients[1] * startColumn + Bounds->AffineCoefficients[2] * startRow;

			Bounds->AffineCoefficients[3] = Bounds->AffineCoefficients[3] + Bounds->AffineCoefficients[4] * startColumn + Bounds->AffineCoefficients[5] * startRow;


			if (inRam)
			{
				if (NumRows * NumColumns < 64000000)
				{
					IsInRam = true;
					Read();
				}
			}


			Value = gcnew ShortValueGrid(this);
		}

		void BinaryShortRaster::PasteRaster(IRaster ^sourceRaster, int startRow, int startColumn)
		{
			constexpr int byteSize = 2;

			if (sourceRaster->DataType != short::typeid)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "sourceRaster")->Replace("%S2", "BinaryShortRaster"));
			}
			ShortRaster ^sourceRasterT = safe_cast<ShortRaster^>(sourceRaster);

			if (startRow + sourceRaster->NumRows <= 0)
			{
				return; // sourceRaster is above this raster
			}
			if (startColumn + sourceRaster->NumColumns <= 0)
			{
				return; // sourceRaster is left of this raster
			}
			if (startRow > NumRows)
			{
				return; // sourceRaster is below this raster
			}
			if (startColumn > NumColumns)
			{
				return; // sourceRaster is to the right of this raster
			}
			if (sourceRaster->CellWidth != CellWidth || sourceRaster->CellHeight != CellHeight)
			{
				throw gcnew ArgumentException(MessageStrings::RastersNeedSameCellSize);
			}

			// These are specified in coordinates that match the source raster
			int sourceStartColumn = 0;
			int sourceStartRow = 0;
			int destStartColumn = startColumn;
			int destStartRow = startRow;

			int numPasteColumns = sourceRaster->NumColumns;
			int numPasteRows = sourceRaster->NumRows;


			// adjust range to cover only the overlapping sections
			if (startColumn < 0)
			{
				sourceStartColumn = -startColumn;
				destStartColumn = 0;
			}
			if (startRow < 0)
			{
				sourceStartRow = -startRow;
				destStartRow = 0;
			}

			if (numPasteRows + destStartRow > NumRows)
			{
				numPasteRows = (NumRows - destStartRow);
			}
			if (numPasteColumns + destStartColumn > NumColumns)
			{
				numPasteColumns = (NumColumns - destStartRow);
			}


			if (IsInRam) // ---------------------- RAM BASED ------------------------------------------------------
			{
				if (sourceRaster->IsInRam)
				{
					// both members are inram, so directly copy values.
					for (int row = 0; row < numPasteRows; row++)
					{
						for (int col = 0; col < numPasteColumns; col++)
						{
							// since we are copying direct, we don't have to do a type check on T 
							Data[destStartRow + row][destStartColumn + col] = sourceRasterT->Data[sourceStartRow + row][sourceStartColumn + col];
						}
					}
				}
				else
				{
					FileStream ^fs = gcnew FileStream(sourceRaster->Filename, FileMode::Open, FileAccess::Write, FileShare::None, (numPasteColumns) * byteSize);
					ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::ReadingValuesFrom_S->Replace("%S", sourceRaster->Filename), numPasteRows);
					fs->Seek(HeaderSize, SeekOrigin::Begin);

					// Position the binary reader at the top of the "sourceRaster"
					fs->Seek(sourceStartRow * sourceRaster->NumColumnsInFile * byteSize, SeekOrigin::Current);
					BinaryReader ^br = gcnew BinaryReader(fs);


					for (int row = 0; row < numPasteRows; row++)
					{
						// Position the binary reader at the beginning of the sourceRaster
						fs->Seek(byteSize * sourceStartColumn, SeekOrigin::Current);

						for (int col = 0; col < numPasteColumns; col++)
						{
							Data[destStartRow + row][destStartColumn + col] = br->ReadInt16();
						}
						pm->CurrentValue = row;
						fs->Seek(byteSize * (NumColumnsInFile - sourceStartColumn - numPasteColumns), SeekOrigin::Current);
					}

					br->Close();
				}
				// The statistics will have changed with the newly pasted data involved
				GetStatistics();
			}
			else // ----------------------------------------- FILE BASED ---------------------------------
			{
				FileStream ^writefs = gcnew FileStream(Filename, FileMode::Open, FileAccess::Write, FileShare::None, NumColumns * byteSize);
				BinaryWriter ^bWriter = gcnew BinaryWriter(writefs);

				ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::WritingValues_S->Replace("%S", Filename), numPasteRows);


				writefs->Seek(HeaderSize, SeekOrigin::Begin);
				writefs->Seek(destStartRow * NumColumnsInFile * byteSize, SeekOrigin::Current);
					// advance to top of paste window area

				if (sourceRaster->IsInRam)
				{
					// we can just write values


					for (int row = 0; row < numPasteColumns; row++)
					{
						// Position the binary reader at the beginning of the sourceRaster
						writefs->Seek(byteSize * destStartColumn, SeekOrigin::Current);

						for (int col = 0; col < numPasteColumns; col++)
						{
							short val = sourceRasterT->Data[sourceStartRow + row][sourceStartColumn + col];
							bWriter->Write(val);
						}
						pm->CurrentValue = row;
						writefs->Seek(byteSize * (NumColumnsInFile - destStartColumn - numPasteColumns), SeekOrigin::Current);
					}
				}
				else
				{
					// Since everything is handled from a file, we don't have to type check.  Just copy the bytes.

					FileStream ^readfs = gcnew FileStream(sourceRaster->Filename, FileMode::Open, FileAccess::Read, FileShare::Read, numPasteColumns * byteSize);
					BinaryReader ^bReader = gcnew BinaryReader(readfs);
					readfs->Seek(HeaderSize, SeekOrigin::Begin);
					readfs->Seek(sourceStartRow * sourceRaster->NumColumnsInFile * byteSize, SeekOrigin::Current);
						// advances to top of paste window area

					for (int row = 0; row < numPasteRows; row++)
					{
						readfs->Seek(sourceStartColumn * byteSize, SeekOrigin::Current);
						writefs->Seek(destStartColumn * byteSize, SeekOrigin::Current);
						array<Byte> ^rowData = bReader->ReadBytes(numPasteColumns * byteSize);
						bWriter->Write(rowData);
						readfs->Seek(sourceRaster->NumColumnsInFile - sourceStartColumn - numPasteColumns, SeekOrigin::Current);
						writefs->Seek(NumColumnsInFile - destStartColumn - numPasteColumns, SeekOrigin::Current);
					}
					bReader->Close();
				}
				bWriter->Close();
			}
		}

		void BinaryShortRaster::Read()
		{
			FileStream ^fs = gcnew FileStream(Filename, FileMode::Open, FileAccess::Read, FileShare::Read, NumColumns * ByteSize);
			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, MessageStrings::ReadingValuesFrom_S->Replace("%S", Filename), NumRows);
			fs->Seek(HeaderSize, SeekOrigin::Begin);

			// Position the binary reader at the top of the "window"
			fs->Seek(StartRow * NumColumnsInFile * ByteSize, SeekOrigin::Current);
			BinaryReader ^br = gcnew BinaryReader(fs);

			double total = 0;
			double sqrTotal = 0;
			Data = gcnew array<array<short>^>(NumRows);


			short min = short::MaxValue;
			short max = short::MinValue;

			for (int row = 0; row < NumRows; row++)
			{
				Data[row] = gcnew array<short>(NumColumns);


				// Position the binary reader at the beginning of the window
				fs->Seek(4 * StartColumn, SeekOrigin::Current);

				for (int col = 0; col < NumColumns; col++)
				{
					short val = br->ReadInt16();

					Data[row][col] = val;

					if (val != ShortNoDataValue || val < -30000)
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
						NumValueCells++;
					}
				}
				pm->CurrentValue = row;
				fs->Seek(ByteSize * (NumColumnsInFile - EndColumn - 1), SeekOrigin::Current);
			}
			Maximum = max;
			Minimum = min;


			StdDeviation = Math::Sqrt((sqrTotal / NumValueCells) - (total / NumValueCells) * (total / NumValueCells));

			br->Close();
		}

		void BinaryShortRaster::ReadHeader(String ^filename)
		{
			// Our older formats used ASCII encoding for the characters, not Unicode.  The difference is that in the old fashion method,
			// of ASCII, each character is a single byte.  In Unicode, it is two bytes.  if we write Future binary handlers, however, they should use unicode,
			// not ASCII, and strings should just use the converter which has a string length followed by the unicode strings.
			BinaryReader ^br = gcnew BinaryReader(gcnew FileStream(filename, FileMode::Open));
			StartColumn = 0;
			NumColumns = br->ReadInt32();
			NumColumnsInFile = NumColumns;
			EndColumn = NumColumns - 1;
			StartRow = 0;
			NumRows = br->ReadInt32();
			NumRowsInFile = NumRows;
			EndRow = NumRows - 1;
			Bounds = gcnew RasterBounds(NumRows, NumColumns, gcnew array<double> {0.0, 1.0, 0.0, NumRows, 0.0, -1.0});
			CellWidth = br->ReadDouble();
			Bounds->AffineCoefficients[5] = -br->ReadDouble(); // dy
			Xllcenter = br->ReadDouble();
			Yllcenter = br->ReadDouble();
			RasterDataTypes dataType = safe_cast<RasterDataTypes>(br->ReadInt32());
			if (dataType != RasterDataTypes::SHORT)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", filename)->Replace("%S2", "BinaryShortRaster"));
			}
			ShortNoDataValue = br->ReadInt16();

			String ^proj = Encoding::ASCII->GetString(br->ReadBytes(255))->Replace('\0', ' ')->Trim();
			Projection = gcnew ProjectionInfo();
			Projection->ReadProj4String(proj);
			Notes = Encoding::ASCII->GetString(br->ReadBytes(255))->Replace('\0', ' ')->Trim();
			if (Notes != nullptr)
			{
				if (Notes->Length == 0)
				{
					Notes = nullptr;
				}
			}
			br->Close();
		}

		array<short> ^BinaryShortRaster::ReadRow(int row)
		{
			FileStream ^fs = gcnew FileStream(Filename, FileMode::Open, FileAccess::Read, FileShare::Read, NumColumnsInFile * ByteSize);
			fs->Seek(HeaderSize, SeekOrigin::Begin);
			fs->Seek(row * NumColumnsInFile * ByteSize, SeekOrigin::Current);
			BinaryReader ^br = gcnew BinaryReader(fs);
			array<short> ^result = gcnew array<short>(NumColumnsInFile);

			for (int col = 0; col < NumColumnsInFile; col++)
			{
				result[col] = br->ReadInt16();
			}


			br->Close();
			return result;
		}

		void BinaryShortRaster::Save()
		{
			Write(Filename);
		}

		void BinaryShortRaster::WriteHeader(String ^filename)
		{
			BinaryWriter ^bw = gcnew BinaryWriter(gcnew FileStream(filename, FileMode::OpenOrCreate));
			bw->Write(NumColumnsInFile);
			bw->Write(NumRowsInFile);
			bw->Write(CellWidth);
			bw->Write(CellHeight);
			bw->Write(Xllcenter);
			bw->Write(Yllcenter);
			constexpr int val = safe_cast<int>(RasterDataTypes::SHORT);
			bw->Write(val);
			bw->Write(ShortNoDataValue);

			// These are each 256 bytes because they are ASCII encoded, not the standard DotNet Unicode
			array<Byte> ^proj = gcnew array<Byte>(255);
			if (Projection != nullptr)
			{
				array<Byte> ^temp = Encoding::ASCII->GetBytes(Projection->ToProj4String());
				int len = Math::Min(temp->Length, 255);
				for (int i = 0; i < len; i++)
				{
					proj[i] = temp[i];
				}
			}
			bw->Write(proj);
			array<Byte> ^note = gcnew array<Byte>(255);
			if (Notes != nullptr)
			{
				array<Byte> ^temp = Encoding::ASCII->GetBytes(Notes);
				int len = Math::Min(temp->Length, 255);
				for (int i = 0; i < len; i++)
				{
					note[i] = temp[i];
				}
			}
			bw->Write(note);
			bw->Close();
		}

		void BinaryShortRaster::WriteValue(int row, int column, short value)
		{
			FileStream ^fs = gcnew FileStream(Filename, FileMode::Open, FileAccess::Write, FileShare::None);
			fs->Seek(HeaderSize, SeekOrigin::Begin);
			fs->Seek(row * NumColumnsInFile * ByteSize, SeekOrigin::Current);
			fs->Seek(column * ByteSize, SeekOrigin::Current);
			BinaryWriter ^bw = gcnew BinaryWriter(fs);
			bw->Write(value);
			bw->Close();
		}

		void BinaryShortRaster::Write(String ^filename)
		{
			FileStream ^fs;
			BinaryWriter ^bw;
			ProgressMeter ^pm = gcnew ProgressMeter(ProgressHandler, "Writing values to " + filename, NumRows);
			Int64 expectedByteCount = NumRows * NumColumns * ByteSize;
			if (expectedByteCount < 1000000)
			{
				pm->StepPercent = 5;
			}
			if (expectedByteCount < 5000000)
			{
				pm->StepPercent = 10;
			}
			if (expectedByteCount < 100000)
			{
				pm->StepPercent = 50;
			}
			if (this->IsFullyWindowed() == false)
			{
				FileInfo ^fi = gcnew FileInfo(filename);
				// if the following test fails, then the target raster doesn't fit the bill for pasting into, so clear it and write a new one.
				if (fi->Length == HeaderSize + ByteSize * NumColumnsInFile * NumRowsInFile)
				{
					WriteHeader(filename);
					// assume that we already have a file set up for us, and just write the window of values into the appropriate place.
					fs = gcnew FileStream(filename, FileMode::OpenOrCreate, FileAccess::Write, FileShare::None, ByteSize * NumColumns);
					fs->Seek(HeaderSize, SeekOrigin::Begin);
					fs->Seek(ByteSize * StartRow, SeekOrigin::Current);
					bw = gcnew BinaryWriter(fs); // encoding doesn't matter because we don't have characters


					for (int row = 0; row < NumRows; row++)
					{
						fs->Seek(StartColumn * ByteSize, SeekOrigin::Current);
						for (int col = 0; col < NumColumns; col++)
						{
							// this is the only line that is type dependant, but I don't want to type check on every value
							bw->Write(Data[row][col]);
						}
						fs->Flush(); // Since I am buffering, make sure that I write the buffered data before seeking
						fs->Seek((NumColumnsInFile - EndColumn - 1) * ByteSize, SeekOrigin::Current);
						pm->CurrentValue = row;
					}


					pm->Reset();
					bw->Close();
					return;
				}
			}

			if (File::Exists(filename))
			{
				File::Delete(filename);
			}
			WriteHeader(filename);

			// Open as append and it will automatically skip the header for us.
			fs = gcnew FileStream(filename, FileMode::Append, FileAccess::Write, FileShare::None, ByteSize * NumColumnsInFile);
			bw = gcnew BinaryWriter(fs);
			// the row and column counters here are relative to the whole file, not just the window that is currently in memory.
			pm->EndValue = NumRowsInFile;


			for (int row = 0; row < NumRowsInFile; row++)
			{
				for (int col = 0; col < NumColumnsInFile; col++)
				{
					if (row < StartRow || row > EndRow || col < StartColumn || col > EndColumn)
					{
						bw->Write(ShortNoDataValue);
					}
					else
					{
						bw->Write(Data[row - StartRow][col - StartColumn]);
					}
				}
				pm->CurrentValue = row;
			}


			fs->Flush(); // flush anything that hasn't gotten written yet.
			pm->Reset();
			bw->Close();
		}

		int BinaryShortRaster::ByteSize::get()
		{
			return 2;
		}

		RasterFileTypes BinaryShortRaster::FileType::get()
		{
			return RasterFileTypes::BINARY;
		}

		int BinaryShortRaster::NumBands::get()
		{
			return 1;
		}

		int BinaryShortRaster::HeaderSize::get()
		{
			return 554 + ByteSize;
		}
	}
}
