using namespace System;

#include "PanFunction.h"
#include "../Components/IMap.h"
#include "GeoMouseArgs.h"
#include "../Components/Map.h"

using namespace System::Drawing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		PanFunction::PanFunction(IMap ^inMap) : MapFunction(inMap)
		{

		}

		bool PanFunction::IsDragging::get()
		{
			return _isDragging;
		}

		void PanFunction::OnMouseDown(GeoMouseArgs ^e)
		{

			if (e->Button == MouseButtons->Left && _preventDrag == false)
			{
				//PreventBackBuffer = true;
				_isDragging = true;
				_dragStart = e->Location;
				_source = e->Map->MapFrame->View;
				Map->CollectAfterDraw = false;

			}
			MapFunction::OnMouseDown(e);
		}

		void PanFunction::OnMouseMove(GeoMouseArgs ^e)
		{

			if (_isDragging)
			{
				Point ^diff = gcnew Point();
				diff->X = _dragStart->X - e->X;
				diff->Y = _dragStart->Y - e->Y;
				e->Map->MapFrame->View = gcnew Rectangle(_source->X + diff->X, _source->Y + diff->Y, _source->Width, _source->Height);
				Map->Invalidate();
			}
			MapFunction::OnMouseMove(e);
		}

		void PanFunction::OnMouseUp(GeoMouseArgs ^e)
		{
			if (e->Button == MouseButtons->Left && _isDragging)
			{
				_isDragging = false;
				//PreventBackBuffer = false;
				Point ^diff = gcnew Point();
				diff->X = _dragStart->X - e->X;
				diff->Y = _dragStart->Y - e->Y;
				e->Map->MapFrame->View = gcnew Rectangle(_source->X + diff->X, _source->Y + diff->Y, _source->Width, _source->Height);
				Map->Invalidate();
				Application::DoEvents();
				_preventDrag = true;
				e->Map->CollectAfterDraw = true;
				//e.Map.MapFrame.View = new Rectangle(_source.X + diff.X, _source.Y + diff.Y, _source.Width, _source.Height); 
				e->Map->MapFrame->Pan(gcnew Point(diff->X, diff->Y));
				_preventDrag = false;
				//e.Map.MapFrame.ResetExtents();
			}

			Map->Invalidate();
			MapFunction::OnMouseUp(e);
		}
	}
}
