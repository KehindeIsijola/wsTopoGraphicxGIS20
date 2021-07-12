#include "ClipArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
//using namespace TopoGraphicxGIS::Main;
//using namespace TopoGraphicxGIS::Data;
//using namespace TopoGraphicxGIS::Drawing;
//using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		ClipArgs::ClipArgs(List<Rectangle> ^clipRectangles)
		{
			_clipRegions = clipRectangles;
		}

		ClipArgs::ClipArgs(Rectangle ^clipRectangle)
		{
			_clipRegions = gcnew List<Rectangle>(gcnew array<Rectangle> {*clipRectangle});
		}

		List<Rectangle> ^ClipArgs::ClipRectangles::get()
		{
			return _clipRegions;
		}

		void ClipArgs::ClipRectangles::set(List<Rectangle> ^value)
		{
			_clipRegions = value;
		}
	}
}
