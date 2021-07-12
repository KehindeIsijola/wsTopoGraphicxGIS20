#include "GeoDrawCompletedArgs.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace GeoMap
	{

		GeoDrawCompletedArgs::GeoDrawCompletedArgs(MapDrawArgs ^args, bool inCancelled) : MapDrawArgs(args->Graphics, args->ClipRectangle, args->GeoGraphics)
		{
			_cancelled = inCancelled;


		}

		GeoDrawCompletedArgs::GeoDrawCompletedArgs(MapDrawArgs ^args, System::Exception ^inException) : MapDrawArgs(args->Graphics, args->ClipRectangle, args->GeoGraphics)
		{

			_exception = inException;

		}

		bool GeoDrawCompletedArgs::Cancelled::get()
		{
			return _cancelled;
		}

		void GeoDrawCompletedArgs::Cancelled::set(bool value)
		{
			_cancelled = value;
		}

		System::Exception ^GeoDrawCompletedArgs::Exception::get()
		{
			return _exception;
		}

		void GeoDrawCompletedArgs::Exception::set(System::Exception ^value)
		{
			_exception = value;
		}
	}
}
