#include "BinaryRasterProvider.h"
#include "../IDataSet.h"
#include "IRaster.h"
#include "Internal/Generic/BgdRaster.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		List<IDataSet^> ^BinaryRasterProvider::Open()
		{
			// This data provider uses a file format, and not the 'other data' methods.;
			return nullptr;
		}

		IRaster ^BinaryRasterProvider::Open(String ^filename)
		{

			RasterDataTypes FileDataType = GetDataType(filename);
			switch (FileDataType)
			{
				case RasterDataTypes::SINGLE:
				{
					BgdRaster<float> ^fRast = gcnew BgdRaster<float>(filename);
					fRast->ProgressHandler = _progressHandler;
					fRast->Open();
					return fRast;
				}
				case RasterDataTypes::DOUBLE:
				{
					BgdRaster<double> ^dRast = gcnew BgdRaster<double>(filename);
					dRast->ProgressHandler = _progressHandler;
					dRast->Open();
					return dRast;
				}
				case RasterDataTypes::SHORT:
				{
					BgdRaster<short> ^sRast = gcnew BgdRaster<short>(filename);
					sRast->ProgressHandler = _progressHandler;
					sRast->Open();
					return sRast;
				}
				case RasterDataTypes::INTEGER:
				{
					BgdRaster<int> ^iRast = gcnew BgdRaster<int>(filename);
					iRast->ProgressHandler = _progressHandler;
					iRast->Open();
					return iRast;
				}
				default:
					return nullptr;
			}
		}

		IDataSet ^BinaryRasterProvider::IDataProvider_Open(String ^filename)
		{
			return Open(filename);
		}

		IRaster ^BinaryRasterProvider::Create(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options)
		{

			if (dataType == short::typeid)
			{
				BgdRaster<short> ^r = gcnew BgdRaster<short>(ySize, xSize);
				r->Filename = name;
				return r;
			}
			if (dataType == int::typeid)
			{
				BgdRaster<int> ^r = gcnew BgdRaster<int>(ySize, xSize);
				r->Filename = name;
				return r;
			}
			if (dataType == float::typeid)
			{
				BgdRaster<float> ^r = gcnew BgdRaster<float>(ySize, xSize);
				r->Filename = name;
				return r;
			}
			if (dataType == double::typeid)
			{
				BgdRaster<double> ^r = gcnew BgdRaster<double>(ySize, xSize);
				r->Filename = name;
				return r;
			}
			if (dataType == Byte::typeid)
			{
				BgdRaster<Byte> ^r = gcnew BgdRaster<Byte>(ySize, xSize);
				r->Filename = name;
				return r;
			}

			return nullptr;

		}

		RasterDataTypes BinaryRasterProvider::GetDataType(String ^filename)
		{
			System::IO::BinaryReader ^br = gcnew System::IO::BinaryReader(gcnew System::IO::FileStream(filename, System::IO::FileMode::Open));
			br->ReadInt32(); // NumColumns
			br->ReadInt32(); // NumRows
			br->ReadDouble(); // CellWidth
			br->ReadDouble(); // CellHeight
			br->ReadDouble(); // xllcenter
			br->ReadDouble(); // yllcenter
			RasterDataTypes result = safe_cast<RasterDataTypes>(br->ReadInt32());
			br->Close();
			return result;
		}

		String ^BinaryRasterProvider::DialogReadFilter::get()
		{
			return "Binary Files (*.bgd)|*.bgd";
		}

		String ^BinaryRasterProvider::DialogWriteFilter::get()
		{
			return "Binary Files (*.bgd)|*.bgd";
		}

		String ^BinaryRasterProvider::Name::get()
		{
			return "TopoGraphicxGIS";
		}

		String ^BinaryRasterProvider::Description::get()
		{
			return "This data provider uses a file format, and not the 'other data' methods.";
		}

		IProgressHandler ^BinaryRasterProvider::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void BinaryRasterProvider::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}
	}
}
