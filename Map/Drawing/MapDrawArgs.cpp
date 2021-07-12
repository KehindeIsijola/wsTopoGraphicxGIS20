#include "MapDrawArgs.h"
#include "MapArgs.h"
#include "IMapFrame.h"

using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapDrawArgs::MapDrawArgs(Graphics ^inGraphics, Rectangle ^clipRectangle, IMapFrame ^inMapFrame)
		{
			_graphics = inGraphics;
			_geoGraphics = gcnew MapArgs(clipRectangle, inMapFrame->Extents);

			_clipRectangle = clipRectangle;
		}

		MapDrawArgs::MapDrawArgs(Graphics ^inGraphics, Rectangle ^clipRectangle, MapArgs ^inGeoGraphics)
		{
			_graphics = inGraphics;
			_clipRectangle = clipRectangle;
		}

		Graphics ^MapDrawArgs::Graphics::get()
		{
			return _graphics;
		}

		void MapDrawArgs::Graphics::set(Graphics ^value)
		{
			_graphics = value;
		}

		MapArgs ^MapDrawArgs::GeoGraphics::get()
		{
			return _geoGraphics;
		}

		void MapDrawArgs::GeoGraphics::set(MapArgs ^value)
		{
			_geoGraphics = value;
		}

		Rectangle ^MapDrawArgs::ClipRectangle::get()
		{
			return _clipRectangle;
		}

		void MapDrawArgs::ClipRectangle::set(Rectangle ^value)
		{
			_clipRectangle = value;
		}
	}
}
