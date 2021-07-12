#include "LegendObjects.h"
#include "globals.h"


namespace LegendControl
{

	ColorInfo::ColorInfo(Color start, Color end, const std::wstring &pCaption, bool transparent)
	{
		StartColor = start;
		EndColor = end;
		Caption = pCaption;
		IsTransparent = transparent;
	}

	ColorInfo::ColorInfo(Color start, Color end, const std::wstring &pCaption)
	{
		StartColor = start;
		EndColor = end;
		Caption = pCaption;
		IsTransparent = false;

	}

	DragInfo::DragInfo()
	{
		Reset();
	}

	void DragInfo::Reset()
	{
		Dragging = false;
		MouseDown = false;
		StartY = 0;
		LegendLocked = false;
		DragLayerIndex = -1;
		DragGroupIndex = -1;
		TargetGroupIndex = -1;
		TargetLayerIndex = -1;
	}

	bool DragInfo::getDraggingLayer() const
	{
		if (DragLayerIndex != -1)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	void DragInfo::StartGroupDrag(int MouseY, int GroupIndex)
	{
		MouseDown = true;
		DragGroupIndex = GroupIndex;
		DragLayerIndex = Constants::INVALID_INDEX;
		StartY = MouseY;
	}

	void DragInfo::StartLayerDrag(int MouseY, int GroupIndex, int LayerIndex)
	{
		MouseDown = true;
		DragGroupIndex = GroupIndex;
		DragLayerIndex = LayerIndex;
		StartY = MouseY;

	}
}
