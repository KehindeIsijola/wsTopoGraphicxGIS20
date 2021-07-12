#include "RasterSymbolizer.h"
#include "../Vectors/IFeatureSymbolizerOld.h"
#include "IShadedRelief.h"
#include "IRasterLayer.h"
#include "IColorScheme.h"
#include "ColorScheme.h"
#include "../ColorSchemes.h"
#include "ColorCategory.h"
#include "RasterEditorSettings.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		bool RasterSymbolizer::ColorSchemeHasUpdated::get()
		{
			return _colorSchemeHasUpdated;
		}

		void RasterSymbolizer::ColorSchemeHasUpdated::set(bool value)
		{
			_colorSchemeHasUpdated = value;
			if (_colorSchemeHasUpdated)
			{
				ColorSchemeHasChanged = true;
			}
		}

		bool RasterSymbolizer::MeshHasChanged::get()
		{
			return _meshHasChanged;
		}

		void RasterSymbolizer::MeshHasChanged::set(bool value)
		{
			_meshHasChanged = value;
		}

		RasterSymbolizer::RasterSymbolizer(IRasterLayer ^layer)
		{
			SetParentItem(layer);
			_parentLayer = layer;
			_raster = layer->DataSet;

			Configure();
		}

		RasterSymbolizer::RasterSymbolizer()
		{
			Configure();
		}

		void RasterSymbolizer::Configure()
		{
			_elevationFactor = 1 / 3640000.0f;
			_isElevation = true;
			_extrusion = 1;
			_shadedRelief = gcnew ShadedRelief();
			_noDataColor = Color::Transparent;
			Scheme = gcnew ColorScheme();
			if (_raster != nullptr)
			{
				_scheme->ApplyScheme(ColorSchemes::FallLeaves, _raster);
			}
		}

		void RasterSymbolizer::CreateHillShade()
		{
			_hillshade = Raster->CreateHillShade(_shadedRelief);
		}

		void RasterSymbolizer::CreateHillShade(IProgressHandler ^progressHandler)
		{
			_hillshade = Raster->CreateHillShade(_shadedRelief, progressHandler);
		}

		Bitmap ^RasterSymbolizer::CreateBitmap()
		{
			String ^filename = System::IO::Path::ChangeExtension(_raster->Filename, ".bmp");
			Bitmap ^bmp = gcnew Bitmap(_raster->NumRows, _raster->NumColumns, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
			bmp->Save(filename); // this is needed so that lockbits doesn't cause exceptions
			_raster->DrawToBitmap(this, bmp);
			bmp->Save(filename);
			return bmp;
		}

		Color ^RasterSymbolizer::GetColor(double value)
		{
			if (value == Raster->NoDataValue)
			{
				return NoDataColor;
			}
			for each (ColorCategory ^cb in _scheme->Categories)
			{
				if (cb->Contains(value))
				{
					return cb->CalculateColor(value);
				}
			}
			return Color::Transparent;
		}

		void RasterSymbolizer::Refresh()
		{
			OnColorSchemeChanged();
			_meshHasChanged = true;
		}

		void RasterSymbolizer::PaintShadingToBitmap(Bitmap ^bitmap, IProgressHandler ^progressHandler)
		{
			System::Drawing::Imaging::BitmapData ^bmpData;

			if (_hillshade == nullptr)
			{
				return;
			}



			// Create a new Bitmap and use LockBits combined with Marshal.Copy to get an array of bytes to work with.

			Rectangle ^rect = gcnew Rectangle(0, 0, bitmap->Width, bitmap->Height);
			try
			{
				bmpData = bitmap->LockBits(rect, System::Drawing::Imaging::ImageLockMode::ReadWrite, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
			}
			catch (ArgumentException ^ex)
			{
				if (ex->ParamName == "format")
				{
					throw gcnew BitmapFormatException();
				}
				Components->LogManager.DefaultLogManager.Exception(ex);
				throw;
			}
			int numBytes = bmpData->Stride * bmpData->Height;
			array<Byte> ^rgbData = gcnew array<Byte>(numBytes);
			System::Runtime::InteropServices::Marshal::Copy(bmpData->Scan0, rgbData, 0, numBytes);


			array<array<float>^> ^hillshade = _hillshade;

			ProgressMeter ^pm = gcnew ProgressMeter(progressHandler, MessageStrings::PaintingHillshade, bitmap->Height);
			if (bitmap->Width * bitmap->Height < 100000)
			{
				pm->StepPercent = 50;
			}
			if (bitmap->Width * bitmap->Height < 500000)
			{
				pm->StepPercent = 10;
			}
			if (bitmap->Width * bitmap->Height < 1000000)
			{
				pm->StepPercent = 5;
			}
			for (int row = 0; row < bitmap->Height; row++)
			{
				for (int col = 0; col < bitmap->Width; col++)
				{
					int offset = row * bmpData->Stride + col * 4;
					Byte b = rgbData[offset];
					Byte g = rgbData[offset + 1];
					Byte r = rgbData[offset + 2];

					//  rgbData[offset + 3] = a; don't worry about alpha


					int red = Convert::ToInt32(r * hillshade[row][col]);
					int green = Convert::ToInt32(g * hillshade[row][col]);
					int blue = Convert::ToInt32(b * hillshade[row][col]);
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

					rgbData[offset] = b;
					rgbData[offset + 1] = g;
					rgbData[offset + 2] = r;
				}
				pm->CurrentValue = row;
			}
			pm->Reset();
			// Copy the values back into the bitmap
			System::Runtime::InteropServices::Marshal::Copy(rgbData, 0, bmpData->Scan0, numBytes);
			bitmap->UnlockBits(bmpData);

			return;
		}

		void RasterSymbolizer::Validate()
		{
			_colorSchemeHasUpdated = false;
			OnColorSchemeChanged();
		}

		bool RasterSymbolizer::ColorSchemeHasChanged::get()
		{
			return _colorSchemeHasChanged;
		}

		void RasterSymbolizer::ColorSchemeHasChanged::set(bool value)
		{
			_colorSchemeHasChanged = value;
		}

		bool RasterSymbolizer::DrapeVectorLayers::get()
		{
			return _drapeVectorLayers;
		}

		void RasterSymbolizer::DrapeVectorLayers::set(bool value)
		{
			_drapeVectorLayers = value;
			OnColorSchemeChanged();
		}

		RasterEditorSettings ^RasterSymbolizer::EditorSettings::get()
		{
			return _scheme->EditorSettings;
		}

		void RasterSymbolizer::EditorSettings::set(RasterEditorSettings ^value)
		{
			_scheme->EditorSettings = value;
		}

		float RasterSymbolizer::ElevationFactor::get()
		{
			return _elevationFactor;
		}

		void RasterSymbolizer::ElevationFactor::set(float value)
		{
			_elevationFactor = value;
			_meshHasChanged = true;
		}

		float RasterSymbolizer::Extrusion::get()
		{
			return _extrusion;
		}

		void RasterSymbolizer::Extrusion::set(float value)
		{
			_extrusion = value;
			_meshHasChanged = true;
		}

		array<array<float>^> ^RasterSymbolizer::HillShade::get()
		{
			if (_shadedRelief->IsUsed == false)
			{
				return nullptr;
			}
			if (ShadedRelief->HasChanged || _hillshade == nullptr)
			{
				_hillshade = Raster->CreateHillShade(ShadedRelief);
			}
			return _hillshade;
		}

		void RasterSymbolizer::HillShade::set(array<array<float>^> ^value)
		{
			_hillshade = value;
		}

		IFeatureSymbolizerOld ^RasterSymbolizer::ImageOutline::get()
		{
			return _imageOutline;
		}

		void RasterSymbolizer::ImageOutline::set(IFeatureSymbolizerOld ^value)
		{
			_imageOutline = value;
			OnSymbologyChange();
		}

		bool RasterSymbolizer::IsElevation::get()
		{
			return _isElevation;
		}

		void RasterSymbolizer::IsElevation::set(bool value)
		{
			_isElevation = value;
			_meshHasChanged = true;
		}

		bool RasterSymbolizer::IsVisible::get()
		{
			return _isVisible;
		}

		void RasterSymbolizer::IsVisible::set(bool value)
		{
			_isVisible = value;
		}

		Color ^RasterSymbolizer::NoDataColor::get()
		{
			return _noDataColor;
		}

		void RasterSymbolizer::NoDataColor::set(Color ^value)
		{
			_noDataColor = value;
			OnColorSchemeChanged();
		}

		IRaster ^RasterSymbolizer::Raster::get()
		{
			return _raster;
		}

		void RasterSymbolizer::Raster::set(IRaster ^value)
		{

			_raster = value;
			if (_raster != nullptr)
			{
				_scheme->CreateCategories(_raster);
			}
		}

		IRasterLayer ^RasterSymbolizer::ParentLayer::get()
		{
			return _parentLayer;
		}

		void RasterSymbolizer::ParentLayer::set(IRasterLayer ^value)
		{
			_parentLayer = value;
		}

		float RasterSymbolizer::Opacity::get()
		{
			return _scheme == nullptr ? 1 : _scheme->Opacity;
		}

		void RasterSymbolizer::Opacity::set(float value)
		{
			if (_scheme == nullptr)
			{
				return;
			}
			_opacity = value;
		}

		IShadedRelief ^RasterSymbolizer::ShadedRelief::get()
		{
			return _shadedRelief;
		}

		void RasterSymbolizer::ShadedRelief::set(IShadedRelief ^value)
		{
			_shadedRelief = value;
			// still not sure what kind of update to use here, if any 
		}

		bool RasterSymbolizer::IsSmoothed::get()
		{
			return _isSmoothed;
		}

		void RasterSymbolizer::IsSmoothed::set(bool value)
		{
			_isSmoothed = value;
		}

		IColorScheme ^RasterSymbolizer::Scheme::get()
		{
			return _scheme;
		}

		void RasterSymbolizer::Scheme::set(IColorScheme ^value)
		{
			if (_scheme != nullptr)
			{
				_scheme->SetParentItem(nullptr);
			}
			_scheme = value;
			if (_scheme != nullptr)
			{
				_scheme->SetParentItem(_parentLayer);
			}
		}

		void RasterSymbolizer::OnColorSchemeUpdated()
		{
			ColorSchemeHasChanged = false;
			_colorSchemeHasUpdated = true;
			ColorSchemeUpdated(this, gcnew EventArgs());
		}

		void RasterSymbolizer::OnColorSchemeChanged()
		{
			_colorSchemeHasChanged = true;
			ColorSchemeChanged(this, gcnew EventArgs());
		}

		void RasterSymbolizer::OnSymbologyChange()
		{
			_symbologyHasChanged = true;
			SymbologyChanged(this, gcnew EventArgs());
		}
	}
}
