using namespace System;

#include "LabelDrawState.h"
#include "ILabelCategory.h"

namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LabelDrawState::LabelDrawState(ILabelCategory ^category)
		{
			Category = category;
			Visible = true;
		}

		LabelDrawState::LabelDrawState(ILabelCategory ^category, bool selected, bool visible)
		{
			Category = category;
			Selected = selected;
			Visible = visible;
		}
	}
}
