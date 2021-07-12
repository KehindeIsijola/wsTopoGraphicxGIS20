#include "ReSampleCells.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
using namespace MapWindow::Map;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Rasters
		{

			IRaster ^ReSampleCells::ReSample(IRaster ^input1, double cellHeight, double cellWidth, String ^destFilename)
			{
				return ReSample(input1, cellHeight, cellWidth,destFilename,nullptr);
			}

			IRaster ^ReSampleCells::ReSample(IRaster ^input1, double cellHeight, double cellWidth, String ^destFilename, IProgressHandler ^progressHandler)
			{
				if (input1 == nullptr)
				{
					return nullptr;
				}

				IEnvelope ^envelope = input1->Bounds.Envelope;

				if (cellHeight == 0)
				{
					cellHeight = envelope->Height / 256;
				}
				if (cellWidth == 0)
				{
					cellWidth = envelope->Width / 256;
				}

				//Calculate new number of columns and rows
				int noOfCol = Convert::ToInt32(Math::Abs(envelope->Width / cellWidth));
				int noOfRow = Convert::ToInt32(Math::Abs(envelope->Height / cellHeight));


				IRaster ^output = Raster::Create(destFilename, "", noOfCol, noOfRow, 1, input1->DataType, gcnew array<String^> {""});
				RasterBounds ^bound = gcnew RasterBounds(noOfRow, noOfCol, envelope);
				output->Bounds = bound;

				output->NoDataValue = input1->NoDataValue;

				RcIndex ^index1;
				int max = (output->Bounds.NumRows);
				ProgressMeter ^pm = gcnew ProgressMeter(progressHandler, "ReSize Cells", max);
				//Loop throug every cell for new value

				for (int i = 0; i < max; i++)
				{
					for (int j = 0; j < output->Bounds.NumColumns; j++)
					{
						//Projet the cell position to Map
						Coordinate ^cellCenter = output->CellToProj(i, j);
						index1 = input1->ProjToCell(cellCenter);

						double val;
						if (index1->Row <= input1->EndRow && index1->Column <= input1->EndColumn && index1->Row > -1 && index1->Column > -1)
						{
							if (input1->Value[index1->Row, index1->Column] == input1->NoDataValue)
							{
								val = output->NoDataValue;
							}
							else
							{
								val = input1->Value[index1->Row, index1->Column];
							}
						}
						else
						{
							val = output->NoDataValue;
						}

						output->Value[i, j] = val;
					}
					pm->CurrentPercent = i;
				}

				output->Save();
				pm->Reset();
				return output;
			}
		}
	}
}
