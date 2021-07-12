#include "StatisticalEventArgs.h"

using namespace System;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		StatisticalEventArgs::StatisticalEventArgs(Statistics ^statistics)
		{
			_stats = statistics;
		}

		Statistics ^StatisticalEventArgs::Statistics::get()
		{
			return _stats;
		}

		void StatisticalEventArgs::Statistics::set(Statistics ^value)
		{
			_stats = value;
		}
	}
}
