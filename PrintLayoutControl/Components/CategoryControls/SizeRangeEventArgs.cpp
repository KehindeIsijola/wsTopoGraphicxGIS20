#include "SizeRangeEventArgs.h"
#include "FeatureSizeRange.h"

using namespace System;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		SizeRangeEventArgs::SizeRangeEventArgs(double startSize, double endSize, IFeatureSymbolizer ^template_Renamed, bool useSizeRange)
		{
			_startSize = startSize;
			_endSize = endSize;
			_template = template_Renamed;
			_useSizeRange = useSizeRange;
		}

		SizeRangeEventArgs::SizeRangeEventArgs(FeatureSizeRange ^range)
		{
			_startSize = range->Start;
			_endSize = range->End;
			_template = range->Symbolizer;
			_useSizeRange = range->UseSizeRange;
		}

		double SizeRangeEventArgs::StartSize::get()
		{
			return _startSize;
		}

		void SizeRangeEventArgs::StartSize::set(double value)
		{
			_startSize = value;
		}

		double SizeRangeEventArgs::EndSize::get()
		{
			return _endSize;
		}

		void SizeRangeEventArgs::EndSize::set(double value)
		{
			_endSize = value;
		}

		bool SizeRangeEventArgs::UseSizeRange::get()
		{
			return _useSizeRange;
		}

		void SizeRangeEventArgs::UseSizeRange::set(bool value)
		{
			_useSizeRange = value;
		}

		IFeatureSymbolizer ^SizeRangeEventArgs::Template::get()
		{
			return _template;
		}

		void SizeRangeEventArgs::Template::set(IFeatureSymbolizer ^value)
		{
			_template = value;
		}
	}
}
