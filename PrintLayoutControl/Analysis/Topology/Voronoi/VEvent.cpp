#include "VEvent.h"
#include "VNode.h"
#include "ToolBox.h"

using namespace System;
namespace MapWindow
{
	namespace Analysis
	{

		int VEvent::CompareTo(Object ^obj)
		{
			if (!(dynamic_cast<VEvent^>(obj) != nullptr))
			{
				throw gcnew ArgumentException("obj not VEvent!");
			}
			int i = Y.CompareTo((safe_cast<VEvent^>(obj))->Y);
			return i != 0 ? i : X.CompareTo((safe_cast<VEvent^>(obj))->X);
		}

		VDataEvent::VDataEvent(Vector2 dp)
		{
			DataPoint = dp;
		}

		double VDataEvent::Y::get()
		{
			return DataPoint.Y;
		}

		double VDataEvent::X::get()
		{
			return DataPoint.X;
		}

		double VCircleEvent::Y::get()
		{
			return Center.Y + MathTools::Dist(NodeN->DataPoint.X, NodeN->DataPoint.Y, Center.X, Center.Y);
		}

		double VCircleEvent::X::get()
		{
			return Center.X;
		}
	}
}
