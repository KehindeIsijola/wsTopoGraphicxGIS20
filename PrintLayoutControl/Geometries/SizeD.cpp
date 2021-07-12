#include "SizeD.h"

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		SizeD::SizeD()
		{

		}

		SizeD::SizeD(double xSize, double ySize, double zSize)
		{
			_xSize = xSize;
			_ySize = ySize;
			_zSize = zSize;
		}

		double SizeD::XSize::get()
		{
			return _xSize;
		}

		void SizeD::XSize::set(double value)
		{
			_xSize = value;
		}

		double SizeD::YSize::get()
		{
			return _ySize;
		}

		void SizeD::YSize::set(double value)
		{
			_ySize = value;
		}

		double SizeD::ZSize::get()
		{
			return _zSize;
		}

		void SizeD::ZSize::set(double value)
		{
			_zSize = value;
		}
	}
}
