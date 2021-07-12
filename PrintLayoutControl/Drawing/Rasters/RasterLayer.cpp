#include "RasterLayer.h"
#include "IRasterSymbolizer.h"
#include "../ILayer.h"
#include "RasterSymbolizer.h"
#include "../ImageProjection.h"
#include "../ILegendItem.h"
#include "../Vectors/IFeatureLayer.h"

using namespace System;
using namespace System::IO;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Projections;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		RasterLayer::RasterLayer(String ^filename)
		{
			IRaster ^r = DataManager::DefaultDataManager::OpenRaster(filename);
			Configure(r);
		}

		RasterLayer::RasterLayer(String ^filename, IProgressHandler ^inProgressHandler)
		{
			Layer::ProgressHandler = inProgressHandler;
			IRaster ^r = DataManager::DefaultDataManager::OpenRaster(filename, true, inProgressHandler);
			Configure(r);
		}

		RasterLayer::RasterLayer(String ^filename, IProgressHandler ^inProgressHandler, ICollection<ILayer^> ^container) : Layer(container)
		{
			Layer::ProgressHandler = inProgressHandler;
			IRaster ^r = DataManager::DefaultDataManager::OpenRaster(filename, true, inProgressHandler);
			Configure(r);
		}

		RasterLayer::RasterLayer(IRaster ^raster)
		{
			Configure(raster);
		}

		RasterLayer::RasterLayer(IRaster ^raster, IProgressHandler ^inProgressHandler, ICollection<ILayer^> ^container) : Layer(container)
		{
			Layer::ProgressHandler = inProgressHandler;
			Configure(raster);
		}

		RasterLayer::RasterLayer(IRaster ^raster, IProgressHandler ^inProgressHandler)
		{
			Layer::ProgressHandler = inProgressHandler;
			Configure(raster);
		}

		void RasterLayer::Configure(IRaster ^raster)
		{
			DataSet = raster;
			_symbolizer = gcnew RasterSymbolizer(this);
			_symbolizer->ColorSchemeUpdated += _symbolizer_SymbologyUpdated;


		}

		void RasterLayer::DisposeObject(bool disposing)
		{
			// Grid is 

			if (disposing)
			{
				DataSet = nullptr;
				_symbolizer = nullptr;

			}

		}

		void RasterLayer::WriteBitmap()
		{
			WriteBitmap(Path::ChangeExtension(DataSet->Filename, ".bmp"), DataSet->ProgressHandler);
		}

		void RasterLayer::WriteBitmap(IProgressHandler ^progressHandler)
		{
			WriteBitmap(Path::ChangeExtension(DataSet->Filename, ".bmp"), progressHandler);
		}

		void RasterLayer::WriteBitmap(String ^filename)
		{
			WriteBitmap(filename, DataSet->ProgressHandler);
		}

		void RasterLayer::WriteBitmap(String ^filename, IProgressHandler ^progressHandler)
		{

			try
			{
				if (File::Exists(filename))
				{
					File::Delete(filename); // we expect textures to get overwritten a lot, so just delete this
				}
			}
			catch (...)
			{
				throw gcnew FileCantBeDeletedException(filename);
			}
			Bitmap ^bmp = gcnew Bitmap(DataSet->NumColumns, DataSet->NumRows, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
			bmp->Save(filename); // for some reason lockbits doesn't work unless we save a copy first.

			if (_symbolizer->DrapeVectorLayers == false)
			{
				// Generate the colorscheme, modified by hillshading if that hillshading is used all in one pass

				DataSet->DrawToBitmap(Symbolizer, bmp, progressHandler);
			}
			else
			{
				// work backwards.  when we get to this layer do the colorscheme.


				// First, use this raster and its colorschme to drop the background
				DataSet->PaintColorSchemeToBitmap(Symbolizer, bmp, progressHandler);



				// Set up a graphics object with a transformation pre-set so drawing a geographic coordinate
				// will draw to the correct location on the bitmap
				Graphics ^g = Graphics::FromImage(bmp);
				g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

				IEnvelope ^extents = DataSet->Bounds.Envelope;
				Rectangle ^target = gcnew Rectangle(0, 0, bmp->Width, bmp->Height);
				ImageProjection ^ip = gcnew ImageProjection(extents, target);



				// Cycle through each layer, and as long as it is not this layer, draw the bmp
				for each (ILegendItem ^layer in GetParentItem()->LegendItems)
				{
					// Temporarilly I am only interested in doing this for vector datasets
					IFeatureLayer ^fl = dynamic_cast<IFeatureLayer^>(layer);
					if (fl == nullptr)
					{
						continue;
					}

					fl->DrawSnapShot(g, ip);

				}

				if (Symbolizer->ShadedRelief->IsUsed)
				{
					// After we have drawn the underlying texture, apply a hillshade if it is requested
					Symbolizer->PaintShadingToBitmap(bmp, progressHandler);
				}
			}
			bmp->Save(Path::ChangeExtension(DataSet->Filename, ".bmp"), System::Drawing::Imaging::ImageFormat::Bmp);
			delete bmp;


			// Create a world file so that the bmp itself becomes geo-referenced
			String ^worldFile = Path::ChangeExtension(DataSet->Filename, ".bpw");
			if (File::Exists(worldFile))
			{
				File::Delete(worldFile);
			}
			FileStream ^fs = gcnew FileStream(worldFile, FileMode::CreateNew, FileAccess::Write);
			StreamWriter ^tw = gcnew StreamWriter(fs);

			// Affine Coefficients
			// X = 0 + 1 * column + 2 * row
			// Y = 3 + 4 * column + 5 * row
			array<double> ^aff = DataSet->Bounds.AffineCoefficients;
			tw->WriteLine(aff[1].ToString());
			tw->WriteLine(aff[2].ToString());
			tw->WriteLine(aff[4].ToString());
			tw->WriteLine(aff[5].ToString());
			tw->WriteLine(aff[0].ToString());
			tw->WriteLine(aff[3].ToString());
			tw->Close(); // closes both tw and fs

			// World file organization (six values written in string format on separate lines)
			// -----------------------
			// dx
			// rotationX
			// rotationY
			// dy
			// X - position
			// Y - position
			Symbolizer->Validate();
			// Symbolizer.ColorSchemeHasChanged = false;
			//OnColorSchemeUpdated();
			OnInvalidate(this, gcnew EventArgs());
			OnItemChanged();
		}

		void RasterLayer::OnExportData()
		{
			SaveFileDialog ^sfd = gcnew SaveFileDialog();
			sfd->Filter = DataManager::DefaultDataManager::RasterWriteFilter;
			if (sfd->ShowDialog() != DialogResult::OK)
			{
				return;
			}
			DataSet->SaveAs(sfd->FileName);
		}

		IRasterBounds ^RasterLayer::Bounds::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->Bounds;
			}
			return nullptr;
		}

		void RasterLayer::Bounds::set(IRasterBounds ^value)
		{
			if (DataSet != nullptr)
			{
				DataSet->Bounds = value;
			}
		}

		double RasterLayer::CellHeight::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->CellHeight;
			}
			return 0;
		}

		double RasterLayer::CellWidth::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->CellWidth;
			}
			return 0;
		}

		bool RasterLayer::Checked::get()
		{
			if (_symbolizer == nullptr)
			{
				return true;
			}
			return _symbolizer->IsVisible;
		}

		void RasterLayer::Checked::set(bool value)
		{
			if (_symbolizer == nullptr)
			{
				return;
			}
			if (value != _symbolizer->IsVisible)
			{
				IsVisible = value;


			}

		}

		Type ^RasterLayer::DataType::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->DataType;
			}
			return nullptr;
		}

		double RasterLayer::East::get()
		{
			if (DataSet != nullptr)
			{
				if (DataSet->Bounds != nullptr)
				{
					return DataSet->Bounds.Right();
				}
			}
			return 0;
		}

		float RasterLayer::ElevationFactor::get()
		{
			if (_symbolizer != nullptr)
			{
				return _symbolizer->ElevationFactor;
			}
			return 0.0f;
		}

		void RasterLayer::ElevationFactor::set(float value)
		{
			if (_symbolizer == nullptr)
			{
				return;
			}
			if (_symbolizer->ElevationFactor != value)
			{
				_symbolizer->ElevationFactor = value;

			}
		}

		IEnvelope ^RasterLayer::Envelope::get()
		{
			if (DataSet != nullptr)
			{
				if (DataSet->Bounds != nullptr)
				{
					return DataSet->Bounds.Envelope;
				}
			}
			return nullptr;
		}

		float RasterLayer::Extrusion::get()
		{
			if (_symbolizer != nullptr)
			{
				return _symbolizer->Extrusion;
			}
			return 0.0f;
		}

		void RasterLayer::Extrusion::set(float value)
		{
			if (_symbolizer == nullptr)
			{
				return;
			}
			if (_symbolizer->Extrusion != value)
			{
				_symbolizer->Extrusion = value;
			}
		}

		String ^RasterLayer::Filename::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->Filename;
			}
			return "No Raster Specified";
		}

		bool RasterLayer::IsVisible::get()
		{
			if (_symbolizer != nullptr)
			{
				return _symbolizer->IsVisible;
			}
			return false;
		}

		void RasterLayer::IsVisible::set(bool value)
		{
			_symbolizer->IsVisible = value;
			OnVisibleChanged(this, gcnew EventArgs());
		}

		IEnumerable<ILegendItem^> ^RasterLayer::LegendItems::get()
		{
			if (_symbolizer == nullptr)
			{
				return nullptr;
			}
			return _symbolizer->Scheme->Categories->Cast<ILegendItem^>();
		}

		String ^RasterLayer::LegendText::get()
		{
			if (_legendText == nullptr && DataSet != nullptr)
			{
				return DataSet->Name;
			}
			return _legendText;
		}

		void RasterLayer::LegendText::set(String ^value)
		{
			_legendText = value;
		}

		double RasterLayer::Maximum::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->Maximum;
			}
			return 0;
		}

		double RasterLayer::Minimum::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->Minimum;
			}
			return 0;
		}

		double RasterLayer::NoDataValue::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->NoDataValue;
			}
			return 0;
		}

		double RasterLayer::North::get()
		{
			if (DataSet != nullptr)
			{
				if (DataSet->Bounds != nullptr)
				{
					return DataSet->Bounds->Top();
				}
			}
			return 0;
		}

		int RasterLayer::NumBands::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->NumBands;
			}
			return 0;
		}

		int RasterLayer::NumColumns::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->NumColumns;
			}
			return 0;
		}

		int RasterLayer::NumRows::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->NumRows;
			}
			return 0;
		}

		ProjectionInfo ^RasterLayer::Projection::get()
		{
			if (DataSet != nullptr)
			{
				return DataSet->Projection;
			}
			return nullptr;
		}

		IRaster ^RasterLayer::DataSet::get()
		{
			return dynamic_cast<IRaster^>(Layer::DataSet);
		}

		void RasterLayer::DataSet::set(IRaster ^value)
		{
			Layer::DataSet = value;
		}

		IRasterSymbolizer ^RasterLayer::Symbolizer::get()
		{
			return _symbolizer;
		}

		void RasterLayer::Symbolizer::set(IRasterSymbolizer ^value)
		{
			if (_symbolizer == value)
			{
				return;
			}
			_symbolizer = value;
			_symbolizer->ParentLayer = this;
			_symbolizer->Scheme->SetParentItem(this);
			_symbolizer->ColorSchemeUpdated += _symbolizer_SymbologyUpdated;
		}

		double RasterLayer::South::get()
		{
			if (DataSet != nullptr)
			{
				if (DataSet->Bounds != nullptr)
				{
					return DataSet->Bounds.Bottom();
				}
			}
			return 0;
		}

		double RasterLayer::West::get()
		{
			if (DataSet != nullptr)
			{
				if (DataSet->Bounds != nullptr)
				{
					return DataSet->Bounds->Left();
				}
			}
			return 0;
		}

		void RasterLayer::_symbolizer_SymbologyUpdated(Object ^sender, EventArgs ^e)
		{
			OnItemChanged();
		}
	}
}
