#include "NavigateEventArgs.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		NavigateEventArgs::NavigateEventArgs(String ^path)
		{
			_path = path;
		}

		String ^NavigateEventArgs::Path::get()
		{
			return _path;
		}

		void NavigateEventArgs::Path::set(String ^value)
		{
			_path = value;
		}
	}
}
