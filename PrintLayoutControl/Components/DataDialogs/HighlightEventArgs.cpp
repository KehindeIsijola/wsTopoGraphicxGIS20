#include "HighlightEventArgs.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		HighlightEventArgs::HighlightEventArgs(bool isHighlighted)
		{
			_isHighlighted = isHighlighted;
		}

		bool HighlightEventArgs::IsHighlighted::get()
		{
			return _isHighlighted;
		}

		void HighlightEventArgs::IsHighlighted::set(bool value)
		{
			_isHighlighted = value;
		}
	}
}
