#include "ClickZoomFunction.h"
#include "../Components/IMap.h"
#include "../Drawing/MapDrawArgs.h"
#include "GeoMouseArgs.h"
#include "../Components/Map.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		ClickZoomFunction::ClickZoomFunction(IMap ^inMap) : MapFunction(inMap)
		{
			_selectionPen = gcnew Pen(Color::Black);
			_selectionPen->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;
		}

		void ClickZoomFunction::OnDraw(MapDrawArgs ^e)
		{
			if (_isDragging)
			{
				Rectangle ^r = Opp::RectangleFromPoints(_startPoint, _currentPoint);
				r->Width -= 1;
				r->Height -= 1;
				e->Graphics->DrawRectangle(Pens::White, r);
				e->Graphics->DrawRectangle(_selectionPen, r);
			}
			MapFunction::OnDraw(e);
		}

		void ClickZoomFunction::OnMouseDown(GeoMouseArgs ^e)
		{
			_startPoint = e->Location;
			_geoStartPoint = e->GeographicLocation;
			if (e->Button == MouseButtons->Left)
			{
				_isDragging = true;
			}


			MapFunction::OnMouseDown(e);
		}

		void ClickZoomFunction::OnMouseMove(GeoMouseArgs ^e)
		{
			_currentPoint = e->Location;
			Map->Invalidate();
			MapFunction::OnMouseMove(e);
		}

		void ClickZoomFunction::OnMouseUp(GeoMouseArgs ^e)
		{
			bool handled = false;
			_currentPoint = e->Location;

			Map->Invalidate();
			if (_isDragging)
			{
				if (_geoStartPoint != nullptr && _startPoint != e->Location)
				{
					IEnvelope ^env = gcnew Envelope(_geoStartPoint->X, e->GeographicLocation->X, _geoStartPoint->Y, e->GeographicLocation->Y);
					if (Math::Abs(e->X - _startPoint->X) > 1 && Math::Abs(e->Y - _startPoint->Y) > 1)
					{
						e->Map->Extents = env;
						handled = true;
					}
				}
			}
			_isDragging = false;

			if (handled == false)
			{
				Rectangle ^r = e->Map->MapFrame->View;
				int w = r->Width;
				int h = r->Height;
				if (e->Button == MouseButtons->Left)
				{
					r->Inflate(-r->Width / 4, -r->Height / 4);
					// The mouse cursor should anchor the geographic location during zoom.
					r->X += (e->X / 2) - w / 4;
					r->Y += (e->Y / 2) - h / 4;
				}
				else
				{
					r->Inflate(r->Width / 2, r->Height / 2);
					r->X += w / 2 - e->X;
					r->Y += h / 2 - e->Y;
				}
				e->Map->MapFrame->View = r;
				e->Map->MapFrame->ResetExtents();
			}

			MapFunction::OnMouseUp(e);
		}
	}
}
