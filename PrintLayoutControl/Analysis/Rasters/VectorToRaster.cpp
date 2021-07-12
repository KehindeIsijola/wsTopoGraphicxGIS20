#include "VectorToRaster.h"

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

		IRaster ^VectorToRaster::ToRaster(IFeatureSet ^fs, double %cellSize, String ^fieldName, String ^destFilename)
		{
			return ToRaster(fs, cellSize, fieldName, destFilename, "", gcnew array<String^> {}, nullptr);
		}

		IRaster ^VectorToRaster::ToRaster(IFeatureSet ^fs, double %cellSize, String ^fieldName, String ^destFilename, String ^driverCode, array<String^> ^options, IProgressHandler ^progressHandler)
		{
			IEnvelope ^env = fs->Envelope;
			if (cellSize == 0)
			{
				if (fs->Envelope->Width < fs->Envelope->Height)
				{
					cellSize = env->Width / 256;
				}
				else
				{
					cellSize = env->Height / 256;
				}
			}
			int w = safe_cast<int>(Math::Ceiling(env->Width / cellSize));
			if (w > 8000)
			{
				w = 8000;
				cellSize = env->Width / 8000;
			}
			int h = safe_cast<int>(Math::Ceiling(env->Height / cellSize));
			if (h > 8000)
			{
				cellSize = env->Height / 8000;
				h = 8000;
			}
			Bitmap ^bmp = gcnew Bitmap(w, h);
			Graphics ^g = Graphics::FromImage(bmp);
			g->Clear(Color::Transparent);
			g->SmoothingMode = SmoothingMode::None;
			g->TextRenderingHint = TextRenderingHint::SingleBitPerPixel;
			g->InterpolationMode = InterpolationMode::NearestNeighbor;
			Hashtable ^colorTable;
			MapArgs ^args = gcnew MapArgs(gcnew Rectangle(0, 0, w, h), env, g);

			switch (fs->FeatureType)
			{
				case FeatureTypes::Polygon:
				{
						MapPolygonLayer ^mpl = gcnew MapPolygonLayer(fs);
						PolygonScheme ^ps = gcnew PolygonScheme();
						colorTable = ps->GenerateUniqueColors(fs, fieldName);
						mpl->Symbology = ps;
						mpl->DrawRegions(args, gcnew List<IEnvelope^>(gcnew array<IEnvelope^> {env}));
				}
					break;
				case FeatureTypes::Line:
				{
						MapLineLayer ^mpl = gcnew MapLineLayer(fs);
						LineScheme ^ps = gcnew LineScheme();
						colorTable = ps->GenerateUniqueColors(fs, fieldName);
						mpl->Symbology = ps;
						mpl->DrawRegions(args, gcnew List<IEnvelope^>(gcnew array<IEnvelope^> {env}));
				}
					break;
				default:
				{
						MapPointLayer ^mpl = gcnew MapPointLayer(fs);
						PointScheme ^ps = gcnew PointScheme();
						colorTable = ps->GenerateUniqueColors(fs, fieldName);
						mpl->Symbology = ps;
						mpl->DrawRegions(args, gcnew List<IEnvelope^>(gcnew array<IEnvelope^> {env}));
				}
					break;
			}
			Type ^tp = fieldName == "FID" ? int::typeid : fs->DataTable.Columns[fieldName].DataType;

			if (tp == String::typeid)
			{
				tp = double::typeid; // We will try to convert to double if it is a string
			}
			Raster ^output = gcnew Raster();
			MWImageData ^image = gcnew MWImageData(bmp, env);
			ProgressMeter ^pm = gcnew ProgressMeter(progressHandler, "Converting To Raster Cells", h);

			output->CreateNew(destFilename, driverCode, w, h, 1, tp, options);
			output->Bounds = gcnew RasterBounds(h, w, env);
			List<RcIndex^> ^locations = gcnew List<RcIndex^>();
			List<String^> ^failureList = gcnew List<String^>();
			for (int row = 0; row < h; row++)
			{
				for (int col = 0; col < w; col++)
				{
					Color ^c = image->GetColor(row, col);
					if (c->A == 0)
					{
						output->Value[row, col] = output->NoDataValue;
					}
					else
					{
						if (colorTable->ContainsKey(c) == false)
						{
							if (c->A < 125)
							{
								output->Value[row, col] = output->NoDataValue;
								continue;
							}
							// Use a color matching distance to pick the closest member
							Object ^val = GetCellValue(w, h, row, col, image, c, colorTable, locations);

							output->Value[row, col] = GetDouble(val, failureList);
						}
						else
						{

							output->Value[row, col] = GetDouble(colorTable[c], failureList);
						}

					}


				}
				pm->CurrentValue = row;
			}
			constexpr int maxIterations = 5;
			int iteration = 0;
			while (locations->Count > 0)
			{
				List<RcIndex^> ^newLocations = gcnew List<RcIndex^>();
				for each (RcIndex ^location in locations)
				{
					Object ^val = GetCellValue(w, h, location->Row, location->Column, image, image->GetColor(location->Row, location->Column), colorTable, newLocations);
					output->Value[location->Row, location->Column] = GetDouble(val, failureList);
				}
				locations = newLocations;
				iteration++;
				if (iteration > maxIterations)
				{
					break;
				}
			}

			pm->Reset();
			return output;
		}

		double VectorToRaster::GetDouble(Object ^val, List<String^> ^failureList)
		{
			double dVal;
			String ^sVal = val->ToString();
			if (double::TryParse(sVal, dVal) == false)
			{
				if (failureList->Contains(sVal))
				{
					dVal = failureList->IndexOf(sVal);
				}
				else
				{
					failureList->Add(sVal);
					dVal = failureList->Count - 1;
				}
			}
			return dVal;
		}

		Object ^VectorToRaster::GetCellValue(int w, int h, int row, int col, MWImageData ^image, Color ^c, Hashtable ^colorTable, List<RcIndex^> ^locations)
		{
			double dmin = double::MaxValue;
			Object ^val = 0;
			bool empty = true;
			// Search 8 neighbor cells for likely blended neighbors
			// (otherwise distant shapes might match better incorrectly)
			for (int i = -1; i < 2; i++)
			{
				for (int j = -1; j < 2; j++)
				{
					if (i == j && j == 0)
					{
						continue;
					}
					if (row + i < 0 || row + i >= h)
					{
						continue;
					}
					if (col + j < 0 || col + j >= w)
					{
						continue;
					}
					Color ^nc = image->GetColor(row + i, col + j);
					if (colorTable->ContainsKey(nc) == false)
					{
						continue;
					}
					double d = (nc->R - c->R) * (nc->R - c->R) + (nc->G - c->G) * (nc->G - c->G) + (nc->B - c->B) * (nc->B - c->B);
					if (d >= dmin)
					{
						continue;
					}

					val = colorTable[nc];
					dmin = d;
					empty = false;
					image->SetColor(row, col, nc);
				}
			}
			if (empty)
			{
				locations->Add(gcnew RcIndex(row, col));
			}
			return val;
		}
	}
}
