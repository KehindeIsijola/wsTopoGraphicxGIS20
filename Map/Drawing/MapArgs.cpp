#include "MapArgs.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapArgs::MapArgs(Rectangle ^bufferRectangle, IEnvelope ^bufferEnvelope)
		{
			_bufferRectangle = bufferRectangle;
			_bufferEnvelope = bufferEnvelope;
		}

		MapArgs::MapArgs(Rectangle ^bufferRectangle, IEnvelope ^bufferEnvelope, Graphics ^g)
		{
			_bufferRectangle = bufferRectangle;
			_bufferEnvelope = bufferEnvelope;
			_graphics = g;
		}

		Rectangle ^MapArgs::ImageRectangle::get()
		{
			return _bufferRectangle;
		}

		IEnvelope ^MapArgs::GeographicExtents::get()
		{
			return _bufferEnvelope;
		}

		Graphics ^MapArgs::Device::get()
		{
			return _graphics;
		}

		double MapArgs::Dx::get()
		{
			return safe_cast<double>(_bufferRectangle->Width) / _bufferEnvelope->Width;
		}

		double MapArgs::Dy::get()
		{
			return safe_cast<double>(_bufferRectangle->Height) / _bufferEnvelope->Height;
		}

		double MapArgs::MinX::get()
		{
			return _bufferEnvelope->Minimum.X;
		}

		double MapArgs::MaxY::get()
		{
			return _bufferEnvelope->Maximum.Y;
		}
	}
}
