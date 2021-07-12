#include "ZoomFunction.h"
#include "../Drawing/IMapFrame.h"
#include "../Components/IMap.h"
#include "GeoMouseArgs.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		ZoomFunction::ZoomFunction(IMap ^inMap) : MapFunction(inMap)
		{
			Configure();
		}

		void ZoomFunction::Configure()
		{
			_zoomTimer = gcnew Timer();
			_zoomTimer->Interval = 100;
			_zoomTimer->Tick += ZoomTimerTick;
			_client = Rectangle::Empty;
		}

		void ZoomFunction::ZoomTimerTick(Object ^sender, EventArgs ^e)
		{
			_zoomTimer->Stop();
			if (_mapFrame == nullptr)
			{
				return;
			}
			_client = Rectangle::Empty;
			_mapFrame->ResetExtents();

		}

		void ZoomFunction::OnMouseWheel(GeoMouseArgs ^e)
		{

			_zoomTimer->Stop(); // if the timer was already started, stop it.
			Rectangle ^r = e->Map->MapFrame->View;

			// For multiple zoom steps before redrawing, we actually
			// want the x coordinate relative to the screen, not
			// the x coordinate relative to the previously modified view.
			if (_client == Rectangle::Empty)
			{
				_client = r;
			}
			int cw = _client->Width;
			int ch = _client->Height;

			int w = r->Width;
			int h = r->Height;
			if (e->Delta > 0)
			{

				r->Inflate(-w / 4, -h / 4);
				// try to keep the mouse cursor in the same geographic position
				r->X += (e->X * w / (2 * cw)) - w / 4;
				r->Y += (e->Y * w / (2 * cw)) - h / 4;
			}
			else
			{
				r->Inflate(w / 2, h / 2);
				r->X += w / 2 - (e->X * w / cw);
				r->Y += h / 2 - (e->Y * w / cw);

			}

			e->Map->MapFrame->View = r;
			e->Map->Invalidate();
			_zoomTimer->Start();
			_mapFrame = e->Map->MapFrame;
			MapFunction::OnMouseWheel(e);
		}
	}
}
